/*******************************************************************************
* \file bthci_agent_interface.c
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
#include "cycfg_pins.h"


// PSB3 is BLE_ONLY device. Hence maximum data length would not exceed 261
#define ACL_PKT_LEN_MAX 261

/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/
// Buffer for sending ACL data to lower
static __attribute__((aligned(4))) uint8_t acl_h2d_buffer[ACL_PKT_LEN_MAX];

/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/


/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/

BTSTACK_PORTING_SECTION_BEGIN
static wiced_result_t bthci_agent_check_and_send_to_lower(hci_packet_type_t pkt_type, uint8_t *p_data, uint16_t len)
{
    cybt_result_t result;
    wiced_result_t ret_val = WICED_SUCCESS;

    SPIF_TRACE_DEBUG("send_to_lower(): pkt_type = %d, p_data = %p, len = %d", pkt_type, p_data, len);

    if((NULL == p_data) || (0U == len))
    {
        SPIF_TRACE_ERROR("send_to_lower(): Invalid data(%p) or length(%d) for pkt_type(%d) ",
                         p_data,
                         len,
                         pkt_type
                         );
        return WICED_ERROR;
    }
    
    result = bthci_agent_hci_write(pkt_type, p_data, (uint32_t)len);
    if(CYBT_SUCCESS != result)
    {
//		Cy_GPIO_Set(BROWN_GPIO1_PORT, BROWN_GPIO1_PIN); // P4.5
		
        SPIF_TRACE_ERROR("send_to_lower(): hci write failed (ret = 0x%x) for pkt_type(%d) ",
                         result,
                         pkt_type
                         );
//        Cy_GPIO_Clr(BROWN_GPIO1_PORT, BROWN_GPIO1_PIN); // P4.5
        ret_val = WICED_ERROR;
    }

    return (ret_val);    
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
uint8_t *bthci_agent_get_acl_to_lower_buffer(wiced_bt_transport_t transport, uint32_t size)
{
	UNUSED_VARIABLE(transport);
    if(size > (uint32_t)ACL_PKT_LEN_MAX)
    {
        SPIF_TRACE_ERROR("get_acl_to_lower_buffer() failure ");
        return NULL;
    }

    return (acl_h2d_buffer);
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
wiced_result_t bthci_agent_send_acl_to_lower(wiced_bt_transport_t transport,
                                            uint8_t *p_data,
                                            uint16_t len
                                            )
{
	UNUSED_VARIABLE(transport);
    return(bthci_agent_check_and_send_to_lower(HCI_PACKET_TYPE_ACL, p_data, len));
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
wiced_result_t bthci_agent_send_iso_to_lower(uint8_t *p_data,
                                            uint16_t len
                                            )
{
    return(bthci_agent_check_and_send_to_lower(HCI_PACKET_TYPE_ISO, p_data, len));
}
BTSTACK_PORTING_SECTION_END

wiced_result_t bthci_agent_send_cmd_to_lower(uint8_t *p_cmd, uint16_t cmd_len)
{
    return(bthci_agent_check_and_send_to_lower(HCI_PACKET_TYPE_COMMAND, p_cmd, cmd_len));
}

uint8_t *bthci_agent_get_sco_to_lower_buffer(uint32_t size)
{
    //NA
    UNUSED_VARIABLE(size);
    return (NULL);
}

wiced_result_t bthci_agent_send_sco_to_lower(uint8_t* p_data, uint8_t len)
{
    //NA
    UNUSED_VARIABLE(p_data);
    UNUSED_VARIABLE(len);
    return WICED_SUCCESS;
}
