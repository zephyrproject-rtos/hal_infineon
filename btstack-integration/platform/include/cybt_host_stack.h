/*******************************************************************************
* \file cybt_host_stack.h
*
* \brief
* Host stack interface used by the btstack-integration porting layer.
*
* This is the only header in the porting layer that depends on the host stack.
* Two host stack modes are supported:
*
* - AIROC BT stack (default): the AIROC btstack headers are used as is.
*
* - External host stack (CYBT_EXTERNAL_HOST_STACK defined): the porting layer
*   is used as an HCI transport by a non-AIROC host (e.g. Zephyr). The AIROC
*   btstack is not required; this header provides the minimal set of types
*   the porting layer needs. The host must implement the upper edge hooks
*   declared below.
*
********************************************************************************
* \copyright
* Copyright 2026 Cypress Semiconductor Corporation (an Infineon company) or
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

#ifndef CYBT_HOST_STACK_H
#define CYBT_HOST_STACK_H

#include <stdint.h>

#ifndef CYBT_EXTERNAL_HOST_STACK

#include "wiced_bt_types.h"

#else /* CYBT_EXTERNAL_HOST_STACK */

#if defined(WICED_BT_TYPES_H) || defined(WICED_DATA_TYPES_H) || \
    defined(WICED_RESULT_H) || defined(WICED_BT_STACK_PLATFORM_H)
#error "CYBT_EXTERNAL_HOST_STACK is defined but AIROC btstack headers are included"
#endif

#include <stdbool.h>

#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE  1
#endif

#ifndef WICED_FALSE
#define WICED_FALSE FALSE
#endif
#ifndef WICED_TRUE
#define WICED_TRUE  TRUE
#endif

#ifndef UNUSED_VARIABLE
#define UNUSED_VARIABLE(x) ((void)(x))
#endif

/** Boolean type */
typedef bool wiced_bool_t;

/** Result codes (values match the AIROC btstack) */
typedef enum
{
    WICED_SUCCESS     = 0x00,
    WICED_QUEUE_ERROR = 0x09,
    WICED_ERROR       = 0x28,
    WICED_BT_SUCCESS  = 0,
} wiced_result_t;

/** Transport type */
typedef uint8_t wiced_bt_transport_t;
#define BT_TRANSPORT_BR_EDR 1   /**< BR/EDR transport */
#define BT_TRANSPORT_LE     2   /**< LE transport */

/** Serialized function prototype */
typedef void (*wiced_bt_serialized_app_func_t)(void *param);

/** Write a 32-bit value in big endian byte order */
#define UINT32_TO_BE_FIELD(p, u32) {*(uint8_t *)(p) = (uint8_t)((u32) >> 24); *((uint8_t *)(p)+1) = (uint8_t)((u32) >> 16); *((uint8_t *)(p)+2) = (uint8_t)((u32) >> 8); *((uint8_t *)(p)+3) = (uint8_t)(u32); }

/******************************************************************************
 * Upper edge hooks implemented by the external host stack and invoked by the
 * porting layer. Prototypes are identical to the AIROC btstack declarations
 * (wiced_bt_stack_platform.h), which provides them in AIROC BT stack mode.
 ******************************************************************************/

/** Process HCI events received from the controller */
extern void wiced_bt_process_hci_events(uint8_t *pData, uint32_t length);

/** Process ACL data received from the controller */
extern void wiced_bt_process_acl_data(uint8_t *pData, uint32_t length);

/** Process ISOC data received from the controller */
extern void wiced_bt_process_isoc_data(uint8_t *pData, uint32_t length);

#endif /* CYBT_EXTERNAL_HOST_STACK */

/******************************************************************************
 * Porting layer callbacks. Implemented by cybt_platform_main.c in AIROC BT
 * stack mode, and by the host stack in external host stack mode.
 ******************************************************************************/

/** Controller is up and ready; the host stack can be started */
extern void cybt_core_stack_init(void);

/** Controller and porting layer exception notification */
extern void cybt_platform_exception_handler(uint16_t code, uint8_t *ptr, uint32_t length);

#ifndef CYBT_EXTERNAL_HOST_STACK
/** Release the AIROC BT stack porting interface (host_stack_platform_interface.c) */
extern void host_stack_platform_interface_deinit(void);
#endif

#endif /* CYBT_HOST_STACK_H */
