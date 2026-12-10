/*******************************************************************************
* \file btss_ipc_interface.c
*
* \brief
* This file implements the WICED BT stack porting interface.
*
********************************************************************************
* \copyright
* Copyright 2018-2019 Cypress Semiconductor Corporation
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
*******************************************************************************/

#include <string.h>

#include "platform_interface.h"
#include "cybt_platform_trace.h"

#include "btss_ipc_internal.h"


/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/
//cy_mutex_t bt_stack_mutex;
//char bt_trace_buf[CYBT_TRACE_BUFFER_SIZE];

/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
extern uint8_t *btss_ipc_hci_get_buffer(hci_packet_type_t pti, uint32_t size);
//extern pf_wiced_exception pf_platform_exception;
//extern cyhal_wdt_t platform_wdt_obj;
//wiced_result_t host_stack_platform_smp_adapter_init(void);

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/

BTSTACK_PORTING_SECTION_BEGIN
uint8_t *btss_ipc_get_acl_to_lower_buffer(wiced_bt_transport_t transport, uint32_t size)
{
    uint8_t *p_bt_msg;

    p_bt_msg = btss_ipc_hci_get_buffer(HCI_PACKET_TYPE_ACL, size);

    if(NULL == p_bt_msg)
    {
        SPIF_TRACE_ERROR("get_acl_to_lower_buffer() failure ");
    }

    return (p_bt_msg);
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
wiced_result_t btss_ipc_send_acl_to_lower(wiced_bt_transport_t transport,
                                            uint8_t *p_data,
                                            uint16_t len
                                            )
{
    cybt_result_t result;
    wiced_result_t ret_val = WICED_SUCCESS;

    SPIF_TRACE_DEBUG("send_acl_to_lower(): p_data = %p, len = %d",
                     p_data,
                     len
                     );

    if(NULL == p_data || 0 == len)
    {
        SPIF_TRACE_ERROR("send_acl_to_lower(): Invalid data(%p) or length(%d)",
                         p_data,
                         len
                         );
        return WICED_ERROR;
    }

    result = btss_ipc_hci_write(HCI_PACKET_TYPE_ACL, p_data, len);
    if(CYBT_SUCCESS != result)
    {
        SPIF_TRACE_ERROR("send_acl_to_lower(): hci write failed (ret = 0x%x)",
                         result
                         );
        ret_val = WICED_ERROR;
    }

    return (ret_val);
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
wiced_result_t btss_ipc_send_iso_to_lower(uint8_t *p_data,
                                            uint16_t len
                                            )
{
    cybt_result_t result;
    wiced_result_t ret_val = WICED_SUCCESS;
    uint8_t *p_bt_msg;

    SPIF_TRACE_DEBUG("send_iso_to_lower(): p_data = %p, len = %d",
                     p_data,
                     len
                     );

    if(NULL == p_data || 0 == len)
    {
        SPIF_TRACE_ERROR("send_iso_to_lower(): Invalid data(%p) or length(%d)",
                         p_data,
                         len
                         );
        return WICED_ERROR;
    }

    p_bt_msg = btss_ipc_hci_get_buffer(HCI_PACKET_TYPE_ISO, len);

    if(NULL == p_bt_msg)
    {
        SPIF_TRACE_ERROR("send_iso_to_lower(): get buffer failure ");
        return WICED_ERROR;
    }

    memcpy(p_bt_msg, p_data, len);

    result = btss_ipc_hci_write(HCI_PACKET_TYPE_ISO, p_bt_msg, len);

    if(CYBT_SUCCESS != result)
    {
        SPIF_TRACE_ERROR("send_iso_to_lower(): hci write failed (ret = 0x%x)",
                         result
                         );
        ret_val = WICED_ERROR;
    }

    return (ret_val);
}
BTSTACK_PORTING_SECTION_END

wiced_result_t btss_ipc_send_cmd_to_lower(uint8_t *p_cmd, uint16_t cmd_len)
{
    cybt_result_t result;
    uint8_t *p_bt_msg;

    SPIF_TRACE_DEBUG("send_cmd_to_lower(): cmd = %p, cmd_len = %d",
                     p_cmd,
                     cmd_len
                     );

    if(NULL == p_cmd || 0 == cmd_len)
    {
        SPIF_TRACE_ERROR("send_cmd_to_lower(): Invalid command (%p) or length(%d)",
                         p_cmd,
                         cmd_len
                         );
        return WICED_ERROR;
    }

    p_bt_msg = btss_ipc_hci_get_buffer(HCI_PACKET_TYPE_COMMAND, cmd_len);

    if(NULL == p_bt_msg)
        return WICED_ERROR;

    memcpy(p_bt_msg, p_cmd, cmd_len);

    result = btss_ipc_hci_write(HCI_PACKET_TYPE_COMMAND, p_bt_msg, cmd_len);

    if(CYBT_SUCCESS != result)
    {
        SPIF_TRACE_ERROR("send_cmd_lower(): hci write failed (ret = 0x%x)",
                         result
                         );
        return WICED_ERROR;
    }

    return WICED_SUCCESS;
}

uint8_t *btss_ipc_get_sco_to_lower_buffer(uint32_t size)
{
    //NA
    return (NULL);
}

wiced_result_t btss_ipc_send_sco_to_lower(uint8_t* p_data, uint8_t len)
{
    //NA
    return WICED_SUCCESS;
}

