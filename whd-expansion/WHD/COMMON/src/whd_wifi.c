/*
 * Copyright 2025, Cypress Semiconductor Corporation (an Infineon company)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/** @file
 *
 * Implements functions called by WHD user APIs, but not directly exposed to user
 *
 * This file provides functions which are not directly exposed to user but, called by end-user functions which allow actions such as
 * seting the MAC address, getting channel info, etc
 */

#include "whd_ap.h"
#include "whd_buffer_api.h"
#include "whd_chip_constants.h"
#include "whd_debug.h"
#include "whd_events_int.h"
#ifndef PROTO_MSGBUF
#include "whd_cdc_bdc.h"
#endif /* PROTO_MSGBUF */
#include "whd_thread_internal.h"
#include "whd_utils.h"
#include "whd_wifi_api.h"
#include "whd_wlioctl.h"
#include "whd_proto.h"

/******************************************************
* @cond       Constants
******************************************************/
#define MAC_ADDRESS_LOCALLY_ADMINISTERED_BIT 0x02
#define WL_ASSOC_INFO_MAX 512
#define WL_EXTRA_BUF_MAX 2048

/******************************************************
*             Local Structures
******************************************************/



/******************************************************
*                   Variables
******************************************************/
void (*whd_wifi_link_update_callback)(void) = NULL;

/******************************************************
*             Function definitions
******************************************************/

static whd_result_t whd_get_iovar_raw(whd_interface_t ifp, const char *iovar_name,
                                      uint16_t request_len, uint8_t *out_buffer,
                                      size_t expected_len)
{
    whd_driver_t whd_driver = ifp->whd_driver;
    whd_buffer_t buffer;
    whd_buffer_t response = NULL;
    whd_result_t result;
    whd_result_t release_result;
    void *request;
    uint8_t *data;
    uint16_t response_len;

    request = whd_proto_get_iovar_buffer(whd_driver, &buffer, request_len, iovar_name);
    CHECK_IOCTL_BUFFER(request);

    result = whd_proto_get_iovar(ifp, buffer, &response);
    if (result != WHD_SUCCESS)
    {
        return result;
    }

    if (response == NULL)
    {
        return WHD_WLAN_BADLEN;
    }

    response_len = whd_buffer_get_current_piece_size(whd_driver, response);
    data = whd_buffer_get_current_piece_data_pointer(whd_driver, response);
    if ( (data == NULL) || (response_len < expected_len) )
    {
        result = WHD_WLAN_BADLEN;
    }
    else
    {
        whd_mem_memcpy(out_buffer, data, expected_len);
    }

    release_result = whd_buffer_release(whd_driver, response, WHD_NETWORK_RX);
    if ( (result == WHD_SUCCESS) && (release_result != WHD_SUCCESS) )
    {
        return release_result;
    }

    return result;
}

whd_result_t whd_get_assoc_ie_info(whd_interface_t ifp, whd_assoc_info_t *whd_assoc_info)
{
    whd_result_t result;
    wl_assoc_info_t assoc_info;
    size_t req_header_len = sizeof(struct wl_dot11_assoc_req);
    const size_t resp_header_len = sizeof(struct wl_dot11_assoc_resp);
    size_t req_ies_len = 0;
    size_t resp_ies_len = 0;

    CHECK_IFP_NULL(ifp);
    CHECK_DRIVER_NULL(ifp->whd_driver);
    if ( (whd_assoc_info == NULL) || (whd_assoc_info->req_ies == NULL) ||
         (whd_assoc_info->resp_ies == NULL) )
    {
        return WHD_BADARG;
    }

    whd_assoc_info->req_ies_len = 0;
    whd_assoc_info->resp_ies_len = 0;

    result = whd_get_iovar_raw(ifp, IOVAR_STR_ASSOC_INFO, WL_EXTRA_BUF_MAX,
                               (uint8_t *)&assoc_info, sizeof(assoc_info));
    if (result != WHD_SUCCESS)
    {
        return result;
    }

    assoc_info.req_len = dtoh32(assoc_info.req_len);
    assoc_info.resp_len = dtoh32(assoc_info.resp_len);
    assoc_info.flags = dtoh32(assoc_info.flags);

    if ( (assoc_info.flags & WLC_ASSOC_REQ_IS_REASSOC) != 0 )
    {
        req_header_len += WHD_ETHER_ADDR_LEN;
    }

    if (assoc_info.req_len != 0)
    {
        if ( (assoc_info.req_len < req_header_len) ||
             (assoc_info.req_len > req_header_len + WL_ASSOC_INFO_MAX) )
        {
            return WHD_WLAN_BADLEN;
        }
        req_ies_len = assoc_info.req_len - req_header_len;
    }

    if (assoc_info.resp_len != 0)
    {
        if ( (assoc_info.resp_len < resp_header_len) ||
             (assoc_info.resp_len > resp_header_len + WL_ASSOC_INFO_MAX) )
        {
            return WHD_WLAN_BADLEN;
        }
        resp_ies_len = assoc_info.resp_len - resp_header_len;
    }

    if (req_ies_len != 0)
    {
        result = whd_get_iovar_raw(ifp, IOVAR_STR_ASSOC_REQ_IES, WL_ASSOC_INFO_MAX,
                                   whd_assoc_info->req_ies, req_ies_len);
        if (result != WHD_SUCCESS)
        {
            return result;
        }
    }

    if (resp_ies_len != 0)
    {
        result = whd_get_iovar_raw(ifp, IOVAR_STR_ASSOC_RESP_IES, WL_ASSOC_INFO_MAX,
                                   whd_assoc_info->resp_ies, resp_ies_len);
        if (result != WHD_SUCCESS)
        {
            return result;
        }
    }

    whd_assoc_info->req_ies_len = req_ies_len;
    whd_assoc_info->resp_ies_len = resp_ies_len;

    return WHD_SUCCESS;
}

whd_result_t whd_wifi_set_mac_address(whd_interface_t ifp, whd_mac_t mac)
{
    whd_buffer_t buffer;
    uint32_t *data;
    whd_driver_t whd_driver = ifp->whd_driver;

    /* AP interface needs to come up with MAC different from STA  */
#ifdef APOLLO_AUDIO

    /* Work around the issue of asking API to set one address and it sets a different address.
     * This will cause any comparison of set and get mac address to fail.  TODO: move twiddling this
     * bit to a higher level.
     */
    if (0)
#else
    if (ifp->role == WHD_AP_ROLE)
#endif
    {
        whd_mac_t ap_mac_address;

        whd_mem_memcpy(&ap_mac_address, &mac, sizeof(whd_mac_t) );
        if (ap_mac_address.octet[0] & MAC_ADDRESS_LOCALLY_ADMINISTERED_BIT)
        {
            ap_mac_address.octet[0] &= (uint8_t) ~(MAC_ADDRESS_LOCALLY_ADMINISTERED_BIT);
        }
        else
        {
            ap_mac_address.octet[0] |= MAC_ADDRESS_LOCALLY_ADMINISTERED_BIT;
        }

        data = (uint32_t *)whd_proto_get_iovar_buffer(whd_driver, &buffer, sizeof(whd_mac_t), IOVAR_STR_CUR_ETHERADDR);
        CHECK_IOCTL_BUFFER(data);
        whd_mem_memcpy(data, &ap_mac_address, sizeof(whd_mac_t) );
        CHECK_RETURN(whd_proto_set_iovar(ifp, buffer, NULL) );

        if (memcmp(&mac, &ap_mac_address, sizeof(whd_mac_t) ) != 0)
        {
            WPRINT_WHD_INFO( (" STA MAC address : %02x:%02x:%02x:%02x:%02x:%02x \n"
                              " AP  MAC address : %02x:%02x:%02x:%02x:%02x:%02x \n",
                              mac.octet[0], mac.octet[1], mac.octet[2],
                              mac.octet[3], mac.octet[4], mac.octet[3],
                              ap_mac_address.octet[0], ap_mac_address.octet[1], ap_mac_address.octet[2],
                              ap_mac_address.octet[3], ap_mac_address.octet[4], ap_mac_address.octet[3]) );
        }
    }
    else
    {
        data = (uint32_t *)whd_proto_get_iovar_buffer(whd_driver, &buffer, sizeof(whd_mac_t), IOVAR_STR_CUR_ETHERADDR);
        CHECK_IOCTL_BUFFER(data);
        whd_mem_memcpy(data, &mac, sizeof(whd_mac_t) );
        CHECK_RETURN(whd_proto_set_iovar(ifp, buffer, NULL) );
    }

    return WHD_SUCCESS;
}
