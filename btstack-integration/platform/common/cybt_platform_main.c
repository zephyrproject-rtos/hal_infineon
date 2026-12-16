/*******************************************************************************
* \file cybt_platform_main.c
*
* \brief
* This file provides functions for WICED BT stack initialization.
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

/* AIROC BT stack only; not built when an external host stack is used */
#ifndef CYBT_EXTERNAL_HOST_STACK

#include "platform_hci.h"
#include "wiced_bt_dev.h"
#include "wiced_bt_cfg.h"
#include "wiced_bt_stack_platform.h"
#include "wiced_bt_stack.h"
#include "wiced_bt_ble_conn.h"
//#include "wiced_bt_gatt.h"
//#include "wiced_bt_version.h"

#include "cybt_platform_trace.h"
#include "cybt_platform_config.h"
#include "platform_interface.h"
#include "platform_registry.h"

#ifdef COMPONENT_HCI_UART
#include "hci_uart_platform_hal_wrapper.h"
#else
#include "platform_util.h"
#endif

#ifndef ENABLE_SMP_SERVER_MODULE
#define ENABLE_SMP_SERVER_MODULE 1
#endif
#ifndef ENABLE_SMP_CLIENT_MODULE
#define ENABLE_SMP_CLIENT_MODULE 1
#endif
#ifndef ENABLE_CREATE_LOCAL_KEYS
#define ENABLE_CREATE_LOCAL_KEYS 1
#endif
#ifndef ENABLE_HOST_RPA_GENERATION
#define ENABLE_HOST_RPA_GENERATION 0
#endif
#ifndef ADD_TO_RESOLVING_LIST_ON_SMP_KEY_UPDATE
#define ADD_TO_RESOLVING_LIST_ON_SMP_KEY_UPDATE 1
#endif

#ifdef PROVIDE_INITIAL_SETUP_DATA_TO_STACK
extern wiced_bt_stack_init_cmd_data_t ctrl_data_for_stack_init;
#endif

/******************************************************************************
 *                                Constants
 ******************************************************************************/
#define HCI_VSC_WRITE_SLEEP_MODE             (0xFC27)
#define HCI_VSC_WRITE_SLEEP_MODE_LENGTH      (12)

#define BT_SLEEP_MODE_ENABLE                 (1)
#define BT_SLEEP_THRESHOLD_HOST              (1)
#define BT_SLEEP_THRESHOLD_HOST_CONTROLLER   (1)
#define BT_SLEEP_ALLOW_HOST_SLEEP_DURING_SCO (1)
#define BT_SLEEP_COMBINE_SLEEP_MODE_AND_LPM  (1)
#define BT_SLEEP_ENABLE_UART_TXD_TRISTATE    (0)
#define BT_SLEEP_PULSED_HOST_WAKE            (0)
#define BT_SLEEP_SLEEP_GUARD_TIME            (0)
#define BT_SLEEP_WAKEUP_GUARD_TIME           (0)
#define BT_SLEEP_TXD_CONFIG                  (1)
#define BT_SLEEP_BT_WAKE_IDLE_TIME           (50)

#define HCI_EVT_COREDUMPTYPE_END             (0xFF)  // Value for 'Core Dump End'
#define HCI_EVT_COREDUMPTYPE_INDEX           (6)     // Index for CoreDumpType

#ifdef RESET_LOCAL_SUPPORT_FEATURE
#define CONNECTION_PARAMETER_REQUEST_PROCEDURE (1) // Feature bit position for Connection Parameters Request Procedure
#endif

extern wiced_result_t host_stack_platform_smp_adapter_init();
extern wiced_result_t app_initialize_btstack_modules(void);
#ifdef COMPONENT_BLESS_IPC
int g_host_rpa_gen = 1;
#else
int g_host_rpa_gen = ENABLE_HOST_RPA_GENERATION;
#endif

/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/
typedef struct
{
    wiced_bt_management_cback_t   *p_app_management_callback;
#if defined (CY_USING_HAL)    
    const cybt_platform_config_t  *p_bt_platform_cfg;
#endif
    bool                          is_sleep_mode_enabled;
} cybt_platform_main_cb_t;

/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/
cybt_platform_main_cb_t cybt_main_cb = {0};

#if defined (CY_USING_HAL)
//WDT object for system rest on exceptions
cyhal_wdt_t platform_wdt_obj;
#endif

pf_wiced_exception pf_platform_exception = NULL;

#ifdef STACK_EXCEPTION_VERBOSE
/*Stack exception message strings*/
const char* const stack_exception_msg [] =
{
    "CYBT_STACK_BASE_EXCEPTION",
    "CYBT_STACK_BUF_CORRUPTED",
    "CYBT_STACK_NOT_BUF_OWNER",
    "CYBT_STACK_FREEBUF_BAD_QID",
    "CYBT_STACK_FREEBUF_BUF_LINKED",
    "CYBT_STACK_SEND_MSG_BAD_DEST",
    "CYBT_STACK_SEND_MSG_BUF_LINKED",
    "CYBT_STACK_ENQUEUE_BUF_LINKED",
    "CYBT_STACK_DELETE_POOL_BAD_QID",
    "CYBT_STACK_BUF_SIZE_TOOBIG",
    "CYBT_STACK_BUF_SIZE_ZERO",
    "CYBT_STACK_ADDR_NOT_IN_BUF",
    "CYBT_STACK_OUT_OF_BUFFERS",
    "CYBT_STACK_GETPOOLBUF_BAD_QID",
    "CYBT_STACK_POOLBUF_BAD_SIZE",
    "CYBT_STACK_NO_INTERFACE",
    "CYBT_STACK_BAD_TRANSPORT",
    "CYBT_STACK_NO_MEMORY",
    "CYBT_STACK_NO_BUF",
    "CYBT_STACK_MAX_EXCEPTION"
};

/*Porting layer exception message strings*/
const char* const porting_exception_msg [] =
{
    "CYBT_PORTING_BASE_EXCEPTION",
    "CYBT_PORTING_HCI_IPC_REL_BUFFER",
    "CYBT_PORTING_MAX_EXCEPTION"
};

/*Controller exception message strings*/
const char* const controller_exception_msg [] =
{
    "CYBT_CONTROLLER_BASE_EXCEPTION",
    "CYBT_CONTROLLER_CORE_DUMP",
    "CYBT_CONTROLLER_RESTARTED",
    "CYBT_CONTROLLER_MAX_EXCEPTION"
};
#endif // #ifdef STACK_EXCEPTION_VERBOSE

/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
extern void host_stack_platform_interface_init(void);
extern const wiced_bt_cfg_settings_t *BTU_GetConfigSettings(void);

#ifdef RESET_LOCAL_SUPPORT_FEATURE
extern void wiced_bt_btm_ble_reset_local_supported_features(uint32_t feature);
#endif

wiced_result_t cybt_core_management_cback( wiced_bt_management_evt_t event, wiced_bt_management_evt_data_t *p_event_data );
void platform_default_exception_handling(uint16_t code, uint8_t *ptr, uint32_t length);
/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/
void bt_sleep_status_cback (wiced_bt_dev_vendor_specific_command_complete_params_t *p_command_complete_params)
{
    MAIN_TRACE_DEBUG("bt_sleep_status_cback(): status = 0x%x",
                     p_command_complete_params->p_param_buf[0]);

    if(HCI_SUCCESS == p_command_complete_params->p_param_buf[0])
    {
        cybt_main_cb.is_sleep_mode_enabled = true;
    }
    else
    {
        cybt_main_cb.is_sleep_mode_enabled = false;
    }
}

bool bt_enable_sleep_mode(void)
{
    wiced_result_t result;
    uint8_t        sleep_vsc[HCI_VSC_WRITE_SLEEP_MODE_LENGTH] = { 0 };

    MAIN_TRACE_DEBUG("bt_enable_sleep_mode()");

// ToDo: update for COMPONENT_BTHCI_AGENT
#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC) || defined(COMPONENT_BTHCI_AGENT))
    {
        memset(sleep_vsc, 0, sizeof(sleep_vsc));
        sleep_vsc[0] = BT_SLEEP_MODE_ENABLE;
    }
#elif defined(COMPONENT_HCI_UART)
    sleep_vsc[0] = BT_SLEEP_MODE_ENABLE;
    sleep_vsc[1] = BT_SLEEP_THRESHOLD_HOST;
    sleep_vsc[2] = BT_SLEEP_THRESHOLD_HOST_CONTROLLER;
#if defined (CY_USING_HAL)
    sleep_vsc[3] = cybt_main_cb.p_bt_platform_cfg->controller_config.sleep_mode.device_wake_polarity;
    sleep_vsc[4] = cybt_main_cb.p_bt_platform_cfg->controller_config.sleep_mode.host_wake_polarity;
#else
    sleep_vsc[3] = hci_uart_platform_hal_gpio_dev_wake_polarity_wrapper();
    sleep_vsc[4] = hci_uart_platform_hal_gpio_host_wake_polarity_wrapper();
#endif // if defined (CY_USING_HAL)
    sleep_vsc[5] = BT_SLEEP_ALLOW_HOST_SLEEP_DURING_SCO;
    sleep_vsc[6] = BT_SLEEP_COMBINE_SLEEP_MODE_AND_LPM;
    sleep_vsc[7] = BT_SLEEP_ENABLE_UART_TXD_TRISTATE;
    sleep_vsc[8] = 0;
    sleep_vsc[9] = 0;
    sleep_vsc[10] = 0;
    sleep_vsc[11] = BT_SLEEP_PULSED_HOST_WAKE;
#endif // if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC) || defined(COMPONENT_BTHCI_AGENT))

    result = wiced_bt_dev_vendor_specific_command(HCI_VSC_WRITE_SLEEP_MODE,
                                                  HCI_VSC_WRITE_SLEEP_MODE_LENGTH,
                                                  sleep_vsc,
                                                  bt_sleep_status_cback
                                                  );
    if(WICED_BT_PENDING != result)
    {
        MAIN_TRACE_ERROR("bt_enable_sleep_mode(): Fail to send vsc (0x%x)", result);
        return false;
    }

    return true;
}

/*
 * On stack initalization complete this call back gets called
*/
void wiced_post_stack_init_cback( void )
{
#if defined (CY_USING_HAL)
    const cybt_platform_config_t *p_bt_platform_cfg = platform_get_config();
    cybt_controller_sleep_config_t *p_sleep_config =
            &(((cybt_platform_config_t *)cybt_main_cb.p_bt_platform_cfg)->controller_config.sleep_mode);
    UNUSED_VARIABLE(p_bt_platform_cfg);
    UNUSED_VARIABLE(p_sleep_config);
#endif // #if defined (CY_USING_HAL)

    MAIN_TRACE_DEBUG("wiced_post_stack_init_cback");

#ifndef DISABLE_DEFAULT_BTSTACK_INIT
    app_initialize_btstack_modules(); // initialize all layers
#endif

    wiced_bt_issue_btm_enabled_evt(cybt_core_management_cback);

#ifdef RESET_LOCAL_SUPPORT_FEATURE
    wiced_bt_btm_ble_reset_local_supported_features(CONNECTION_PARAMETER_REQUEST_PROCEDURE);
#endif

//Todo - replace conditions with a macro
    bool status = false;
#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))
    if(CYBT_SLEEP_MODE_ENABLED == p_sleep_config->sleep_mode_enabled)
#elif defined(COMPONENT_BTHCI_AGENT)
    if(bthci_agent_get_sleep_mode_enabled())
#else // means COMPONENT_HCI_UART
    if(hci_uart_platform_hal_get_sleep_mode_enabled_wrapper())
#endif //if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_BLESS_IPC))
    {
        status = ENABLE_SLEEP_MODE();
    }
    else
    {
        MAIN_TRACE_ERROR("wiced_post_stack_init_cback(): BT sleep mode is NOT enabled");
    }

    if(false == status)
    {
        MAIN_TRACE_ERROR("wiced_post_stack_init_cback(): Fail to init sleep mode");
    }
}

/*
* This call back gets called for each HCI event.
*/
wiced_bool_t wiced_stack_event_handler_cback (uint8_t *p_event)
{
	UNUSED_VARIABLE(p_event);
    return WICED_FALSE;
}

wiced_result_t wiced_ble_write_local_keys_to_stack(wiced_bt_local_identity_keys_t *p_keys)
{
    wiced_result_t res = WICED_ERROR;
    wiced_bt_features_t features = {0};

    wiced_bt_ble_read_le_features(NULL, features);
    int use_host_generation = (features[0] & (1 << 6)) ? 0 : 1;

    if (g_host_rpa_gen)
    {
        use_host_generation = 1;
    }

    MAIN_TRACE_DEBUG("[%s] host %d 0x%x", __FUNCTION__, use_host_generation, wiced_bt_get_btm_startup_flags());

    if (use_host_generation)
    {
#ifndef DISABLE_HOST_RPA_GENERATION
        res = wiced_ble_init_host_private_addr_generation(p_keys);
#endif
    }
    else
    {
#ifndef DISABLE_CTLR_RPA_GENERATION
        res = wiced_ble_init_ctlr_private_addr_generation(p_keys);
#endif
    }
    wiced_bt_issue_btm_enabled_evt(cybt_core_management_cback);
    return res;
}

static wiced_result_t init_layers(void)
{
    /* handle in porting layer */
	wiced_result_t res = WICED_BT_SUCCESS;
#if (ENABLE_SMP_SERVER_MODULE == 1)
    res = wiced_bt_smp_server_module_init();
    if(res == WICED_BT_SUCCESS)
#endif
	{
#if (ENABLE_SMP_CLIENT_MODULE == 1)
    res = wiced_bt_smp_client_module_init();
#endif
	}

#if (ENABLE_CREATE_LOCAL_KEYS == 1)
    {
        wiced_bt_local_identity_keys_t keys = {0};

        wiced_ble_read_local_identity_keys_from_app(&keys);

        MAIN_TRACE_DEBUG("[%s] mask 0x%x", __FUNCTION__, keys.key_type_mask);

        if (keys.key_type_mask != 0)
        {
            wiced_ble_write_local_keys_to_stack(&keys);
        }
        else
        {
            wiced_ble_create_local_identity_keys();
        }
    }
#endif
    return res;
}

#if (defined(__GNUC__) || defined(__ARMCC_VERSION)|| defined(__llvm__))
extern __attribute__((weak)) wiced_result_t app_initialize_btstack_modules(void)
{
     return init_layers();
}
#endif

#if defined(__ICCARM__)
extern wiced_result_t app_initialize_btstack_modules(void);
#pragma weak app_initialize_btstack_modules=init_layers
#endif

wiced_result_t cybt_core_management_cback( wiced_bt_management_evt_t event, wiced_bt_management_evt_data_t *p_event_data )
{
    wiced_result_t result = WICED_BT_SUCCESS;
    int send_to_app = 1;

    switch(event)
    {
        case BTM_ENABLED_EVT:
            wiced_bt_init_resolution(); // To be removed, only required for non-privacy controllers
#if (ADD_TO_RESOLVING_LIST_ON_SMP_KEY_UPDATE == 0)
            /* Turn of auto enabling the resolving list */
            wiced_bt_ble_resolving_list_auto_enable_set(0);
#endif
        break;
#if (ENABLE_CREATE_LOCAL_KEYS == 1)
        case BTM_LOCAL_IDENTITY_KEYS_UPDATE_EVT:
        {
            wiced_ble_write_local_keys_to_stack(&p_event_data->local_identity_keys_update);
        }
        break;
        case BTM_BLE_DEVICE_ADDRESS_UPDATE_EVENT:
            wiced_bt_issue_btm_enabled_evt(cybt_core_management_cback);
            break;
#endif
#if (ADD_TO_RESOLVING_LIST_ON_SMP_KEY_UPDATE == 1)
        case BTM_PAIRED_DEVICE_LINK_KEYS_UPDATE_EVT:
        {
            wiced_bt_device_link_keys_t *p_key_data = &p_event_data->paired_device_link_keys_update;
            wiced_bt_dev_add_device_to_address_resolution_db(p_key_data);
        }
        break;
#endif
        default:
            break;
    }

    if(send_to_app && cybt_main_cb.p_app_management_callback)
    {
        result = cybt_main_cb.p_app_management_callback(event, p_event_data);
    }

    return result;
}

void cybt_core_stack_init(void)
{
    wiced_result_t result;

    /* Start the stack */
    wiced_bt_stack_init_internal(cybt_core_management_cback,
                                 wiced_post_stack_init_cback,
                                 wiced_stack_event_handler_cback
                                 );

    result = host_stack_platform_smp_adapter_init();
    if(WICED_SUCCESS != result)
	{
		MAIN_TRACE_ERROR("host_stack_platform_smp_adapter_init(): failed, result = 0x%x", result);
	}
}

wiced_result_t wiced_bt_stack_init(wiced_bt_management_cback_t *p_bt_management_cback,
                                   const wiced_bt_cfg_settings_t *p_bt_cfg_settings
                                   )
{
    wiced_result_t result = WICED_BT_SUCCESS;

    MAIN_TRACE_DEBUG("wiced_bt_stack_init()");

    cybt_main_cb.is_sleep_mode_enabled = false;

    platform_init();

    cybt_main_cb.p_app_management_callback = p_bt_management_cback;

    host_stack_platform_interface_init();

#ifdef PROVIDE_INITIAL_SETUP_DATA_TO_STACK
    wiced_bt_set_stack_initial_setup_data(&ctrl_data_for_stack_init);
#else
    wiced_bt_enable_stack_default_flow();
#endif

    /* Configure the stack */
    if (0 == wiced_bt_set_stack_config(p_bt_cfg_settings))
    {
        MAIN_TRACE_ERROR("wiced_bt_set_stack_config(): Failed\n");
        return WICED_BT_ERROR;
    }

#ifndef COMPONENT_BTHCI_AGENT
    result = (wiced_result_t)platform_task_init((void *)p_bt_cfg_settings);
#else
    void *p_arg = NULL;
    if(bthci_agent_hci_open(p_arg) != CYBT_SUCCESS)
        result = WICED_BT_ERROR;
#endif

    return result;
}

wiced_result_t wiced_bt_stack_deinit( void )
{
    wiced_result_t result = WICED_BT_SUCCESS;

#ifdef COMPONENT_HCI_UART
    result = hci_uart_platform_stack_deinit();
    if (WICED_BT_SUCCESS != result)
        return result;

    return WICED_BT_SUCCESS;

#elif defined(COMPONENT_BTHCI_AGENT)
    result = (wiced_result_t)bthci_agent_hci_close();
    if (WICED_BT_SUCCESS != result)
        return result;

    platform_deinit();
    return WICED_BT_SUCCESS;

#else // BTSS and BLESS IPC platforms
    // BTSS and BLESS IPC platforms
    result = (wiced_result_t)ipc_platform_task_deinit();
    if (WICED_BT_SUCCESS != result)
        return result;

    platform_deinit();

    return WICED_BT_SUCCESS;
#endif // #ifdef COMPONENT_HCI_UART
}

bool platform_get_sleep_mode_status(void)
{
    return cybt_main_cb.is_sleep_mode_enabled;
}

#if defined (CY_USING_HAL)
void cybt_platform_config_init(const cybt_platform_config_t *p_bt_platform_cfg)
{
    MAIN_TRACE_DEBUG("cybt_platform_config_init()");

    cybt_main_cb.p_bt_platform_cfg = p_bt_platform_cfg;
}

const cybt_platform_config_t* platform_get_config(void)
{
    return cybt_main_cb.p_bt_platform_cfg;
}
#endif

void wiced_set_exception_callback(pf_wiced_exception pf_handler)
{
	pf_platform_exception = pf_handler;
}

#ifdef STACK_EXCEPTION_VERBOSE
const char* wiced_get_exception_message(uint16_t code)
{
	const char* p_str = "UNKNOWN EXCEPTION";

    if (code <= CYBT_STACK_MAX_EXCEPTION && code >= CYBT_STACK_BASE_EXCEPTION)
    {
        p_str = stack_exception_msg[(code) & (0xFFF)];
    }

    if(code <= CYBT_PORTING_MAX_EXCEPTION && code >= CYBT_PORTING_BASE_EXCEPTION)
    {
	p_str = porting_exception_msg[(code) & (0xFFF)];
    }
    else if(code <= CYBT_CONTROLLER_MAX_EXCEPTION && code >= CYBT_CONTROLLER_BASE_EXCEPTION)
    {
	p_str = controller_exception_msg[(code) & (0xFFF)];
    }
    return p_str;
}
#endif

__attribute__((weak)) cybt_result_t cybt_send_coredump_hci_trace (uint16_t data_size, uint8_t *p_data)
{
	UNUSED_VARIABLE(data_size);
	UNUSED_VARIABLE(p_data);
	return CYBT_SUCCESS;
}

#ifndef COMPONENT_HCI_UART
void cybt_platform_exception_handler(uint16_t code, uint8_t *ptr, uint32_t length)
{
    if(pf_platform_exception!=NULL)
    {
        pf_platform_exception(code, (uint8_t *)ptr, length);
    }
    else
    {
        platform_default_exception_handling(code, ptr, length);
    }
}


void platform_default_exception_handling(uint16_t code, uint8_t *ptr, uint32_t length)
{
	char buf[CYBT_TRACE_BUFFER_SIZE]={0};
	uint8_t* ptr_temp=ptr;
	uint8_t offset=0, len=length;
#ifdef STACK_EXCEPTION_VERBOSE
	const char* msg = wiced_get_exception_message(code);
#else
	const char* msg = "";
#endif

	MAIN_TRACE_ERROR("[%s]: 0x%x %s len:%lu Reason:\n", __FUNCTION__, code, msg, length);

	if(code!=CYBT_CONTROLLER_CORE_DUMP)
	{
		/*Buffer the data and print the exception data*/
		while(ptr_temp && len!=0)
		{
			/*Need 3 char in buf to print one byte of data since format is "%02x "*/
			offset+=snprintf(buf+offset, sizeof(buf)-offset, "%02x ", *ptr_temp++);
			if(offset>=(CYBT_TRACE_BUFFER_SIZE-3) || len==1)
			{
				MAIN_TRACE_ERROR("%s \n", buf);
				memset(buf,0,CYBT_TRACE_BUFFER_SIZE);
				offset=0;
			}
			len--;
		}

#if defined (CY_USING_HAL)
		/*Initiate WDT. Reset the system*/
		cyhal_wdt_init(&platform_wdt_obj, PLATFORM_WDT_TIME_OUT_MS);
#endif // #if defined (CY_USING_HAL)
	}
	else
	{
		cybt_send_coredump_hci_trace(length, (uint8_t *)ptr);
	}

    UNUSED_VARIABLE(msg);
}
#endif // ifndef COMPONENT_HCI_UART

#endif /* CYBT_EXTERNAL_HOST_STACK */
