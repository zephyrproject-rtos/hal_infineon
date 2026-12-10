/*******************************************************************************
* \file platform_prm.c
*
* \brief
* Provides utilities for BT firmware download.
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

#if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_HCI_UART))

#include <string.h>
#include <stdbool.h>

#include "wiced_bt_dev.h"
#include "cyabs_rtos.h"

#include "platform_prm.h"
#include "cybt_platform_trace.h"


/*****************************************************************************
 *                                Constants
 *****************************************************************************/
#define HCI_VSC_DOWNLOAD_MINI_DRV        (0xFC2E)
#define HCI_VSC_WRITE_RAM                (0xFC4C)
#define HCI_VSC_LAUNCH_RAM               (0xFC4E)

/* dest ram location */
#define PLATFORM_DEST_RAM_LOCATION           (0x00085D00)

#ifdef COMPONENT_HCI_UART
#define PLATFORM_MINIDRV_2_PATCH_RAM_DELAY   (50)
#define PLATFORM_END_DELAY                   (250)  /* delay before sending any new command (ms) */
#endif

#define PLATFORM_MAX_PRM_LEN                 (250)


/*****************************************************************************
 *                           Type Definitions
 *****************************************************************************/
enum
{
    PLATFORM_PRM_ST_IDLE  = 0,
    PLATFORM_PRM_ST_INITIALIZING,
    PLATFORM_PRM_ST_INITIALIZING_DONE,
    PLATFORM_PRM_ST_LOADING_DATA,
    PLATFORM_PRM_ST_LOADING_DATA_DONE,
    PLATFORM_PRM_ST_LAUNCHING_RAM
};
typedef uint8_t platform_prm_state_t;

/* Define a structure for CYBT PRM Control Block
*/
typedef struct
{
    platform_prm_state_t      state;                /* download state */
    uint8_t               internal_patch;       /* internal patch or not */
    uint16_t              opcode;  /* current opcode being used for the download */
    uint32_t              patch_length;         /* total patch length need to download*/
    const uint8_t*        p_patch_data;         /* pointer to orginal patch data */
    uint32_t              tx_patch_length;      /* patch length send to controller */
    platform_prm_cback_t     *p_cb;                /* call back for patch ram status */
    uint32_t              dest_ram;
    uint8_t               format_type;          /* patch format bin/hcd/... */
} platform_prm_cb_t;


/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/
/* patch ram control block */
static platform_prm_cb_t platform_prm_cb;


/******************************************************************************
 *                          Function Declarations
 ******************************************************************************/
/* Vendor specified command complete callback */
static void platform_prm_command_complete_cback(wiced_bt_dev_vendor_specific_command_complete_params_t *p_param);

/* Send next patch of data */
static void platform_prm_send_next_patch(void);

/* Launching RAM */
static void platform_prm_launch_ram_internal(void);

BTSTACK_PORTING_SECTION_BEGIN
/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/

/*******************************************************************************
**
** Function         platform_prm_download
**
** Description      Register patch ram callback, and start the patch ram
**                  download process.
** Input Param      p_cb - callback for download status
**                  p_patch_buf - address of patch ram buffer
**                  patch_buf_len - length of patch ram buffer
**                  address - address of patch ram to be written,
**                  format_type - patch format type ( bin, hcd ...)
**                  download_mini_drv - enable to download minidriver
**
** Returns          true if successful, otherwise false
**
*******************************************************************************/
bool platform_prm_download (platform_prm_cback_t *p_cb,
                        const uint8_t  *p_patch_buf,
                        uint32_t patch_buf_len,
                        uint32_t address,
                        uint8_t  format_type,
                        bool download_mini_drv
                        )
{
    PRM_TRACE_DEBUG("cybt_prm_init()");

    memset(&platform_prm_cb, 0, sizeof(platform_prm_cb_t));

    platform_prm_cb.opcode = HCI_VSC_DOWNLOAD_MINI_DRV;

    if (p_patch_buf)
    {
        platform_prm_cb.p_patch_data = p_patch_buf;
        platform_prm_cb.patch_length = patch_buf_len;
        if (platform_prm_cb.patch_length == 0)
        {
            return false;
        }

        platform_prm_cb.internal_patch = TRUE;
    }
    else
    {
        platform_prm_cb.internal_patch = FALSE;
    }
    platform_prm_cb.format_type = format_type;
    platform_prm_cb.p_cb = p_cb;

    if( address )
    {
        platform_prm_cb.dest_ram = address;
    }
    else
    {
        platform_prm_cb.dest_ram = PLATFORM_DEST_RAM_LOCATION;
    }

    platform_prm_cb.state = PLATFORM_PRM_ST_INITIALIZING;
    if(true == download_mini_drv)
    {
        wiced_bt_dev_vendor_specific_command(platform_prm_cb.opcode,
                                             0,
                                             NULL,
                                             platform_prm_command_complete_cback
                                             );
    }
    else
    {
        uint8_t p_param_buf = 0;
        wiced_bt_dev_vendor_specific_command_complete_params_t dummy_resp = {
            .opcode = HCI_VSC_DOWNLOAD_MINI_DRV,
            .p_param_buf = &p_param_buf
        };
        platform_prm_command_complete_cback(&dummy_resp);
    }

    return true;
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
/*******************************************************************************
**
** Function         platform_prm_command_complete_cback
**
** Description      This is the vendor specific comand complete event call back.
**
** Returns          void
**
*******************************************************************************/
static void platform_prm_command_complete_cback(wiced_bt_dev_vendor_specific_command_complete_params_t *p_param)
{
    /* if it is not completed */
    if (p_param->p_param_buf[0] != 0)
    {
        if (platform_prm_cb.p_cb)
            (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_ABORT);
        return;
    }

    switch (platform_prm_cb.state)
    {
        case PLATFORM_PRM_ST_INITIALIZING:
            if (!(p_param->opcode == platform_prm_cb.opcode))
            {
                if (platform_prm_cb.p_cb)
                    (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_ABORT);
                return;
            }
            platform_prm_cb.state = PLATFORM_PRM_ST_INITIALIZING_DONE;
            PRM_TRACE_DEBUG("PLATFORM_PRM_ST_INITIALIZING_DONE");

#ifdef COMPONENT_HCI_UART
            cy_rtos_delay_milliseconds(PLATFORM_MINIDRV_2_PATCH_RAM_DELAY);
#endif

            if (!platform_prm_cb.internal_patch)
            {
                if (platform_prm_cb.p_cb)
                    (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_CONTINUE);
            }
            else
            {
                platform_prm_cb.state = PLATFORM_PRM_ST_LOADING_DATA;
                platform_prm_send_next_patch();
            }
            break;
        case PLATFORM_PRM_ST_LOADING_DATA:
            if (!(p_param->opcode == HCI_VSC_WRITE_RAM))
            {
                if (platform_prm_cb.p_cb)
                {
                    (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_ABORT);
                }
                return;
            }
            if (platform_prm_cb.tx_patch_length >= platform_prm_cb.patch_length)
            {
                platform_prm_cb.state = PLATFORM_PRM_ST_LOADING_DATA_DONE;
                /* For internal patch, if all patches are sent */
                if (platform_prm_cb.internal_patch)
                {
                    PRM_TRACE_DEBUG("Internal patch download completed, starting launching ram");
                    platform_prm_cb.state = PLATFORM_PRM_ST_LAUNCHING_RAM;
                    platform_prm_launch_ram_internal();
                }
                /* For external patch, send contiune to application back */
                else
                {
                    PRM_TRACE_DEBUG("External patch piece down, wait for next piece");
                    platform_prm_cb.dest_ram += platform_prm_cb.patch_length;
                    if (platform_prm_cb.p_cb)
                        (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_CONTINUE);
                }
            }
            else
            {
                /* Have not complete this piece yet */
                platform_prm_send_next_patch();
            }
            break;
        case PLATFORM_PRM_ST_LAUNCHING_RAM:
            if (!(p_param->opcode == HCI_VSC_LAUNCH_RAM))
            {
                if (platform_prm_cb.p_cb)
                    (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_ABORT);
                return;
            }

            PRM_TRACE_DEBUG("Launch RAM successful");

#ifdef COMPONENT_HCI_UART
            cy_rtos_delay_milliseconds(PLATFORM_END_DELAY);
#endif

            if (platform_prm_cb.p_cb)
                (platform_prm_cb.p_cb)(PLATFORM_PRM_STS_COMPLETE);

            memset(&platform_prm_cb, 0, sizeof(platform_prm_cb_t));

            break;
        default:
            PRM_TRACE_WARNING("platform_prm_command_complete_cback(): unexpected state (%u)", (unsigned int)platform_prm_cb.state);
            break;
    }
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
/*******************************************************************************
**
** Function         platform_prm_send_next_patch
**
** Description      Send next patch of data: 250 bytes max
**
** Returns          void
**
*******************************************************************************/
static void platform_prm_send_next_patch(void)
{
    uint8_t   write_ram_vsc[260], *p;
    uint32_t  len, offset = platform_prm_cb.tx_patch_length;
    uint16_t  vsc_command;

    if (platform_prm_cb.format_type == PLATFORM_PRM_FORMAT_HCD)
    {
        p = (uint8_t *)(platform_prm_cb.p_patch_data + offset);

        STREAM_TO_UINT16 (vsc_command, p);
        STREAM_TO_UINT8  (len, p);

#if (defined(COMPONENT_CYW20829B0) || defined(COMPONENT_CYW89829B0))
        if ( vsc_command == HCI_VSC_LAUNCH_RAM )
        {
            /* set hf0 to 48MHz */
            Cy_SysClk_ClkHfSetSource(0U, CY_SYSCLK_CLKHF_IN_CLKPATH1);
        }
#endif // (defined(COMPONENT_CYW20829B0) || defined(COMPONENT_CYW89829B0))

        wiced_bt_dev_vendor_specific_command(vsc_command,
                                             (uint8_t)len,
                                             p,
                                             platform_prm_command_complete_cback
                                             );

        /* including 3 bytes header */
        platform_prm_cb.tx_patch_length += (len + 3);

        if ( vsc_command == HCI_VSC_LAUNCH_RAM )
        {
            platform_prm_cb.state = PLATFORM_PRM_ST_LAUNCHING_RAM;
        }
    }
    else
    {
        len = (platform_prm_cb.patch_length - platform_prm_cb.tx_patch_length);

        if (len > PLATFORM_MAX_PRM_LEN)
            len = PLATFORM_MAX_PRM_LEN;

        /* Address in little endian order */
        write_ram_vsc[0] =  (platform_prm_cb.dest_ram + offset)        & 0xFF;
        write_ram_vsc[1] = ((platform_prm_cb.dest_ram + offset) >>  8) & 0xFF;
        write_ram_vsc[2] = ((platform_prm_cb.dest_ram + offset) >> 16) & 0xFF;
        write_ram_vsc[3] = ((platform_prm_cb.dest_ram + offset) >> 24) & 0xFF;

        memcpy(write_ram_vsc + 4, platform_prm_cb.p_patch_data + offset, len);

        wiced_bt_dev_vendor_specific_command (HCI_VSC_WRITE_RAM,
                                              (uint8_t) (len+4),
                                              write_ram_vsc,
                                              platform_prm_command_complete_cback
                                              );

        platform_prm_cb.tx_patch_length += len;
    }
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
/*******************************************************************************
**
** Function         platform_prm_load_data
**
** Description      Download data to controller if application need to provide patch data.
**
** Input Param      p_patch_data            - pointer to patch data
**                  patch_data_len          - patch data len
**
** Returns          TRUE if successful, otherwise FALSE
**
*******************************************************************************/
bool platform_prm_load_data (uint8_t  *p_patch_data,
                         uint16_t patch_data_len
                         )
{
    /* Only load data if loading minidri or data piece is done */
    if (platform_prm_cb.state != PLATFORM_PRM_ST_INITIALIZING_DONE
            && platform_prm_cb.state != PLATFORM_PRM_ST_LOADING_DATA_DONE
            )
    {
        return false;
    }

    if (patch_data_len == 0)
    {
        return false;
    }

    platform_prm_cb.tx_patch_length = 0;
    platform_prm_cb.p_patch_data = p_patch_data;
    platform_prm_cb.patch_length = patch_data_len;

    platform_prm_cb.state = PLATFORM_PRM_ST_LOADING_DATA;
    /* state could be changed inside platform_prm_send_next_patch() if file is HCD format */
    platform_prm_send_next_patch();

    PRM_TRACE_DEBUG("platform_prm_load_data(): send next patch");

    return true;
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
/*******************************************************************************
**
** Function         platform_prm_launch_ram
**
** Description      After all patches are download, lauch ram
** Input Param
**
**
** Returns          TRUE if successful, otherwise FALSE
**
*******************************************************************************/
bool platform_prm_launch_ram(void)
{
    /* Only launch ram if data piece is done */
    if (platform_prm_cb.state != PLATFORM_PRM_ST_LOADING_DATA_DONE)
    {
        return false;
    }

    PRM_TRACE_DEBUG("Externl patch download completed, starting launching ram");

    platform_prm_cb.state = PLATFORM_PRM_ST_LAUNCHING_RAM;
    platform_prm_launch_ram_internal();

    return true;
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
/*******************************************************************************
**
** Function         platform_prm_launch_ram
**
** Description      Launch RAM
**
** Returns          void
**
*******************************************************************************/
static void platform_prm_launch_ram_internal(void)
{
    uint8_t write_launch_ram_vsc[4] = {0xFF, 0xFF, 0xFF, 0xFF};

    wiced_bt_dev_vendor_specific_command(HCI_VSC_LAUNCH_RAM,
                                         4,
                                         write_launch_ram_vsc,
                                         platform_prm_command_complete_cback
                                         );
}
BTSTACK_PORTING_SECTION_END

BTSTACK_PORTING_SECTION_BEGIN
/*******************************************************************************
**
** Function         platform_prm_get_state
**
** Description      get patch ram state info
** Input Param
**
**
** Returns          patch ram state
**
*******************************************************************************/
uint8_t platform_prm_get_state(void)
{
    return (platform_prm_cb.state);
}
BTSTACK_PORTING_SECTION_END
#endif // #if (defined(COMPONENT_BTSS_IPC) || defined(COMPONENT_HCI_UART))

