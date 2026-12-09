/***************************************************************************//**
* \file partition_psb3xxx.h
* \version 1.0.0
*
* \brief
* Memory partition definitons for the PSB3XXX device
*
* This header defines the layout of memory regions including RRAM, SRAM, MMIO
* and XIP
*
********************************************************************************
* \copyright
* (c) (2025), Cypress Semiconductor Corporation (an Infineon company) or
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

#ifndef _PARTITION_PSB3XXX_H_
#define _PARTITION_PSB3XXX_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "cy_device_headers.h"

#define RRAM_NS_START               0x22000000UL
#define RRAM_S_START                0x32000000UL
#define RRAM_SIZE                   CY_RRAM_SIZE
#define RRAM_NS_SAHB_START          RRAM_NS_START
#define RRAM_S_SAHB_START           RRAM_S_START
#define RRAM_NS_CBUS_START          CY_RRAM_NS_CBUS_BASE
#define RRAM_S_CBUS_START           CY_RRAM_S_CBUS_BASE

#define SRAM0_NS_SAHB_START         0x24000000UL
#define SRAM0_S_SAHB_START          0x34000000UL
#define SRAM0_NS_CBUS_START         CY_SRAM_NS_CBUS_BASE
#define SRAM0_S_CBUS_START          CY_SRAM_S_CBUS_BASE

#define MMIO_NS_M33SYS_START        0x4C000000UL
#define MMIO_S_M33SYS_START         0x5C000000UL
#define MMIO_M33SYS_SIZE            0x02400000UL

#define XIP_NS_SAHB_START           0x60000000UL
#define XIP_S_SAHB_START            0x70000000UL
#define XIP_NS_CBUS_START           CY_XIP_NS_CBUS_BASE
#define XIP_S_CBUS_START            CY_XIP_S_CBUS_BASE
#define XIP_SIZE                    CY_XIP_SIZE

#ifdef __cplusplus
}
#endif

#endif /* _PARTITION_PSB3XXX_H_ */