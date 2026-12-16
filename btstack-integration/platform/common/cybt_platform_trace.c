/*******************************************************************************
* \file cybt_platform_trace.c
*
* \brief
* Provides platform logging functionality.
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

#include <stdint.h>
#include <stdio.h>

#include "cybt_platform_trace.h"

#if(CYBT_PLATFORM_TRACE_ENABLE == 1)

/******************************************************************************
 *                           Variables Definitions
 ******************************************************************************/
cybt_platform_trace_cb_t trace_cb =
{
    .trace_level =
    {
        INITIAL_TRACE_LEVEL_MAIN,
        INITIAL_TRACE_LEVEL_SPIF,
        INITIAL_TRACE_LEVEL_HCITX_TASK,
        INITIAL_TRACE_LEVEL_HCIRX_TASK,
        INITIAL_TRACE_LEVEL_HCI_DRV,
        INITIAL_TRACE_LEVEL_HCI_LOG,
        INITIAL_TRACE_LEVEL_MEMORY,
        INITIAL_TRACE_LEVEL_PRM,
        INITIAL_TRACE_LEVEL_STACK,
        INITIAL_TRACE_LEVEL_APP,
        INITIAL_TRACE_LEVEL_BT_TASK,
        INITIAL_TRACE_LEVEL_BTHCI_AGENT
    }
};
#endif // if(CYBT_PLATFORM_TRACE_ENABLE == 1)

/******************************************************************************
 *                           Function Definitions
 ******************************************************************************/

/********************************************************************************
 **
 **    Function Name:   cybt_platform_set_trace_level
 **
 **    Purpose:  Set trace level
 **
 **    Input Parameters:  id:    trace id
 **                       level: trace level
 **    Returns:
 **                      Nothing
 **
 *********************************************************************************/
void cybt_platform_set_trace_level(cybt_trace_id_t id,
                                   cybt_trace_level_t level
                                   )
{
#if(CYBT_PLATFORM_TRACE_ENABLE == 1)
    const cybt_trace_level_t trace_level_max = (cybt_trace_level_t)CYBT_TRACE_LEVEL_MAX;
    const cybt_trace_id_t trace_id_max = (cybt_trace_id_t)CYBT_TRACE_ID_MAX;
    const cybt_trace_id_t trace_id_all = (cybt_trace_id_t)CYBT_TRACE_ID_ALL;

    if(level > trace_level_max)
    {
        return;
    }

    if(id < trace_id_max)
    {
        trace_cb.trace_level[id] = level;
    }
    else if(id == trace_id_all)
    {
        uint8_t idx;

        for(idx = 0U; idx < trace_id_max; idx++)
        {
            trace_cb.trace_level[idx] = level;
        }
    }
    else
    {
        /* Invalid trace id: ignore request. */
    }
#else
    UNUSED_VARIABLE(id);
    UNUSED_VARIABLE(level);
#endif
}

