/*******************************************************************************
* \file cybt_result.h
*
* \brief
* Defines BT basic function result. Based on this information it's easy to know
* whether the result is succeed or error with detail description.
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

#ifndef CYBT_RESULT_H
#define CYBT_RESULT_H

/**
 *  @addtogroup    result_types   Bluetooth Result Codes
 *
 * Defines all possible return codes for Bluetooth stack operations.
 * These codes indicate success or specific error conditions that occurred
 * during the execution of BT platform functions.
 *
 *  @{
 */

/*****************************************************************************
 *                           Type Definitions
 ****************************************************************************/

/**
 * Bluetooth result code enumeration.
 *
 * Provides comprehensive result codes for BT operations including:
 * - Success status (CYBT_SUCCESS)
 * - Parameter validation errors
 * - Memory allocation and queue errors
 * - HCI communication errors
 * - GPIO and peripheral initialization errors
 * - IPC (Inter-Processor Communication) errors
 *
 * @note Each error code is categorized by its error domain to facilitate
 *       debugging and error handling
 */
typedef enum
{
    CYBT_SUCCESS = 0,                       /**< Operation completed successfully */
    CYBT_ERR_BADARG = 0xB1,                 /**< Invalid argument provided */
    CYBT_ERR_OUT_OF_MEMORY,                 /**< Insufficient memory available */
    CYBT_ERR_TIMEOUT,                       /**< Operation timed out */
    CYBT_ERR_HCI_INIT_FAILED,               /**< HCI initialization failed */
    CYBT_ERR_HCI_UNSUPPORTED_IF,            /**< Unsupported HCI interface type */
    CYBT_ERR_HCI_UNSUPPORTED_BAUDRATE,      /**< Unsupported HCI UART baudrate */
    CYBT_ERR_HCI_NOT_INITIALIZE,            /**< HCI not initialized */
    CYBT_ERR_HCI_WRITE_FAILED,              /**< HCI write operation failed */
    CYBT_ERR_HCI_READ_FAILED,               /**< HCI read operation failed */
    CYBT_ERR_HCI_ABORT_FAILED,              /**< HCI abort operation failed */
    CYBT_ERR_HCI_GET_TX_MUTEX_FAILED,       /**< Failed to acquire HCI TX mutex */
    CYBT_ERR_HCI_GET_RX_MUTEX_FAILED,       /**< Failed to acquire HCI RX mutex */
    CYBT_ERR_HCI_SET_BAUDRATE_FAILED,       /**< Failed to set HCI baudrate */
    CYBT_ERR_HCI_SET_FLOW_CTRL_FAILED,      /**< Failed to set HCI flow control */
    CYBT_ERR_INIT_MEMPOOL_FAILED,           /**< Memory pool initialization failed */
    CYBT_ERR_INIT_QUEUE_FAILED,             /**< Queue initialization failed */
    CYBT_ERR_CREATE_TASK_FAILED,            /**< Task creation failed */
    CYBT_ERR_SEND_QUEUE_FAILED,             /**< Failed to send message to queue */
    CYBT_ERR_MEMPOOL_NOT_INITIALIZE,        /**< Memory pool not initialized */
    CYBT_ERR_QUEUE_ALMOST_FULL,             /**< Queue is nearly full */
    CYBT_ERR_QUEUE_FULL,                    /**< Queue is full */
    CYBT_ERR_GPIO_NC_FAIL,                  /**< GPIO not connected error */
    CYBT_ERR_GPIO_POWER_INIT_FAILED,        /**< GPIO power initialization failed */
    CYBT_ERR_GPIO_INIT_FAILED,              /**< GPIO initialization failed */
    CYBT_ERR_GENERIC,                       /**< Generic/unknown error */
    CYBT_ERR_HCI_IPC_INIT_FAILED,           /**< HCI IPC initialization failed */
    CYBT_ERR_HCI_IPC_DEINIT_FAILED,         /**< HCI IPC deinitialization failed */
    CYBT_ERR_HCI_IPC_GET_PTI_FAILED,        /**< Failed to get IPC packet type info */
    CYBT_ERR_HCI_IPC_REL_BUFFER_FAILED,     /**< Failed to release IPC buffer */
    CYBT_ERR_HCI_IPC_REL_CHNL_FAILED,       /**< Failed to release IPC channel */
    CYBT_ERR_HCI_IPC_GET_FIFO_FAILED,       /**< Failed to get IPC FIFO */
    CYBT_ERR_INIT_EVENT_FAILED              /**< Event initialization failed */
} cybt_result_t;

/**@} */

#endif
