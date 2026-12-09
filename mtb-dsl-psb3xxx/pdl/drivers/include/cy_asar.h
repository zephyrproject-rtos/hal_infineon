/***************************************************************************//**
* \file cy_asar.h
* \version 1.0
*
* Provides the public API declarations for the MXS22 ASAR ADC driver.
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

/**
* \addtogroup group_asar
* \{
* The ASAR driver provides an API to configure the MXS22 Asynchronous
* Successive Approximation Register (ASAR) ADC.
*
* The ASAR ADC is a 12-bit asynchronous SAR converter capable of up to
* 5 MS/s operation. It features:
* - Up to 16 muxed virtual channels
* - Up to 32-entry sequencer state table for flexible scan configurations
* - Primary and secondary triggers with tailgating support
* - Accumulate-and-dump averaging
* - Two configurable FIR/IIR digital filters (up to 64 taps)
* - Configurable FIFO with up to 8 partitions
* - Up to 8 range detectors
* - Pre-ADC voltage dividers for 3.3V I/O
* - Active and Deep Sleep operation modes
* - Offset and linearity calibration
* - Gain and offset correction per channel
* - Wake timer for duty-cycled low-power operation
*
* Depending on the device, the actual number of channels, sequencer
* entries, range detectors, etc. can vary.
*
* \section group_asar_configuration Configuration Considerations
* Typical usage:
* - Configure virtual channels using \ref Cy_ASAR_Channel_SetConfig
* - Configure static settings (reference, sample times, calibration)
*   using \ref Cy_ASAR_Init
* - Program the sequencer state table using \ref Cy_ASAR_SetSequencerEntry
* - Configure triggers using \ref Cy_ASAR_SetTriggerConfig
* - Enable the ASAR and wait for ready using \ref Cy_ASAR_Enable and
*   \ref Cy_ASAR_IsReady
* - Start conversions via software trigger (\ref Cy_ASAR_SoftwareTrigger)
*   or hardware trigger
* - Read results from channel result registers or FIFO
*
* \note Always disable the ASAR (ENABLE.ENABLED=0) before changing the
* operating mode (HS/LP). Re-enable after configuration.
*
* \note Calibration is only expected to run in HS mode where the
* calibration clock is between 80 MHz and 100 MHz, or up to 200 MHz
* (single-ended)/180 MHz (differential) if \c runWithFastClkEn is set.
*
* Calibration data for the ASAR ADC Core can be obtained two ways.
*  -# Run the built-in HW calibration search (SE/DIFF_CAL_*_EN bits in
*     \ref cy_stc_asar_config_t). Takes up to ~1 ms.
*  -# Load factory-calibrated values from RRAM via
*     \ref Cy_ASAR_SARADC_LoadFactoryTrims.
*
* \ref Cy_ASAR_Init loads the factory trims from RRAM. If calibration
* is enabled, \c saradcCalCtrlConfig / \c saradcConvCtrlConfig are applied,
* the HW calibration search (on ASAR enable) re-calibrates and overwrites
* the factory trims with the values it finds.
*
* Divider channel coefficients (gain and offset trims) are loaded per
* channel using \ref Cy_ASAR_Channel_LoadDivCoeffFromRram.
*
* \section group_asar_changelog Changelog
* <table class="doxtable">
*   <tr><th>Version</th><th>Changes</th><th>Reason for Change</th></tr>
*   <tr>
*     <td>1.0</td>
*     <td>Initial version</td>
*     <td></td>
*   </tr>
* </table>
*
* \defgroup group_asar_macros Macros
* \{
*   \defgroup group_asar_macros_interrupt        Result Interrupt Masks
*   \defgroup group_asar_macros_range_interrupt   Range Interrupt Masks
*   \defgroup group_asar_macros_error_interrupt   Error Interrupt Masks
*   \defgroup group_asar_macros_fifo_interrupt    FIFO Interrupt Masks
* \}
* \defgroup group_asar_functions Functions
* \defgroup group_asar_data_structures Data Structures
* \defgroup group_asar_enums Enumerated Types
*/

#if !defined(CY_ASAR_H)
#define CY_ASAR_H

#include "cy_device.h"

#if (defined(CY_IP_MXS22ASAR) || defined(CY_IP_MXS22ASAR_INSTANCES)) || defined(CY_DOXYGEN)

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "cy_syslib.h"
#include "cy_syspm.h"

#if defined(__cplusplus)
extern "C" {
#endif

/*******************************************************************************
*                           Macro Definitions
*******************************************************************************/

/**
* \addtogroup group_asar_macros
* \{
*/

/** Driver major version */
#define CY_ASAR_DRV_VERSION_MAJOR   1

/** Driver minor version */
#define CY_ASAR_DRV_VERSION_MINOR   0

/** ASAR driver ID */
#define CY_ASAR_ID                  CY_PDL_DRV_ID(0x9AUL)

/** Maximum number of muxed virtual channels */
#define CY_ASAR_MAX_MUX_CHANNELS    (ASAR_ASAR_MUX_CHAN_NR)

/** Maximum number of sequencer state table entries */
#define CY_ASAR_MAX_SEQ_ENTRIES     (ASAR_ASAR_SEQ_ENTRY_NR)

/** Maximum number of range detectors */
#define CY_ASAR_MAX_RANGE_STRUCTS   (ASAR_ASAR_RANGE_NR)

/** Maximum number of FIFO partitions */
#define CY_ASAR_MAX_FIFO_PARTS      (ASAR_ASAR_FIFO_DIV)

#if (ASAR_FILT_PRESENT == 1U)
/** Maximum number of digital filters (ASAR_FILT_PRESENT=1 devices only) */
#define CY_ASAR_MAX_FILTERS         (ASAR_ASAR_FILT_NR)

/** Maximum number of filter taps (FIR) (ASAR_FILT_PRESENT=1 devices only) */
#define CY_ASAR_MAX_FILTER_TAPS     (ASAR_ASAR_FILT_MAX_TAP_NR)
#endif /* (ASAR_FILT_PRESENT == 1U) */

/** Maximum number of gain/offset correction coefficients */
#define CY_ASAR_MAX_COEFFICIENTS    (ASAR_ASAR_CHAN_COEFF_NR)

/** COEFF_SEL value indicating channel correction is disabled (no CHAN_COEFF slot assigned) */
#define CY_ASAR_COEFF_SEL_DISABLED  (0U)

/** Maximum number of sample time configurations */
#define CY_ASAR_MAX_SAMPLE_TIMES    (3UL)

/** Maximum number of divider pairs */
#define CY_ASAR_MAX_DIVIDERS        (ASAR_ASAR_DIV_PAIR_NR)

/** Maximum number of trigger output pulse channels */
#define CY_ASAR_MAX_TR_OUT_PULSE    (4UL)

/** Maximum number of trigger output level channels */
#define CY_ASAR_MAX_TR_OUT_LEVEL    (4UL)

/** ADC full-scale count for the 12-bit SAR conversion result (2^12) */
#define CY_ASAR_ADC_FULL_SCALE_COUNTS (4096UL)

/** Unit conversion factor: microvolts per millivolt */
#define CY_ASAR_UVOLTS_PER_MVOLT      (1000L)

/** \} group_asar_macros */

/**
* \addtogroup group_asar_macros_interrupt
* \{
*/
/** Primary end-of-scan interrupt */
#define CY_ASAR_INTR_RESULT_PRIM_EOS    (ASAR_CFG_ASAR_RESULT_INTR_ASAR_PRIM_EOS_Msk)
/** Secondary end-of-scan interrupt */
#define CY_ASAR_INTR_RESULT_SEC_EOS     (ASAR_CFG_ASAR_RESULT_INTR_ASAR_SEC_EOS_Msk)
/** Filter 0 done interrupt */
#if (ASAR_FILT_PRESENT == 1U)
#define CY_ASAR_INTR_RESULT_FILT0_DONE  (ASAR_CFG_ASAR_RESULT_INTR_FILT0_DONE_Msk)
/** Filter 1 done interrupt */
#define CY_ASAR_INTR_RESULT_FILT1_DONE  (ASAR_CFG_ASAR_RESULT_INTR_FILT1_DONE_Msk)
#endif /* (ASAR_FILT_PRESENT == 1U) */
/** \} group_asar_macros_interrupt */

/**
* \addtogroup group_asar_macros_range_interrupt
* \{
*/
/** Range interrupt mask (bits 0-7, one per range detector) */
#define CY_ASAR_INTR_RANGE_ALL         (ASAR_CFG_ASAR_RANGE_INTR_ASAR_RANGE_Msk)
/** \} group_asar_macros_range_interrupt */

/**
* \addtogroup group_asar_macros_error_interrupt
* \{
*/
/** Primary result overflow */
#define CY_ASAR_INTR_ERR_PRIM_RESULT_OVF  (ASAR_CFG_ASAR_ERROR_INTR_ASAR_PRIM_RESULT_OVF_Msk)
/** Secondary result overflow */
#define CY_ASAR_INTR_ERR_SEC_RESULT_OVF   (ASAR_CFG_ASAR_ERROR_INTR_ASAR_SEC_RESULT_OVF_Msk)
/** Filter 0 result overflow */
#if (ASAR_FILT_PRESENT == 1U)
#define CY_ASAR_INTR_ERR_FILT0_RESULT_OVF (ASAR_CFG_ASAR_ERROR_INTR_ASAR_FILT0_RESULT_OVF_Msk)
/** Filter 1 result overflow */
#define CY_ASAR_INTR_ERR_FILT1_RESULT_OVF (ASAR_CFG_ASAR_ERROR_INTR_ASAR_FILT1_RESULT_OVF_Msk)
#endif /* (ASAR_FILT_PRESENT == 1U) */
/** Primary trigger collision */
#define CY_ASAR_INTR_ERR_PRIM_TR_COL      (ASAR_CFG_ASAR_ERROR_INTR_ASAR_PRIM_TR_COL_Msk)
/** Secondary trigger collision */
#define CY_ASAR_INTR_ERR_SEC_TR_COL        (ASAR_CFG_ASAR_ERROR_INTR_ASAR_SEC_TR_COL_Msk)
/** \} group_asar_macros_error_interrupt */

/**
* \addtogroup group_asar_macros_fifo_interrupt
* \{
*/
/** FIFO level interrupt (bits 0-7, one per sub-FIFO) */
#define CY_ASAR_INTR_FIFO_LEVEL_ALL       (ASAR_FIFO_FIFO_INTR_FIFO_LEVEL_Msk)
/** FIFO overflow interrupt (bits 8-15, one per sub-FIFO) */
#define CY_ASAR_INTR_FIFO_OVERFLOW_ALL     (ASAR_FIFO_FIFO_INTR_FIFO_OVERFLOW_Msk)
/** FIFO underflow interrupt (bits 16-23, one per sub-FIFO) */
#define CY_ASAR_INTR_FIFO_UNDERFLOW_ALL    (ASAR_FIFO_FIFO_INTR_FIFO_UNDERFLOW_Msk)
/** \} group_asar_macros_fifo_interrupt */


/*******************************************************************************
*                           Enumerated Types
*******************************************************************************/

/**
* \addtogroup group_asar_enums
* \{
*/

/** ASAR driver return status */
typedef enum
{
    CY_ASAR_SUCCESS   = 0x00U,                                     /**< Operation completed successfully */
    CY_ASAR_BAD_PARAM = CY_ASAR_ID | CY_PDL_STATUS_ERROR | 0x01U, /**< Invalid parameter */
} cy_en_asar_status_t;

/** HS reference voltage selection (CTRL.HS_VREF_SEL) */
typedef enum
{
    CY_ASAR_VREF_VDDA       = 0U,  /**< VDDA reference */
    CY_ASAR_VREF_EXTERNAL   = 1U,  /**< External reference */
    CY_ASAR_VREF_VBGR       = 2U,  /**< Bandgap reference from SRSS */
    CY_ASAR_VREF_VDDA_BY2   = 3U,  /**< VDDA/2 reference */
} cy_en_asar_vref_sel_t;

/** Differential sampling mode (CTRL.DIFF_SAMP_MODE) */
typedef enum
{
    CY_ASAR_DIFF_SAMP_MODE_0 = 0U, /**< Differential sampling mode 0 */
    CY_ASAR_DIFF_SAMP_MODE_1 = 1U, /**< Differential sampling mode 1 */
    CY_ASAR_DIFF_SAMP_MODE_2 = 2U, /**< Differential sampling mode 2 */
} cy_en_asar_diff_samp_mode_t;

/** Mux channel enable mode in sequencer (SEQ_DATA.MUX01_CHAN_EN) */
typedef enum
{
    CY_ASAR_MUX_DISABLED              = 0U, /**< Muxed channel samplers disabled */
    CY_ASAR_MUX0_SINGLE_ENDED         = 1U, /**< Only MUX0 sampler, single-ended */
    CY_ASAR_MUX1_SINGLE_ENDED         = 2U, /**< Only MUX1 sampler, single-ended */
    CY_ASAR_MUX0_AND_MUX1_SINGLE_ENDED = 3U, /**< Both samplers, single-ended */
    CY_ASAR_MUX0_AND_MUX1_DIFF        = 4U, /**< Both samplers, differential (MUX0=POS, MUX1=NEG) */
#if (ASAR_AFE_PRESENT == 1U)
    CY_ASAR_MUX0_INTG0                = 5U, /**< Integrator 0 extended resolution (AFE_PRESENT=1 devices only) */
    CY_ASAR_MUX0_INTG1                = 6U, /**< Integrator 1 extended resolution (AFE_PRESENT=1 devices only) */
#endif /* (ASAR_AFE_PRESENT == 1U) */
} cy_en_asar_mux_chan_en_t;

/** Sample time selection in sequencer (SEQ_DATA.SAMP_TIME_SEL) */
typedef enum
{
    CY_ASAR_SAMPLE_TIME_DISABLED = 0U, /**< No sample time (immediate conversion) */
    CY_ASAR_SAMPLE_TIME_0       = 1U, /**< Use SAMPLE_TIME[0] */
    CY_ASAR_SAMPLE_TIME_1       = 2U, /**< Use SAMPLE_TIME[1] */
    CY_ASAR_SAMPLE_TIME_2       = 3U, /**< Use SAMPLE_TIME[2] */
    CY_ASAR_SAMPLE_TIME_INTERNAL = 4U, /**< Internal sampling mode (50ns self-timed) */
} cy_en_asar_sample_time_sel_t;

/** Sequencer next action (SEQ_DATA.NEXT_ACTION) */
typedef enum
{
    CY_ASAR_NEXT_ACTION_STOP           = 0U, /**< Scan complete: assert DONE + EOS, go to idle */
    CY_ASAR_NEXT_ACTION_GO_TO_ENTRY    = 1U, /**< Continuous: assert EOS, jump back to entry address */
    CY_ASAR_NEXT_ACTION_GO_TO_NEXT     = 2U, /**< Proceed to next state in the scan */
} cy_en_asar_next_action_t;

/** Trigger source selection (TR_CFG.PRIM_TR_SEL / SEC_TR_SEL) */
typedef enum
{
    CY_ASAR_TRIGGER_FW         = 0U, /**< Firmware trigger */
    CY_ASAR_TRIGGER_HW_TR0     = 1U, /**< Hardware trigger input 0 */
    CY_ASAR_TRIGGER_HW_TR1     = 2U, /**< Hardware trigger input 1 */
    CY_ASAR_TRIGGER_HW_TR2     = 3U, /**< Hardware trigger input 2 */
    CY_ASAR_TRIGGER_HW_TR3     = 4U, /**< Hardware trigger input 3 */
    CY_ASAR_TRIGGER_TIMER      = 5U, /**< Internal timer trigger */
#if (ASAR_AC_PRESENT == 0U)
    CY_ASAR_TRIGGER_WAKE_TIMER = 6U, /**< Wake timer (primary only, AC_PRESENT=0) */
#else
    CY_ASAR_TRIGGER_AC_SEC     = 6U, /**< Autonomous controller (secondary only, AC_PRESENT=1) */
    CY_ASAR_TRIGGER_AC_PRIM    = 7U, /**< Autonomous controller (primary only, AC_PRESENT=1) */
#endif
} cy_en_asar_trigger_sel_t;

/** Range detection condition (RANGE_CFG.RANGE_COND) */
typedef enum
{
    CY_ASAR_RANGE_COND_BELOW    = 0U, /**< Result < Low */
    CY_ASAR_RANGE_COND_INSIDE   = 1U, /**< Low <= Result < High */
    CY_ASAR_RANGE_COND_ABOVE    = 2U, /**< High <= Result */
    CY_ASAR_RANGE_COND_OUTSIDE  = 3U, /**< Result < Low || High <= Result */
} cy_en_asar_range_cond_t;

/** Averaging shift mode (MUX_CHAN_CFG.AVG_SHIFT) */
typedef enum
{
    CY_ASAR_AVG_SHIFT_DEFAULT  = 0U, /**< Default shift to fit result width */
    CY_ASAR_AVG_SHIFT_12       = 1U, /**< Right-shift accumulated result to 12 bits */
    CY_ASAR_AVG_SHIFT_16       = 2U, /**< Right-shift accumulated result to 16 bits (32-bit result only) */
} cy_en_asar_avg_shift_t;

/** Filter type (FILT_CFG.FILT_TYPE) */
#if (ASAR_FILT_PRESENT == 1U)
typedef enum
{
    CY_ASAR_FILT_TYPE_FIR = 0U, /**< Finite Impulse Response filter */
    CY_ASAR_FILT_TYPE_IIR = 1U, /**< Infinite Impulse Response filter */
} cy_en_asar_filt_type_t;
#endif /* (ASAR_FILT_PRESENT == 1U) */

/** FIFO partition configuration (FIFO.CFG.SEL) */
typedef enum
{
    CY_ASAR_FIFO_CFG_1_FIFO  = 0U, /**< 1 FIFO (full depth) */
    CY_ASAR_FIFO_CFG_2_FIFO  = 1U, /**< 2 sub-FIFOs */
    CY_ASAR_FIFO_CFG_4_FIFO  = 2U, /**< 4 sub-FIFOs */
#if (ASAR_ASAR_FIFO_DIV == 8U)
    CY_ASAR_FIFO_CFG_8_FIFO  = 3U, /**< 8 sub-FIFOs (ASAR_FIFO_DIV=8 devices only) */
#endif /* (ASAR_ASAR_FIFO_DIV == 8U) */
} cy_en_asar_fifo_cfg_t;

/** Wake timer clock source (WAKE_TIMER.CFG.CLOCK_SEL) */
typedef enum
{
    CY_ASAR_WAKE_TIMER_CLK_LF = 0U, /**< 32 kHz low-frequency clock */
    CY_ASAR_WAKE_TIMER_CLK_MF = 1U, /**< 4 MHz medium-frequency clock */
} cy_en_asar_wake_timer_clk_t;

/** Sampler enable (SAMP_CFG.SAMP_EN) */
typedef enum
{
    CY_ASAR_SAMP_DISABLED = 0U, /**< Sampler disabled */
    CY_ASAR_SAMP_0_EN     = 1U, /**< Sampler 0 enabled */
    CY_ASAR_SAMP_1_EN     = 2U, /**< Sampler 1 enabled */
    CY_ASAR_SAMP_BOTH_EN  = 3U, /**< Both samplers enabled */
} cy_en_asar_samp_en_t;

/** \} group_asar_enums */


/*******************************************************************************
*                           Data Structures
*******************************************************************************/

/**
* \addtogroup group_asar_data_structures
* \{
*/

/** Configuration of a muxed virtual channel (MUX_CHAN_CFG register) */
typedef struct
{
    uint8_t   posSel;       /**< Positive input selection (0-31: ANAIO, 32-39: DIV_ANAIO).
                                 See POS_SEL field. */
    bool      isSigned;     /**< true = signed result, false = unsigned */
    bool      usePump;      /**< true = synchronize sampling to AFE pump transients */
    uint8_t   coeffSel;     /**< Gain/offset correction coefficient selection (0=disabled, 1-8=COEFF 0-7) */
    uint8_t   negSel;       /**< Negative input selection for differential mode */
    cy_en_asar_avg_shift_t  avgShift;   /**< Averaging shift mode */
    uint8_t   rangeSel;     /**< Range detector selection (0=disabled, 1-8=RANGE 0-7) */
    uint8_t   fifoSel;      /**< FIFO selection (0=disabled, 1-8=FIFO 0-7) */
} cy_stc_asar_channel_config_t;

/** Configuration of a sequencer state table entry (SEQ_DATA register) */
typedef struct
{
    cy_en_asar_mux_chan_en_t     muxChanEn;      /**< MUX channel enable mode */
    uint8_t                      mux0ChanSel;    /**< MUX0 virtual channel selection (0-15) */
    uint8_t                      mux1ChanSel;    /**< MUX1 virtual channel selection (0-15) */
    cy_en_asar_sample_time_sel_t sampleTimeSel;  /**< Sample time selection */
    uint8_t                      avgCnt;         /**< Averaging count encoded: accumulations = 2^(avgCnt+1).
                                                      Valid range: 0-7 */
    bool                         avgEn;          /**< Enable averaging for this state */
    cy_en_asar_next_action_t     nextAction;     /**< Action after completing this state */
} cy_stc_asar_seq_entry_t;

/** Trigger configuration (TR_CFG register) */
typedef struct
{
    cy_en_asar_trigger_sel_t  primTrSel;       /**< Primary trigger source */
    uint8_t                   primEntryAddr;   /**< Primary trigger entry address in state table (0-31) */
    cy_en_asar_trigger_sel_t  secTrSel;        /**< Secondary trigger source */
    uint8_t                   secEntryAddr;    /**< Secondary trigger entry address in state table (0-31) */
    bool                      secTailgating;   /**< Enable secondary trigger tailgating */
} cy_stc_asar_trigger_config_t;

/** Trigger delay configuration (TR_DELAY register) */
typedef struct
{
    bool      enabled;      /**< Enable trigger delay */
    uint16_t  hsDelay;      /**< HS mode delay value (12-bit) */
    uint8_t   lpDelay;      /**< LP mode delay value (8-bit) */
} cy_stc_asar_trigger_delay_t;

/** Range detector configuration (RANGE_CFG + RANGE_LOW + RANGE_HIGH) */
typedef struct
{
    cy_en_asar_range_cond_t  condition;   /**< Range detection condition */
    uint32_t                 lowValue;    /**< Low threshold */
    uint32_t                 highValue;   /**< High threshold */
} cy_stc_asar_range_config_t;

/** Digital filter configuration (FILT_CFG register) (ASAR_FILT_PRESENT=1 devices only) */
#if (ASAR_FILT_PRESENT == 1U)
typedef struct
{
    uint8_t                  channelSel;     /**< Input channel selection (0=disabled, 1-16=MUX channel 0-15) */
    uint8_t                  numTaps;        /**< Number of taps (FIR: 0-63) or biquads (IIR: 0-20) */
    uint8_t                  shiftSel;       /**< Right-shift amount for output (0-15) */
    bool                     waitTapInit;    /**< Wait for all taps to be filled before producing output */
    cy_en_asar_filt_type_t   filtType;       /**< Filter type: FIR or IIR */
    uint8_t                  rangeSel;       /**< Range detector selection (0=disabled, 1-8) */
    uint8_t                  fifoSel;        /**< FIFO selection (0=disabled, 1-8) */
} cy_stc_asar_filter_config_t;
#endif /* (ASAR_FILT_PRESENT == 1U) */

/** Divider configuration (DIV_CTRL register) */
typedef struct
{
    bool      biasEn;         /**< Enable divider bias */
    bool      posDivBypass;   /**< Bypass positive divider */
    bool      negDivBypass;   /**< Bypass negative divider */
} cy_stc_asar_divider_config_t;

/** Wake timer configuration */
typedef struct
{
    cy_en_asar_wake_timer_clk_t  clockSel;           /**< Clock source selection */
    uint16_t                     period;             /**< Wake timer period (16-bit) */
    uint8_t                      ppXtraCycles;       /**< Post-processing extra cycles */
    uint8_t                      pwrUpInitPeriod;    /**< Power-up initialization period */
    bool                         srssPwrCycleEn;     /**< Enable SRSS power cycling */
} cy_stc_asar_wake_timer_config_t;

/** Channel gain/offset correction coefficient */
typedef struct
{
    uint16_t  offset;   /**< 12-bit signed offset correction */
    uint16_t  gain;     /**< 16-bit unsigned fixed-point gain (1.15 format) */
} cy_stc_asar_chan_coeff_t;

/** FIFO buffer entry returned by Cy_ASAR_Fifo_ReadBuffer / Cy_ASAR_Fifo_ReadAll */
typedef struct
{
    uint8_t   channelId;   /**< Channel ID (upper 5 bits of FIFO data). Invalid if channel ID not enabled. */
    int16_t   dataWord;    /**< 16-bit SAR/FIR result (lower 16 bits of FIFO data) */
} cy_stc_asar_fifo_buffer_t;

/** FIFO status (read/write pointer positions) */
typedef struct
{
    uint16_t  rdPtr;   /**< Read pointer position */
    uint16_t  wrPtr;   /**< Write pointer position */
} cy_stc_asar_fifo_status_t;

/* SARADC calibration config */
struct cy_stc_asar_saradc_calctrl_cfg;
struct cy_stc_asar_saradc_convctrl_cfg;

/** Top-level ASAR configuration structure */
typedef struct
{
    /* CTRL register fields */
    cy_en_asar_vref_sel_t       hsVrefSel;           /**< HS reference voltage selection */
    bool                        seCalOffsetEn;       /**< Enable single-ended offset calibration on startup */
    bool                        seCalLinearityEn;    /**< Enable single-ended linearity calibration on startup */
    bool                        diffCalOffsetEn;     /**< Enable differential offset calibration on startup */
    bool                        diffCalLinearityEn;  /**< Enable differential linearity calibration on startup */
    bool                        bufDutyCycleEn;      /**< Enable reference buffer duty cycling */
    cy_en_asar_diff_samp_mode_t diffSampMode;        /**< Differential sampling mode */
    bool                        asyncDlyTuneEn;      /**< Enable async delay tuning */
    bool                        chanIdEn;            /**< Enable channel ID in FIFO data */

    /* SAMP_CFG */
    cy_en_asar_samp_en_t        sampEn;              /**< Sampler enable configuration */

    /* SAMPLE_TIME[3] */
    uint16_t  hsSampleTime[CY_ASAR_MAX_SAMPLE_TIMES]; /**< HS sample time values (12-bit each) */
    uint8_t   lpSampleTime[CY_ASAR_MAX_SAMPLE_TIMES]; /**< LP sample time values (8-bit each) */

    /* INIT_START_TIME */
    uint16_t  hsInitTime;     /**< HS initial startup time (12-bit) */
    uint8_t   lpInitTime;     /**< LP initial startup time (6-bit) */

    /* CONV_CTRL */
    uint8_t   hsExtConvCnt;   /**< HS external conversion count (6-bit) */
    uint8_t   hsIntConvCnt;   /**< HS internal conversion count (6-bit) */
    uint8_t   lpExtConvCnt;   /**< LP external conversion count (1-bit) */
    uint8_t   lpIntConvCnt;   /**< LP internal conversion count (1-bit) */
    uint8_t   hsMuxUpdateCnt; /**< HS MUX update count (2-bit) */

    /* Channel result notification masks */
    uint16_t  chanResultMask;  /**< Which channel results generate interrupts (bitmask, 16 channels) */
#if (ASAR_FILT_PRESENT == 1U)
    uint8_t   filtResultMask;  /**< Which filter results generate interrupts (bitmask, 2 filters) (ASAR_FILT_PRESENT=1 devices only) */
#endif /* (ASAR_FILT_PRESENT == 1U) */

    /* Trigger configuration */
    const cy_stc_asar_trigger_config_t  *triggerConfig;  /**< Trigger configuration (NULL to skip) */

    /* Bridge */
    bool      bridgeWriteBuff;    /**< Enable AHB bridge write buffering */
    bool      bridgeDownMode;     /**< Select bridge down mode */

    /* AROUTE default MUX selection */
    uint8_t   mux0InitSel;   /**< MUX0 initial/default selection (6-bit) */
    uint8_t   mux1InitSel;   /**< MUX1 initial/default selection (6-bit) */

    /* SARADC calibration config */
    const struct cy_stc_asar_saradc_calctrl_cfg  *saradcCalCtrlConfig;  /**< Calibration averaging/timing config */
    const struct cy_stc_asar_saradc_convctrl_cfg *saradcConvCtrlConfig; /**< Result/weight-scaling config */

} cy_stc_asar_config_t;

/** \} group_asar_data_structures */


/*******************************************************************************
*                           Function Prototypes
*******************************************************************************/

/**
* \addtogroup group_asar_functions
* \{
*/

/* Core */
cy_en_asar_status_t Cy_ASAR_Init(ASAR_Type *base, const cy_stc_asar_config_t *config);
void Cy_ASAR_DeInit(ASAR_Type *base);

/* Channel */
cy_en_asar_status_t Cy_ASAR_Channel_SetConfig(ASAR_Type *base, uint32_t chanIdx,
                                               const cy_stc_asar_channel_config_t *config);
cy_en_asar_status_t Cy_ASAR_Channel_SetCoefficient(ASAR_Type *base, uint32_t coeffIdx,
                                                    const cy_stc_asar_chan_coeff_t *coeff);
cy_en_asar_status_t Cy_ASAR_Channel_LoadDivCoeff(ASAR_Type *base,
                                                  const cy_stc_asar_seq_entry_t *entry);

/* Sequencer */
cy_en_asar_status_t Cy_ASAR_SetSequencerEntry(ASAR_Type *base, uint32_t entryIdx,
                                               const cy_stc_asar_seq_entry_t *entry);

/* Trigger */
cy_en_asar_status_t Cy_ASAR_SetTriggerConfig(ASAR_Type *base, const cy_stc_asar_trigger_config_t *config);
cy_en_asar_status_t Cy_ASAR_SetTriggerDelay(ASAR_Type *base, const cy_stc_asar_trigger_delay_t *delay);

/* Range */
cy_en_asar_status_t Cy_ASAR_Range_SetConfig(ASAR_Type *base, uint32_t rangeIdx,
                                             const cy_stc_asar_range_config_t *config);

/* Filter (ASAR_FILT_PRESENT=1 devices only) */
#if (ASAR_FILT_PRESENT == 1U)
cy_en_asar_status_t Cy_ASAR_Filter_SetConfig(ASAR_Type *base, uint32_t filtIdx,
                                              const cy_stc_asar_filter_config_t *config);
#endif /* (ASAR_FILT_PRESENT == 1U) */

/* FIFO */
cy_en_asar_status_t Cy_ASAR_Fifo_SetLevel(ASAR_Type *base, uint32_t fifoIdx, uint32_t level);

/* Divider */
cy_en_asar_status_t Cy_ASAR_Divider_SetConfig(ASAR_Type *base, uint32_t divIdx,
                                               const cy_stc_asar_divider_config_t *config);

/* Wake timer */
cy_en_asar_status_t Cy_ASAR_WakeTimer_SetConfig(ASAR_Type *base, const cy_stc_asar_wake_timer_config_t *config);

/* FIFO read (multi-entry) */
void Cy_ASAR_Fifo_ReadAll(const ASAR_Type *base, uint32_t fifoIdx,
                          cy_stc_asar_fifo_buffer_t *fifoBuf, uint32_t *numBuf);

/* Conversion helpers */
int16_t  Cy_ASAR_CountsTo_mVolts(uint32_t chanIdx, uint16_t vRef, int16_t chanCounts);
int32_t  Cy_ASAR_CountsTo_uVolts(uint32_t chanIdx, uint16_t vRef, int16_t chanCounts);

/* Power management */
cy_en_syspm_status_t Cy_ASAR_DeepSleepCallback(cy_stc_syspm_callback_params_t *callbackParams,
                                                cy_en_syspm_callback_mode_t mode);


/*******************************************************************************
*                       Inline Function Implementation
*******************************************************************************/

/*******************************************************************************
* Function Name: Cy_ASAR_Enable
****************************************************************************//**
*
* Enables the ASAR IP block. After enabling, wait for \ref Cy_ASAR_IsReady
* to return true before starting conversions.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Enable(ASAR_Type *base)
{
    ASAR_CFG_ENABLE(base) |= ASAR_CFG_ENABLE_ENABLED_Msk;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Disable
****************************************************************************//**
*
* Disables the ASAR IP block. Always disable before changing operating mode.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Disable(ASAR_Type *base)
{
    ASAR_CFG_ENABLE(base) &= ~ASAR_CFG_ENABLE_ENABLED_Msk;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetMode
****************************************************************************//**
*
* Sets the ASAR operating mode (HS or LP). Must be called while ASAR is
* disabled (ENABLE.ENABLED = 0). Write MODE_UNLOCK=1 before MODE_SEL.
*
* \param base
* Pointer to the ASAR instance.
*
* \param lpMode
* true = Low Power mode, false = High Speed mode
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetMode(ASAR_Type *base, bool lpMode)
{
    uint32_t regVal = ASAR_CFG_ENABLE_MODE_UNLOCK_Msk;
    if (lpMode)
    {
        regVal |= ASAR_CFG_ENABLE_MODE_SEL_Msk;
    }
    ASAR_CFG_ENABLE(base) = regVal;
}

/*******************************************************************************
* Function Name: Cy_ASAR_IsReady
****************************************************************************//**
*
* Returns whether the ASAR is ready for operation (calibration and
* initialization complete).
*
* \param base
* Pointer to the ASAR instance.
*
* \return true if ASAR is ready, false otherwise.
*
*******************************************************************************/
__STATIC_INLINE bool Cy_ASAR_IsReady(const ASAR_Type *base)
{
    return (0UL != (ASAR_CFG_STATUS(base) & ASAR_CFG_STATUS_READY_Msk));
}

/*******************************************************************************
* Function Name: Cy_ASAR_IsBusy
****************************************************************************//**
*
* Returns whether the ASAR is currently performing a conversion.
*
* \param base
* Pointer to the ASAR instance.
*
* \return true if ASAR is busy, false otherwise.
*
*******************************************************************************/
__STATIC_INLINE bool Cy_ASAR_IsBusy(const ASAR_Type *base)
{
    return (0UL != (ASAR_CFG_STATUS(base) & ASAR_CFG_STATUS_BUSY_Msk));
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetMode
****************************************************************************//**
*
* Returns the current operating mode from the STATUS register.
*
* \param base
* Pointer to the ASAR instance.
*
* \return true if in LP mode, false if in HS mode.
*
*******************************************************************************/
__STATIC_INLINE bool Cy_ASAR_GetMode(const ASAR_Type *base)
{
    return (0UL != (ASAR_CFG_STATUS(base) & ASAR_CFG_STATUS_MODE_Msk));
}

/*******************************************************************************
* Function Name: Cy_ASAR_SoftwareTrigger
****************************************************************************//**
*
* Issues a firmware trigger to start a sequencer scan.
*
* \param base
* Pointer to the ASAR instance.
*
* \param primary
* true = issue primary firmware trigger
*
* \param secondary
* true = issue secondary firmware trigger
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SoftwareTrigger(ASAR_Type *base, bool primary, bool secondary)
{
    uint32_t val = 0UL;
    if (primary)
    {
        val |= ASAR_CFG_FW_TR_PRIM_TR_Msk;
    }
    if (secondary)
    {
        val |= ASAR_CFG_FW_TR_SEC_TR_Msk;
    }
    ASAR_CFG_FW_TR(base) = val;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Channel_GetResult
****************************************************************************//**
*
* Reads the conversion result of a muxed virtual channel.
*
* \param base
* Pointer to the ASAR instance.
*
* \param chanIdx
* The channel index (0 to CY_ASAR_MAX_MUX_CHANNELS-1).
*
* \return
* The 32-bit channel result (format depends on signed/unsigned and
* averaging configuration).
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_Channel_GetResult(const ASAR_Type *base, uint32_t chanIdx)
{
    return ASAR_CFG_MUX_CHAN_RESULT(base, chanIdx);
}

/*******************************************************************************
* Function Name: Cy_ASAR_Channel_IsResultUpdated
****************************************************************************//**
*
* Checks if a channel result has been updated since last read.
*
* \param base
* Pointer to the ASAR instance.
*
* \param chanIdx
* The channel index (0 to CY_ASAR_MAX_MUX_CHANNELS-1).
*
* \return true if the channel result has been updated.
*
*******************************************************************************/
__STATIC_INLINE bool Cy_ASAR_Channel_IsResultUpdated(const ASAR_Type *base, uint32_t chanIdx)
{
    return (0UL != (ASAR_CFG_CHAN_RESULT_UPDATED(base) & (1UL << chanIdx)));
}

/*******************************************************************************
* Function Name: Cy_ASAR_Filter_GetResult
****************************************************************************//**
*
* Reads the result of a digital filter.
*
* \param base
* Pointer to the ASAR instance.
*
* \param filtIdx
* The filter index (0 or 1).
*
* \return
* The 32-bit filter result.
*
*******************************************************************************/
#if (ASAR_FILT_PRESENT == 1U)
__STATIC_INLINE uint32_t Cy_ASAR_Filter_GetResult(const ASAR_Type *base, uint32_t filtIdx)
{
    return ASAR_CFG_FILT_RESULT(base, filtIdx);
}
#endif /* (ASAR_FILT_PRESENT == 1U) */

/*******************************************************************************
* Function Name: Cy_ASAR_Filter_SetCoefficient
****************************************************************************//**
*
* Sets a filter coefficient value.
*
* \param base
* Pointer to the ASAR instance.
*
* \param filtIdx
* The filter index (0 or 1).
*
* \param coefIdx
* The coefficient index (0 to CY_ASAR_MAX_FILTER_TAPS-1).
*
* \param value
* The 16-bit coefficient value.
*
*******************************************************************************/
#if (ASAR_FILT_PRESENT == 1U)
__STATIC_INLINE void Cy_ASAR_Filter_SetCoefficient(ASAR_Type *base, uint32_t filtIdx,
                                                    uint32_t coefIdx, uint16_t value)
{
    if (0UL == filtIdx)
    {
        ASAR_FILT0_COEF(base, coefIdx) = (uint32_t)value;
    }
    else
    {
        ASAR_FILT1_COEF(base, coefIdx) = (uint32_t)value;
    }
}
#endif /* (ASAR_FILT_PRESENT == 1U) */

/*******************************************************************************
* Function Name: Cy_ASAR_Filter_SetTap
****************************************************************************//**
*
* Sets a filter tap value.
*
* \param base
* Pointer to the ASAR instance.
*
* \param filtIdx
* The filter index (0 or 1).
*
* \param tapIdx
* The tap index (0 to CY_ASAR_MAX_FILTER_TAPS-1).
*
* \param value
* The 32-bit tap value.
*
*******************************************************************************/
#if (ASAR_FILT_PRESENT == 1U)
__STATIC_INLINE void Cy_ASAR_Filter_SetTap(ASAR_Type *base, uint32_t filtIdx,
                                            uint32_t tapIdx, uint32_t value)
{
    if (0UL == filtIdx)
    {
        ASAR_FILT0_TAP(base, tapIdx) = value;
    }
    else
    {
        ASAR_FILT1_TAP(base, tapIdx) = value;
    }
}
#endif /* (ASAR_FILT_PRESENT == 1U) */

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_SetConfig
****************************************************************************//**
*
* Configures the FIFO partition mode.
*
* \param base
* Pointer to the ASAR instance.
*
* \param cfg
* FIFO partition configuration.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_SetConfig(ASAR_Type *base, cy_en_asar_fifo_cfg_t cfg)
{
    ASAR_FIFO_CFG(base) = (uint32_t)cfg;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_Clear
****************************************************************************//**
*
* Clears one or more FIFO partitions.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoMask
* Bitmask of FIFOs to clear (bit 0 = FIFO 0, etc.).
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_Clear(ASAR_Type *base, uint8_t fifoMask)
{
    ASAR_FIFO_CLR(base) = (uint32_t)fifoMask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_Read
****************************************************************************//**
*
* Reads one entry from a FIFO partition.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoIdx
* The FIFO partition index (0 to CY_ASAR_MAX_FIFO_PARTS-1).
*
* \return
* The 32-bit FIFO data (may include channel ID in upper bits if enabled).
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_Fifo_Read(const ASAR_Type *base, uint32_t fifoIdx)
{
    return ASAR_FIFO_RD_DATA(base, fifoIdx);
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_GetUsed
****************************************************************************//**
*
* Returns the number of entries currently in a FIFO partition.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoIdx
* The FIFO partition index (0 to CY_ASAR_MAX_FIFO_PARTS-1).
*
* \return
* Number of entries in the FIFO partition.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_Fifo_GetUsed(const ASAR_Type *base, uint32_t fifoIdx)
{
    return (ASAR_FIFO_USED(base, fifoIdx) & ASAR_FIFO_USED_USED_Msk);
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetRangeStatus
****************************************************************************//**
*
* Returns the range detection status for all channels and filters.
*
* \param base
* Pointer to the ASAR instance.
*
* \return
* Bits [15:0] = channel range status, bits [17:16] = filter range status.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetRangeStatus(const ASAR_Type *base)
{
    return ASAR_CFG_RANGE_STATUS(base);
}

/* ---- Result Interrupts ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_GetResultInterrupt
****************************************************************************//**
*
* Returns the raw (unmasked) result interrupt status.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Raw result interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetResultInterrupt(const ASAR_Type *base)
{
    return ASAR_CFG_RESULT_INTR(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_ClearResultInterrupt
****************************************************************************//**
*
* Clears the specified result interrupt status bits.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of result interrupt bits to clear.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_ClearResultInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_RESULT_INTR(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetResultInterruptMask
****************************************************************************//**
*
* Sets the result interrupt mask, enabling the specified interrupt sources.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of result interrupt bits to enable.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetResultInterruptMask(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_RESULT_INTR_MASK(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetResultInterruptMask
****************************************************************************//**
*
* Returns the current result interrupt mask.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Result interrupt mask bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetResultInterruptMask(const ASAR_Type *base)
{
    return ASAR_CFG_RESULT_INTR_MASK(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetResultInterruptMasked
****************************************************************************//**
*
* Returns the masked result interrupt status (raw status AND mask).
*
* \param base
* Pointer to the ASAR instance.
*
* \return Masked result interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetResultInterruptMasked(const ASAR_Type *base)
{
    return ASAR_CFG_RESULT_INTR_MASKED(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetResultInterrupt
****************************************************************************//**
*
* Triggers the specified result interrupt(s) in software.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of result interrupt bits to set.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetResultInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_RESULT_INTR_SET(base) = mask;
}

/* ---- Range Interrupts ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_GetRangeInterrupt
****************************************************************************//**
*
* Returns the raw (unmasked) range interrupt status.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Raw range interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetRangeInterrupt(const ASAR_Type *base)
{
    return ASAR_CFG_RANGE_INTR(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_ClearRangeInterrupt
****************************************************************************//**
*
* Clears the specified range interrupt status bits.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of range interrupt bits to clear.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_ClearRangeInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_RANGE_INTR(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetRangeInterruptMask
****************************************************************************//**
*
* Sets the range interrupt mask, enabling the specified interrupt sources.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of range interrupt bits to enable.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetRangeInterruptMask(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_RANGE_INTR_MASK(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetRangeInterruptMask
****************************************************************************//**
*
* Returns the current range interrupt mask.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Range interrupt mask bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetRangeInterruptMask(const ASAR_Type *base)
{
    return ASAR_CFG_RANGE_INTR_MASK(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetRangeInterruptMasked
****************************************************************************//**
*
* Returns the masked range interrupt status (raw status AND mask).
*
* \param base
* Pointer to the ASAR instance.
*
* \return Masked range interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetRangeInterruptMasked(const ASAR_Type *base)
{
    return ASAR_CFG_RANGE_INTR_MASKED(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetRangeInterrupt
****************************************************************************//**
*
* Triggers the specified range interrupt(s) in software.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of range interrupt bits to set.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetRangeInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_RANGE_INTR_SET(base) = mask;
}

/* ---- Error Interrupts ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_GetErrorInterrupt
****************************************************************************//**
*
* Returns the raw (unmasked) error interrupt status.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Raw error interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetErrorInterrupt(const ASAR_Type *base)
{
    return ASAR_CFG_ERROR_INTR(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_ClearErrorInterrupt
****************************************************************************//**
*
* Clears the specified error interrupt status bits.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of error interrupt bits to clear.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_ClearErrorInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_ERROR_INTR(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetErrorInterruptMask
****************************************************************************//**
*
* Sets the error interrupt mask, enabling the specified interrupt sources.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of error interrupt bits to enable.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetErrorInterruptMask(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_ERROR_INTR_MASK(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetErrorInterruptMask
****************************************************************************//**
*
* Returns the current error interrupt mask.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Error interrupt mask bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetErrorInterruptMask(const ASAR_Type *base)
{
    return ASAR_CFG_ERROR_INTR_MASK(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetErrorInterruptMasked
****************************************************************************//**
*
* Returns the masked error interrupt status (raw status AND mask).
*
* \param base
* Pointer to the ASAR instance.
*
* \return Masked error interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_GetErrorInterruptMasked(const ASAR_Type *base)
{
    return ASAR_CFG_ERROR_INTR_MASKED(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetErrorInterrupt
****************************************************************************//**
*
* Triggers the specified error interrupt(s) in software.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of error interrupt bits to set.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetErrorInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_CFG_ERROR_INTR_SET(base) = mask;
}

/* ---- FIFO Interrupts ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_GetInterrupt
****************************************************************************//**
*
* Returns the raw (unmasked) FIFO interrupt status.
*
* \param base
* Pointer to the ASAR instance.
*
* \return Raw FIFO interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_Fifo_GetInterrupt(const ASAR_Type *base)
{
    return ASAR_FIFO_FIFO_INTR(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_ClearInterrupt
****************************************************************************//**
*
* Clears the specified FIFO interrupt status bits.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of FIFO interrupt bits to clear.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_ClearInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_FIFO_FIFO_INTR(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_SetInterruptMask
****************************************************************************//**
*
* Sets the FIFO interrupt mask, enabling the specified interrupt sources.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of FIFO interrupt bits to enable.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_SetInterruptMask(ASAR_Type *base, uint32_t mask)
{
    ASAR_FIFO_FIFO_INTR_MASK(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_GetInterruptMasked
****************************************************************************//**
*
* Returns the masked FIFO interrupt status (raw status AND mask).
*
* \param base
* Pointer to the ASAR instance.
*
* \return Masked FIFO interrupt status bits.
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_ASAR_Fifo_GetInterruptMasked(const ASAR_Type *base)
{
    return ASAR_FIFO_FIFO_INTR_MASKED(base);
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_SetInterrupt
****************************************************************************//**
*
* Triggers the specified FIFO interrupt(s) in software.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Mask of FIFO interrupt bits to set.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_SetInterrupt(ASAR_Type *base, uint32_t mask)
{
    ASAR_FIFO_FIFO_INTR_SET(base) = mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_GetStatus
****************************************************************************//**
*
* Returns the read and write pointer positions for a FIFO partition.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoIdx
* The FIFO partition index (0 to CY_ASAR_MAX_FIFO_PARTS-1).
*
* \return
* FIFO status structure with rdPtr and wrPtr.
*
*******************************************************************************/
__STATIC_INLINE cy_stc_asar_fifo_status_t Cy_ASAR_Fifo_GetStatus(const ASAR_Type *base, uint32_t fifoIdx)
{
    cy_stc_asar_fifo_status_t status;
    uint32_t reg = ASAR_FIFO_STATUS(base, fifoIdx);
    status.rdPtr = (uint16_t)_FLD2VAL(ASAR_FIFO_STATUS_RD_PTR, reg);
    status.wrPtr = (uint16_t)_FLD2VAL(ASAR_FIFO_STATUS_WR_PTR, reg);
    return status;
}

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_ReadBuffer
****************************************************************************//**
*
* Reads one FIFO entry and returns it as a parsed buffer with channel ID
* and data word separated.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoIdx
* The FIFO partition index (0 to CY_ASAR_MAX_FIFO_PARTS-1).
*
* \param fifoBuf
* Pointer to the output buffer structure.
*
* \note
* If channel ID is not enabled in configuration, the channelId field
* is invalid.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_ReadBuffer(const ASAR_Type *base, uint32_t fifoIdx,
                                              cy_stc_asar_fifo_buffer_t *fifoBuf)
{
    uint32_t raw = ASAR_FIFO_RD_DATA(base, fifoIdx);
    fifoBuf->channelId = (uint8_t)_FLD2VAL(ASAR_FIFO_RD_DATA_CHAN_ID, raw);
    fifoBuf->dataWord  = (int16_t)(uint16_t)_FLD2VAL(ASAR_FIFO_RD_DATA_DATA, raw);
}

/*******************************************************************************
* Function Name: Cy_ASAR_Filter_IsUpdated
****************************************************************************//**
*
* Checks whether a filter result has been updated (new result available).
*
* \param base
* Pointer to the ASAR instance.
*
* \param filtIdx
* The filter index (0 or 1).
*
* \return true if the filter result is available, false otherwise.
*
*******************************************************************************/
#if (ASAR_FILT_PRESENT == 1U)
__STATIC_INLINE bool Cy_ASAR_Filter_IsUpdated(const ASAR_Type *base, uint32_t filtIdx)
{
    return (0UL != (ASAR_CFG_FILT_RESULT_UPDATED(base) & (1UL << filtIdx)));
}
#endif /* (ASAR_FILT_PRESENT == 1U) */

/*******************************************************************************
* Function Name: Cy_ASAR_RefBuffDutyCycle
****************************************************************************//**
*
* Enables or disables the ADC reference buffer duty cycling. When enabled,
* the ADC turns off the output buffer of the reference at the end of each
* conversion to save power. Conversion time increases from 200 ns to 250 ns.
*
* \param base
* Pointer to the ASAR instance.
*
* \param enable
* true to enable duty cycling, false to disable.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_RefBuffDutyCycle(ASAR_Type *base, bool enable)
{
    if (enable)
    {
        ASAR_CFG_CTRL(base) |= ASAR_CFG_CTRL_BUF_DUTY_CYCLE_EN_Msk;
    }
    else
    {
        ASAR_CFG_CTRL(base) &= ~ASAR_CFG_CTRL_BUF_DUTY_CYCLE_EN_Msk;
    }
}

/* ---- Trigger Timer ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_TriggerTimer_Enable
****************************************************************************//**
*
* Enables the internal trigger timer used to periodically trigger conversions.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_TriggerTimer_Enable(ASAR_Type *base)
{
    ASAR_TR_TIMER_CTRL(base) |= ASAR_TR_TIMER_CTRL_ENABLED_Msk;
}

/*******************************************************************************
* Function Name: Cy_ASAR_TriggerTimer_Disable
****************************************************************************//**
*
* Disables the internal trigger timer.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_TriggerTimer_Disable(ASAR_Type *base)
{
    ASAR_TR_TIMER_CTRL(base) &= ~ASAR_TR_TIMER_CTRL_ENABLED_Msk;
}

/*******************************************************************************
* Function Name: Cy_ASAR_TriggerTimer_SetPeriod
****************************************************************************//**
*
* Sets the trigger timer period for both HS and LP modes.
*
* \param base
* Pointer to the ASAR instance.
*
* \param hsPeriod
* Trigger timer period value used in High Speed mode.
*
* \param lpPeriod
* Trigger timer period value used in Low Power mode.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_TriggerTimer_SetPeriod(ASAR_Type *base, uint16_t hsPeriod, uint16_t lpPeriod)
{
    ASAR_TR_TIMER_PERIOD(base) = _VAL2FLD(ASAR_TR_TIMER_PERIOD_HS_PER_VAL, hsPeriod) |
                            _VAL2FLD(ASAR_TR_TIMER_PERIOD_LP_PER_VAL, lpPeriod);
}

/* ---- Wake Timer ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_WakeTimer_Enable
****************************************************************************//**
*
* Enables the wake timer used to periodically wake the ASAR from Deep Sleep.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_WakeTimer_Enable(ASAR_Type *base)
{
    ASAR_WAKE_TIMER_CTRL(base) |= ASAR_WAKE_TIMER_CTRL_ENABLED_Msk;
}

/*******************************************************************************
* Function Name: Cy_ASAR_WakeTimer_Disable
****************************************************************************//**
*
* Disables the wake timer.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_WakeTimer_Disable(ASAR_Type *base)
{
    ASAR_WAKE_TIMER_CTRL(base) &= ~ASAR_WAKE_TIMER_CTRL_ENABLED_Msk;
}

/* ---- Deep Sleep Mode ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_SetDeepSleepRequest
****************************************************************************//**
*
* Requests or releases entry into Deep Sleep mode for the ASAR.
*
* \param base
* Pointer to the ASAR instance.
*
* \param request
* true to request Deep Sleep entry, false to clear the request.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetDeepSleepRequest(ASAR_Type *base, bool request)
{
    if (request)
    {
        ASAR_CFG_SYS_MODE(base) |= ASAR_CFG_SYS_MODE_DPSLP_REQ_Msk;
    }
    else
    {
        ASAR_CFG_SYS_MODE(base) &= ~ASAR_CFG_SYS_MODE_DPSLP_REQ_Msk;
    }
}

/*******************************************************************************
* Function Name: Cy_ASAR_GetDeepSleepAck
****************************************************************************//**
*
* Returns whether the ASAR has acknowledged the Deep Sleep request.
*
* \param base
* Pointer to the ASAR instance.
*
* \return true if Deep Sleep entry is acknowledged, false otherwise.
*
*******************************************************************************/
__STATIC_INLINE bool Cy_ASAR_GetDeepSleepAck(const ASAR_Type *base)
{
    return (0UL != (ASAR_CFG_SYS_MODE_STATUS(base) & ASAR_CFG_SYS_MODE_STATUS_DPSLP_ACK_Msk));
}

/* ---- Channel/Filter Result Masks ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_SetChannelResultMask
****************************************************************************//**
*
* Sets the mask of channels whose results contribute to range detection.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Bitmask of channels to include in range detection.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetChannelResultMask(ASAR_Type *base, uint16_t mask)
{
    ASAR_CFG_CHAN_RESULT_MASK(base) = (uint32_t)mask;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetFilterResultMask
****************************************************************************//**
*
* Sets the mask of filters whose results contribute to range detection.
*
* \param base
* Pointer to the ASAR instance.
*
* \param mask
* Bitmask of filters to include in range detection.
*
*******************************************************************************/
#if (ASAR_FILT_PRESENT == 1U)
__STATIC_INLINE void Cy_ASAR_SetFilterResultMask(ASAR_Type *base, uint8_t mask)
{
    ASAR_CFG_FILT_RESULT_MASK(base) = (uint32_t)mask;
}
#endif /* (ASAR_FILT_PRESENT == 1U) */

/* ---- Trigger Output Configuration ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_SetTriggerOutputPulse
****************************************************************************//**
*
* Configures the trigger source selection for a trigger output pulse.
*
* \param base
* Pointer to the ASAR instance.
*
* \param outIdx
* The trigger output index.
*
* \param trSel
* The trigger source selection value.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetTriggerOutputPulse(ASAR_Type *base, uint32_t outIdx, uint8_t trSel)
{
    ASAR_CFG_TR_OUT_PULSE(base, outIdx) = _VAL2FLD(ASAR_CFG_TR_OUT_PULSE_TR_SEL, trSel);
}

/*******************************************************************************
* Function Name: Cy_ASAR_SetTriggerOutputLevel
****************************************************************************//**
*
* Enables or disables range-level-based trigger output for a trigger output.
*
* \param base
* Pointer to the ASAR instance.
*
* \param outIdx
* The trigger output index.
*
* \param rangeLevelEn
* Bitmask enabling range level(s) that assert the trigger output.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_SetTriggerOutputLevel(ASAR_Type *base, uint32_t outIdx, uint8_t rangeLevelEn)
{
    ASAR_CFG_TR_OUT_LEVEL(base, outIdx) = _VAL2FLD(ASAR_CFG_TR_OUT_LEVEL_ASAR_RANGE_LEVEL_EN, rangeLevelEn);
}

/* ---- FIFO Trigger Output ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_SetTriggerOutputEnable
****************************************************************************//**
*
* Enables trigger output generation for the specified FIFO partitions.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoMask
* Bitmask of FIFO partitions to enable trigger output for.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_Fifo_SetTriggerOutputEnable(ASAR_Type *base, uint8_t fifoMask)
{
    ASAR_FIFO_TR_OUT_CFG(base) = _VAL2FLD(ASAR_FIFO_TR_OUT_CFG_TR_OUT_EN, fifoMask);
}

/* ---- QActive Reset ---- */

/*******************************************************************************
* Function Name: Cy_ASAR_ResetQActive
****************************************************************************//**
*
* Resets the QActive signal used for clock/power domain handshaking.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
__STATIC_INLINE void Cy_ASAR_ResetQActive(ASAR_Type *base)
{
    ASAR_WAKE_TIMER_PWR_CTRL(base) |= ASAR_WAKE_TIMER_PWR_CTRL_QACTIVE_RESET_Msk;
}

/** \} group_asar_functions */

/** \} group_asar */

#if defined(__cplusplus)
}
#endif

#endif /* CY_IP_MXS22ASAR */

#endif /* CY_ASAR_H */
