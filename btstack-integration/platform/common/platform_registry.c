/*******************************************************************************
* \file platform_registry.c
*
* \brief
* Provides implementation for platform operation registry.
*
********************************************************************************
* \copyright
* Copyright 2024-2025 Cypress Semiconductor Corporation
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

#include "platform_registry.h"
#include "cybt_platform_trace.h"
#include <string.h>
#include "platform_interface.h"

#if defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC)
extern cybt_result_t ipc_platform_task_init(void *p_arg);
#endif

uint8_t *stack_get_acl_to_lower_buffer(wiced_bt_transport_t transport, uint32_t size)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_get_acl_to_lower_buffer(transport, size);
#elif defined(COMPONENT_BTHCI_AGENT)
    return bthci_agent_get_acl_to_lower_buffer(transport, size);
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_get_acl_to_lower_buffer(transport, size);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_get_acl_to_lower_buffer(transport, size);
#else
    UNUSED_VARIABLE(transport);
    UNUSED_VARIABLE(size);
    return NULL;
#endif
}

wiced_result_t stack_send_acl_to_lower(wiced_bt_transport_t transport, uint8_t *p_data, uint16_t len)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_send_acl_to_lower(transport, p_data, len);
#elif defined(COMPONENT_BTHCI_AGENT)
    return bthci_agent_send_acl_to_lower(transport, p_data, len);
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_send_acl_to_lower(transport, p_data, len);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_send_acl_to_lower(transport, p_data, len);
#else
    UNUSED_VARIABLE(transport);
    UNUSED_VARIABLE(p_data);
    UNUSED_VARIABLE(len);
    return WICED_ERROR;
#endif
}

wiced_result_t stack_send_cmd_to_lower(uint8_t *p_cmd, uint16_t cmd_len)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_send_cmd_to_lower(p_cmd, cmd_len);
#elif defined(COMPONENT_BTHCI_AGENT)
    return bthci_agent_send_cmd_to_lower(p_cmd, cmd_len);
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_send_cmd_to_lower(p_cmd, cmd_len);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_send_cmd_to_lower(p_cmd, cmd_len);
#else
    UNUSED_VARIABLE(p_cmd);
    UNUSED_VARIABLE(cmd_len);
    return WICED_ERROR;
#endif
}

uint8_t *stack_get_sco_to_lower_buffer(uint32_t size)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_get_sco_to_lower_buffer(size);
#elif defined(COMPONENT_BTHCI_AGENT)
    return bthci_agent_get_sco_to_lower_buffer(size);
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_get_sco_to_lower_buffer(size);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_get_sco_to_lower_buffer(size);
#else
    UNUSED_VARIABLE(size);
    return NULL;
#endif
}

wiced_result_t stack_send_sco_to_lower(uint8_t *p_data, uint8_t len)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_send_sco_to_lower(p_data, len);
#elif defined(COMPONENT_BTHCI_AGENT)
    return bthci_agent_send_sco_to_lower(p_data, len);
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_send_sco_to_lower(p_data, len);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_send_sco_to_lower(p_data, len);
#else
    UNUSED_VARIABLE(p_data);
    UNUSED_VARIABLE(len);
    return WICED_ERROR;
#endif
}

wiced_result_t stack_send_iso_to_lower(uint8_t *p_data, uint16_t len)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_send_iso_to_lower(p_data, len);
#elif defined(COMPONENT_BTHCI_AGENT)
    return bthci_agent_send_iso_to_lower(p_data, len);
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_send_iso_to_lower(p_data, len);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_send_iso_to_lower(p_data, len);
#else
    UNUSED_VARIABLE(p_data);
    UNUSED_VARIABLE(len);
    return WICED_ERROR;
#endif
}

#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC) || defined(COMPONENT_HCI_UART))
cybt_result_t platform_task_init(void *p_arg)
{
#if defined(COMPONENT_HCI_UART)
    return hci_uart_platform_task_init(p_arg);
#elif (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))
    return ipc_platform_task_init(p_arg);
#endif
}
#endif // #if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC) || defined(COMPONENT_HCI_UART))


#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))
cybt_result_t ipc_hci_open(void *p_arg)
{
#if defined(COMPONENT_BTSS_IPC)
    return btss_ipc_hci_open(p_arg);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_hci_open(p_arg);
#endif
}

cybt_result_t ipc_hci_close(void)
{
#if defined(COMPONENT_BLESS_IPC)
    return bless_ipc_hci_close();
#elif defined(COMPONENT_BTSS_IPC)
    return btss_ipc_hci_close();
#endif
}

cybt_result_t ipc_hci_read(void *event, hci_packet_type_t *pti, uint8_t *p_data, uint32_t *p_length)
{
#if defined(COMPONENT_BTSS_IPC)
    return btss_ipc_hci_read(event, pti, p_data, p_length);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_hci_read(event, pti, p_data, p_length);
#endif
}

void ipc_evt_hci_post_stack_init(void)
{
#if defined(COMPONENT_BTSS_IPC)
    btss_ipc_hci_post_stack_init();
#elif defined(COMPONENT_BLESS_IPC)
    bless_ipc_hci_post_stack_init();
#endif
    return;
}

cybt_result_t ipc_evt_msg_to_bt_task(const uint16_t msg, bool is_from_isr)
{
#if defined(COMPONENT_BTSS_IPC)
    return btss_ipc_msg_to_bt_task(msg, is_from_isr);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_msg_to_bt_task(msg, is_from_isr);
#endif
}

uint16_t ipc_evt_hci_get_rx_fifo_count(void)
{
#if defined(COMPONENT_BTSS_IPC)
    return btss_ipc_hci_get_rx_fifo_count();
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_hci_get_rx_fifo_count();
#endif
}

uint16_t ipc_evt_get_event_id(void *event)
{
#if defined(COMPONENT_BTSS_IPC)
    return btss_ipc_get_event_id(event);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_get_event_id(event);
#endif
}

bool ipc_evt_hci_process_if_coredump(uint8_t *p_data, uint32_t length)
{
#if defined(COMPONENT_BTSS_IPC)
    return btss_ipc_hci_process_if_coredump(p_data, length);
#elif defined(COMPONENT_BLESS_IPC)
    return bless_ipc_hci_process_if_coredump(p_data, length);
#endif
}
#endif // COMPONENT_BTSS_IPC || COMPONENT_BLESS_IPC
