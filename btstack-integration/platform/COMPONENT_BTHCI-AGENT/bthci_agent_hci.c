/***************************************************************************//**
* \file bthci_agent_hci.c
*
* \brief
* Implementation for BT porting interface on FreeRTOS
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

#include "mtb_bt154.h"

#include "cybt_platform_trace.h"
#include "platform_interface.h"
#include "wiced_bt_stack_platform.h"

#include "cycfg_pins.h"
#include "cybsp_bt_config.h"

/******************************************************************************
 *                                Constants
 ******************************************************************************/
#define NOT_IN_ISR              (false)
#define IN_ISR                  (true)

#define MAX_IPC_RETRIES         (20)
// PSB3 is LE only. Hence maximum rx_packet_length would not exceed 261.
#define HCI_RX_PKT_LEN_MAX      (261)

#ifndef BT154_TASK_STACK_SIZE
#define BT154_TASK_STACK_SIZE  4608 /*in Bytes*/
#endif

/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/
typedef struct
{
	bt154_app_event_handler_t handler;
	uint32_t eventId;
} bthci_agent_bt154_app_event_handler_t;

/******************************************************************************
 *                           Callback Prototypes
 ******************************************************************************/
//cy_en_syspm_status_t cybt_platform_syspm_DeepSleepCallback(cy_stc_syspm_callback_params_t* callbackParams,
//                                                 cy_en_syspm_callback_mode_t mode);

/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/


uint8_t is_stack_inited = 0;

#if 0
static cy_stc_syspm_callback_params_t cybt_syspm_callback_param = { NULL, NULL };
static cy_stc_syspm_callback_t        cybt_syspm_callback       =
{
    .callback       = &cybt_platform_syspm_DeepSleepCallback,
    .type           = (cy_en_syspm_callback_type_t) CY_SYSPM_MODE_DEEPSLEEP_RAM,
    .callbackParams = &cybt_syspm_callback_param,
    .order          = 253u,
};
#endif


__attribute__((aligned(4))) uint8_t packet_buffer[HCI_RX_PKT_LEN_MAX];

bt154_hci_client_t g_platform_bt154_hci_client;
bt154_func_list_t *p_platform_bt154_hci_client_func_list;

void bthci_agent_process_timer(uint32_t eventId);
void bthci_agent_call_app_in_stack_context(uint32_t eventId);

bthci_agent_bt154_app_event_handler_t app_event_handler[] = {
	{.handler = bthci_agent_process_timer, .eventId = 0},
	{.handler = bthci_agent_call_app_in_stack_context, .eventId = 1},
};


/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
extern void cybt_platform_exception_handler(uint16_t error, uint8_t *ptr, uint32_t length);
extern void cybt_core_stack_init(void);
extern void host_stack_platform_interface_deinit(void);

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/

void bthci_agent_process_timer(uint32_t eventId)
{
	BTHCIAGENT_TRACE_DEBUG("TIMER_CB triggered! %ld \r\n", eventId);
	wiced_bt_process_timer();
}
void bthci_agent_call_app_in_stack_context(uint32_t eventId)
{
	BTHCIAGENT_TRACE_DEBUG("SERIALIZE_CB triggered! %ld \r\n", eventId);
	call_app_in_stack_context();
}

BTSTACK_PORTING_SECTION_BEGIN
cybt_result_t send_msg_to_bt154_hci_client(const uint16_t msg, bool is_from_isr)
{
    cybt_result_t result;
    UNUSED_VARIABLE(is_from_isr);

    switch(msg)
    {
        case BTHCI_AGENT_EVT_TIMEOUT:
            result = mtb_bt154_appPostExtEvent(app_event_handler[0].eventId);
            break;
//        case BT_EVT_TASK_SHUTDOWN:
//            result = ipc_send_msg_to_bt_task(&shutdown_msg, is_from_isr);
//            result = ipc_send_msg_to_bt_task(&reset_msg, is_from_isr);
//            break;
        case BTHCI_AGENT_EVT_APP_SERIALIZATION:
            result = mtb_bt154_appPostExtEvent(app_event_handler[1].eventId);        
            break;
        default:
            result = CYBT_ERR_BADARG;
            break;
    }
    return (result);
}
BTSTACK_PORTING_SECTION_END

//cy_en_syspm_status_t cybt_platform_syspm_DeepSleepCallback(cy_stc_syspm_callback_params_t* callbackParams,
//                                                 cy_en_syspm_callback_mode_t mode)
//{
//    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;
//
//    return retVal;
//}

cybt_result_t bthci_agent_hci_write(hci_packet_type_t pti,
                                      uint8_t *p_data,
                                      uint32_t length
                                      )
{
    cybt_result_t status =  CYBT_SUCCESS;

    // ToDo handle retry in case of failure
    status = (cybt_result_t)p_platform_bt154_hci_client_func_list->write(&g_platform_bt154_hci_client, p_data, length, pti);
    
    return status;
}


cybt_result_t bthci_agent_hci_close(void)
{
    cy_rslt_t result;
    cybt_result_t status = CYBT_SUCCESS;

    BTHCIAGENT_TRACE_DEBUG("[%s] Enter \r\n", __FUNCTION__);

    // Deregister external event handlers registered during init
    for(uint8_t i = 0; i < sizeof(app_event_handler)/sizeof(app_event_handler[0]); i++)
    {
        result = mtb_bt154_appDeregisterExtEventHandler(app_event_handler[i].eventId);
        if (result != CY_RSLT_SUCCESS)
        {
            BTHCIAGENT_TRACE_ERROR("[%s] Deregister event handler [%d] failed: 0x%x \r\n", __FUNCTION__, i, result);
            status = CYBT_ERR_GENERIC;
        }
    }

    // Deregister the HCI client
    result = mtb_bt154_deregisterHciClient(&g_platform_bt154_hci_client);
    if (result != CY_RSLT_SUCCESS)
    {
        BTHCIAGENT_TRACE_ERROR("[%s] Deregister HCI client failed: 0x%x \r\n", __FUNCTION__, result);
        status = CYBT_ERR_GENERIC;
    }

    // Clear the function list pointer
    p_platform_bt154_hci_client_func_list = NULL;

    // Fully deinitialize the BT154 application
    result = mtb_bt154_appDeinit();
    if (result != CY_RSLT_SUCCESS)
    {
        BTHCIAGENT_TRACE_ERROR("[%s] mtb_bt154_appDeinit failed: 0x%x \r\n", __FUNCTION__, result);
        status = CYBT_ERR_GENERIC;
    }

    wiced_bt_stack_shutdown();
    host_stack_platform_interface_deinit();
    // Clear stack initialization flag
    is_stack_inited = 0;

    BTHCIAGENT_TRACE_DEBUG("[%s] Exit (status: 0x%x) \r\n", __FUNCTION__, status);

    return status;
}


bool bthci_agent_process_coredump(uint8_t *p_data, uint32_t length)
{
    /* You may get multiple core dump packets don't assert here */
    cybt_platform_exception_handler(CYBT_CONTROLLER_CORE_DUMP, p_data, length);
    return true;
}

// ToDo Add once DSI crypto Suite is available
void bthci_agent_get_trng(uint8_t *p_rand, uint8_t *p_len)
{
    UNUSED_VARIABLE(p_rand);
    UNUSED_VARIABLE(p_len);
}

bool bthci_agent_get_sleep_mode_enabled(void)
{
    bool sleep_mode = false;

    if(CYBSP_BT_PLATFORM_CFG_SLEEP_MODE_LP_ENABLED)
    {
        sleep_mode = true;
    }

    return sleep_mode;
}

bool bthci_agent_handle_hci_rx_packet(uint8_t *buffer, uint16_t length)
{
    uint8_t pti;
    uint8_t *p_hci_rx_pkt;
    
    if((buffer == NULL) || (length == 0))
        return false;

    pti = buffer[0];
    p_hci_rx_pkt = &buffer[1];

    //BTHCIAGENT_TRACE_DEBUG("%s PTI:%d \n", __func__, pti);
    
    switch(pti)
    {
        case HCI_PACKET_TYPE_EVENT:
            hci_event_packet_header_t *p_hci_evt_header = (hci_event_packet_header_t *)p_hci_rx_pkt;
            // ToDo if(false == CYBT_PLATFORM_HCI_PROCESS_IF_COREDUMP(&packet_buffer[0], length))
            {
                /* If not core dump packet process through btstack */
                wiced_bt_process_hci_events(p_hci_rx_pkt, (sizeof(hci_event_packet_header_t) + p_hci_evt_header->content_length));
            }
            break;

        case HCI_PACKET_TYPE_ACL:
            hci_acl_packet_header_t *p_hci_acl_header = (hci_acl_packet_header_t *)p_hci_rx_pkt;                
            wiced_bt_process_acl_data(p_hci_rx_pkt, (sizeof(hci_acl_packet_header_t) + p_hci_acl_header->length));
            break;

        case HCI_PACKET_TYPE_SCO:
            //NA
            break;
        case HCI_PACKET_TYPE_ISO:
            hci_iso_packet_header_t *p_hci_iso_header = (hci_iso_packet_header_t *)p_hci_rx_pkt;
            wiced_bt_process_isoc_data(p_hci_rx_pkt, (sizeof(hci_iso_packet_header_t) + p_hci_iso_header->content_length));
            break;

        case HCI_PACKET_TYPE_DIAG:
            //sent packet to tracing uart
            break;

        default:
            return false;
    }

    return true;
}

bt154_event_cb_rsp_t bt154_hci_client_EventHandler(bt154_ext_event_t event, void *eventInfo)
{
	//BTHCIAGENT_TRACE_DEBUG("[%s] event:%ld \r\n", __FUNCTION__, event);
    switch(event)
    {
        case BT154_EXT_EVENT_GET_D2H_BUFFER:
        {
            // provide the buffer to copy D2H data
            bt154_event_data_get_buf_t *p_getD2hBuffer = (bt154_event_data_get_buf_t *)eventInfo;
            p_getD2hBuffer->pHciBufferPtr = &packet_buffer[0];

            return BT154_EVENT_CB_RSP_SUCCESS;
        }
        case BT154_EXT_EVENT_NEW_D2H_PACKET:
        {
            // Process received D2H data
            bt154_event_data_new_buf_t *p_new_rx_packet = (bt154_event_data_new_buf_t *)eventInfo;
            
            if(is_stack_inited)
            {
				if(bthci_agent_handle_hci_rx_packet(p_new_rx_packet->pHciPacket, p_new_rx_packet->length) == false)
				{
					return BT154_EVENT_CB_RSP_ERROR;
				}
            }
            else
            {
                BTHCIAGENT_TRACE_ERROR("Received packet from controller before AIROC stack init! \r\n");
                return BT154_EVENT_CB_RSP_ERROR;
            }
            return BT154_EVENT_CB_RSP_SUCCESS;
        }
        case BT154_EXT_EVENT_SET_CONFIG:
        {
            // Nothing to be done
            BTHCIAGENT_TRACE_DEBUG("BT154_EXT_EVENT_SET_CONFIG received \r\n");
            bt154_set_config_id_t config_id;
            
            bt154_set_config_event_data_t *p_set_config_evt_data = (bt154_set_config_event_data_t *)eventInfo;
            config_id = p_set_config_evt_data->configId;
            
            BTHCIAGENT_TRACE_DEBUG("config_id : %d \r\n", config_id);
            
            switch(config_id)
            {
				case BT154_CONFIG_ID_SET_UART_BAUD_RATE:
				    break;
				case BT154_CONFIG_ID_APPLY_UART_BAUD_RATE:
				    break;
				case BT154_CONFIG_ID_SET_SLEEP_PARAMS:
				    break;
				case BT154_CONFIG_ID_SET_FLOW_CONTROL:
				{
					bt154_set_config_flow_control_t *p_flow_control_config = (bt154_set_config_flow_control_t *)p_set_config_evt_data->params;
					bool flow = p_flow_control_config->flowOn;
					BTHCIAGENT_TRACE_DEBUG("flow : %d \r\n", flow);
					
					bt154_state_t state = g_platform_bt154_hci_client.stateAndInfo.state;
					
					BTHCIAGENT_TRACE_DEBUG("state : %d \r\n", state);
			
					if(flow == true)
					{
						if(state == BT154_STATE_BOOTLOADER)
						{
                            // No need to do anything
						}
						else if(state == BT154_STATE_TRANSPORT_READY)
						{
							is_stack_inited = 1;
							cybt_core_stack_init();
						}
					}
				}
				    break;
				case BT154_CONFIG_ID_SET_DEV_WAKE_GPIO:
				    break;
				case BT154_CONFIG_ID_SET_HOST_WAKE_GPIO:
				    break;
				case BT154_CONFIG_ID_SET_D2H_MESSAGE:
				    break;
                default:
                    BTHCIAGENT_TRACE_DEBUG("[%s] Received unhandled config_id : %d \r\n", __FUNCTION__, config_id);
			}
            
            return BT154_EVENT_CB_RSP_SUCCESS;
        }
        case BT154_EXT_EVENT_RESUME_H2D:
            // Handled by checkPendingTask
            BTHCIAGENT_TRACE_DEBUG("BT154_EXT_EVENT_RESUME_H2D received \r\n");
            return BT154_EVENT_CB_RSP_SUCCESS;
        case BT154_EXT_STATE_CHANGE:
        {
			bt154_state_t state = g_platform_bt154_hci_client.stateAndInfo.state;

            BTHCIAGENT_TRACE_DEBUG("BT154_EXT_STATE_CHANGE to %d \r\n", state);
			
			if(state == BT154_STATE_TRAP)
			{
				BTHCIAGENT_TRACE_ERROR("state is BT154_STATE_TRAP \r\n");
			}
			
			return BT154_EVENT_CB_RSP_SUCCESS;
        }
        default:
            break;
    }
    return BT154_EVENT_CB_RSP_ERROR;
}

cybt_result_t bthci_agent_hci_open(void *p_arg)
{
	BTHCIAGENT_TRACE_DEBUG("[%s] Enter \r\n", __FUNCTION__);
    cy_rslt_t result;
    
    UNUSED_VARIABLE(p_arg);

    // BT154 application configuration
    bt154_app_config_t appConfig =
    {
        .pConfig = NULL,
        .spinelRegFunc = NULL, // Register Spinel transport function
        .taskStackSize = BT154_TASK_STACK_SIZE, //0x1200 1024,
        .taskPriority = 5,
        .bt154IrqPriority = 7, // Set the BT154 IRQ priority
        .numTransportConfigs = 0
    };

    // Initialize the BT154 application with the provided configuration
    result = mtb_bt154_appInit(&appConfig);

    if (result != CY_RSLT_SUCCESS)
    {
        // Handle BT154 application initialization error
        BTHCIAGENT_TRACE_ERROR("[%s] mtb_bt154_appInit FAILED!! \n", __func__);
        return CYBT_ERR_HCI_NOT_INITIALIZE;
    }

    // Confugure the client
    memset(&g_platform_bt154_hci_client, 0, sizeof(bt154_hci_client_t));
    
    // Register the HCI Transport to BTSS
    g_platform_bt154_hci_client.eventCb = bt154_hci_client_EventHandler;
    g_platform_bt154_hci_client.stateAndInfo.handlerType = BT154_HCI_CLIENT_BTBLE;
    g_platform_bt154_hci_client.stateAndInfo.rxOffset = 0; //hciConfig->rxOffset;
    g_platform_bt154_hci_client.stateAndInfo.txOffset = 0; //hciConfig->txOffset;
    g_platform_bt154_hci_client.stateAndInfo.coredumpEvtNoPkt = false;
    g_platform_bt154_hci_client.stateAndInfo.flowOff = true;
    p_platform_bt154_hci_client_func_list = mtb_bt154_registerHciClient(&g_platform_bt154_hci_client);
    
    if (p_platform_bt154_hci_client_func_list == NULL)
    {
        BTHCIAGENT_TRACE_ERROR("[%s] Bt154 H Register Handler Failure \n", __FUNCTION__);
        return CYBT_ERR_HCI_NOT_INITIALIZE;
    }
    
    for(uint8_t i = 0; i < sizeof(app_event_handler)/sizeof(app_event_handler[0]); i++)
    {
		result = mtb_bt154_appRegisterExtEventHandler(app_event_handler[i].handler, &app_event_handler[i].eventId);
		if (result != CY_RSLT_SUCCESS)
		    return CYBT_ERR_HCI_NOT_INITIALIZE;
		BTHCIAGENT_TRACE_DEBUG("eventId[%d] %d \n", i, app_event_handler[i].eventId);
	}
    
    BTHCIAGENT_TRACE_DEBUG("[%s] Exit \r\n", __FUNCTION__);

    return  CYBT_SUCCESS;
}
