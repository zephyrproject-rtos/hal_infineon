/*******************************************************************************
* \file host_stack_platform_interface.c
*
* \brief
* This file implements the WICED BT stack porting interface.
*
********************************************************************************
* \copyright
* Copyright 2018-2021 Cypress Semiconductor Corporation (an Infineon company) or
* an affiliate of Cypress Semiconductor Corporation.
*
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

/* AIROC BT stack only; not built when an external host stack is used */
#ifndef CYBT_EXTERNAL_HOST_STACK

#include <string.h>

#include "cyabs_rtos.h"
#include "wiced_bt_stack_platform.h"
#include "platform_hci.h"
#include "platform_interface.h"
#include "platform_registry.h"
#include "cybt_platform_trace.h"
//#include "cycfg_pins.h"

#ifndef USE_AIROC_STACK_SMP
#define USE_AIROC_STACK_SMP 1
#endif


/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/
cy_mutex_t bt_stack_mutex;
char bt_trace_buf[CYBT_TRACE_BUFFER_SIZE];

/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
extern pf_wiced_exception pf_platform_exception;
#if defined (CY_USING_HAL)
extern cyhal_wdt_t platform_wdt_obj;
#endif
void host_stack_exception_handler(uint16_t code, void* ptr, uint32_t length);
void host_stack_mutex_lock(void * p_lock_context);
void host_stack_mutex_unlock(void * p_lock_context);
void host_stack_print_trace_log(char *p_trace_buf,
                                int trace_buf_len,
                                wiced_bt_trace_type_t trace_type
                                );
void host_stack_platform_interface_init(void);
wiced_result_t host_stack_platform_smp_adapter_init(void);
void host_stack_platform_interface_deinit(void);

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/

void host_stack_exception_handler(uint16_t code, void* ptr, uint32_t length)
{
    if (pf_platform_exception != NULL)
    {
        pf_platform_exception(code, (uint8_t *)ptr, length);
    }
    else
    {
		char buf[50]={0};
		uint8_t* ptr_temp=(uint8_t *)ptr;
		uint8_t offset=0, len=length;
#ifdef STACK_EXCEPTION_VERBOSE
        const char* msg = wiced_get_exception_message(code);
#else
        const char* msg = "";
#endif

		while(ptr_temp && len--)
		{
			offset+=snprintf(buf+offset, sizeof(buf)-offset, "%02x ", *ptr_temp++);
		}
		SPIF_TRACE_ERROR("[%s]: 0x%x %s len:%lu reason:\"%s\"\n", __FUNCTION__, code, msg, length, buf);

#if defined (CY_USING_HAL)
        /*Initiate WDT. Reset the system*/
        (void)cyhal_wdt_init(&platform_wdt_obj, PLATFORM_WDT_TIME_OUT_MS);
#endif
    }
}

BTSTACK_PORTING_SECTION_BEGIN
void host_stack_mutex_lock(void * p_lock_context)
{
    UNUSED_VARIABLE(p_lock_context);
    (void)cy_rtos_get_mutex(&bt_stack_mutex, CY_RTOS_NEVER_TIMEOUT);
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
void host_stack_mutex_unlock(void * p_lock_context)
{
    UNUSED_VARIABLE(p_lock_context);
    (void)cy_rtos_set_mutex(&bt_stack_mutex);
}
BTSTACK_PORTING_SECTION_END

void host_stack_print_trace_log(char *p_trace_buf,
                                int trace_buf_len,
                                wiced_bt_trace_type_t trace_type
                                )
{
	UNUSED_VARIABLE(trace_buf_len);
    switch(trace_type)
    {
        case WICED_BT_TRACE_ERROR:
        case WICED_BT_TRACE_CRIT_ERROR:
            STACK_TRACE_ERROR("%s", p_trace_buf);
            break;
        case WICED_BT_TRACE_WARN:
            STACK_TRACE_WARNING("%s", p_trace_buf);
            break;
        case WICED_BT_TRACE_API:
            STACK_TRACE_API("%s", p_trace_buf);
            break;
        case WICED_BT_TRACE_EVENT:
            STACK_TRACE_EVENT("%s", p_trace_buf);
            break;
        case WICED_BT_TRACE_DEBUG:
            STACK_TRACE_DEBUG("%s", p_trace_buf);
            break;
        default:
            break;
    }
}

#ifdef ENABLE_BT_SPY_LOG
#ifdef COMPONENT_BTHCI_AGENT
#include "cybt_debug_uart.h"
void hci_trace_cback(wiced_bt_hci_trace_type_t type,
                     uint16_t length, uint8_t* p_data)
{
    (void)cybt_debug_uart_send_hci_trace(type, length, p_data);
}
#endif
#endif

void host_stack_platform_interface_init(void)
{
    wiced_bt_stack_platform_t platform_interface = {0};
    wiced_result_t result;
    cy_rslt_t cy_result;

    platform_interface.pf_exception               = host_stack_exception_handler;
    platform_interface.pf_os_malloc               = platform_malloc;
    platform_interface.pf_os_free                 = platform_free;
    platform_interface.pf_get_tick_count_64       = platform_get_tick_count_us;
    platform_interface.pf_set_next_timeout        = platform_set_next_timeout;
    platform_interface.stack_lock.p_lock_context  = NULL;
    platform_interface.stack_lock.pf_lock_func    = host_stack_mutex_lock;
    platform_interface.stack_lock.pf_unlock_func  = host_stack_mutex_unlock;
    platform_interface.pf_get_acl_to_lower_buffer = stack_get_acl_to_lower_buffer;
    platform_interface.pf_write_acl_to_lower      = stack_send_acl_to_lower;
    platform_interface.pf_write_cmd_to_lower      = stack_send_cmd_to_lower;
    platform_interface.pf_get_sco_to_lower_buffer = stack_get_sco_to_lower_buffer;
    platform_interface.pf_write_sco_to_lower      = stack_send_sco_to_lower;
    platform_interface.pf_write_iso_to_lower      = stack_send_iso_to_lower;
#ifdef ENABLE_BT_SPY_LOG
#ifdef COMPONENT_BTHCI_AGENT
    platform_interface.pf_hci_trace_cback_t       = hci_trace_cback; //NULL;
#else
    platform_interface.pf_hci_trace_cback_t       = NULL;
#endif // ifdef COMPONENT_BTHCI_AGENT
#else
    platform_interface.pf_hci_trace_cback_t       = NULL;
#endif
    platform_interface.pf_debug_trace             = host_stack_print_trace_log;
    platform_interface.trace_buffer               = bt_trace_buf;
    platform_interface.trace_buffer_len           = CYBT_TRACE_BUFFER_SIZE;
    platform_interface.pf_patch_download          = PATCH_DOWNLOAD_FN;
    platform_interface.is_legacy_bless_controller = BLESS_CONTROLLER;
    platform_interface.pf_get_trng                = PLATFORM_GET_TRNG; // ToDo: Add platform trng later

    (void)memset(bt_trace_buf, 0, CYBT_TRACE_BUFFER_SIZE);

    cy_result = cy_rtos_init_mutex(&bt_stack_mutex);
    if(CY_RSLT_SUCCESS != cy_result)
    {
        SPIF_TRACE_ERROR("platform_interface_init(): lock init failed, result = 0x%x", cy_result);
    }

    result = wiced_bt_stack_platform_initialize(&platform_interface);

    if(WICED_SUCCESS != result)
    {
        SPIF_TRACE_ERROR("platform_interface_init(): failed, result = 0x%x", result);
    }
}

wiced_result_t host_stack_platform_smp_adapter_init(void)
{
    wiced_result_t result = WICED_ERROR;

#if (defined(USE_AIROC_STACK_SMP) && (USE_AIROC_STACK_SMP == 1))
    result = wiced_bt_set_default_smp_adapter();
#endif

    return result;
}


void host_stack_platform_interface_deinit(void)
{
    wiced_bt_stack_platform_t host_stack_platform_if = {0};
    wiced_result_t result;

    result = wiced_bt_stack_platform_initialize(&host_stack_platform_if);

    if(WICED_SUCCESS != result)
    {
        SPIF_TRACE_ERROR("platform_interface_deinit(): failed, result = 0x%x", result);
    }

    (void)cy_rtos_deinit_mutex(&bt_stack_mutex);
}

#endif /* CYBT_EXTERNAL_HOST_STACK */
