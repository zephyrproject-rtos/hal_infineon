/***************************************************************************//**
* ASAR IP definitions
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

#ifndef _CYIP_ASAR_V2_H_
#define _CYIP_ASAR_V2_H_

#include "cyip_headers.h"

/*******************************************************************************
*                                     ASAR
*******************************************************************************/

#define ASAR_CFG_SECTION_SIZE                   0x00000400UL
#define ASAR_FILT0_SECTION_SIZE                 0x00000008UL
#define ASAR_FILT1_SECTION_SIZE                 0x00000008UL
#define ASAR_FIFO_SECTION_SIZE                  0x00000100UL
#define ASAR_AFE_SECTION_SIZE                   0x00000100UL
#define ASAR_TR_TIMER_SECTION_SIZE              0x00000100UL
#define ASAR_WAKE_TIMER_SECTION_SIZE            0x00000100UL
#define ASAR_SECTION_SIZE                       0x00008000UL

/**
  * \brief ASAR Controller Configuration registers (ASAR_CFG)
  */
typedef struct {
  __IOM uint32_t ENABLE;                        /*!< 0x00000000 ASAR Control register */
  __IOM uint32_t CTRL;                          /*!< 0x00000004 ASAR Control register */
  __IOM uint32_t SAMP_CFG;                      /*!< 0x00000008 ASAR Sampler Static Configuration register */
  __IOM uint32_t FILT_CFG[2];                   /*!< 0x0000000C Filter Configuration register */
  __IOM uint32_t TR_CFG;                        /*!< 0x00000014 Trigger Configuration */
  __IOM uint32_t TR_DELAY;                      /*!< 0x00000018 Primary Trigger Delay */
  __IOM uint32_t FW_TR;                         /*!< 0x0000001C Firmware Trigger */
  __IOM uint32_t SAMPLE_TIME[3];                /*!< 0x00000020 Sample control register */
   __IM uint32_t RESERVED;
  __IOM uint32_t INIT_START_TIME;               /*!< 0x00000030 ADC Startup Time on Initial Startup */
   __IM uint32_t RESERVED1;
  __IOM uint32_t CONV_CTRL;                     /*!< 0x00000038 ASAR Conversion Control register */
   __IM uint32_t RESERVED2;
  __IOM uint32_t SYS_MODE;                      /*!< 0x00000040 System/Chip mode register. */
   __IM uint32_t SYS_MODE_STATUS;               /*!< 0x00000044 System/Chip mode status register. */
   __IM uint32_t RESERVED3[2];
  __IOM uint32_t MUX_CHAN_CFG[16];              /*!< 0x00000050 Channel Configuration */
  __IOM uint32_t RANGE_CFG[8];                  /*!< 0x00000090 Global range detect mode register. */
  __IOM uint32_t RANGE_LOW[8];                  /*!< 0x000000B0 Global range detect low value register. */
  __IOM uint32_t RANGE_HIGH[8];                 /*!< 0x000000D0 Global range detect high value register. */
   __IM uint32_t MUX_CHAN_RESULT[16];           /*!< 0x000000F0 High Speed / Low Power Muxed Channel result register */
   __IM uint32_t FILT_RESULT[2];                /*!< 0x00000130 Filter result register */
   __IM uint32_t RESERVED4[2];
  __IOM uint32_t CHAN_RESULT_MASK;              /*!< 0x00000140 Channel result mask */
  __IOM uint32_t FILT_RESULT_MASK;              /*!< 0x00000144 Filter result mask */
  __IOM uint32_t CHAN_RESULT_UPDATED;           /*!< 0x00000148 Channel result register status */
  __IOM uint32_t FILT_RESULT_UPDATED;           /*!< 0x0000014C Filter result register status */
   __IM uint32_t STATUS;                        /*!< 0x00000150 ASAR status register */
  __IOM uint32_t RANGE_STATUS;                  /*!< 0x00000154 Range status register */
   __IM uint32_t RESERVED5[2];
  __IOM uint32_t CHAN_COEFF[8];                 /*!< 0x00000160 Channel correction coefficients */
   __IM uint32_t RESERVED6[32];
  __IOM uint32_t ASAR_RESULT_INTR;              /*!< 0x00000200 ASAR Interrupt register */
  __IOM uint32_t ASAR_RESULT_INTR_SET;          /*!< 0x00000204 ASAR Interrupt request set register */
  __IOM uint32_t ASAR_RESULT_INTR_MASK;         /*!< 0x00000208 ASAR Interrupt request mask */
   __IM uint32_t ASAR_RESULT_INTR_MASKED;       /*!< 0x0000020C ASAR Interrupt request masked */
  __IOM uint32_t ASAR_RANGE_INTR;               /*!< 0x00000210 ASAR Range Interrupt register */
  __IOM uint32_t ASAR_RANGE_INTR_SET;           /*!< 0x00000214 ASAR Range Interrupt request set register */
  __IOM uint32_t ASAR_RANGE_INTR_MASK;          /*!< 0x00000218 ASAR Range Interrupt request mask */
   __IM uint32_t ASAR_RANGE_INTR_MASKED;        /*!< 0x0000021C ASAR Range Interrupt request masked */
  __IOM uint32_t ASAR_ERROR_INTR;               /*!< 0x00000220 ASAR Error Interrupt register */
  __IOM uint32_t ASAR_ERROR_INTR_SET;           /*!< 0x00000224 ASAR Error Interrupt request set register */
  __IOM uint32_t ASAR_ERROR_INTR_MASK;          /*!< 0x00000228 ASAR Error Interrupt request mask */
   __IM uint32_t ASAR_ERROR_INTR_MASKED;        /*!< 0x0000022C ASAR Error Interrupt request masked */
  __IOM uint32_t TR_OUT_PULSE[4];               /*!< 0x00000230 ASAR Pulse Trigger source */
  __IOM uint32_t TR_OUT_LEVEL[4];               /*!< 0x00000240 ASAR Level Trigger source */
  __IOM uint32_t BRIDGE_CTRL;                   /*!< 0x00000250 AHB Bridge settings */
   __IM uint32_t RESERVED7[3];
  __IOM uint32_t DIV_CTRL[8];                   /*!< 0x00000260 DIVIDER settings */
   __IM uint32_t RESERVED8[32];
  __IOM uint32_t AROUTE_INIT;                   /*!< 0x00000300 AROUTE switch default value */
   __IM uint32_t RESERVED9[63];
} ASAR_CFG_Type;                                /*!< Size = 1024 (0x400) */

/**
  * \brief ASAR Digital Filter 0 coefficient and tap registers (ASAR_FILT0)
  */
typedef struct {
  __IOM uint32_t COEF;                          /*!< 0x00000000 Coefficient Value */
  __IOM uint32_t TAP;                           /*!< 0x00000004 Tap Value */
} ASAR_FILT0_Type;                              /*!< Size = 8 (0x8) */

/**
  * \brief ASAR Digital Filter 1 coefficient and tap registers (ASAR_FILT1)
  */
typedef struct {
  __IOM uint32_t COEF;                          /*!< 0x00000000 Coefficient Value */
  __IOM uint32_t TAP;                           /*!< 0x00000004 Tap Value */
} ASAR_FILT1_Type;                              /*!< Size = 8 (0x8) */

/**
  * \brief ASAR FIFO Configuration registers (ASAR_FIFO)
  */
typedef struct {
  __IOM uint32_t CFG;                           /*!< 0x00000000 FIFO configuration register. */
  __IOM uint32_t CLR;                           /*!< 0x00000004 FIFO FW clear register */
   __IM uint32_t RESERVED[6];
  __IOM uint32_t LEVEL[8];                      /*!< 0x00000020 FIFO level register. */
   __IM uint32_t RD_DATA[8];                    /*!< 0x00000040 FIFO 21-bit read data register */
   __IM uint32_t USED[8];                       /*!< 0x00000060 FIFO used register */
   __IM uint32_t STATUS[8];                     /*!< 0x00000080 FIFO status register */
  __IOM uint32_t FIFO_INTR;                     /*!< 0x000000A0 FIFO Interrupt request register */
  __IOM uint32_t FIFO_INTR_SET;                 /*!< 0x000000A4 FIFO Interrupt set request register */
  __IOM uint32_t FIFO_INTR_MASK;                /*!< 0x000000A8 FIFO Interrupt mask register */
   __IM uint32_t FIFO_INTR_MASKED;              /*!< 0x000000AC FIFO Interrupt masked request register */
  __IOM uint32_t TR_OUT_CFG;                    /*!< 0x000000B0 LEVEL Trigger out enable register */
   __IM uint32_t RESERVED1[19];
} ASAR_FIFO_Type;                               /*!< Size = 256 (0x100) */

/**
  * \brief AFE Configuration (ASAR_AFE)
  */
typedef struct {
  __IOM uint32_t INTG_CFG[2];                   /*!< 0x00000000 Integrator Configuration */
   __IM uint32_t RESERVED[2];
  __IOM uint32_t INTG_DIV[2];                   /*!< 0x00000010 Integrator Clock Divider */
   __IM uint32_t RESERVED1[2];
  __IOM uint32_t INTG_TRIM[2];                  /*!< 0x00000020 Integrator Trim */
   __IM uint32_t RESERVED2[2];
  __IOM uint32_t OA_CHOP_EN[2];                 /*!< 0x00000030 Op Amp A Circuit Chopping Enable for each Slice */
   __IM uint32_t RESERVED3[2];
  __IOM uint32_t OA_PUMP_EN[2];                 /*!< 0x00000040 Op Amp A Pump Enable for each Slice */
   __IM uint32_t RESERVED4[2];
  __IOM uint32_t OA_PUMP_DIV;                   /*!< 0x00000050 Pump Divider Configuration */
   __IM uint32_t RESERVED5[43];
} ASAR_AFE_Type;                                /*!< Size = 256 (0x100) */

/**
  * \brief Trigger Timer Configuration (ASAR_TR_TIMER)
  */
typedef struct {
  __IOM uint32_t CTRL;                          /*!< 0x00000000 Timer control register */
   __IM uint32_t RESERVED;
  __IOM uint32_t PERIOD;                        /*!< 0x00000008 Timer period register */
   __IM uint32_t RESERVED1[61];
} ASAR_TR_TIMER_Type;                           /*!< Size = 256 (0x100) */

/**
  * \brief Wakeup Timer Configuration (ASAR_WAKE_TIMER)
  */
typedef struct {
  __IOM uint32_t CTRL;                          /*!< 0x00000000 Wake timer control register */
  __IOM uint32_t CFG;                           /*!< 0x00000004 Wake timer configuration register */
  __IOM uint32_t PERIOD;                        /*!< 0x00000008 Wake tiimer period register */
  __IOM uint32_t PWR_CTRL;                      /*!< 0x0000000C Duty cycle and power options */
   __IM uint32_t RESERVED[60];
} ASAR_WAKE_TIMER_Type;                         /*!< Size = 256 (0x100) */

/**
  * \brief ASAR ADC Controller and Configuration (ASAR)
  */
typedef struct {
  __IOM uint32_t SEQ_DATA[32];                  /*!< 0x00000000 ASAR Controller SequencerTable */
   __IM uint32_t RESERVED[224];
        ASAR_CFG_Type CFG;                      /*!< 0x00000400 ASAR Controller Configuration registers */
        ASAR_FILT0_Type FILT0[64];              /*!< 0x00000800 ASAR Digital Filter 0 coefficient and tap registers */
   __IM uint32_t RESERVED1[384];
        ASAR_FILT1_Type FILT1[64];              /*!< 0x00001000 ASAR Digital Filter 1 coefficient and tap registers */
   __IM uint32_t RESERVED2[896];
        ASAR_FIFO_Type FIFO;                    /*!< 0x00002000 ASAR FIFO Configuration registers */
   __IM uint32_t RESERVED3[1984];
        ASAR_AFE_Type AFE;                      /*!< 0x00004000 AFE Configuration */
   __IM uint32_t RESERVED4[448];
        ASAR_TR_TIMER_Type TR_TIMER;            /*!< 0x00004800 Trigger Timer Configuration */
   __IM uint32_t RESERVED5[448];
        ASAR_WAKE_TIMER_Type WAKE_TIMER;        /*!< 0x00005000 Wakeup Timer Configuration */
} ASAR_Type;                                    /*!< Size = 20736 (0x5100) */


/* ASAR_CFG.ENABLE */
#define ASAR_CFG_ENABLE_MODE_SEL_Pos            0UL
#define ASAR_CFG_ENABLE_MODE_SEL_Msk            0x1UL
#define ASAR_CFG_ENABLE_MODE_UNLOCK_Pos         8UL
#define ASAR_CFG_ENABLE_MODE_UNLOCK_Msk         0x100UL
#define ASAR_CFG_ENABLE_ENABLED_Pos             31UL
#define ASAR_CFG_ENABLE_ENABLED_Msk             0x80000000UL
/* ASAR_CFG.CTRL */
#define ASAR_CFG_CTRL_HS_VREF_SEL_Pos           0UL
#define ASAR_CFG_CTRL_HS_VREF_SEL_Msk           0x7UL
#define ASAR_CFG_CTRL_SE_CAL_OFFSET_EN_Pos      4UL
#define ASAR_CFG_CTRL_SE_CAL_OFFSET_EN_Msk      0x10UL
#define ASAR_CFG_CTRL_SE_CAL_LINEARITY_EN_Pos   5UL
#define ASAR_CFG_CTRL_SE_CAL_LINEARITY_EN_Msk   0x20UL
#define ASAR_CFG_CTRL_DIFF_CAL_OFFSET_EN_Pos    6UL
#define ASAR_CFG_CTRL_DIFF_CAL_OFFSET_EN_Msk    0x40UL
#define ASAR_CFG_CTRL_DIFF_CAL_LINEARITY_EN_Pos 7UL
#define ASAR_CFG_CTRL_DIFF_CAL_LINEARITY_EN_Msk 0x80UL
#define ASAR_CFG_CTRL_BUF_DUTY_CYCLE_EN_Pos     8UL
#define ASAR_CFG_CTRL_BUF_DUTY_CYCLE_EN_Msk     0x100UL
#define ASAR_CFG_CTRL_DIFF_SAMP_MODE_Pos        9UL
#define ASAR_CFG_CTRL_DIFF_SAMP_MODE_Msk        0x600UL
#define ASAR_CFG_CTRL_ASYNC_DLY_TUNE_EN_Pos     11UL
#define ASAR_CFG_CTRL_ASYNC_DLY_TUNE_EN_Msk     0x800UL
#define ASAR_CFG_CTRL_CHAN_ID_EN_Pos            16UL
#define ASAR_CFG_CTRL_CHAN_ID_EN_Msk            0x10000UL
/* ASAR_CFG.SAMP_CFG */
#define ASAR_CFG_SAMP_CFG_SAMP_EN_Pos           0UL
#define ASAR_CFG_SAMP_CFG_SAMP_EN_Msk           0x3UL
/* ASAR_CFG.FILT_CFG */
#define ASAR_CFG_FILT_CFG_CHANNEL_SEL_Pos       0UL
#define ASAR_CFG_FILT_CFG_CHANNEL_SEL_Msk       0x1FUL
#define ASAR_CFG_FILT_CFG_NUM_TAPS_OR_BIQUADS_Pos 8UL
#define ASAR_CFG_FILT_CFG_NUM_TAPS_OR_BIQUADS_Msk 0x3F00UL
#define ASAR_CFG_FILT_CFG_SHIFT_SEL_Pos         16UL
#define ASAR_CFG_FILT_CFG_SHIFT_SEL_Msk         0xF0000UL
#define ASAR_CFG_FILT_CFG_WAIT_TAP_INIT_Pos     20UL
#define ASAR_CFG_FILT_CFG_WAIT_TAP_INIT_Msk     0x100000UL
#define ASAR_CFG_FILT_CFG_FILT_TYPE_Pos         21UL
#define ASAR_CFG_FILT_CFG_FILT_TYPE_Msk         0x200000UL
#define ASAR_CFG_FILT_CFG_RANGE_SEL_Pos         24UL
#define ASAR_CFG_FILT_CFG_RANGE_SEL_Msk         0xF000000UL
#define ASAR_CFG_FILT_CFG_FIFO_SEL_Pos          28UL
#define ASAR_CFG_FILT_CFG_FIFO_SEL_Msk          0xF0000000UL
/* ASAR_CFG.TR_CFG */
#define ASAR_CFG_TR_CFG_PRIM_TR_SEL_Pos         0UL
#define ASAR_CFG_TR_CFG_PRIM_TR_SEL_Msk         0x7UL
#define ASAR_CFG_TR_CFG_PRIM_INFRA_ENTRY_ADDR_Pos 4UL
#define ASAR_CFG_TR_CFG_PRIM_INFRA_ENTRY_ADDR_Msk 0x1F0UL
#define ASAR_CFG_TR_CFG_SEC_TR_SEL_Pos          12UL
#define ASAR_CFG_TR_CFG_SEC_TR_SEL_Msk          0x7000UL
#define ASAR_CFG_TR_CFG_SEC_INFRA_ENTRY_ADDR_Pos 16UL
#define ASAR_CFG_TR_CFG_SEC_INFRA_ENTRY_ADDR_Msk 0x1F0000UL
#define ASAR_CFG_TR_CFG_SEC_TAILGATING_Pos      24UL
#define ASAR_CFG_TR_CFG_SEC_TAILGATING_Msk      0x1000000UL
/* ASAR_CFG.TR_DELAY */
#define ASAR_CFG_TR_DELAY_TR_DELAY_EN_Pos       0UL
#define ASAR_CFG_TR_DELAY_TR_DELAY_EN_Msk       0x1UL
#define ASAR_CFG_TR_DELAY_TR_HS_DELAY_Pos       8UL
#define ASAR_CFG_TR_DELAY_TR_HS_DELAY_Msk       0xFFF00UL
#define ASAR_CFG_TR_DELAY_TR_LP_DELAY_Pos       20UL
#define ASAR_CFG_TR_DELAY_TR_LP_DELAY_Msk       0xFF00000UL
/* ASAR_CFG.FW_TR */
#define ASAR_CFG_FW_TR_PRIM_TR_Pos              0UL
#define ASAR_CFG_FW_TR_PRIM_TR_Msk              0x1UL
#define ASAR_CFG_FW_TR_SEC_TR_Pos               1UL
#define ASAR_CFG_FW_TR_SEC_TR_Msk               0x2UL
/* ASAR_CFG.SAMPLE_TIME */
#define ASAR_CFG_SAMPLE_TIME_HS_SAMPLE_TIME_Pos 0UL
#define ASAR_CFG_SAMPLE_TIME_HS_SAMPLE_TIME_Msk 0xFFFUL
#define ASAR_CFG_SAMPLE_TIME_LP_SAMPLE_TIME_Pos 16UL
#define ASAR_CFG_SAMPLE_TIME_LP_SAMPLE_TIME_Msk 0xFF0000UL
/* ASAR_CFG.INIT_START_TIME */
#define ASAR_CFG_INIT_START_TIME_HS_INIT_TIME_Pos 0UL
#define ASAR_CFG_INIT_START_TIME_HS_INIT_TIME_Msk 0xFFFUL
#define ASAR_CFG_INIT_START_TIME_LP_INIT_TIME_Pos 16UL
#define ASAR_CFG_INIT_START_TIME_LP_INIT_TIME_Msk 0x3F0000UL
/* ASAR_CFG.CONV_CTRL */
#define ASAR_CFG_CONV_CTRL_HS_EXT_CONV_CNT_Pos  0UL
#define ASAR_CFG_CONV_CTRL_HS_EXT_CONV_CNT_Msk  0x3FUL
#define ASAR_CFG_CONV_CTRL_HS_INT_CONV_CNT_Pos  8UL
#define ASAR_CFG_CONV_CTRL_HS_INT_CONV_CNT_Msk  0x3F00UL
#define ASAR_CFG_CONV_CTRL_LP_EXT_CONV_CNT_Pos  16UL
#define ASAR_CFG_CONV_CTRL_LP_EXT_CONV_CNT_Msk  0x10000UL
#define ASAR_CFG_CONV_CTRL_LP_INT_CONV_CNT_Pos  18UL
#define ASAR_CFG_CONV_CTRL_LP_INT_CONV_CNT_Msk  0x40000UL
#define ASAR_CFG_CONV_CTRL_HS_MUX_UPDATE_CNT_Pos 24UL
#define ASAR_CFG_CONV_CTRL_HS_MUX_UPDATE_CNT_Msk 0x3000000UL
/* ASAR_CFG.SYS_MODE */
#define ASAR_CFG_SYS_MODE_DPSLP_REQ_Pos         0UL
#define ASAR_CFG_SYS_MODE_DPSLP_REQ_Msk         0x1UL
/* ASAR_CFG.SYS_MODE_STATUS */
#define ASAR_CFG_SYS_MODE_STATUS_DPSLP_ACK_Pos  0UL
#define ASAR_CFG_SYS_MODE_STATUS_DPSLP_ACK_Msk  0x1UL
/* ASAR_CFG.MUX_CHAN_CFG */
#define ASAR_CFG_MUX_CHAN_CFG_POS_SEL_Pos       0UL
#define ASAR_CFG_MUX_CHAN_CFG_POS_SEL_Msk       0x3FUL
#define ASAR_CFG_MUX_CHAN_CFG_SIGNED_Pos        6UL
#define ASAR_CFG_MUX_CHAN_CFG_SIGNED_Msk        0x40UL
#define ASAR_CFG_MUX_CHAN_CFG_USE_PUMP_Pos      7UL
#define ASAR_CFG_MUX_CHAN_CFG_USE_PUMP_Msk      0x80UL
#define ASAR_CFG_MUX_CHAN_CFG_COEFF_SEL_Pos     8UL
#define ASAR_CFG_MUX_CHAN_CFG_COEFF_SEL_Msk     0xF00UL
#define ASAR_CFG_MUX_CHAN_CFG_NEG_SEL_Pos       12UL
#define ASAR_CFG_MUX_CHAN_CFG_NEG_SEL_Msk       0x3F000UL
#define ASAR_CFG_MUX_CHAN_CFG_AVG_SHIFT_Pos     19UL
#define ASAR_CFG_MUX_CHAN_CFG_AVG_SHIFT_Msk     0x180000UL
#define ASAR_CFG_MUX_CHAN_CFG_RANGE_SEL_Pos     24UL
#define ASAR_CFG_MUX_CHAN_CFG_RANGE_SEL_Msk     0xF000000UL
#define ASAR_CFG_MUX_CHAN_CFG_FIFO_SEL_Pos      28UL
#define ASAR_CFG_MUX_CHAN_CFG_FIFO_SEL_Msk      0xF0000000UL
/* ASAR_CFG.RANGE_CFG */
#define ASAR_CFG_RANGE_CFG_RANGE_COND_Pos       0UL
#define ASAR_CFG_RANGE_CFG_RANGE_COND_Msk       0x3UL
/* ASAR_CFG.RANGE_LOW */
#define ASAR_CFG_RANGE_LOW_RANGE_LOW_Pos        0UL
#define ASAR_CFG_RANGE_LOW_RANGE_LOW_Msk        0xFFFFFFFFUL
/* ASAR_CFG.RANGE_HIGH */
#define ASAR_CFG_RANGE_HIGH_RANGE_HIGH_Pos      0UL
#define ASAR_CFG_RANGE_HIGH_RANGE_HIGH_Msk      0xFFFFFFFFUL
/* ASAR_CFG.MUX_CHAN_RESULT */
#define ASAR_CFG_MUX_CHAN_RESULT_RESULT_Pos     0UL
#define ASAR_CFG_MUX_CHAN_RESULT_RESULT_Msk     0xFFFFFFFFUL
/* ASAR_CFG.FILT_RESULT */
#define ASAR_CFG_FILT_RESULT_RESULT_Pos         0UL
#define ASAR_CFG_FILT_RESULT_RESULT_Msk         0xFFFFFFFFUL
/* ASAR_CFG.CHAN_RESULT_MASK */
#define ASAR_CFG_CHAN_RESULT_MASK_MUX_CHAN_RESULT_MASK_Pos 0UL
#define ASAR_CFG_CHAN_RESULT_MASK_MUX_CHAN_RESULT_MASK_Msk 0xFFFFUL
/* ASAR_CFG.FILT_RESULT_MASK */
#define ASAR_CFG_FILT_RESULT_MASK_FILT_RESULT_MASK_Pos 0UL
#define ASAR_CFG_FILT_RESULT_MASK_FILT_RESULT_MASK_Msk 0x3UL
/* ASAR_CFG.CHAN_RESULT_UPDATED */
#define ASAR_CFG_CHAN_RESULT_UPDATED_MUX_CHAN_RESULT_UPDATED_Pos 0UL
#define ASAR_CFG_CHAN_RESULT_UPDATED_MUX_CHAN_RESULT_UPDATED_Msk 0xFFFFUL
/* ASAR_CFG.FILT_RESULT_UPDATED */
#define ASAR_CFG_FILT_RESULT_UPDATED_FILT_RESULT_UPDATED_Pos 0UL
#define ASAR_CFG_FILT_RESULT_UPDATED_FILT_RESULT_UPDATED_Msk 0x3UL
/* ASAR_CFG.STATUS */
#define ASAR_CFG_STATUS_READY_Pos               0UL
#define ASAR_CFG_STATUS_READY_Msk               0x1UL
#define ASAR_CFG_STATUS_MODE_Pos                8UL
#define ASAR_CFG_STATUS_MODE_Msk                0x100UL
#define ASAR_CFG_STATUS_BUSY_Pos                31UL
#define ASAR_CFG_STATUS_BUSY_Msk                0x80000000UL
/* ASAR_CFG.RANGE_STATUS */
#define ASAR_CFG_RANGE_STATUS_MUX_CHAN_RANGE_STATUS_Pos 0UL
#define ASAR_CFG_RANGE_STATUS_MUX_CHAN_RANGE_STATUS_Msk 0xFFFFUL
#define ASAR_CFG_RANGE_STATUS_FILT_RANGE_STATUS_Pos 16UL
#define ASAR_CFG_RANGE_STATUS_FILT_RANGE_STATUS_Msk 0x30000UL
/* ASAR_CFG.CHAN_COEFF */
#define ASAR_CFG_CHAN_COEFF_OFFSET_Pos          0UL
#define ASAR_CFG_CHAN_COEFF_OFFSET_Msk          0xFFFUL
#define ASAR_CFG_CHAN_COEFF_GAIN_Pos            16UL
#define ASAR_CFG_CHAN_COEFF_GAIN_Msk            0xFFFF0000UL
/* ASAR_CFG.ASAR_RESULT_INTR */
#define ASAR_CFG_ASAR_RESULT_INTR_ASAR_PRIM_EOS_Pos 0UL
#define ASAR_CFG_ASAR_RESULT_INTR_ASAR_PRIM_EOS_Msk 0x1UL
#define ASAR_CFG_ASAR_RESULT_INTR_ASAR_SEC_EOS_Pos 1UL
#define ASAR_CFG_ASAR_RESULT_INTR_ASAR_SEC_EOS_Msk 0x2UL
#define ASAR_CFG_ASAR_RESULT_INTR_FILT0_DONE_Pos 2UL
#define ASAR_CFG_ASAR_RESULT_INTR_FILT0_DONE_Msk 0x4UL
#define ASAR_CFG_ASAR_RESULT_INTR_FILT1_DONE_Pos 3UL
#define ASAR_CFG_ASAR_RESULT_INTR_FILT1_DONE_Msk 0x8UL
/* ASAR_CFG.ASAR_RESULT_INTR_SET */
#define ASAR_CFG_ASAR_RESULT_INTR_SET_ASAR_PRIM_EOS_Pos 0UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_ASAR_PRIM_EOS_Msk 0x1UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_ASAR_SEC_EOS_Pos 1UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_ASAR_SEC_EOS_Msk 0x2UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_FILT0_DONE_Pos 2UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_FILT0_DONE_Msk 0x4UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_FILT1_DONE_Pos 3UL
#define ASAR_CFG_ASAR_RESULT_INTR_SET_FILT1_DONE_Msk 0x8UL
/* ASAR_CFG.ASAR_RESULT_INTR_MASK */
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_ASAR_PRIM_EOS_Pos 0UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_ASAR_PRIM_EOS_Msk 0x1UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_ASAR_SEC_EOS_Pos 1UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_ASAR_SEC_EOS_Msk 0x2UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_FILT0_DONE_Pos 2UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_FILT0_DONE_Msk 0x4UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_FILT1_DONE_Pos 3UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASK_FILT1_DONE_Msk 0x8UL
/* ASAR_CFG.ASAR_RESULT_INTR_MASKED */
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_ASAR_PRIM_EOS_Pos 0UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_ASAR_PRIM_EOS_Msk 0x1UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_ASAR_SEC_EOS_Pos 1UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_ASAR_SEC_EOS_Msk 0x2UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_FILT0_DONE_Pos 2UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_FILT0_DONE_Msk 0x4UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_FILT1_DONE_Pos 3UL
#define ASAR_CFG_ASAR_RESULT_INTR_MASKED_FILT1_DONE_Msk 0x8UL
/* ASAR_CFG.ASAR_RANGE_INTR */
#define ASAR_CFG_ASAR_RANGE_INTR_ASAR_RANGE_Pos 0UL
#define ASAR_CFG_ASAR_RANGE_INTR_ASAR_RANGE_Msk 0xFFUL
/* ASAR_CFG.ASAR_RANGE_INTR_SET */
#define ASAR_CFG_ASAR_RANGE_INTR_SET_ASAR_RANGE_Pos 0UL
#define ASAR_CFG_ASAR_RANGE_INTR_SET_ASAR_RANGE_Msk 0xFFUL
/* ASAR_CFG.ASAR_RANGE_INTR_MASK */
#define ASAR_CFG_ASAR_RANGE_INTR_MASK_ASAR_RANGE_Pos 0UL
#define ASAR_CFG_ASAR_RANGE_INTR_MASK_ASAR_RANGE_Msk 0xFFUL
/* ASAR_CFG.ASAR_RANGE_INTR_MASKED */
#define ASAR_CFG_ASAR_RANGE_INTR_MASKED_ASAR_RANGE_Pos 0UL
#define ASAR_CFG_ASAR_RANGE_INTR_MASKED_ASAR_RANGE_Msk 0xFFUL
/* ASAR_CFG.ASAR_ERROR_INTR */
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_PRIM_RESULT_OVF_Pos 0UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_PRIM_RESULT_OVF_Msk 0x1UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_SEC_RESULT_OVF_Pos 1UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_SEC_RESULT_OVF_Msk 0x2UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_FILT0_RESULT_OVF_Pos 2UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_FILT0_RESULT_OVF_Msk 0x4UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_FILT1_RESULT_OVF_Pos 3UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_FILT1_RESULT_OVF_Msk 0x8UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_PRIM_TR_COL_Pos 4UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_PRIM_TR_COL_Msk 0x10UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_SEC_TR_COL_Pos 5UL
#define ASAR_CFG_ASAR_ERROR_INTR_ASAR_SEC_TR_COL_Msk 0x20UL
/* ASAR_CFG.ASAR_ERROR_INTR_SET */
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_PRIM_RESULT_OVF_Pos 0UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_PRIM_RESULT_OVF_Msk 0x1UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_SEC_RESULT_OVF_Pos 1UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_SEC_RESULT_OVF_Msk 0x2UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_FILT0_RESULT_OVF_Pos 2UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_FILT0_RESULT_OVF_Msk 0x4UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_FILT1_RESULT_OVF_Pos 3UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_FILT1_RESULT_OVF_Msk 0x8UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_PRIM_TR_COL_Pos 4UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_PRIM_TR_COL_Msk 0x10UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_SEC_TR_COL_Pos 5UL
#define ASAR_CFG_ASAR_ERROR_INTR_SET_ASAR_SEC_TR_COL_Msk 0x20UL
/* ASAR_CFG.ASAR_ERROR_INTR_MASK */
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_PRIM_RESULT_OVF_Pos 0UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_PRIM_RESULT_OVF_Msk 0x1UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_SEC_RESULT_OVF_Pos 1UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_SEC_RESULT_OVF_Msk 0x2UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_FILT0_RESULT_OVF_Pos 2UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_FILT0_RESULT_OVF_Msk 0x4UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_FILT1_RESULT_OVF_Pos 3UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_FILT1_RESULT_OVF_Msk 0x8UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_PRIM_TR_COL_Pos 4UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_PRIM_TR_COL_Msk 0x10UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_SEC_TR_COL_Pos 5UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASK_ASAR_SEC_TR_COL_Msk 0x20UL
/* ASAR_CFG.ASAR_ERROR_INTR_MASKED */
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_PRIM_RESULT_OVF_Pos 0UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_PRIM_RESULT_OVF_Msk 0x1UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_SEC_RESULT_OVF_Pos 1UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_SEC_RESULT_OVF_Msk 0x2UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_FILT0_RESULT_OVF_Pos 2UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_FILT0_RESULT_OVF_Msk 0x4UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_FILT1_RESULT_OVF_Pos 3UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_FILT1_RESULT_OVF_Msk 0x8UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_PRIM_TR_COL_Pos 4UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_PRIM_TR_COL_Msk 0x10UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_SEC_TR_COL_Pos 5UL
#define ASAR_CFG_ASAR_ERROR_INTR_MASKED_ASAR_SEC_TR_COL_Msk 0x20UL
/* ASAR_CFG.TR_OUT_PULSE */
#define ASAR_CFG_TR_OUT_PULSE_TR_SEL_Pos        0UL
#define ASAR_CFG_TR_OUT_PULSE_TR_SEL_Msk        0xFUL
/* ASAR_CFG.TR_OUT_LEVEL */
#define ASAR_CFG_TR_OUT_LEVEL_ASAR_RANGE_LEVEL_EN_Pos 0UL
#define ASAR_CFG_TR_OUT_LEVEL_ASAR_RANGE_LEVEL_EN_Msk 0xFFUL
/* ASAR_CFG.BRIDGE_CTRL */
#define ASAR_CFG_BRIDGE_CTRL_WRITE_BUFF_Pos     0UL
#define ASAR_CFG_BRIDGE_CTRL_WRITE_BUFF_Msk     0x1UL
#define ASAR_CFG_BRIDGE_CTRL_BRIDGE_DOWN_MODE_Pos 1UL
#define ASAR_CFG_BRIDGE_CTRL_BRIDGE_DOWN_MODE_Msk 0x2UL
/* ASAR_CFG.DIV_CTRL */
#define ASAR_CFG_DIV_CTRL_BIAS_EN_Pos           0UL
#define ASAR_CFG_DIV_CTRL_BIAS_EN_Msk           0x1UL
#define ASAR_CFG_DIV_CTRL_POS_DIV_BYPASS_Pos    1UL
#define ASAR_CFG_DIV_CTRL_POS_DIV_BYPASS_Msk    0x2UL
#define ASAR_CFG_DIV_CTRL_NEG_DIV_BYPASS_Pos    2UL
#define ASAR_CFG_DIV_CTRL_NEG_DIV_BYPASS_Msk    0x4UL
/* ASAR_CFG.AROUTE_INIT */
#define ASAR_CFG_AROUTE_INIT_MUX0_INIT_SEL_Pos  0UL
#define ASAR_CFG_AROUTE_INIT_MUX0_INIT_SEL_Msk  0x3FUL
#define ASAR_CFG_AROUTE_INIT_MUX1_INIT_SEL_Pos  8UL
#define ASAR_CFG_AROUTE_INIT_MUX1_INIT_SEL_Msk  0x3F00UL


/* ASAR_FILT0.COEF */
#define ASAR_FILT0_COEF_COEF_Pos                0UL
#define ASAR_FILT0_COEF_COEF_Msk                0xFFFFUL
/* ASAR_FILT0.TAP */
#define ASAR_FILT0_TAP_TAP_Pos                  0UL
#define ASAR_FILT0_TAP_TAP_Msk                  0xFFFFFFFFUL


/* ASAR_FILT1.COEF */
#define ASAR_FILT1_COEF_COEF_Pos                0UL
#define ASAR_FILT1_COEF_COEF_Msk                0xFFFFUL
/* ASAR_FILT1.TAP */
#define ASAR_FILT1_TAP_TAP_Pos                  0UL
#define ASAR_FILT1_TAP_TAP_Msk                  0xFFFFFFFFUL


/* ASAR_FIFO.CFG */
#define ASAR_FIFO_CFG_SEL_Pos                   0UL
#define ASAR_FIFO_CFG_SEL_Msk                   0x3UL
/* ASAR_FIFO.CLR */
#define ASAR_FIFO_CLR_CLR_Pos                   0UL
#define ASAR_FIFO_CLR_CLR_Msk                   0xFFUL
/* ASAR_FIFO.LEVEL */
#define ASAR_FIFO_LEVEL_LEVEL_Pos               0UL
#define ASAR_FIFO_LEVEL_LEVEL_Msk               0x1FFUL
/* ASAR_FIFO.RD_DATA */
#define ASAR_FIFO_RD_DATA_RESULT_Pos            0UL
#define ASAR_FIFO_RD_DATA_RESULT_Msk            0xFFFFFFFFUL
#define ASAR_FIFO_RD_DATA_DATA_Pos              0UL
#define ASAR_FIFO_RD_DATA_DATA_Msk              0xFFFFUL
#define ASAR_FIFO_RD_DATA_CHAN_ID_Pos           16UL
#define ASAR_FIFO_RD_DATA_CHAN_ID_Msk           0x1F0000UL
/* ASAR_FIFO.USED */
#define ASAR_FIFO_USED_USED_Pos                 0UL
#define ASAR_FIFO_USED_USED_Msk                 0x3FFUL
/* ASAR_FIFO.STATUS */
#define ASAR_FIFO_STATUS_RD_PTR_Pos             0UL
#define ASAR_FIFO_STATUS_RD_PTR_Msk             0x1FFUL
#define ASAR_FIFO_STATUS_WR_PTR_Pos             16UL
#define ASAR_FIFO_STATUS_WR_PTR_Msk             0x1FF0000UL
/* ASAR_FIFO.FIFO_INTR */
#define ASAR_FIFO_FIFO_INTR_FIFO_LEVEL_Pos      0UL
#define ASAR_FIFO_FIFO_INTR_FIFO_LEVEL_Msk      0xFFUL
#define ASAR_FIFO_FIFO_INTR_FIFO_OVERFLOW_Pos   8UL
#define ASAR_FIFO_FIFO_INTR_FIFO_OVERFLOW_Msk   0xFF00UL
#define ASAR_FIFO_FIFO_INTR_FIFO_UNDERFLOW_Pos  16UL
#define ASAR_FIFO_FIFO_INTR_FIFO_UNDERFLOW_Msk  0xFF0000UL
/* ASAR_FIFO.FIFO_INTR_SET */
#define ASAR_FIFO_FIFO_INTR_SET_FIFO_LEVEL_SET_Pos 0UL
#define ASAR_FIFO_FIFO_INTR_SET_FIFO_LEVEL_SET_Msk 0xFFUL
#define ASAR_FIFO_FIFO_INTR_SET_FIFO_OVERFLOW_Pos 8UL
#define ASAR_FIFO_FIFO_INTR_SET_FIFO_OVERFLOW_Msk 0xFF00UL
#define ASAR_FIFO_FIFO_INTR_SET_FIFO_UNDERFLOW_Pos 16UL
#define ASAR_FIFO_FIFO_INTR_SET_FIFO_UNDERFLOW_Msk 0xFF0000UL
/* ASAR_FIFO.FIFO_INTR_MASK */
#define ASAR_FIFO_FIFO_INTR_MASK_FIFO_LEVEL_MASK_Pos 0UL
#define ASAR_FIFO_FIFO_INTR_MASK_FIFO_LEVEL_MASK_Msk 0xFFUL
#define ASAR_FIFO_FIFO_INTR_MASK_FIFO_OVERFLOW_Pos 8UL
#define ASAR_FIFO_FIFO_INTR_MASK_FIFO_OVERFLOW_Msk 0xFF00UL
#define ASAR_FIFO_FIFO_INTR_MASK_FIFO_UNDERFLOW_Pos 16UL
#define ASAR_FIFO_FIFO_INTR_MASK_FIFO_UNDERFLOW_Msk 0xFF0000UL
/* ASAR_FIFO.FIFO_INTR_MASKED */
#define ASAR_FIFO_FIFO_INTR_MASKED_FIFO_LEVEL_MASKED_Pos 0UL
#define ASAR_FIFO_FIFO_INTR_MASKED_FIFO_LEVEL_MASKED_Msk 0xFFUL
#define ASAR_FIFO_FIFO_INTR_MASKED_FIFO_OVERFLOW_Pos 8UL
#define ASAR_FIFO_FIFO_INTR_MASKED_FIFO_OVERFLOW_Msk 0xFF00UL
#define ASAR_FIFO_FIFO_INTR_MASKED_FIFO_UNDERFLOW_Pos 16UL
#define ASAR_FIFO_FIFO_INTR_MASKED_FIFO_UNDERFLOW_Msk 0xFF0000UL
/* ASAR_FIFO.TR_OUT_CFG */
#define ASAR_FIFO_TR_OUT_CFG_TR_OUT_EN_Pos      0UL
#define ASAR_FIFO_TR_OUT_CFG_TR_OUT_EN_Msk      0xFFUL


/* ASAR_AFE.INTG_CFG */
#define ASAR_AFE_INTG_CFG_BITS_OSR_Pos          0UL
#define ASAR_AFE_INTG_CFG_BITS_OSR_Msk          0xFUL
#define ASAR_AFE_INTG_CFG_CHOP_EN_Pos           8UL
#define ASAR_AFE_INTG_CFG_CHOP_EN_Msk           0x100UL
#define ASAR_AFE_INTG_CFG_VREF_RANGE_Pos        12UL
#define ASAR_AFE_INTG_CFG_VREF_RANGE_Msk        0x3000UL
/* ASAR_AFE.INTG_DIV */
#define ASAR_AFE_INTG_DIV_HS_DIV_VAL_Pos        0UL
#define ASAR_AFE_INTG_DIV_HS_DIV_VAL_Msk        0xFFUL
#define ASAR_AFE_INTG_DIV_LP_DIV_VAL_Pos        8UL
#define ASAR_AFE_INTG_DIV_LP_DIV_VAL_Msk        0xF00UL
/* ASAR_AFE.INTG_TRIM */
#define ASAR_AFE_INTG_TRIM_HOLD_CYCLES_Pos      0UL
#define ASAR_AFE_INTG_TRIM_HOLD_CYCLES_Msk      0x3UL
#define ASAR_AFE_INTG_TRIM_RESET_CYCLES_Pos     4UL
#define ASAR_AFE_INTG_TRIM_RESET_CYCLES_Msk     0x10UL
/* ASAR_AFE.OA_CHOP_EN */
#define ASAR_AFE_OA_CHOP_EN_OA_CHOP_EN_Pos      0UL
#define ASAR_AFE_OA_CHOP_EN_OA_CHOP_EN_Msk      0x1UL
/* ASAR_AFE.OA_PUMP_EN */
#define ASAR_AFE_OA_PUMP_EN_PUMP_EN_Pos         0UL
#define ASAR_AFE_OA_PUMP_EN_PUMP_EN_Msk         0x1UL
#define ASAR_AFE_OA_PUMP_EN_PUMP_SYNC_Pos       1UL
#define ASAR_AFE_OA_PUMP_EN_PUMP_SYNC_Msk       0x2UL
/* ASAR_AFE.OA_PUMP_DIV */
#define ASAR_AFE_OA_PUMP_DIV_HS_PUMP_DIV_Pos    16UL
#define ASAR_AFE_OA_PUMP_DIV_HS_PUMP_DIV_Msk    0xFF0000UL
#define ASAR_AFE_OA_PUMP_DIV_LP_PUMP_DIV_Pos    24UL
#define ASAR_AFE_OA_PUMP_DIV_LP_PUMP_DIV_Msk    0x3000000UL


/* ASAR_TR_TIMER.CTRL */
#define ASAR_TR_TIMER_CTRL_ENABLED_Pos          31UL
#define ASAR_TR_TIMER_CTRL_ENABLED_Msk          0x80000000UL
/* ASAR_TR_TIMER.PERIOD */
#define ASAR_TR_TIMER_PERIOD_HS_PER_VAL_Pos     0UL
#define ASAR_TR_TIMER_PERIOD_HS_PER_VAL_Msk     0xFFFFUL
#define ASAR_TR_TIMER_PERIOD_LP_PER_VAL_Pos     16UL
#define ASAR_TR_TIMER_PERIOD_LP_PER_VAL_Msk     0xFFFF0000UL


/* ASAR_WAKE_TIMER.CTRL */
#define ASAR_WAKE_TIMER_CTRL_ENABLED_Pos        31UL
#define ASAR_WAKE_TIMER_CTRL_ENABLED_Msk        0x80000000UL
/* ASAR_WAKE_TIMER.CFG */
#define ASAR_WAKE_TIMER_CFG_CLOCK_SEL_Pos       0UL
#define ASAR_WAKE_TIMER_CFG_CLOCK_SEL_Msk       0x3UL
/* ASAR_WAKE_TIMER.PERIOD */
#define ASAR_WAKE_TIMER_PERIOD_PER_VAL_Pos      0UL
#define ASAR_WAKE_TIMER_PERIOD_PER_VAL_Msk      0xFFFFUL
/* ASAR_WAKE_TIMER.PWR_CTRL */
#define ASAR_WAKE_TIMER_PWR_CTRL_PP_XTRA_CYCLES_Pos 0UL
#define ASAR_WAKE_TIMER_PWR_CTRL_PP_XTRA_CYCLES_Msk 0xFUL
#define ASAR_WAKE_TIMER_PWR_CTRL_SRSS_PWR_UP_INIT_PERIOD_Pos 8UL
#define ASAR_WAKE_TIMER_PWR_CTRL_SRSS_PWR_UP_INIT_PERIOD_Msk 0xFF00UL
#define ASAR_WAKE_TIMER_PWR_CTRL_SRSS_PWR_CYCLE_EN_Pos 29UL
#define ASAR_WAKE_TIMER_PWR_CTRL_SRSS_PWR_CYCLE_EN_Msk 0x20000000UL
#define ASAR_WAKE_TIMER_PWR_CTRL_QACTIVE_RESET_Pos 30UL
#define ASAR_WAKE_TIMER_PWR_CTRL_QACTIVE_RESET_Msk 0x40000000UL


/* ASAR.SEQ_DATA */
#define ASAR_SEQ_DATA_RESERVED_0_Pos            0UL
#define ASAR_SEQ_DATA_RESERVED_0_Msk            0xFFUL
#define ASAR_SEQ_DATA_MUX01_CHAN_EN_Pos         8UL
#define ASAR_SEQ_DATA_MUX01_CHAN_EN_Msk         0x700UL
#define ASAR_SEQ_DATA_RESERVED_2_Pos            11UL
#define ASAR_SEQ_DATA_RESERVED_2_Msk            0x800UL
#define ASAR_SEQ_DATA_MUX0_CHAN_SEL_Pos         12UL
#define ASAR_SEQ_DATA_MUX0_CHAN_SEL_Msk         0xF000UL
#define ASAR_SEQ_DATA_MUX1_CHAN_SEL_Pos         16UL
#define ASAR_SEQ_DATA_MUX1_CHAN_SEL_Msk         0xF0000UL
#define ASAR_SEQ_DATA_SAMP_TIME_SEL_Pos         20UL
#define ASAR_SEQ_DATA_SAMP_TIME_SEL_Msk         0x700000UL
#define ASAR_SEQ_DATA_RESERVED_3_Pos            23UL
#define ASAR_SEQ_DATA_RESERVED_3_Msk            0x800000UL
#define ASAR_SEQ_DATA_AVG_CNT_Pos               24UL
#define ASAR_SEQ_DATA_AVG_CNT_Msk               0x7000000UL
#define ASAR_SEQ_DATA_AVG_EN_Pos                27UL
#define ASAR_SEQ_DATA_AVG_EN_Msk                0x8000000UL
#define ASAR_SEQ_DATA_RESERVED_4_Pos            28UL
#define ASAR_SEQ_DATA_RESERVED_4_Msk            0x30000000UL
#define ASAR_SEQ_DATA_NEXT_ACTION_Pos           30UL
#define ASAR_SEQ_DATA_NEXT_ACTION_Msk           0xC0000000UL


#endif /* _CYIP_ASAR_V2_H_ */


/* [] END OF FILE */
