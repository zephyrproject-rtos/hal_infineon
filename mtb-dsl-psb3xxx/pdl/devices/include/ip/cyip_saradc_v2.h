/***************************************************************************//**
* SARADC IP definitions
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

#ifndef _CYIP_SARADC_V2_H_
#define _CYIP_SARADC_V2_H_

#include "cyip_headers.h"

/*******************************************************************************
*                                    SARADC
*******************************************************************************/

#define SARADC_SECTION_SIZE                     0x00008000UL

/**
  * \brief ASAR ADC Core (Calibration and Test) (SARADC)
  */
typedef struct {
  __IOM uint32_t CALCTRL;                       /*!< 0x00000000 SARADC Calibration Control Register */
  __IOM uint32_t CONVCTRL;                      /*!< 0x00000004 SARADC Conversion Control Register */
   __IM uint32_t RESERVED[2];
  __IOM uint32_t COMP_TRIM;                     /*!< 0x00000010 Comparator Trims */
  __IOM uint32_t SAMP_TRIM;                     /*!< 0x00000014 Sample Delay Trims */
   __IM uint32_t RESERVED1;
  __IOM uint32_t LOOP_TRIM;                     /*!< 0x0000001C Loop Delay Trim */
  __IOM uint32_t SE_OFFSET;                     /*!< 0x00000020 Single Ended Offset */
  __IOM uint32_t DIFF_OFFSET;                   /*!< 0x00000024 Differential Offset */
   __IM uint32_t RESERVED2[6];
  __IOM uint32_t SE_DAC_WEIGHT12[2];            /*!< 0x00000040 Single Ended DAC Weight for bit 12 */
   __IM uint32_t RESERVED3[6];
  __IOM uint32_t SE_DAC_WEIGHT11[2];            /*!< 0x00000060 Single Ended DAC Weight for bit 11 */
   __IM uint32_t RESERVED4[6];
  __IOM uint32_t SE_DAC_WEIGHT10[2];            /*!< 0x00000080 Single Ended DAC Weight for bit 10 */
   __IM uint32_t RESERVED5[6];
  __IOM uint32_t SE_DAC_WEIGHT9[2];             /*!< 0x000000A0 Single Ended DAC Weight for bit 9 */
   __IM uint32_t RESERVED6[6];
  __IOM uint32_t SE_DAC_WEIGHT8[2];             /*!< 0x000000C0 Single Ended DAC Weight for bit 8 */
   __IM uint32_t RESERVED7[6];
  __IOM uint32_t SE_DAC_WEIGHT7[2];             /*!< 0x000000E0 Single Ended DAC Weight for bit 7 */
   __IM uint32_t RESERVED8[6];
  __IOM uint32_t SE_DAC_WEIGHT6[2];             /*!< 0x00000100 Single Ended DAC Weight for bit 6 */
   __IM uint32_t RESERVED9[6];
  __IOM uint32_t SE_DAC_WEIGHT5[2];             /*!< 0x00000120 Single Ended DAC Weight for bit 5 */
   __IM uint32_t RESERVED10[6];
  __IOM uint32_t SE_DAC_WEIGHT4[2];             /*!< 0x00000140 Single Ended DAC Weight for bit 4 */
   __IM uint32_t RESERVED11[6];
  __IOM uint32_t DIFF_DAC_WEIGHT12[2];          /*!< 0x00000160 Differential DAC Weight for bit 12 */
   __IM uint32_t RESERVED12[6];
  __IOM uint32_t DIFF_DAC_WEIGHT11[2];          /*!< 0x00000180 Differential DAC Weight for bit 11 */
   __IM uint32_t RESERVED13[6];
  __IOM uint32_t DIFF_DAC_WEIGHT10[2];          /*!< 0x000001A0 Differential DAC Weight for bit 10 */
   __IM uint32_t RESERVED14[6];
  __IOM uint32_t DIFF_DAC_WEIGHT9[2];           /*!< 0x000001C0 Differential DAC Weight for bit 9 */
   __IM uint32_t RESERVED15[6];
  __IOM uint32_t DIFF_DAC_WEIGHT8[2];           /*!< 0x000001E0 Differential DAC Weight for bit 8 */
   __IM uint32_t RESERVED16[6];
  __IOM uint32_t DIFF_DAC_WEIGHT7[2];           /*!< 0x00000200 Differential DAC Weight for bit 7 */
   __IM uint32_t RESERVED17[6];
  __IOM uint32_t DIFF_DAC_WEIGHT6[2];           /*!< 0x00000220 Differential DAC Weight for bit 6 */
   __IM uint32_t RESERVED18[6];
  __IOM uint32_t DIFF_DAC_WEIGHT5[2];           /*!< 0x00000240 Differential DAC Weight for bit 5 */
   __IM uint32_t RESERVED19[6];
  __IOM uint32_t DIFF_DAC_WEIGHT4[2];           /*!< 0x00000260 Differential DAC Weight for bit 4 */
   __IM uint32_t RESERVED20[6];
  __IOM uint32_t ASYNC_DLY_TUNE_WINDOW;         /*!< 0x00000280 Async delay tuning window based on clk_hf */
  __IOM uint32_t ASYNC_DLY_CYCLE_RESULT;        /*!< 0x00000284 Async delay count result register */
  __IOM uint32_t CORE_CONV_TIME;                /*!< 0x00000288 Coversion time of core */
} SARADC_Type;                                  /*!< Size = 652 (0x28C) */


/* SARADC.CALCTRL */
#define SARADC_CALCTRL_AVG_Pos                  0UL
#define SARADC_CALCTRL_AVG_Msk                  0x3UL
#define SARADC_CALCTRL_STC_Pos                  4UL
#define SARADC_CALCTRL_STC_Msk                  0x30UL
#define SARADC_CALCTRL_DIFF_CAL_REDUCE_TIME_Pos 8UL
#define SARADC_CALCTRL_DIFF_CAL_REDUCE_TIME_Msk 0x100UL
#define SARADC_CALCTRL_RUN_WITH_FAST_CLK_Pos    9UL
#define SARADC_CALCTRL_RUN_WITH_FAST_CLK_Msk    0x200UL
#define SARADC_CALCTRL_LIN_CAP_NUM_Pos          12UL
#define SARADC_CALCTRL_LIN_CAP_NUM_Msk          0xF000UL
/* SARADC.CONVCTRL */
#define SARADC_CONVCTRL_RES_RAW_Pos             0UL
#define SARADC_CONVCTRL_RES_RAW_Msk             0x1UL
#define SARADC_CONVCTRL_WSCALE_DIS_Pos          1UL
#define SARADC_CONVCTRL_WSCALE_DIS_Msk          0x2UL
/* SARADC.COMP_TRIM */
#define SARADC_COMP_TRIM_COMP_MIN_NOISE_Pos     0UL
#define SARADC_COMP_TRIM_COMP_MIN_NOISE_Msk     0xFUL
/* SARADC.SAMP_TRIM */
#define SARADC_SAMP_TRIM_SAMP_DELAY_3NS_Pos     0UL
#define SARADC_SAMP_TRIM_SAMP_DELAY_3NS_Msk     0x7UL
#define SARADC_SAMP_TRIM_SAMP_DELAY_7NS_Pos     4UL
#define SARADC_SAMP_TRIM_SAMP_DELAY_7NS_Msk     0x70UL
#define SARADC_SAMP_TRIM_SAMP_DELAY_50NS_Pos    8UL
#define SARADC_SAMP_TRIM_SAMP_DELAY_50NS_Msk    0x700UL
/* SARADC.LOOP_TRIM */
#define SARADC_LOOP_TRIM_LOOP_DELAY_TRIM_Pos    0UL
#define SARADC_LOOP_TRIM_LOOP_DELAY_TRIM_Msk    0x1FUL
/* SARADC.SE_OFFSET */
#define SARADC_SE_OFFSET_CH0_OFFSET_Pos         0UL
#define SARADC_SE_OFFSET_CH0_OFFSET_Msk         0xFFFUL
#define SARADC_SE_OFFSET_CH0_OFFSET_SIGN_Pos    12UL
#define SARADC_SE_OFFSET_CH0_OFFSET_SIGN_Msk    0x1000UL
#define SARADC_SE_OFFSET_CH1_OFFSET_Pos         16UL
#define SARADC_SE_OFFSET_CH1_OFFSET_Msk         0xFFF0000UL
#define SARADC_SE_OFFSET_CH1_OFFSET_SIGN_Pos    28UL
#define SARADC_SE_OFFSET_CH1_OFFSET_SIGN_Msk    0x10000000UL
/* SARADC.DIFF_OFFSET */
#define SARADC_DIFF_OFFSET_CH0_OFFSET_Pos       0UL
#define SARADC_DIFF_OFFSET_CH0_OFFSET_Msk       0xFFFUL
#define SARADC_DIFF_OFFSET_CH0_OFFSET_SIGN_Pos  12UL
#define SARADC_DIFF_OFFSET_CH0_OFFSET_SIGN_Msk  0x1000UL
#define SARADC_DIFF_OFFSET_CH1_OFFSET_Pos       16UL
#define SARADC_DIFF_OFFSET_CH1_OFFSET_Msk       0xFFF0000UL
#define SARADC_DIFF_OFFSET_CH1_OFFSET_SIGN_Pos  28UL
#define SARADC_DIFF_OFFSET_CH1_OFFSET_SIGN_Msk  0x10000000UL
/* SARADC.SE_DAC_WEIGHT12 */
#define SARADC_SE_DAC_WEIGHT12_WEIGHT12_Pos     0UL
#define SARADC_SE_DAC_WEIGHT12_WEIGHT12_Msk     0x3FFUL
/* SARADC.SE_DAC_WEIGHT11 */
#define SARADC_SE_DAC_WEIGHT11_WEIGHT11_Pos     0UL
#define SARADC_SE_DAC_WEIGHT11_WEIGHT11_Msk     0x3FFUL
/* SARADC.SE_DAC_WEIGHT10 */
#define SARADC_SE_DAC_WEIGHT10_WEIGHT10_Pos     0UL
#define SARADC_SE_DAC_WEIGHT10_WEIGHT10_Msk     0x1FFUL
/* SARADC.SE_DAC_WEIGHT9 */
#define SARADC_SE_DAC_WEIGHT9_WEIGHT9_Pos       0UL
#define SARADC_SE_DAC_WEIGHT9_WEIGHT9_Msk       0x1FFUL
/* SARADC.SE_DAC_WEIGHT8 */
#define SARADC_SE_DAC_WEIGHT8_WEIGHT8_Pos       0UL
#define SARADC_SE_DAC_WEIGHT8_WEIGHT8_Msk       0x1FFUL
/* SARADC.SE_DAC_WEIGHT7 */
#define SARADC_SE_DAC_WEIGHT7_WEIGHT7_Pos       0UL
#define SARADC_SE_DAC_WEIGHT7_WEIGHT7_Msk       0xFFUL
/* SARADC.SE_DAC_WEIGHT6 */
#define SARADC_SE_DAC_WEIGHT6_WEIGHT6_Pos       0UL
#define SARADC_SE_DAC_WEIGHT6_WEIGHT6_Msk       0xFFUL
/* SARADC.SE_DAC_WEIGHT5 */
#define SARADC_SE_DAC_WEIGHT5_WEIGHT5_Pos       0UL
#define SARADC_SE_DAC_WEIGHT5_WEIGHT5_Msk       0x7FUL
/* SARADC.SE_DAC_WEIGHT4 */
#define SARADC_SE_DAC_WEIGHT4_WEIGHT4_Pos       0UL
#define SARADC_SE_DAC_WEIGHT4_WEIGHT4_Msk       0x7FUL
/* SARADC.DIFF_DAC_WEIGHT12 */
#define SARADC_DIFF_DAC_WEIGHT12_WEIGHT12_Pos   0UL
#define SARADC_DIFF_DAC_WEIGHT12_WEIGHT12_Msk   0x3FFUL
/* SARADC.DIFF_DAC_WEIGHT11 */
#define SARADC_DIFF_DAC_WEIGHT11_WEIGHT11_Pos   0UL
#define SARADC_DIFF_DAC_WEIGHT11_WEIGHT11_Msk   0x3FFUL
/* SARADC.DIFF_DAC_WEIGHT10 */
#define SARADC_DIFF_DAC_WEIGHT10_WEIGHT10_Pos   0UL
#define SARADC_DIFF_DAC_WEIGHT10_WEIGHT10_Msk   0x1FFUL
/* SARADC.DIFF_DAC_WEIGHT9 */
#define SARADC_DIFF_DAC_WEIGHT9_WEIGHT9_Pos     0UL
#define SARADC_DIFF_DAC_WEIGHT9_WEIGHT9_Msk     0x1FFUL
/* SARADC.DIFF_DAC_WEIGHT8 */
#define SARADC_DIFF_DAC_WEIGHT8_WEIGHT8_Pos     0UL
#define SARADC_DIFF_DAC_WEIGHT8_WEIGHT8_Msk     0x1FFUL
/* SARADC.DIFF_DAC_WEIGHT7 */
#define SARADC_DIFF_DAC_WEIGHT7_WEIGHT7_Pos     0UL
#define SARADC_DIFF_DAC_WEIGHT7_WEIGHT7_Msk     0xFFUL
/* SARADC.DIFF_DAC_WEIGHT6 */
#define SARADC_DIFF_DAC_WEIGHT6_WEIGHT6_Pos     0UL
#define SARADC_DIFF_DAC_WEIGHT6_WEIGHT6_Msk     0xFFUL
/* SARADC.DIFF_DAC_WEIGHT5 */
#define SARADC_DIFF_DAC_WEIGHT5_WEIGHT5_Pos     0UL
#define SARADC_DIFF_DAC_WEIGHT5_WEIGHT5_Msk     0x7FUL
/* SARADC.DIFF_DAC_WEIGHT4 */
#define SARADC_DIFF_DAC_WEIGHT4_WEIGHT4_Pos     0UL
#define SARADC_DIFF_DAC_WEIGHT4_WEIGHT4_Msk     0x7FUL
/* SARADC.ASYNC_DLY_TUNE_WINDOW */
#define SARADC_ASYNC_DLY_TUNE_WINDOW_TUNE_WINDOW_CNT_Pos 0UL
#define SARADC_ASYNC_DLY_TUNE_WINDOW_TUNE_WINDOW_CNT_Msk 0x1FFUL
/* SARADC.ASYNC_DLY_CYCLE_RESULT */
#define SARADC_ASYNC_DLY_CYCLE_RESULT_ASYNC_DLY_3NS_CNT_Pos 0UL
#define SARADC_ASYNC_DLY_CYCLE_RESULT_ASYNC_DLY_3NS_CNT_Msk 0x3FUL
#define SARADC_ASYNC_DLY_CYCLE_RESULT_ASYNC_DLY_7NS_CNT_Pos 8UL
#define SARADC_ASYNC_DLY_CYCLE_RESULT_ASYNC_DLY_7NS_CNT_Msk 0x3F00UL
#define SARADC_ASYNC_DLY_CYCLE_RESULT_ASYNC_DLY_50NS_CNT_Pos 16UL
#define SARADC_ASYNC_DLY_CYCLE_RESULT_ASYNC_DLY_50NS_CNT_Msk 0x3F0000UL
/* SARADC.CORE_CONV_TIME */
#define SARADC_CORE_CONV_TIME_CORE_CONV_TIME_Pos 0UL
#define SARADC_CORE_CONV_TIME_CORE_CONV_TIME_Msk 0x3FUL


#endif /* _CYIP_SARADC_V2_H_ */


/* [] END OF FILE */
