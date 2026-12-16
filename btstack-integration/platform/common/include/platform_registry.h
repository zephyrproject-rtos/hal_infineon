/*******************************************************************************
* \file platform_registry.h
*
* \brief
* Provides API to access platform operation registry.
*
********************************************************************************
* \copyright
* Copyright 2024-2025 Cypress Semiconductor Corporation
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

#ifndef PLATFORM_REGISTRY_H
#define PLATFORM_REGISTRY_H

#include "cybt_result.h"
#include "platform_hci.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

/******************************************************************************
 *                           Type Definitions
 ******************************************************************************/

/**
 *  @addtogroup    platform_registry   Platform Registry Interface
 *
 * Provides registry-backed wrappers for host stack operations and HCI
 * communication, abstracting platform-specific implementations and enabling
 * dynamic selection of HCI transport and event handling mechanisms.
 *
 *  @{
 */

/******************************************************************************
 *                        Function Declarations
 ******************************************************************************/

/**
 * Get buffer for ACL packet to be sent to lower (controller).
 *
 * @param[in] transport : Bluetooth transport type (BR/EDR or LE)
 * @param[in] size      : Size of buffer needed in bytes
 *
 * @returns  Pointer to allocated buffer, or NULL if allocation failed
 */
uint8_t *stack_get_acl_to_lower_buffer(wiced_bt_transport_t transport, uint32_t size);

/**
 * Send ACL packet to Bluetooth controller.
 *
 * @param[in] transport : Bluetooth transport type (BR/EDR or LE)
 * @param[in] p_data    : Pointer to ACL packet data
 * @param[in] len       : Length of ACL packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t stack_send_acl_to_lower(wiced_bt_transport_t transport, uint8_t *p_data, uint16_t len);

/**
 * Send HCI command to Bluetooth controller.
 *
 * @param[in] p_cmd     : Pointer to HCI command data
 * @param[in] cmd_len   : Length of HCI command in bytes
 *
 * @returns  WICED_BT_SUCCESS if command sent successfully
 *           Error code if operation failed
 */
wiced_result_t stack_send_cmd_to_lower(uint8_t *p_cmd, uint16_t cmd_len);

/**
 * Get buffer for SCO packet to be sent to lower (controller).
 *
 * @param[in] size      : Size of buffer needed in bytes
 *
 * @returns  Pointer to allocated buffer, or NULL if allocation failed
 */
uint8_t *stack_get_sco_to_lower_buffer(uint32_t size);

/**
 * Send SCO packet to Bluetooth controller.
 *
 * @param[in] p_data    : Pointer to SCO packet data
 * @param[in] len       : Length of SCO packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t stack_send_sco_to_lower(uint8_t *p_data, uint8_t len);

/**
 * Send ISO (Isochronous) packet to Bluetooth controller.
 *
 * @param[in] p_data    : Pointer to ISO packet data
 * @param[in] len       : Length of ISO packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t stack_send_iso_to_lower(uint8_t *p_data, uint16_t len);

#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC) || defined(COMPONENT_HCI_UART))
/**
 * Initialize Bluetooth related OS tasks.
 *
 * @param[in] p_arg: Pointer to an argument if any
 *
 * @returns  CYBT_SUCCESS
 *           CYBT_ERR_INIT_MEMPOOL_FAILED
 *           CYBT_ERR_INIT_QUEUE_FAILED
 *           CYBT_ERR_CREATE_TASK_FAILED
 */
cybt_result_t platform_task_init(void *p_arg);
#endif // if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC) || defined(COMPONENT_HCI_UART))

#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))
/**
 * Open HCI transport for IPC-backed platforms.
 *
 * Initializes the selected IPC backend (BTSS/BLESS) and prepares
 * transport resources required for controller communication.
 *
 * @param[in] p_arg: Optional backend-specific initialization argument
 *
 * @returns  CYBT_SUCCESS if transport initialization is successful
 *           Backend-specific error code on failure
 */
cybt_result_t ipc_hci_open(void *p_arg);

/**
 * Close HCI transport for IPC-backed platforms.
 *
 * Releases IPC transport resources allocated during initialization.
 *
 * @returns  CYBT_SUCCESS if transport deinitialization is successful
 *           Backend-specific error code on failure
 */
cybt_result_t ipc_hci_close(void);

/**
 * Read an HCI packet from IPC-backed transport.
 *
 * Retrieves packet type and payload from the backend event object.
 *
 * @param[in]  event      : Pointer to backend event object
 * @param[out] pti        : Pointer to receive decoded HCI packet type
 * @param[out] p_data     : Buffer to receive packet payload
 * @param[out] p_length   : Pointer to receive payload length in bytes
 *
 * @returns  CYBT_SUCCESS if packet is decoded successfully
 *           Backend-specific error code on failure
 */
cybt_result_t ipc_hci_read(void *event, hci_packet_type_t *pti, uint8_t *p_data, uint32_t *p_length);

/**
 * Notify backend that host stack initialization is complete.
 *
 * This hook allows the active IPC backend to post any initialization-complete
 * signaling required by its transport/event pipeline.
 *
 * @returns  void
 */
void ipc_evt_hci_post_stack_init(void);

/**
 * Send a message/event ID to BT task through the active IPC backend.
 *
 * @param[in] msg         : Event/message ID to enqueue
 * @param[in] is_from_isr : true if called from ISR context, false otherwise
 *
 * @returns  CYBT_SUCCESS on successful enqueue
 *           Backend-specific error code on failure
 */
cybt_result_t ipc_evt_msg_to_bt_task(const uint16_t msg, bool is_from_isr);

/**
 * Get current RX FIFO depth from the active IPC backend.
 *
 * @returns  Number of pending RX FIFO entries
 */
uint16_t ipc_evt_hci_get_rx_fifo_count(void);

/**
 * Extract backend event ID from an event object.
 *
 * @param[in] event: Pointer to backend event object
 *
 * @returns  Backend-defined event ID
 */
uint16_t ipc_evt_get_event_id(void *event);

/**
 * Check whether an incoming HCI payload corresponds to controller coredump data.
 *
 * @param[in] p_data  : Pointer to payload buffer
 * @param[in] length  : Payload length in bytes
 *
 * @returns  true if payload belongs to coredump flow
 *           false otherwise
 */
bool ipc_evt_hci_process_if_coredump(uint8_t *p_data, uint32_t length);
#endif

#ifdef __cplusplus
}
#endif

#endif // PLATFORM_REGISTRY_H
