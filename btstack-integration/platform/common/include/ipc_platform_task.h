/*******************************************************************************
* \file ipc_platform_task.h
*
* \brief
* Provides API for OS task communication setup.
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


#ifndef IPC_PLATFORM_TASK_H
#define IPC_PLATFORM_TASK_H

#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))

#include <stdint.h>
#include <stdbool.h>

#include "cyabs_rtos.h"

#include "cybt_result.h"

#ifndef CYBT_EXTERNAL_HOST_STACK
#include "wiced_bt_version.h"
#endif

/*****************************************************************************
 *                                Macros
 *****************************************************************************/

#define IPC_BT_EVT_STATIC_GROUP                (0x8000)
#define IPC_BT_EVT_DYNAMIC_GROUP               (0x0000)

#define IPC_BT_EVT_ANY                         (0x0)
#define IPC_BT_EVT_TIMEOUT                     (IPC_BT_EVT_STATIC_GROUP | 0x0401)
#define IPC_BT_EVT_CORE_HCI                    (IPC_BT_EVT_STATIC_GROUP | 0x0201)
#define IPC_BT_EVT_CORE_HCI_WRITE_BUF_AVAIL    (IPC_BT_EVT_STATIC_GROUP | 0x0202)
#define IPC_BT_EVT_TASK_BOOT_COMPLETES         (IPC_BT_EVT_STATIC_GROUP | 0x0601)
#define IPC_BT_EVT_TASK_SHUTDOWN               (IPC_BT_EVT_STATIC_GROUP | 0x0101)
#define IPC_BT_EVT_TASK_RESET_COMPLETE         (IPC_BT_EVT_STATIC_GROUP | 0x0102)
#define IPC_BT_EVT_APP_SERIALIZATION           (IPC_BT_EVT_STATIC_GROUP | 0x0801)

#define IS_IPC_BT_EVT_STATIC(e)                ( ( (e) & (IPC_BT_EVT_STATIC_GROUP) ) ? true : false )

#define IPC_BT_TASK_ID_BTU                     (0)
#define IPC_BT_TASK_NUM                        (1)
#define IPC_BT_TASK_NAME_BTU                   "IPC_BT_Task"
#define IPC_BTU_TASK_PRIORITY                  (CY_RTOS_PRIORITY_HIGH)

#ifndef IPC_BTU_TASK_STACK_SIZE
#ifdef COMPONENT_BTSS_IPC
#define IPC_BTU_TASK_STACK_SIZE                (0x1200)
#else
#define IPC_BTU_TASK_STACK_SIZE                (0x2400)
#endif // ifdef COMPONENT_BTSS_IPC
#endif // ifndef IPC_BTU_TASK_STACK_SIZE

#define IPC_TASK_DEFAULT_POOL_SIZE        (2048)
#define IPC_INVALID_QUEUE_UTILIZATION     (0xFF)

/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/
/**
 * Task queue related declaration
 */

#define IPC_BTU_TASK_QUEUE_COUNT        (64)

/* Queue will have pointer, hence item size is sizeof(uint32_t) */
#define IPC_BTU_TASK_QUEUE_ITEM_SIZE    (sizeof(uint32_t))

#ifdef __cplusplus
extern "C"
{
#endif

/*****************************************************************************
 *                           Function Declarations
 ****************************************************************************/
/**
 * Send message to BT task.
 *
 * @param[in] p_bt_msg    : the pointer of the message
 * @param[in] is_from_isr : true if this function is called from isr context
 *                         otherwise false
 *
 * @returns  CYBT_SUCCESS
 *           CYBT_ERR_BADARG
 *           CYBT_ERR_QUEUE_ALMOST_FULL
 *           CYBT_ERR_SEND_QUEUE_FAILED
 */
cybt_result_t ipc_send_msg_to_bt_task(void *p_bt_msg, bool is_from_isr);

/**
 * Get BT task queue utilization.
 *
 * @returns  Queue utilization in percent (0-100)
 *           IPC_INVALID_QUEUE_UTILIZATION if the queue cannot be read
 */
uint8_t ipc_task_queue_utilization(void);

/**
 * De-initialise IPC platform task, which will send shutdown message to BT task and delete the task.
 *
 * @returns  CYBT_SUCCESS
 *           CYBT_ERR_SEND_QUEUE_FAILED
 */
cybt_result_t ipc_platform_task_deinit(void);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif // if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))

#endif // IPC_PLATFORM_TASK_H
