/*******************************************************************************
* \file bthci_agent_internal.h
*
* \brief
* Internal definitions and function declarations for BTHCI Agent platform
* implementation. Provides HCI communication interface for BT HCI Agent,
* which acts as a Bluetooth HCI client/translator for external BT stacks.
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

#ifndef BTHCI_AGENT_INTERNAL_H
#define BTHCI_AGENT_INTERNAL_H

#include "cyabs_rtos.h"
#include "platform_hci.h"

/**
 *  @addtogroup    bthci_agent_internal   BTHCI Agent Internal Definitions
 *
 * Defines platform control macros and HCI interface declarations for
 * BTHCI Agent platform, enabling Bluetooth HCI communication via an
 * external HCI agent.
 *
 *  @{
 */

#define BLESS_CONTROLLER     WICED_FALSE

#define LOCK                             (true)  /**< Lock flag for mutex operations */
#define UNLOCK                           (false) /**< Unlock flag for mutex operations */

/** Enable sleep mode for the BT device */
#define ENABLE_SLEEP_MODE()              (bt_enable_sleep_mode())

/** Patch download callback (not used in agent mode) */
#define PATCH_DOWNLOAD_FN              (NULL)

/** Platform TRNG (True Random Number Generator) function pointer */
#define PLATFORM_GET_TRNG              (NULL)

/******************************************************************************
 *                                Constants
 ******************************************************************************/

/** BTHCI Agent timeout event ID */
#define BTHCI_AGENT_EVT_TIMEOUT                 (0x8401)

/** BTHCI Agent app serialization event ID */
#define BTHCI_AGENT_EVT_APP_SERIALIZATION       (0x8801)

/******************************************************************************
 *                           Function Declarations
 ******************************************************************************/

/**
 * Open HCI connection for BTHCI Agent platform.
 *
 * @param[in] p_arg     : Pointer to optional configuration argument
 *
 * @returns  CYBT_SUCCESS if HCI connection opened successfully
 *           CYBT_ERR_HCI_INIT_FAILED if initialization failed
 */
cybt_result_t bthci_agent_hci_open(void *p_arg);

/**
 * Close HCI connection.
 *
 * @returns  CYBT_SUCCESS if HCI connection closed successfully
 *           Error code if operation failed
 */
cybt_result_t bthci_agent_hci_close(void);

/**
 * Get buffer for ACL packet to be sent to lower (BT HCI agent/controller).
 *
 * @param[in] transport : Bluetooth transport type (BR/EDR or LE)
 * @param[in] size      : Size of buffer needed in bytes
 *
 * @returns  Pointer to allocated buffer, or NULL if allocation failed
 */
uint8_t *bthci_agent_get_acl_to_lower_buffer(wiced_bt_transport_t transport, uint32_t size);

/**
 * Send ACL packet to BT HCI Agent/controller.
 *
 * @param[in] transport : Bluetooth transport type (BR/EDR or LE)
 * @param[in] p_data    : Pointer to ACL packet data
 * @param[in] len       : Length of ACL packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t bthci_agent_send_acl_to_lower(wiced_bt_transport_t transport, uint8_t *p_data, uint16_t len);

/**
 * Send HCI command to BT HCI Agent/controller.
 *
 * @param[in] p_cmd     : Pointer to HCI command data
 * @param[in] cmd_len   : Length of HCI command in bytes
 *
 * @returns  WICED_BT_SUCCESS if command sent successfully
 *           Error code if operation failed
 */
wiced_result_t bthci_agent_send_cmd_to_lower(uint8_t *p_cmd, uint16_t cmd_len);

/**
 * Get buffer for SCO packet to be sent to lower (BT HCI agent/controller).
 *
 * @param[in] size      : Size of buffer needed in bytes
 *
 * @returns  Pointer to allocated buffer, or NULL if allocation failed
 */
uint8_t *bthci_agent_get_sco_to_lower_buffer(uint32_t size);

/**
 * Send SCO packet to BT HCI Agent/controller.
 *
 * @param[in] p_data    : Pointer to SCO packet data
 * @param[in] len       : Length of SCO packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t bthci_agent_send_sco_to_lower(uint8_t* p_data, uint8_t len);

/**
 * Send ISO (Isochronous) packet to BT HCI Agent/controller.
 *
 * @param[in] p_data    : Pointer to ISO packet data
 * @param[in] len       : Length of ISO packet in bytes
 *
 * @returns  WICED_BT_SUCCESS if packet sent successfully
 *           Error code if operation failed
 */
wiced_result_t bthci_agent_send_iso_to_lower(uint8_t *p_data, uint16_t len);

/**
 * Write HCI packet to the BT HCI Agent.
 *
 * @param[in] pti       : HCI packet type (Command, ACL, SCO, or ISO)
 * @param[in] p_data    : Pointer to packet data
 * @param[in] length    : Length of the packet data in bytes
 *
 * @returns  CYBT_SUCCESS if packet written successfully
 *           Error code if write operation failed
 */
cybt_result_t bthci_agent_hci_write(hci_packet_type_t pti, uint8_t *p_data, uint32_t length);

/**
 * Send message to external BT154 HCI client.
 *
 * @param[in] msg         : Message ID
 * @param[in] is_from_isr : true if called from ISR context, false otherwise
 *
 * @returns  CYBT_SUCCESS if message sent successfully
 *           Error code if operation failed
 */
cybt_result_t send_msg_to_bt154_hci_client(const uint16_t msg, bool is_from_isr);

/**
 * Query whether sleep mode is enabled for BTHCI Agent.
 *
 * @returns  true if sleep mode is enabled
 *           false if sleep mode is disabled
 */
bool bthci_agent_get_sleep_mode_enabled(void);

/**@} */

#endif // BTHCI_AGENT_INTERNAL_H

