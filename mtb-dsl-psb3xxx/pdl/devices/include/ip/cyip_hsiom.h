/***************************************************************************//**
* HSIOM IP definitions
*
********************************************************************************
* \copyright
* (c) 2016-2026, Infineon Technologies AG or an affiliate of
* Infineon Technologies AG.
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

#ifndef _CYIP_HSIOM_H_
#define _CYIP_HSIOM_H_

#include "cyip_headers.h"

/*******************************************************************************
*                                    HSIOM
*******************************************************************************/

#define HSIOM_PRT_SECTION_SIZE                  0x00000010UL
#define HSIOM_SEC_PRT_SECTION_SIZE              0x00000010UL
#define HSIOM_CFG_SECTION_SIZE                  0x00000300UL
#define HSIOM_SECTION_SIZE                      0x00004000UL

/**
  * \brief IO Mux (HSIOM_PRT)
  */
typedef struct {
  __IOM uint32_t PORT_SEL0;                     /*!< 0x00000000 Port selection 0 */
  __IOM uint32_t PORT_SEL1;                     /*!< 0x00000004 Port selection 1 */
   __IM uint32_t RESERVED[2];
} HSIOM_PRT_Type;                               /*!< Size = 16 (0x10) */

/**
  * \brief HSIOM secure attribute port registers (HSIOM_SEC_PRT)
  */
typedef struct {
  __IOM uint32_t NONSECURE_MASK;                /*!< 0x00000000 Non-Secure Mask */
   __IM uint32_t RESERVED[3];
} HSIOM_SEC_PRT_Type;                           /*!< Size = 16 (0x10) */

/**
  * \brief HSIOM_CFG (HSIOM_CFG)
  */
typedef struct {
  __IOM uint32_t AMUX_SPLIT_CTL[64];            /*!< 0x00000000 AMUX splitter cell control */
  __IOM uint32_t MONITOR_CTL_0;                 /*!< 0x00000100 Power/Ground Monitor cell control 0 */
  __IOM uint32_t MONITOR_CTL_1;                 /*!< 0x00000104 Power/Ground Monitor cell control 1 */
  __IOM uint32_t MONITOR_CTL_2;                 /*!< 0x00000108 Power/Ground Monitor cell control 2 */
  __IOM uint32_t MONITOR_CTL_3;                 /*!< 0x0000010C Power/Ground Monitor cell control 3 */
   __IM uint32_t RESERVED[124];
} HSIOM_CFG_Type;                               /*!< Size = 768 (0x300) */

/**
  * \brief IO Matrix (IOM) (HSIOM)
  */
typedef struct {
        HSIOM_PRT_Type PRT[128];                /*!< 0x00000000 IO Mux */
   __IM uint32_t RESERVED[512];
        HSIOM_SEC_PRT_Type SEC_PRT[128];        /*!< 0x00001000 HSIOM secure attribute port registers */
   __IM uint32_t RESERVED1[512];
        HSIOM_CFG_Type CFG;                     /*!< 0x00002000 HSIOM_CFG */
} HSIOM_Type;                                   /*!< Size = 8960 (0x2300) */


/* HSIOM_PRT.PORT_SEL0 */
#define HSIOM_PRT_PORT_SEL0_IO0_SEL_Pos         0UL
#define HSIOM_PRT_PORT_SEL0_IO0_SEL_Msk         0x1FUL
#define HSIOM_PRT_PORT_SEL0_IO1_SEL_Pos         8UL
#define HSIOM_PRT_PORT_SEL0_IO1_SEL_Msk         0x1F00UL
#define HSIOM_PRT_PORT_SEL0_IO2_SEL_Pos         16UL
#define HSIOM_PRT_PORT_SEL0_IO2_SEL_Msk         0x1F0000UL
#define HSIOM_PRT_PORT_SEL0_IO3_SEL_Pos         24UL
#define HSIOM_PRT_PORT_SEL0_IO3_SEL_Msk         0x1F000000UL
/* HSIOM_PRT.PORT_SEL1 */
#define HSIOM_PRT_PORT_SEL1_IO4_SEL_Pos         0UL
#define HSIOM_PRT_PORT_SEL1_IO4_SEL_Msk         0x1FUL
#define HSIOM_PRT_PORT_SEL1_IO5_SEL_Pos         8UL
#define HSIOM_PRT_PORT_SEL1_IO5_SEL_Msk         0x1F00UL
#define HSIOM_PRT_PORT_SEL1_IO6_SEL_Pos         16UL
#define HSIOM_PRT_PORT_SEL1_IO6_SEL_Msk         0x1F0000UL
#define HSIOM_PRT_PORT_SEL1_IO7_SEL_Pos         24UL
#define HSIOM_PRT_PORT_SEL1_IO7_SEL_Msk         0x1F000000UL


/* HSIOM_SEC_PRT.NONSECURE_MASK */
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE0_Pos 0UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE0_Msk 0x1UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE1_Pos 1UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE1_Msk 0x2UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE2_Pos 2UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE2_Msk 0x4UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE3_Pos 3UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE3_Msk 0x8UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE4_Pos 4UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE4_Msk 0x10UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE5_Pos 5UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE5_Msk 0x20UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE6_Pos 6UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE6_Msk 0x40UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE7_Pos 7UL
#define HSIOM_SEC_PRT_NONSECURE_MASK_NONSECURE7_Msk 0x80UL


/* HSIOM_CFG.AMUX_SPLIT_CTL */
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_AA_SL_Pos 0UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_AA_SL_Msk 0x1UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_AA_SR_Pos 1UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_AA_SR_Msk 0x2UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_AA_S0_Pos 2UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_AA_S0_Msk 0x4UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_BB_SL_Pos 4UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_BB_SL_Msk 0x10UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_BB_SR_Pos 5UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_BB_SR_Msk 0x20UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_BB_S0_Pos 6UL
#define HSIOM_CFG_AMUX_SPLIT_CTL_SWITCH_BB_S0_Msk 0x40UL
/* HSIOM_CFG.MONITOR_CTL_0 */
#define HSIOM_CFG_MONITOR_CTL_0_MONITOR_EN_Pos  0UL
#define HSIOM_CFG_MONITOR_CTL_0_MONITOR_EN_Msk  0xFFFFFFFFUL
/* HSIOM_CFG.MONITOR_CTL_1 */
#define HSIOM_CFG_MONITOR_CTL_1_MONITOR_EN_Pos  0UL
#define HSIOM_CFG_MONITOR_CTL_1_MONITOR_EN_Msk  0xFFFFFFFFUL
/* HSIOM_CFG.MONITOR_CTL_2 */
#define HSIOM_CFG_MONITOR_CTL_2_MONITOR_EN_Pos  0UL
#define HSIOM_CFG_MONITOR_CTL_2_MONITOR_EN_Msk  0xFFFFFFFFUL
/* HSIOM_CFG.MONITOR_CTL_3 */
#define HSIOM_CFG_MONITOR_CTL_3_MONITOR_EN_Pos  0UL
#define HSIOM_CFG_MONITOR_CTL_3_MONITOR_EN_Msk  0xFFFFFFFFUL


#endif /* _CYIP_HSIOM_H_ */


/* [] END OF FILE */
