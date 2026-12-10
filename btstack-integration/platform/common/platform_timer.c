/***************************************************************************//**
* \file platform_timer.c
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
#include "cyabs_rtos.h"
#include "platform_interface.h"
#include "platform_registry.h"
#include "cybt_platform_trace.h"


/******************************************************************************
 *                                Constants
 ******************************************************************************/
#define NOT_IN_ISR             (false)
#define IN_ISR                 (true)
#define ENABLE_EVENT           (true)
#define DISABLE_EVENT          (false)

/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/


/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/

static cy_timer_t stack_timer;
/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
//#ifdef COMPONENT_BTHCI_AGENT
//extern cybt_result_t send_msg_to_bt154_hci_client(const uint16_t msg, bool is_from_isr);
//#else
//extern cybt_result_t cybt_platform_msg_to_bt_task(const uint16_t msg, bool is_from_isr);
//#endif // #ifdef COMPONENT_BTHCI_AGENT

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/
uint64_t platform_get_tick_count_us(void)
{
    static cy_time_t last_time_in_ms = 0;
    static uint64_t abs_time_cnt_in_us_hi = 0;
    cy_time_t cur_time_in_ms;
    uint64_t cur_time_in_ms64 = 0U;
    uint64_t cur_time_in_us64 = 0U;

    cy_rtos_get_time(&cur_time_in_ms);

    if((uint64_t)cur_time_in_ms < (uint64_t)last_time_in_ms)
    {
        abs_time_cnt_in_us_hi += (uint64_t)0x100000000;
    }

    last_time_in_ms = cur_time_in_ms;

    cur_time_in_ms64 = (uint64_t)cur_time_in_ms + abs_time_cnt_in_us_hi;
    cur_time_in_us64 = (cur_time_in_ms64 * (uint64_t)1000);
    return (cur_time_in_us64);
}

void platform_set_next_timeout(uint64_t abs_tick_us_to_expire)
{
    uint64_t curr_time_in_us = platform_get_tick_count_us();
    uint64_t time_to_expire_in_us = abs_tick_us_to_expire - curr_time_in_us;

    if(abs_tick_us_to_expire <= curr_time_in_us)
    {
        // Already expired...
#ifdef COMPONENT_BTHCI_AGENT
        send_msg_to_bt154_hci_client(BTHCI_AGENT_EVT_TIMEOUT, NOT_IN_ISR);
#elif defined(COMPONENT_HCI_UART)
        send_msg_to_hci_uart_rx_task(BT_IND_TO_BTS_TIMER, true);
#else
        ipc_evt_msg_to_bt_task(IPC_BT_EVT_TIMEOUT, NOT_IN_ISR);
#endif // #ifdef COMPONENT_BTHCI_AGENT
        return;
    }

    {
        cy_rslt_t result;
        cy_time_t next_timeout = (cy_time_t)(time_to_expire_in_us / (uint64_t)1000);

        /* No need to stop this timer, internally FREE-RTOS restarting the timer
         * Leaving reminder (~1ms), Its ok verified */
        result = cy_rtos_start_timer(&stack_timer, next_timeout);
        if(CY_RSLT_SUCCESS != result)
        {
            MAIN_TRACE_ERROR("timer failed to start %x %u\n", result, next_timeout);
        }
    }
}

static void platform_stack_timer_callback(cy_timer_callback_arg_t arg)
{
	UNUSED_VARIABLE(arg);
    /* Will be called from TmrSVC rtos thread context and not from ISR context */
#ifdef COMPONENT_BTHCI_AGENT
    (void)send_msg_to_bt154_hci_client(BTHCI_AGENT_EVT_TIMEOUT, NOT_IN_ISR);
#elif defined(COMPONENT_HCI_UART)
    hci_uart_platform_sleep_lock();

    (void)send_msg_to_hci_uart_rx_task(BT_IND_TO_BTS_TIMER, true);

    hci_uart_platform_sleep_unlock();
#else
    (void)ipc_evt_msg_to_bt_task(IPC_BT_EVT_TIMEOUT, NOT_IN_ISR);
#endif // #ifdef COMPONENT_BTHCI_AGENT    
}

void platform_stack_timer_init(void)
{
    (void)cy_rtos_init_timer(&stack_timer, CY_TIMER_TYPE_ONCE, platform_stack_timer_callback, 0U);
}

void platform_stack_timer_deinit(void)
{
    (void)cy_rtos_deinit_timer(&stack_timer);
}
