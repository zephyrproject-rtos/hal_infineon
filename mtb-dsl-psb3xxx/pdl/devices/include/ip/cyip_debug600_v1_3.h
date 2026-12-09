/***************************************************************************//**
* DEBUG600 IP definitions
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

#ifndef _CYIP_DEBUG600_V1_3_H_
#define _CYIP_DEBUG600_V1_3_H_

#include "cyip_headers.h"

/*******************************************************************************
*                                   DEBUG600
*******************************************************************************/

#define DEBUG600_SECTION_SIZE                   0x00000200UL

/**
  * \brief DEBUG600
  */
typedef struct {
   __IM uint32_t VERSION;                       /*!< 0x00000000 IP Version Information */
   __IM uint32_t RESERVED[63];
  __IOM uint32_t DT_BLOCK_M33_0[16];            /*!< 0x00000100 DT_BLOCK for AHB-AP of M33_0 */
  __IOM uint32_t DT_BLOCK_M33_1[16];            /*!< 0x00000140 DT_BLOCK for AHB-AP of M33_1 */
  __IOM uint32_t DT_BLOCK_M55_0[16];            /*!< 0x00000180 DT_BLOCK for AHB-AP of M55_0 */
  __IOM uint32_t DT_BLOCK_M55_1[16];            /*!< 0x000001C0 DT_BLOCK for AHB-AP of M55_1 */
} DEBUG600_Type;                                /*!< Size = 512 (0x200) */


/* DEBUG600.VERSION */
#define DEBUG600_VERSION_MINOR_Pos              0UL
#define DEBUG600_VERSION_MINOR_Msk              0xFFUL
#define DEBUG600_VERSION_MAJOR_Pos              8UL
#define DEBUG600_VERSION_MAJOR_Msk              0xFF00UL
/* DEBUG600.DT_BLOCK_M33_0 */
#define DEBUG600_DT_BLOCK_M33_0_DT_BLOCK_CTL_M33_0_Pos 0UL
#define DEBUG600_DT_BLOCK_M33_0_DT_BLOCK_CTL_M33_0_Msk 0xFUL
#define DEBUG600_DT_BLOCK_M33_0_DT_BLOCK_STATUS_M33_0_Pos 16UL
#define DEBUG600_DT_BLOCK_M33_0_DT_BLOCK_STATUS_M33_0_Msk 0xF0000UL
/* DEBUG600.DT_BLOCK_M33_1 */
#define DEBUG600_DT_BLOCK_M33_1_DT_BLOCK_CTL_M33_1_Pos 0UL
#define DEBUG600_DT_BLOCK_M33_1_DT_BLOCK_CTL_M33_1_Msk 0xFUL
#define DEBUG600_DT_BLOCK_M33_1_DT_BLOCK_STATUS_M33_1_Pos 16UL
#define DEBUG600_DT_BLOCK_M33_1_DT_BLOCK_STATUS_M33_1_Msk 0xF0000UL
/* DEBUG600.DT_BLOCK_M55_0 */
#define DEBUG600_DT_BLOCK_M55_0_DT_BLOCK_CTL_M55_0_Pos 0UL
#define DEBUG600_DT_BLOCK_M55_0_DT_BLOCK_CTL_M55_0_Msk 0xFUL
#define DEBUG600_DT_BLOCK_M55_0_DT_BLOCK_STATUS_M55_0_Pos 16UL
#define DEBUG600_DT_BLOCK_M55_0_DT_BLOCK_STATUS_M55_0_Msk 0xF0000UL
/* DEBUG600.DT_BLOCK_M55_1 */
#define DEBUG600_DT_BLOCK_M55_1_DT_BLOCK_CTL_M55_1_Pos 0UL
#define DEBUG600_DT_BLOCK_M55_1_DT_BLOCK_CTL_M55_1_Msk 0xFUL
#define DEBUG600_DT_BLOCK_M55_1_DT_BLOCK_STATUS_M55_1_Pos 16UL
#define DEBUG600_DT_BLOCK_M55_1_DT_BLOCK_STATUS_M55_1_Msk 0xF0000UL


#endif /* _CYIP_DEBUG600_V1_3_H_ */


/* [] END OF FILE */
