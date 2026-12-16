/***************************************************************************//**
* \file platform_freertos.c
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
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include "platform_interface.h"
#include "cybt_platform_trace.h"

/******************************************************************************
 *                                Constants
 ******************************************************************************/


/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/


/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/



/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
//extern void platform_stack_timer_init(void);
//extern void platform_stack_timer_deinit(void);

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/
void *platform_malloc(uint32_t req_size)
{
    if(req_size)
        return malloc((size_t) req_size);
    else
        return NULL;
}

void platform_free(void *p_mem_block)
{
    if(p_mem_block != NULL)
        free(p_mem_block);
}

void platform_disable_irq(void)
{
    __disable_irq();
}

void platform_enable_irq(void)
{
    __enable_irq();
}

void platform_init(void)
{
#ifdef COMPONENT_HCI_UART
    hci_uart_platform_init();
#else
    platform_stack_timer_init();
#endif
}

void platform_deinit(void)
{
    MAIN_TRACE_DEBUG("platform_deinit()");
#ifdef COMPONENT_HCI_UART
    hci_uart_platform_deinit();
#else
    platform_stack_timer_deinit();
#endif
}

__attribute__((weak)) cybt_result_t cybt_debug_uart_send_trace(uint16_t length, uint8_t* p_data)
{
	UNUSED_VARIABLE(length);
	UNUSED_VARIABLE(p_data);
	return CYBT_SUCCESS;
}

void platform_log_print(const char *fmt_str, ...)
{
    static char buffer[CYBT_TRACE_BUFFER_SIZE];
    va_list ap;
    int len;

    va_start(ap, fmt_str);
    len = vsnprintf(buffer, CYBT_TRACE_BUFFER_SIZE, fmt_str, ap);
    va_end(ap);

    cybt_debug_uart_send_trace(len, (uint8_t*)buffer);
}
