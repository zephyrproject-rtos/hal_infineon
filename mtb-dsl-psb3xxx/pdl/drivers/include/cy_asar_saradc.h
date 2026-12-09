/***************************************************************************//**
* \file cy_asar_saradc.h
* \version 1.0
*
* Provides the public API declarations for the SARADC (Calibration and Test
* Core) block associated with the MXS22 ASAR ADC.
*
********************************************************************************
* \copyright
* (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG.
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

#if !defined(CY_ASAR_SARADC_H)
#define CY_ASAR_SARADC_H

#include "cy_asar.h"

#if (defined(CY_IP_MXS22ASAR) || defined(CY_IP_MXS22ASAR_INSTANCES)) || defined(CY_DOXYGEN)

#if defined(__cplusplus)
extern "C" {
#endif

/**
* \addtogroup group_asar_macros
* \{
*/

/** RRAM address of the SARADC trim table (DEVICE_RT_CFG_PUBLIC2). */
#define CY_ASAR_SARADC_TRIM_ADDR                   (0x12008067UL)

/** Trim table read address, on the non-secure RRAM alias. */
#define CY_ASAR_SARADC_TRIM_BASE_ADDR              (CY_ASAR_SARADC_TRIM_ADDR & ~SECURE_ALIAS_OFFSET)

/** CRC32 seed for the trim table: its address on the secure SBUS (0x32008067). */
#define CY_ASAR_SARADC_TRIM_CRC_SEED               (CY_ASAR_SARADC_TRIM_ADDR | CY_RRAM_S_SBUS_BASE)

/** Number of bytes to read from RRAM, including the trailing CRC word. */
#define CY_ASAR_SARADC_TRIM_SIZE_BYTES             (0x01A8UL)
/** Size in bytes of trim word */
#define CY_ASAR_SARADC_TRIM_WORD_SIZE              (4UL)
/** Base posSel / negSel value for divider inputs. */
#define CY_ASAR_DIV_ANAIO_BASE                     (32U)
/** Number of divider coefficient modes (P, N, D). */
#define CY_ASAR_DIV_COEFF_MODE_NR                  (3U)
/** RRAM trim index used for divider bypass mode. */
#define CY_ASAR_SARADC_DIV_BYPASS_IDX              (5U)
/** Number of divider trim slots in the RRAM table. */
#define CY_ASAR_SARADC_DIV_TRIM_NR                 (CY_ASAR_SARADC_DIV_BYPASS_IDX + 1U)
/** Number of divider coefficient trim entries (divider trim slots x modes). */
#define ASAR_SARADC_DIV_COEFF_NR                   (CY_ASAR_SARADC_DIV_TRIM_NR * CY_ASAR_DIV_COEFF_MODE_NR)
/** Number of channels in the SE_OFFSET / DIFF_OFFSET registers. */
#define CY_ASAR_SARADC_OFFSET_CHAN_NR              (2U)

/** Word index for divider \p d (0-5) and mode \p m (0=P, 1=N, 2=D). */
#define CY_ASAR_SARADC_TRIM_IDX_CFG_DIV(d, m) \
    (CY_ASAR_SARADC_TRIM_IDX_CFG_DIV_BASE + ((uint32_t)(d) * 6UL) + ((uint32_t)(m) * 2UL))

/** RRAM address of the trim word at index \p idx. */
#define CY_ASAR_SARADC_TRIM_WORD_ADDR(idx) \
    (CY_ASAR_SARADC_TRIM_BASE_ADDR + ((uint32_t)(idx) * CY_ASAR_SARADC_TRIM_WORD_SIZE))


/** Word indices of the trim values. */
#define CY_ASAR_SARADC_TRIM_IDX_SIZE               (0UL)  /**< FW_LOADED_TRIMS_SIZE (byte offset 0x0000) */
#define CY_ASAR_SARADC_TRIM_IDX_COMP_TRIM          (2UL)  /* 0x0008 */
#define CY_ASAR_SARADC_TRIM_IDX_SAMP_TRIM          (4UL)  /* 0x0010 */
#define CY_ASAR_SARADC_TRIM_IDX_LOOP_TRIM_DEFAULT  (6UL)  /* 0x0018 */
#define CY_ASAR_SARADC_TRIM_IDX_LOOP_TRIM_DIVIDER  (8UL)  /* 0x0020 */
#define CY_ASAR_SARADC_TRIM_IDX_CALCTRL            (10UL) /* 0x0028 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_OFFSET          (12UL) /* 0x0030 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_OFFSET        (14UL) /* 0x0038 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT12_0  (16UL) /* 0x0040 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT12_1  (18UL) /* 0x0048 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT11_0  (20UL) /* 0x0050 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT11_1  (22UL) /* 0x0058 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT10_0  (24UL) /* 0x0060 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT10_1  (26UL) /* 0x0068 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT9_0   (28UL) /* 0x0070 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT9_1   (30UL) /* 0x0078 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT8_0   (32UL) /* 0x0080 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT8_1   (34UL) /* 0x0088 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT7_0   (36UL) /* 0x0090 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT7_1   (38UL) /* 0x0098 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT6_0   (40UL) /* 0x00A0 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT6_1   (42UL) /* 0x00A8 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT5_0   (44UL) /* 0x00B0 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT5_1   (46UL) /* 0x00B8 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT4_0   (48UL) /* 0x00C0 */
#define CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT4_1   (50UL) /* 0x00C8 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT12  (52UL) /* 0x00D0 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT11  (54UL) /* 0x00D8 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT10  (56UL) /* 0x00E0 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT9   (58UL) /* 0x00E8 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT8   (60UL) /* 0x00F0 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT7   (62UL) /* 0x00F8 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT6   (64UL) /* 0x0100 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT5   (66UL) /* 0x0108 */
#define CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT4   (68UL) /* 0x0110 */

/** Base index of the divider coefficient trims (ASAR_CFG_xP/N/D_DIV). */
#define CY_ASAR_SARADC_TRIM_IDX_CFG_DIV_BASE       (70UL) /* 0x0118 - ASAR_CFG_0P_DIV */

/** \} group_asar_macros */

/**
* \addtogroup group_asar_enums
* \{
*/

/** Divider coefficient mode: selects which trim entry to load for a divider. */
typedef enum
{
    CY_ASAR_DIV_COEFF_MODE_P = 0U, /**< Divider on the positive input, single-ended. */
    CY_ASAR_DIV_COEFF_MODE_N = 1U, /**< Divider on the negative input, single-ended. */
    CY_ASAR_DIV_COEFF_MODE_D = 2U  /**< Divider used in differential mode. */
} cy_en_asar_div_coeff_mode_t;

/** Calibration averaging factor (CALCTRL.AVG). Encoding is not monotonic. */
typedef enum
{
    CY_ASAR_SARADC_CAL_AVG_32  = 0U, /**< 32 averaging repetitions per calibration value. */
    CY_ASAR_SARADC_CAL_AVG_64  = 1U, /**< 64 averaging repetitions per calibration value. */
    CY_ASAR_SARADC_CAL_AVG_128 = 2U, /**< 128 averaging repetitions per calibration value. */
    CY_ASAR_SARADC_CAL_AVG_2   = 3U  /**< 2 averaging repetitions per calibration value. */
} cy_en_asar_saradc_cal_avg_t;

/** Calibration sample time control (CALCTRL.STC). Encoding is not monotonic. */
typedef enum
{
    CY_ASAR_SARADC_CAL_STC_32 = 0U, /**< 32 analog clock cycles for the first calibration sample. */
    CY_ASAR_SARADC_CAL_STC_16 = 1U, /**< 16 analog clock cycles for the first calibration sample. */
    CY_ASAR_SARADC_CAL_STC_8  = 2U, /**< 8 analog clock cycles for the first calibration sample. */
    CY_ASAR_SARADC_CAL_STC_64 = 3U  /**< 64 analog clock cycles for the first calibration sample. */
} cy_en_asar_saradc_cal_stc_t;

/** \} group_asar_enums */

/**
* \addtogroup group_asar_data_structures
* \{
*/

/** User-programmable subset of CALCTRL. */
typedef struct cy_stc_asar_saradc_calctrl_cfg
{
    cy_en_asar_saradc_cal_avg_t avg;                /**< Calibration averaging factor. */
    cy_en_asar_saradc_cal_stc_t stc;                /**< Calibration sample time control. */
    bool                        diffCalReduceTimeEn;/**< Reduce differential calibration time. */
    bool                        runWithFastClkEn;   /**< Run calibration with fast clock. */
} cy_stc_asar_saradc_calctrl_cfg_t;

/** CONVCTRL configuration for the calibration/test core. */
typedef struct cy_stc_asar_saradc_convctrl_cfg
{
    bool resRawEn;    /**< Output the raw (13-bit) result instead of the processed (12-bit) one. */
    bool wscaleDisEn; /**< Disable scaling of weights during calibration. */
} cy_stc_asar_saradc_convctrl_cfg_t;

/** \} group_asar_data_structures */

/**
* \addtogroup group_asar_functions
* \{
*/

cy_en_asar_status_t Cy_ASAR_SARADC_SetCalCtrl(SARADC_Type *base, const cy_stc_asar_saradc_calctrl_cfg_t *config);
cy_en_asar_status_t Cy_ASAR_SARADC_SetConvCtrl(SARADC_Type *base, const cy_stc_asar_saradc_convctrl_cfg_t *config);
void Cy_ASAR_SARADC_DeInit(SARADC_Type *base);
bool Cy_ASAR_SARADC_LoadFactoryTrims(SARADC_Type *base);
uint8_t Cy_ASAR_SARADC_GetLinCapNum(const SARADC_Type *base);
int16_t Cy_ASAR_SARADC_GetSeOffset(const SARADC_Type *base, uint8_t chan);
int16_t Cy_ASAR_SARADC_GetDiffOffset(const SARADC_Type *base, uint8_t chan);
cy_en_asar_status_t Cy_ASAR_Channel_LoadDivCoeffFromRram(ASAR_Type *base, uint32_t coeffSel, uint32_t chanInSel,
                                                          cy_en_asar_div_coeff_mode_t mode, bool divBypass);

/** \} group_asar_functions */

#if defined(__cplusplus)
}
#endif

#endif /* CY_IP_MXS22ASAR */

#endif /* CY_ASAR_SARADC_H */

/* [] END OF FILE */
