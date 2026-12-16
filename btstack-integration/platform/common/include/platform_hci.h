/*******************************************************************************
* \file platform_hci.h
*
* \brief
* Provides API to access BT HCI transport.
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

#ifndef PLATFORM_HCI_H
#define PLATFORM_HCI_H

#include <stdint.h>
#include "cybt_result.h"
#include "cybt_host_stack.h"

/******************************************************************************
 *                                Constants
 ******************************************************************************/
#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_HCI_UART))
#define HCI_UART_DEFAULT_BAUDRATE  (115200)    /**< HCI UART default controller baudrate */
#endif

/* HCI PB flag used to detect L2CAP header presence in ACL Data Packet. Refer BT Spec Version 5.4 | Vol 4, Part E 5.4.2 HCI ACL Data packets*/
#define START_OF_NON_AUTO_FLUSHABLE_PKT_PB_FLAG     0x00

/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/

/**
 * HCI packet type enumeration.
 *
 * Defines all supported HCI packet types used in Bluetooth communication.
 * Each type corresponds to different layers of the Bluetooth stack.
 *
 * @note These types are used to classify packets during HCI transport operations
 */
typedef enum
{
    HCI_PACKET_TYPE_IGNORE   = 0x00,   /**< Ignore packet - used for flow control */
    HCI_PACKET_TYPE_COMMAND  = 0x01,   /**< HCI Command packet from Host to Controller */
    HCI_PACKET_TYPE_ACL      = 0x02,   /**< HCI ACL (Asynchronous Connection-oriented Link) data packet */
    HCI_PACKET_TYPE_SCO      = 0x03,   /**< HCI SCO (Synchronous Connection-Oriented) data packet */
    HCI_PACKET_TYPE_EVENT    = 0x04,   /**< HCI Event packet from Controller to Host */
    HCI_PACKET_TYPE_ISO      = 0x05,   /**< HCI ISO (Isochronous) data packet (LE only) */
    HCI_PACKET_TYPE_DIAG     = 0x07,   /**< HCI Diagnostic packet for debugging */
    HCI_PACKET_TYPE_LOOPBACK = 0xFF    /**< HCI Loopback packet for self-testing */
} hci_packet_type_t;

/**
 * HCI Event packet header structure.
 *
 * Contains the header information of HCI Event packets received from
 * the Bluetooth Controller. These events notify the Host layer about
 * state changes and asynchronous operations.
 */
typedef struct
{
    uint8_t           event_code;       /**< Event code identifying the event type (e.g., LE Meta Event, Disconnect) */
    uint8_t           content_length;   /**< Length of the event parameter payload in bytes */
} hci_event_packet_header_t;

/**
 * HCI ACL packet header structure.
 *
 * Contains the header information of HCI ACL (Asynchronous Connection-oriented Link)
 * data packets. ACL packets are used for bidirectional point-to-point communication
 * in the Bluetooth connection. Packet Boundary and Broadcast flags control fragmentation
 * and delivery scope.
 *
 * @note This structure uses bit-field packing for memory efficiency
 */
typedef struct __attribute__((__packed__)){
	unsigned	handle: 12; /**< Connection handle identifying the ACL connection (12 bits) */
	unsigned	pb: 2;		/**< Packet Boundary flag - controls L2CAP segmentation (2 bits) */
	unsigned	bc: 2;		/**< Broadcast flag - controls packet distribution scope (2 bits) */
	unsigned	length: 16; /**< Total length of the payload data in bytes (16 bits) */
} hci_acl_packet_header_t;

/**
 * HCI SCO packet header structure.
 *
 * Contains the header information of HCI SCO (Synchronous Connection-Oriented)
 * data packets. SCO packets are used for synchronous point-to-point communication,
 * typically for voice/audio data with guaranteed delivery timing.
 */
typedef struct
{
    uint16_t          hci_handle;       /**< SCO connection handle */
    uint8_t           content_length;   /**< Length of the SCO packet payload in bytes */
} hci_sco_packet_header_t;

/**
 * HCI ISO packet header structure.
 *
 * Contains the header information of HCI ISO (Isochronous) data packets
 * used in Bluetooth LE Isochronous feature. ISO packets provide guaranteed
 * bandwidth and latency for streaming applications.
 */
typedef struct
{
    uint16_t          iso_handle;       /**< Isochronous connection/stream handle */
    uint16_t          content_length;   /**< Length of the ISO packet payload in bytes */
} hci_iso_packet_header_t;

/**
 * HCI Loopback packet header structure.
 *
 * Contains the header information of HCI Loopback packets used for
 * self-testing and diagnostic purposes. Loopback packets are echoed
 * back to the sender without being processed by the stack.
 */
typedef struct
{
    uint8_t           content_length;   /**< Length of the loopback packet payload in bytes */
} hci_loopback_packet_header_t;

#endif
