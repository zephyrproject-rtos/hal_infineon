/*******************************************************************************
* \file btss_ipc_internal.h
*
* \brief
* Internal definitions and function declarations for BTSS (Bluetooth Subsystem)
* IPC (Inter-Processor Communication) platform implementation. 
* Provides low-level HCI communication interface for 20829/BTSS platform
* using IPC mechanism between processors.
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

#ifndef BTSS_IPC_INTERNAL_H
#define BTSS_IPC_INTERNAL_H

#include "cyabs_rtos.h"
#include "platform_hci.h"

/**
 *  @addtogroup    btss_ipc_internal   BTSS IPC Internal Definitions
 *
 * Provides HCI communication interface declarations and platform macros
 * for BTSS (Bluetooth Subsystem) IPC platform, including HCI read/write
 * operations, buffer management, and power control.
 *
 *  @{
 */

#define BLESS_CONTROLLER     WICED_FALSE

#define LOCK                             (true)  /**< Lock flag for mutex operations */
#define UNLOCK                           (false) /**< Unlock flag for mutex operations */

/** Control BT controller sleep mode via power dependency */
#define CONTROLLER_SLEEP(enable)         (Cy_BTSS_PowerDep(enable))

/** Enable sleep mode for the BT device */
#define ENABLE_SLEEP_MODE()              (bt_enable_sleep_mode())

#ifdef FPGA_TEST_PLATFORM
/** Patch download callback (disabled for FPGA testing) */
#define PATCH_DOWNLOAD_FN              (NULL)
#else
/** Patch download callback for production platforms */
#define PATCH_DOWNLOAD_FN              (bt_post_reset_cback)
#endif

/** TRNG (True Random Number Generator) function pointer */
#define PLATFORM_GET_TRNG              (btss_ipc_get_trng)

#if(RELBUF_DELAY_IN_US > 0)
/**
 * Introduce delay for buffer release operations.
 * Used to ensure proper timing between IPC communications.
 */
#define RELBUF_DELAY()  Cy_SysLib_DelayUs(RELBUF_DELAY_IN_US)
#else
#define RELBUF_DELAY()
#endif

/******************************************************************************
 *                           Function Declarations
 ******************************************************************************/

/**
 * Open HCI IPC transport connection for BTSS platform.
 *
 * @param[in] p_arg     : Pointer to optional configuration argument
 *
 * @returns  CYBT_SUCCESS if IPC transport opened successfully
 *           CYBT_ERR_HCI_INIT_FAILED if initialization failed
 */
cybt_result_t btss_ipc_hci_open(void *p_arg);

/**
 * Close HCI IPC transport connection.
 *
 * @returns  CYBT_SUCCESS if IPC transport closed successfully
 *           Error code if operation failed
 */
cybt_result_t btss_ipc_hci_close(void);

/**
 * Block until the controller reports CY_BT_IPC_BOOT_FULLY_UP.
 *
 * @param[in] is_from_isr : true if called from ISR context, false otherwise
 *
 * @returns  void
 */
void btss_ipc_hci_wait_for_boot_fully_up(bool is_from_isr);

/**
 * Write HCI packet via IPC transport.
 *
 * @param[in] pti       : HCI packet type (Command, ACL, SCO, or ISO)
 * @param[in] p_data    : Pointer to packet data
 * @param[in] length    : Length of the packet data in bytes
 *
 * @returns  CYBT_SUCCESS if packet written successfully
 *           Error code if write operation failed
 */
cybt_result_t btss_ipc_hci_write(hci_packet_type_t pti, uint8_t *p_data, uint32_t length);

/**
 * Read HCI packet from IPC transport.
 *
 * @param[in]  event        : Pointer to event structure
 * @param[out] pti          : Pointer to HCI packet type variable
 * @param[out] p_data       : Pointer to buffer for packet data
 * @param[out] p_length     : Pointer to variable receiving packet length
 *
 * @returns  CYBT_SUCCESS if packet read successfully
 *           Error code if read operation failed
 */
cybt_result_t btss_ipc_hci_read(void *event, hci_packet_type_t *pti, uint8_t  *p_data, uint32_t *p_length);

/**
 * Notify stack of post-initialization completion for BTSS platform.
 *
 * @returns  void
 */
void btss_ipc_hci_post_stack_init(void);

/**
 * Send message to BT task via IPC.
 *
 * @param[in] msg         : Message ID
 * @param[in] is_from_isr : true if called from ISR context, false otherwise
 *
 * @returns  CYBT_SUCCESS if message sent successfully
 *           Error code if operation failed
 */
cybt_result_t btss_ipc_msg_to_bt_task(const uint16_t msg, bool is_from_isr);

/**
 * Get the count of messages in HCI RX FIFO.
 *
 * @returns  Number of messages in RX FIFO
 */
uint16_t btss_ipc_hci_get_rx_fifo_count(void);

/**
 * Extract event ID from HCI event packet.
 *
 * @param[in] event : Pointer to HCI event structure
 *
 * @returns  Event ID extracted from the event structure
 */
uint16_t btss_ipc_get_event_id(void *event);

/**
 * Process core dump if HCI packet contains core dump data.
 *
 * @param[in] p_data : Pointer to packet data
 * @param[in] length : Length of packet data in bytes
 *
 * @returns  true if packet is a core dump packet, false otherwise
 */
bool btss_ipc_hci_process_if_coredump(uint8_t *p_data, uint32_t length);

/**
 * Get buffer for ACL packet to be sent to controller via IPC.
 *
 * @param[in] transport : Bluetooth transport type (BR/EDR or LE)
 * @param[in] size      : Size of buffer needed in bytes
 *
 * @returns  Pointer to allocated buffer, or NULL if allocation failed
 */
uint8_t *btss_ipc_get_acl_to_lower_buffer(wiced_bt_transport_t transport, uint32_t size);

/**
 * Send ACL packet to Bluetooth controller via IPC.
 *
 * @param[in] transport : Bluetooth transport type (BR/EDR or LE)
 * @param[in] p_data    : Pointer to ACL packet data
 * @param[in] len       : Length of ACL packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t btss_ipc_send_acl_to_lower(wiced_bt_transport_t transport, uint8_t *p_data, uint16_t len);

/**
 * Send ISO (Isochronous) packet to Bluetooth controller via IPC.
 *
 * @param[in] p_data    : Pointer to ISO packet data
 * @param[in] len       : Length of ISO packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t btss_ipc_send_iso_to_lower(uint8_t *p_data, uint16_t len);

/**
 * Send HCI command to Bluetooth controller via IPC.
 *
 * @param[in] p_cmd     : Pointer to HCI command data
 * @param[in] cmd_len   : Length of HCI command in bytes
 *
 * @returns  WICED_BT_SUCCESS if command sent successfully
 *           Error code if operation failed
 */
wiced_result_t btss_ipc_send_cmd_to_lower(uint8_t *p_cmd, uint16_t cmd_len);

/**
 * Get buffer for SCO packet to be sent to controller via IPC.
 *
 * @param[in] size      : Size of buffer needed in bytes
 *
 * @returns  Pointer to allocated buffer, or NULL if allocation failed
 */
uint8_t *btss_ipc_get_sco_to_lower_buffer(uint32_t size);

/**
 * Send SCO packet to Bluetooth controller via IPC.
 *
 * @param[in] p_data    : Pointer to SCO packet data
 * @param[in] len       : Length of SCO packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t btss_ipc_send_sco_to_lower(uint8_t* p_data, uint8_t len);

/**
 * Callback invoked after BT controller reset/firmware download completion.
 *
 * @returns  void
 *
 * @note Typically called to restore device configuration after patch download
 */
void bt_post_reset_cback(void);

/**
 * Get True Random Number from platform.
 *
 * @param[out] p_rand : Pointer to buffer for random number
 * @param[out] p_len  : Pointer to variable receiving length of random number
 *
 * @returns  void
 */
void btss_ipc_get_trng(uint8_t *p_rand, uint8_t *p_len);

/**@} */

#endif // BTSS_IPC_INTERNAL_H

