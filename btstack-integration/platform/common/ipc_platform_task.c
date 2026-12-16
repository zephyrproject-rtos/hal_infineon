/*******************************************************************************
* \file ipc_platform_task.c
*
* \brief
* Provides functions for OS task communication.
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

#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))

#include "cyabs_rtos.h"
#include "cybt_platform_config.h"
#include "ipc_platform_task.h"
#include "platform_interface.h"
#include "platform_registry.h"
#include "cybt_platform_trace.h"

#ifdef COMPONENT_BTSS_IPC
#include "btss_ipc_internal.h"
#elif defined(COMPONENT_BLESS_IPC)
#include "bless_ipc_internal.h"
#endif

/******************************************************************************
 *                                Constants
 ******************************************************************************/
#define NOT_IN_ISR             (false)
#define IN_ISR                 (true)

/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
extern cybt_result_t ipc_bttask_init(void*);
extern void ipc_bttask_deinit(void);

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/
cybt_result_t ipc_platform_task_init(void *p_arg)
{
    cybt_result_t task_result;

    task_result = ipc_bttask_init(p_arg);
    if(CYBT_SUCCESS != task_result)
        return task_result;

    return task_result;
}

cybt_result_t ipc_platform_task_deinit(void)
{
    cy_rslt_t result;

    MAIN_TRACE_DEBUG("ipc_platform_task_deinit()");

    result = ipc_evt_msg_to_bt_task(IPC_BT_EVT_TASK_SHUTDOWN, NOT_IN_ISR);

    if(CY_RSLT_SUCCESS != result)
    {
        MAIN_TRACE_ERROR("ipc_platform_task_deinit(): send queue failure (0x%x)", result);
        return CYBT_ERR_SEND_QUEUE_FAILED;
    }

    ipc_bttask_deinit();

    return CYBT_SUCCESS;
}
#endif //#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))
