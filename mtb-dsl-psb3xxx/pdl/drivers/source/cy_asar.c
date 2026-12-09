/***************************************************************************//**
* \file cy_asar.c
* \version 1.0
*
* Provides the API implementation for the MXS22 ASAR ADC driver.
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

#include "cy_asar.h"
#include "cy_asar_saradc.h"

#if defined(CY_IP_MXS22ASAR) || defined(CY_IP_MXS22ASAR_INSTANCES)


/*******************************************************************************
* Function Name: Cy_ASAR_Init
****************************************************************************//**
*
* Initializes the ASAR block with the provided configuration. The ASAR must
* be disabled (ENABLE.ENABLED = 0) before calling this function.
*
* This function configures:
* - Reference voltage, calibration enables, sampling mode
* - Sample time values and startup time
* - Conversion control parameters
* - Channel/filter result masks
* - AHB bridge settings
* - AROUTE default MUX selection
* - Trigger configuration (if provided)
* - SARADC calibration
*
* After calling Cy_ASAR_Init, the user should:
* 1. Configure virtual channels with \ref Cy_ASAR_Channel_SetConfig
* 2. Program sequencer entries with \ref Cy_ASAR_SetSequencerEntry
* 3. Enable the ASAR with \ref Cy_ASAR_Enable
* 4. Wait for \ref Cy_ASAR_IsReady to return true
*
* \param base
* Pointer to the ASAR instance.
*
* \param config
* Pointer to the configuration structure \ref cy_stc_asar_config_t.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Init(ASAR_Type *base, const cy_stc_asar_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config))
    {
        /* CTRL register */
        ASAR_CFG_CTRL(base) = _VAL2FLD(ASAR_CFG_CTRL_HS_VREF_SEL,        (uint32_t)config->hsVrefSel) |
                         _BOOL2FLD(ASAR_CFG_CTRL_SE_CAL_OFFSET_EN,   config->seCalOffsetEn) |
                         _BOOL2FLD(ASAR_CFG_CTRL_SE_CAL_LINEARITY_EN, config->seCalLinearityEn) |
                         _BOOL2FLD(ASAR_CFG_CTRL_DIFF_CAL_OFFSET_EN,  config->diffCalOffsetEn) |
                         _BOOL2FLD(ASAR_CFG_CTRL_DIFF_CAL_LINEARITY_EN, config->diffCalLinearityEn) |
                         _BOOL2FLD(ASAR_CFG_CTRL_BUF_DUTY_CYCLE_EN,  config->bufDutyCycleEn) |
                         _VAL2FLD(ASAR_CFG_CTRL_DIFF_SAMP_MODE,      (uint32_t)config->diffSampMode) |
                         _BOOL2FLD(ASAR_CFG_CTRL_ASYNC_DLY_TUNE_EN,  config->asyncDlyTuneEn) |
                         _BOOL2FLD(ASAR_CFG_CTRL_CHAN_ID_EN,          config->chanIdEn);

        /* SAMP_CFG */
        ASAR_CFG_SAMP_CFG(base) = _VAL2FLD(ASAR_CFG_SAMP_CFG_SAMP_EN, (uint32_t)config->sampEn);

        /* SAMPLE_TIME[0..2] */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_SAMPLE_TIMES; i++)
        {
            ASAR_CFG_SAMPLE_TIME(base, i) =
                _VAL2FLD(ASAR_CFG_SAMPLE_TIME_HS_SAMPLE_TIME, (uint32_t)config->hsSampleTime[i]) |
                _VAL2FLD(ASAR_CFG_SAMPLE_TIME_LP_SAMPLE_TIME, (uint32_t)config->lpSampleTime[i]);
        }

        /* INIT_START_TIME */
        ASAR_CFG_INIT_START_TIME(base) =
            _VAL2FLD(ASAR_CFG_INIT_START_TIME_HS_INIT_TIME, (uint32_t)config->hsInitTime) |
            _VAL2FLD(ASAR_CFG_INIT_START_TIME_LP_INIT_TIME, (uint32_t)config->lpInitTime);

        /* CONV_CTRL */
        ASAR_CFG_CONV_CTRL(base) =
            _VAL2FLD(ASAR_CFG_CONV_CTRL_HS_EXT_CONV_CNT,     (uint32_t)config->hsExtConvCnt) |
            _VAL2FLD(ASAR_CFG_CONV_CTRL_HS_INT_CONV_CNT,     (uint32_t)config->hsIntConvCnt) |
            _VAL2FLD(ASAR_CFG_CONV_CTRL_LP_EXT_CONV_CNT,     (uint32_t)config->lpExtConvCnt) |
            _VAL2FLD(ASAR_CFG_CONV_CTRL_LP_INT_CONV_CNT,     (uint32_t)config->lpIntConvCnt) |
            _VAL2FLD(ASAR_CFG_CONV_CTRL_HS_MUX_UPDATE_CNT,   (uint32_t)config->hsMuxUpdateCnt);

        /* Channel and filter result masks */
        ASAR_CFG_CHAN_RESULT_MASK(base) = (uint32_t)config->chanResultMask;
#if (ASAR_FILT_PRESENT == 1U)
        ASAR_CFG_FILT_RESULT_MASK(base) = (uint32_t)config->filtResultMask;
#endif /* (ASAR_FILT_PRESENT == 1U) */

        /* Bridge control */
        ASAR_CFG_BRIDGE_CTRL(base) =
            _BOOL2FLD(ASAR_CFG_BRIDGE_CTRL_WRITE_BUFF, config->bridgeWriteBuff) |
            _BOOL2FLD(ASAR_CFG_BRIDGE_CTRL_BRIDGE_DOWN_MODE, config->bridgeDownMode);

        /* AROUTE initial MUX selection */
        ASAR_CFG_AROUTE_INIT(base) =
            _VAL2FLD(ASAR_CFG_AROUTE_INIT_MUX0_INIT_SEL, (uint32_t)config->mux0InitSel) |
            _VAL2FLD(ASAR_CFG_AROUTE_INIT_MUX1_INIT_SEL, (uint32_t)config->mux1InitSel);

        /* Trigger configuration */
        if (NULL != config->triggerConfig)
        {
            (void)Cy_ASAR_SetTriggerConfig(base, config->triggerConfig);
        }

        /* Load factory trims from RRAM */
        (void)Cy_ASAR_SARADC_LoadFactoryTrims(SARADC);

        /* If any internal calibration mode is enabled, overwrite CALCTRL/CONVCTRL
         * with the user-supplied calibration configuration. */
        if (config->seCalOffsetEn || config->seCalLinearityEn ||
            config->diffCalOffsetEn || config->diffCalLinearityEn)
        {
            if (NULL != config->saradcCalCtrlConfig)
            {
                /* Set calibration averaging/timing */
                (void)Cy_ASAR_SARADC_SetCalCtrl(SARADC, config->saradcCalCtrlConfig);
            }

            if (NULL != config->saradcConvCtrlConfig)
            {
                /* Set raw-result/weight-scaling */
                (void)Cy_ASAR_SARADC_SetConvCtrl(SARADC, config->saradcConvCtrlConfig);
            }
        }

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_DeInit
****************************************************************************//**
*
* De-initializes the ASAR block by resetting key registers to default values.
* Also resets the SARADC calibration/conversion control registers.
*
* \param base
* Pointer to the ASAR instance.
*
*******************************************************************************/
void Cy_ASAR_DeInit(ASAR_Type *base)
{
    if (NULL != base)
    {
        /* Disable first */
        ASAR_CFG_ENABLE(base) = 0UL;

        /* Clear configuration registers */
        ASAR_CFG_CTRL(base)        = 0UL;
        ASAR_CFG_SAMP_CFG(base)    = 0UL;
        ASAR_CFG_TR_CFG(base)      = 0UL;
        ASAR_CFG_TR_DELAY(base)    = 0UL;
        ASAR_CFG_CONV_CTRL(base)   = 0UL;
        ASAR_CFG_BRIDGE_CTRL(base) = 0UL;
        ASAR_CFG_AROUTE_INIT(base) = 0UL;

        ASAR_CFG_CHAN_RESULT_MASK(base) = 0UL;
#if (ASAR_FILT_PRESENT == 1U)
        ASAR_CFG_FILT_RESULT_MASK(base) = 0UL;
#endif /* (ASAR_FILT_PRESENT == 1U) */

        /* Clear sample times */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_SAMPLE_TIMES; i++)
        {
            ASAR_CFG_SAMPLE_TIME(base, i) = 0UL;
        }

        ASAR_CFG_INIT_START_TIME(base) = 0UL;

        /* Clear all virtual channel configurations */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_MUX_CHANNELS; i++)
        {
            ASAR_CFG_MUX_CHAN_CFG(base, i) = 0UL;
        }

        /* Clear all sequencer entries */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_SEQ_ENTRIES; i++)
        {
            ASAR_SEQ_DATA(base, i) = 0UL;
        }

        /* Clear range detectors */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_RANGE_STRUCTS; i++)
        {
            ASAR_CFG_RANGE_CFG(base, i)  = 0UL;
            ASAR_CFG_RANGE_LOW(base, i)  = 0UL;
            ASAR_CFG_RANGE_HIGH(base, i) = 0UL;
        }

        /* Clear coefficients */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_COEFFICIENTS; i++)
        {
            ASAR_CFG_CHAN_COEFF(base, i) = 0UL;
        }

        /* Clear interrupt masks */
        ASAR_CFG_RESULT_INTR_MASK(base) = 0UL;
        ASAR_CFG_RANGE_INTR_MASK(base)  = 0UL;
        ASAR_CFG_ERROR_INTR_MASK(base)  = 0UL;
        ASAR_FIFO_FIFO_INTR_MASK(base)  = 0UL;

        /* Clear pending interrupts */
        ASAR_CFG_RESULT_INTR(base) = 0xFFFFFFFFUL;
        ASAR_CFG_RANGE_INTR(base)  = 0xFFFFFFFFUL;
        ASAR_CFG_ERROR_INTR(base)  = 0xFFFFFFFFUL;
        ASAR_FIFO_FIFO_INTR(base)  = 0xFFFFFFFFUL;

        /* Clear trigger output config */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_TR_OUT_PULSE; i++)
        {
            ASAR_CFG_TR_OUT_PULSE(base, i) = 0UL;
            ASAR_CFG_TR_OUT_LEVEL(base, i) = 0UL;
        }

        /* Disable timers */
        ASAR_TR_TIMER_CTRL(base)       = 0UL;
        ASAR_TR_TIMER_PERIOD(base)     = 0UL;
        ASAR_WAKE_TIMER_CTRL(base)     = 0UL;
        ASAR_WAKE_TIMER_CFG(base)      = 0UL;
        ASAR_WAKE_TIMER_PERIOD(base)   = 0UL;
        ASAR_WAKE_TIMER_PWR_CTRL(base) = 0UL;

        /* Clear FIFO */
        ASAR_FIFO_CFG(base) = 0UL;
        ASAR_FIFO_CLR(base) = 0xFFUL;
        ASAR_FIFO_TR_OUT_CFG(base) = 0UL;

        /* Clear divider controls */
        for (uint32_t i = 0UL; i < CY_ASAR_MAX_DIVIDERS; i++)
        {
            ASAR_CFG_DIV_CTRL(base, i) = 0UL;
        }

        /* Reset SARADC calibration/conversion control registers */
        Cy_ASAR_SARADC_DeInit(SARADC);
    }
}


/*******************************************************************************
* Function Name: Cy_ASAR_Channel_SetConfig
****************************************************************************//**
*
* Configures a muxed virtual channel.
*
* \param base
* Pointer to the ASAR instance.
*
* \param chanIdx
* The channel index (0 to CY_ASAR_MAX_MUX_CHANNELS-1).
*
* \param config
* Pointer to the channel configuration structure.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Channel_SetConfig(ASAR_Type *base, uint32_t chanIdx,
                                               const cy_stc_asar_channel_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config) && (chanIdx < CY_ASAR_MAX_MUX_CHANNELS))
    {
        ASAR_CFG_MUX_CHAN_CFG(base, chanIdx) =
            _VAL2FLD(ASAR_CFG_MUX_CHAN_CFG_POS_SEL,    (uint32_t)config->posSel) |
            _BOOL2FLD(ASAR_CFG_MUX_CHAN_CFG_SIGNED,     config->isSigned) |
            _BOOL2FLD(ASAR_CFG_MUX_CHAN_CFG_USE_PUMP,   config->usePump) |
            _VAL2FLD(ASAR_CFG_MUX_CHAN_CFG_COEFF_SEL,   (uint32_t)config->coeffSel) |
            _VAL2FLD(ASAR_CFG_MUX_CHAN_CFG_NEG_SEL,     (uint32_t)config->negSel) |
            _VAL2FLD(ASAR_CFG_MUX_CHAN_CFG_AVG_SHIFT,   (uint32_t)config->avgShift) |
            _VAL2FLD(ASAR_CFG_MUX_CHAN_CFG_RANGE_SEL,   (uint32_t)config->rangeSel) |
            _VAL2FLD(ASAR_CFG_MUX_CHAN_CFG_FIFO_SEL,    (uint32_t)config->fifoSel);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Channel_SetCoefficient
****************************************************************************//**
*
* Sets a gain/offset correction coefficient for channel post-processing.
*
* \param base
* Pointer to the ASAR instance.
*
* \param coeffIdx
* Coefficient index (0 to CY_ASAR_MAX_COEFFICIENTS-1).
*
* \param coeff
* Pointer to the coefficient structure containing offset (12-bit) and
* gain (16-bit, 1.15 fixed-point format).
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Channel_SetCoefficient(ASAR_Type *base, uint32_t coeffIdx,
                                                    const cy_stc_asar_chan_coeff_t *coeff)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != coeff) && (coeffIdx < CY_ASAR_MAX_COEFFICIENTS))
    {
        ASAR_CFG_CHAN_COEFF(base, coeffIdx) =
            _VAL2FLD(ASAR_CFG_CHAN_COEFF_OFFSET, (uint32_t)coeff->offset) |
            _VAL2FLD(ASAR_CFG_CHAN_COEFF_GAIN,   (uint32_t)coeff->gain);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_SetSequencerEntry
****************************************************************************//**
*
* Programs a single sequencer state table entry. The sequencer controls
* the ADC scan sequence, defining which channels are sampled, sampling
* parameters, averaging, and the next action after completion.
*
* \param base
* Pointer to the ASAR instance.
*
* \param entryIdx
* State table entry index (0 to CY_ASAR_MAX_SEQ_ENTRIES-1).
*
* \param entry
* Pointer to the sequencer entry configuration.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_SetSequencerEntry(ASAR_Type *base, uint32_t entryIdx,
                                               const cy_stc_asar_seq_entry_t *entry)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != entry) && (entryIdx < CY_ASAR_MAX_SEQ_ENTRIES))
    {
        ASAR_SEQ_DATA(base, entryIdx) =
            _VAL2FLD(ASAR_SEQ_DATA_MUX01_CHAN_EN,   (uint32_t)entry->muxChanEn) |
            _VAL2FLD(ASAR_SEQ_DATA_MUX0_CHAN_SEL,    (uint32_t)entry->mux0ChanSel) |
            _VAL2FLD(ASAR_SEQ_DATA_MUX1_CHAN_SEL,    (uint32_t)entry->mux1ChanSel) |
            _VAL2FLD(ASAR_SEQ_DATA_SAMP_TIME_SEL,   (uint32_t)entry->sampleTimeSel) |
            _VAL2FLD(ASAR_SEQ_DATA_AVG_CNT,          (uint32_t)entry->avgCnt) |
            _BOOL2FLD(ASAR_SEQ_DATA_AVG_EN,          entry->avgEn) |
            _VAL2FLD(ASAR_SEQ_DATA_NEXT_ACTION,      (uint32_t)entry->nextAction);

        /* Load the channel coefficient based on the mux mode. */
        (void)Cy_ASAR_Channel_LoadDivCoeff(base, entry);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Channel_LoadDivCoeff
****************************************************************************//**
*
* Loads the channel coefficient for a sequencer entry. The mux mode selects the
* P, N or D trim, which is loaded only when the channel input is a divider.
*
* \param base
* Pointer to the ASAR instance.
*
* \param entry
* Pointer to the sequencer entry \ref cy_stc_asar_seq_entry_t.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Channel_LoadDivCoeff(ASAR_Type *base,
                                                  const cy_stc_asar_seq_entry_t *entry)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != entry))
    {
        uint32_t mux0Cfg = ASAR_CFG_MUX_CHAN_CFG(base, entry->mux0ChanSel);
        uint32_t mux1Cfg = ASAR_CFG_MUX_CHAN_CFG(base, entry->mux1ChanSel);

        uint32_t posSel         = _FLD2VAL(ASAR_CFG_MUX_CHAN_CFG_POS_SEL,   mux0Cfg);
        uint32_t negSel         = _FLD2VAL(ASAR_CFG_MUX_CHAN_CFG_NEG_SEL,   mux1Cfg);
        uint32_t mux0CoeffSel   = _FLD2VAL(ASAR_CFG_MUX_CHAN_CFG_COEFF_SEL, mux0Cfg);
        uint32_t mux1CoeffSel   = _FLD2VAL(ASAR_CFG_MUX_CHAN_CFG_COEFF_SEL, mux1Cfg);

        /* Get divider index and bypass status for pos/neg inputs. */
        uint32_t posDivIdx = posSel - CY_ASAR_DIV_ANAIO_BASE;
        uint32_t negDivIdx = negSel - CY_ASAR_DIV_ANAIO_BASE;
        bool     posBypass = false;
        bool     negBypass = false;

        if ((posSel >= CY_ASAR_DIV_ANAIO_BASE) && (posDivIdx < CY_ASAR_MAX_DIVIDERS))
        {
            uint32_t divCtrl = ASAR_CFG_DIV_CTRL(base, posDivIdx);
            posBypass = _FLD2BOOL(ASAR_CFG_DIV_CTRL_POS_DIV_BYPASS, divCtrl);
        }

        if ((negSel >= CY_ASAR_DIV_ANAIO_BASE) && (negDivIdx < CY_ASAR_MAX_DIVIDERS))
        {
            uint32_t divCtrl = ASAR_CFG_DIV_CTRL(base, negDivIdx);
            negBypass = _FLD2BOOL(ASAR_CFG_DIV_CTRL_NEG_DIV_BYPASS, divCtrl);
        }

        /* Differential trim only uses the shared bypass slot when both sides are bypassed. */
        bool diffBypass = posBypass && negBypass;

        switch (entry->muxChanEn)
        {
            case CY_ASAR_MUX0_SINGLE_ENDED:
                ret = Cy_ASAR_Channel_LoadDivCoeffFromRram(base, mux0CoeffSel, posSel, CY_ASAR_DIV_COEFF_MODE_P, posBypass);
                break;

            case CY_ASAR_MUX1_SINGLE_ENDED:
                ret = Cy_ASAR_Channel_LoadDivCoeffFromRram(base, mux1CoeffSel, negSel, CY_ASAR_DIV_COEFF_MODE_N, negBypass);
                break;

            case CY_ASAR_MUX0_AND_MUX1_SINGLE_ENDED:
            {
                /* Both MUX0 (P-trim) and MUX1 (N-trim) are active; load each independently. */
                cy_en_asar_status_t ret0 = Cy_ASAR_Channel_LoadDivCoeffFromRram(base, mux0CoeffSel, posSel, CY_ASAR_DIV_COEFF_MODE_P, posBypass);
                cy_en_asar_status_t ret1 = Cy_ASAR_Channel_LoadDivCoeffFromRram(base, mux1CoeffSel, negSel, CY_ASAR_DIV_COEFF_MODE_N, negBypass);
                ret = ((CY_ASAR_SUCCESS == ret0) && (CY_ASAR_SUCCESS == ret1)) ?
                      CY_ASAR_SUCCESS : CY_ASAR_BAD_PARAM;
                break;
            }

            case CY_ASAR_MUX0_AND_MUX1_DIFF:
                ret = Cy_ASAR_Channel_LoadDivCoeffFromRram(base, mux0CoeffSel, posSel, CY_ASAR_DIV_COEFF_MODE_D, diffBypass);
                break;

            default:
                /* Invalid mux mode: report bad parameter. */
                ret = CY_ASAR_BAD_PARAM;
                break;
        }
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_SetTriggerConfig
****************************************************************************//**
*
* Configures the primary and secondary trigger settings.
*
* \param base
* Pointer to the ASAR instance.
*
* \param config
* Pointer to the trigger configuration structure.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_SetTriggerConfig(ASAR_Type *base, const cy_stc_asar_trigger_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config))
    {
        ASAR_CFG_TR_CFG(base) =
            _VAL2FLD(ASAR_CFG_TR_CFG_PRIM_TR_SEL,            (uint32_t)config->primTrSel) |
            _VAL2FLD(ASAR_CFG_TR_CFG_PRIM_INFRA_ENTRY_ADDR,  (uint32_t)config->primEntryAddr) |
            _VAL2FLD(ASAR_CFG_TR_CFG_SEC_TR_SEL,             (uint32_t)config->secTrSel) |
            _VAL2FLD(ASAR_CFG_TR_CFG_SEC_INFRA_ENTRY_ADDR,   (uint32_t)config->secEntryAddr) |
            _BOOL2FLD(ASAR_CFG_TR_CFG_SEC_TAILGATING,         config->secTailgating);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_SetTriggerDelay
****************************************************************************//**
*
* Configures the primary trigger delay. Useful for allowing AFE chopping
* transients to settle before the sequencer starts.
*
* \param base
* Pointer to the ASAR instance.
*
* \param delay
* Pointer to the trigger delay configuration.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_SetTriggerDelay(ASAR_Type *base, const cy_stc_asar_trigger_delay_t *delay)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != delay))
    {
        ASAR_CFG_TR_DELAY(base) =
            _BOOL2FLD(ASAR_CFG_TR_DELAY_TR_DELAY_EN, delay->enabled) |
            _VAL2FLD(ASAR_CFG_TR_DELAY_TR_HS_DELAY,  (uint32_t)delay->hsDelay) |
            _VAL2FLD(ASAR_CFG_TR_DELAY_TR_LP_DELAY,  (uint32_t)delay->lpDelay);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Range_SetConfig
****************************************************************************//**
*
* Configures a range detector structure.
*
* \param base
* Pointer to the ASAR instance.
*
* \param rangeIdx
* Range detector index (0 to CY_ASAR_MAX_RANGE_STRUCTS-1).
*
* \param config
* Pointer to the range configuration structure.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Range_SetConfig(ASAR_Type *base, uint32_t rangeIdx,
                                             const cy_stc_asar_range_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config) && (rangeIdx < CY_ASAR_MAX_RANGE_STRUCTS))
    {
        ASAR_CFG_RANGE_CFG(base, rangeIdx) =
            _VAL2FLD(ASAR_CFG_RANGE_CFG_RANGE_COND, (uint32_t)config->condition);

        ASAR_CFG_RANGE_LOW(base, rangeIdx)  = config->lowValue;
        ASAR_CFG_RANGE_HIGH(base, rangeIdx) = config->highValue;

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Filter_SetConfig
****************************************************************************//**
*
* Configures a digital filter (FIR or IIR).
*
* \param base
* Pointer to the ASAR instance.
*
* \param filtIdx
* Filter index (0 or 1).
*
* \param config
* Pointer to the filter configuration structure.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
#if (ASAR_FILT_PRESENT == 1U)
cy_en_asar_status_t Cy_ASAR_Filter_SetConfig(ASAR_Type *base, uint32_t filtIdx,
                                              const cy_stc_asar_filter_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config) && (filtIdx < CY_ASAR_MAX_FILTERS))
    {
        ASAR_CFG_FILT_CFG(base, filtIdx) =
            _VAL2FLD(ASAR_CFG_FILT_CFG_CHANNEL_SEL,          (uint32_t)config->channelSel) |
            _VAL2FLD(ASAR_CFG_FILT_CFG_NUM_TAPS_OR_BIQUADS,  (uint32_t)config->numTaps) |
            _VAL2FLD(ASAR_CFG_FILT_CFG_SHIFT_SEL,            (uint32_t)config->shiftSel) |
            _BOOL2FLD(ASAR_CFG_FILT_CFG_WAIT_TAP_INIT,       config->waitTapInit) |
            _VAL2FLD(ASAR_CFG_FILT_CFG_FILT_TYPE,            (uint32_t)config->filtType) |
            _VAL2FLD(ASAR_CFG_FILT_CFG_RANGE_SEL,            (uint32_t)config->rangeSel) |
            _VAL2FLD(ASAR_CFG_FILT_CFG_FIFO_SEL,             (uint32_t)config->fifoSel);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}
#endif /* (ASAR_FILT_PRESENT == 1U) */


/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_SetLevel
****************************************************************************//**
*
* Sets the interrupt threshold level for a FIFO partition. The FIFO level
* interrupt triggers when the number of entries transitions from LEVEL
* to LEVEL+1.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoIdx
* FIFO partition index (0 to CY_ASAR_MAX_FIFO_PARTS-1).
*
* \param level
* Threshold level (9-bit value, max depends on FIFO depth and partitioning).
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Fifo_SetLevel(ASAR_Type *base, uint32_t fifoIdx, uint32_t level)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (fifoIdx < CY_ASAR_MAX_FIFO_PARTS))
    {
        ASAR_FIFO_LEVEL(base, fifoIdx) = _VAL2FLD(ASAR_FIFO_LEVEL_LEVEL, level);
        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Divider_SetConfig
****************************************************************************//**
*
* Configures a pre-ADC voltage divider. The divider scales 3.3V I/O signals
* down to the 1.8V ADC input range.
*
* \param base
* Pointer to the ASAR instance.
*
* \param divIdx
* Divider index (0 to CY_ASAR_MAX_DIVIDERS-1).
*
* \param config
* Pointer to the divider configuration structure.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Divider_SetConfig(ASAR_Type *base, uint32_t divIdx,
                                               const cy_stc_asar_divider_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config) && (divIdx < CY_ASAR_MAX_DIVIDERS))
    {
        ASAR_CFG_DIV_CTRL(base, divIdx) =
            _BOOL2FLD(ASAR_CFG_DIV_CTRL_BIAS_EN,       config->biasEn) |
            _BOOL2FLD(ASAR_CFG_DIV_CTRL_POS_DIV_BYPASS, config->posDivBypass) |
            _BOOL2FLD(ASAR_CFG_DIV_CTRL_NEG_DIV_BYPASS, config->negDivBypass);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_WakeTimer_SetConfig
****************************************************************************//**
*
* Configures the wake timer for duty-cycled low-power operation.
*
* The wake timer periodically wakes the ASAR local power domain for
* LP-mode scans, then allows it to return to quiescence. This minimizes
* both switching and leakage current.
*
* \param base
* Pointer to the ASAR instance.
*
* \param config
* Pointer to the wake timer configuration structure.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_WakeTimer_SetConfig(ASAR_Type *base,
                                                 const cy_stc_asar_wake_timer_config_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config))
    {
        ASAR_WAKE_TIMER_CFG(base) = _VAL2FLD(ASAR_WAKE_TIMER_CFG_CLOCK_SEL, (uint32_t)config->clockSel);

        ASAR_WAKE_TIMER_PERIOD(base) = _VAL2FLD(ASAR_WAKE_TIMER_PERIOD_PER_VAL, (uint32_t)config->period);

        ASAR_WAKE_TIMER_PWR_CTRL(base) =
            _VAL2FLD(ASAR_WAKE_TIMER_PWR_CTRL_PP_XTRA_CYCLES,          (uint32_t)config->ppXtraCycles) |
            _VAL2FLD(ASAR_WAKE_TIMER_PWR_CTRL_SRSS_PWR_UP_INIT_PERIOD, (uint32_t)config->pwrUpInitPeriod) |
            _BOOL2FLD(ASAR_WAKE_TIMER_PWR_CTRL_SRSS_PWR_CYCLE_EN,      config->srssPwrCycleEn);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Fifo_ReadAll
****************************************************************************//**
*
* Reads all valid entries from a FIFO partition into a user-provided buffer.
*
* \param base
* Pointer to the ASAR instance.
*
* \param fifoIdx
* FIFO partition index (0 to CY_ASAR_MAX_FIFO_PARTS-1).
*
* \param fifoBuf
* Pointer to an array of \ref cy_stc_asar_fifo_buffer_t to store the results.
* Must be large enough to hold all entries (size >= FIFO depth for the partition).
*
* \param numBuf
* Pointer to a variable that receives the number of entries read.
*
*******************************************************************************/
void Cy_ASAR_Fifo_ReadAll(const ASAR_Type *base, uint32_t fifoIdx,
                          cy_stc_asar_fifo_buffer_t *fifoBuf, uint32_t *numBuf)
{
    if ((NULL != base) && (NULL != fifoBuf) && (NULL != numBuf) &&
        (fifoIdx < CY_ASAR_MAX_FIFO_PARTS))
    {
        uint32_t count = 0UL;
        uint32_t used = ASAR_FIFO_USED(base, fifoIdx) & ASAR_FIFO_USED_USED_Msk;

        while (count < used)
        {
            uint32_t raw = ASAR_FIFO_RD_DATA(base, fifoIdx);
            fifoBuf[count].channelId = (uint8_t)_FLD2VAL(ASAR_FIFO_RD_DATA_CHAN_ID, raw);
            fifoBuf[count].dataWord  = (int16_t)(uint16_t)_FLD2VAL(ASAR_FIFO_RD_DATA_DATA, raw);
            count++;
        }

        *numBuf = count;
    }
    else if (NULL != numBuf)
    {
        *numBuf = 0UL;
    }
    else
    {
        /* Do nothing — invalid parameters */
    }
}


/*******************************************************************************
* Function Name: Cy_ASAR_CountsTo_mVolts
****************************************************************************//**
*
* Converts the raw ADC result in counts to millivolts.
*
* \param chanIdx
* Channel index (used to determine signed/unsigned interpretation if needed).
*
* \param vRef
* ADC reference voltage in millivolts (e.g. 3300 for VDDA=3.3V).
*
* \param chanCounts
* Conversion result from \ref Cy_ASAR_Channel_GetResult (signed 12-bit).
*
* \return
* Voltage in millivolts.
*
*******************************************************************************/
int16_t Cy_ASAR_CountsTo_mVolts(uint32_t chanIdx, uint16_t vRef, int16_t chanCounts)
{
    (void)chanIdx;

    /* Scale the raw counts by vRef, normalized to the 12-bit SAR full-scale range */
    return (int16_t)(((int32_t)chanCounts * (int32_t)vRef) / (int32_t)CY_ASAR_ADC_FULL_SCALE_COUNTS);
}


/*******************************************************************************
* Function Name: Cy_ASAR_CountsTo_uVolts
****************************************************************************//**
*
* Converts the raw ADC result in counts to microvolts.
*
* \param chanIdx
* Channel index (used to determine signed/unsigned interpretation if needed).
*
* \param vRef
* ADC reference voltage in millivolts (e.g. 3300 for VDDA=3.3V).
*
* \param chanCounts
* Conversion result from \ref Cy_ASAR_Channel_GetResult (signed 12-bit).
*
* \return
* Voltage in microvolts.
*
*******************************************************************************/
int32_t Cy_ASAR_CountsTo_uVolts(uint32_t chanIdx, uint16_t vRef, int16_t chanCounts)
{
    (void)chanIdx;

    /* Scale the raw counts by vRef, normalized to the 12-bit SAR full-scale range, then convert mV to uV */
    return ((int32_t)chanCounts * (int32_t)vRef * CY_ASAR_UVOLTS_PER_MVOLT) / (int32_t)CY_ASAR_ADC_FULL_SCALE_COUNTS;
}


/*******************************************************************************
* Function Name: Cy_ASAR_DeepSleepCallback
****************************************************************************//**
*
* Callback to prepare the ASAR before entering Deep Sleep and to re-enable
* the ASAR after exiting Deep Sleep. Uses the Q-channel protocol
* (SYS_MODE.DPSLP_REQ / SYS_MODE_STATUS.DPSLP_ACK).
*
* Register this callback with \ref Cy_SysPm_RegisterCallback.
*
* \param callbackParams
* Pointer to the callback parameters structure. The base pointer should be
* stored in callbackParams->base as an ASAR_Type*.
*
* \param mode
* Callback mode (CHECK_READY / CHECK_FAIL / BEFORE_TRANSITION / AFTER_TRANSITION).
*
* \return
* \ref cy_en_syspm_status_t
*
*******************************************************************************/
cy_en_syspm_status_t Cy_ASAR_DeepSleepCallback(cy_stc_syspm_callback_params_t *callbackParams,
                                                cy_en_syspm_callback_mode_t mode)
{
    cy_en_syspm_status_t ret = CY_SYSPM_SUCCESS;
    ASAR_Type *base = (ASAR_Type *)callbackParams->base;

    switch (mode)
    {
        case CY_SYSPM_CHECK_READY:
        {
            /* Check that ASAR is not busy with a conversion */
            if (Cy_ASAR_IsBusy(base))
            {
                ret = CY_SYSPM_FAIL;
            }
        }
        break;

        case CY_SYSPM_CHECK_FAIL:
            /* Nothing to undo */
        break;

        case CY_SYSPM_BEFORE_TRANSITION:
        {
            /* Request deep sleep via Q-channel */
            ASAR_CFG_SYS_MODE(base) |= ASAR_CFG_SYS_MODE_DPSLP_REQ_Msk;

            /* Wait for acknowledgment */
            while (0UL == (ASAR_CFG_SYS_MODE_STATUS(base) & ASAR_CFG_SYS_MODE_STATUS_DPSLP_ACK_Msk))
            {
                /* Wait */
            }
        }
        break;

        case CY_SYSPM_AFTER_TRANSITION:
        {
            /* Clear deep sleep request */
            ASAR_CFG_SYS_MODE(base) &= ~ASAR_CFG_SYS_MODE_DPSLP_REQ_Msk;

            /* Wait for acknowledgment to clear */
            while (0UL != (ASAR_CFG_SYS_MODE_STATUS(base) & ASAR_CFG_SYS_MODE_STATUS_DPSLP_ACK_Msk))
            {
                /* Wait */
            }
        }
        break;

        default:
            ret = CY_SYSPM_FAIL;
        break;
    }

    return ret;
}


#endif /* CY_IP_MXS22ASAR */
