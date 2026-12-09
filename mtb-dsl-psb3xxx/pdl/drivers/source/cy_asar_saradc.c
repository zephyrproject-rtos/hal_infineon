/***************************************************************************//**
* \file cy_asar_saradc.c
* \version 1.0
*
* Provides the API implementation for the SARADC (Calibration and Test Core)
* block associated with the MXS22 ASAR ADC.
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

#include "cy_asar_saradc.h"

#if defined(CY_IP_MXS22ASAR) || defined(CY_IP_MXS22ASAR_INSTANCES)

#include "cy_rram.h"

#if defined(__cplusplus)
extern "C" {
#endif

/*******************************************************************************
* Function Name: ASAR_SARADC_Crc32d6a
****************************************************************************//**
*
* Computes the CRC used to validate the SARADC RRAM trim data.
*
* \param data
* Pointer to the data buffer to checksum.
*
* \param size
* Number of bytes in the data buffer.
*
* \param init
* CRC seed value.
*
* \return
* Computed CRC value.
*
*******************************************************************************/
static uint32_t ASAR_SARADC_Crc32d6a(uint8_t const * data, uint32_t size, uint32_t init)
{
    uint32_t crc = init;
    const uint32_t s  = 8UL;
    const uint32_t h  = 32UL;
    const uint32_t hs = h - s;

    for (uint32_t i = 0U; i < size; ++i)
    {
        uint32_t a = (crc >> hs) ^ data[i];
        uint32_t b = (a << 18U) ^ (a << 17U) ^ (a << 15U) ^ (a << 14U) ^ a;
        crc = b ^ (crc << s);
    }

    return crc;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_SetCalCtrl
****************************************************************************//**
*
* Programs the user-configurable CALCTRL fields (AVG/STC/DIFF_CAL_REDUCE_TIME/
* RUN_WITH_FAST_CLK).
*
* \note Used only when the built-in HW calibration search is enabled.
*
* \param base
* Pointer to the SARADC instance.
*
* \param config
* Pointer to the CALCTRL configuration structure \ref cy_stc_asar_saradc_calctrl_cfg_t.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_SARADC_SetCalCtrl(SARADC_Type *base, const cy_stc_asar_saradc_calctrl_cfg_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config))
    {
        /* Update the calibration control fields. */
        SARADC_CALCTRL(base) = (SARADC_CALCTRL(base) & SARADC_CALCTRL_LIN_CAP_NUM_Msk) |
                                _VAL2FLD(SARADC_CALCTRL_AVG, (uint32_t)config->avg) |
                                _VAL2FLD(SARADC_CALCTRL_STC, (uint32_t)config->stc) |
                                _BOOL2FLD(SARADC_CALCTRL_DIFF_CAL_REDUCE_TIME, config->diffCalReduceTimeEn) |
                                _BOOL2FLD(SARADC_CALCTRL_RUN_WITH_FAST_CLK, config->runWithFastClkEn);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_SetConvCtrl
****************************************************************************//**
*
* Programs CONVCTRL.RES_RAW and CONVCTRL.WSCALE_DIS.
*
* \note Used only when the built-in HW calibration search is enabled.
*
* \param base
* Pointer to the SARADC instance.
*
* \param config
* Pointer to the configuration structure \ref cy_stc_asar_saradc_convctrl_cfg_t.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_SARADC_SetConvCtrl(SARADC_Type *base, const cy_stc_asar_saradc_convctrl_cfg_t *config)
{
    cy_en_asar_status_t ret = CY_ASAR_BAD_PARAM;

    if ((NULL != base) && (NULL != config))
    {
        SARADC_CONVCTRL(base) = _BOOL2FLD(SARADC_CONVCTRL_RES_RAW, config->resRawEn) |
                                _BOOL2FLD(SARADC_CONVCTRL_WSCALE_DIS, config->wscaleDisEn);

        ret = CY_ASAR_SUCCESS;
    }

    return ret;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_DeInit
****************************************************************************//**
*
* Resets the user-configurable CALCTRL fields to their POR default
* (LIN_CAP_NUM is left untouched), and resets CONVCTRL (RES_RAW/WSCALE_DIS)
* to its POR default.
*
* \param base
* Pointer to the SARADC instance.
*
*******************************************************************************/
void Cy_ASAR_SARADC_DeInit(SARADC_Type *base)
{
    if (NULL != base)
    {
        SARADC_CALCTRL(base) &= SARADC_CALCTRL_LIN_CAP_NUM_Msk;
        SARADC_CONVCTRL(base) = 0UL;
    }
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_LoadFactoryTrims
****************************************************************************//**
*
* Reads the SARADC factory trim table from RRAM and applies the
* calibration trim values. Called by \ref Cy_ASAR_Init; these
* may later be overwritten by the HW calibration search if calibration
* is enabled.
*
* \param base
* Pointer to the SARADC instance.
*
* \return
* true  - RRAM read succeeded and registers were loaded.
* false - RRAM read failed; no registers were modified.
*
*******************************************************************************/
bool Cy_ASAR_SARADC_LoadFactoryTrims(SARADC_Type *base)
{
    uint32_t trimmData[CY_ASAR_SARADC_TRIM_SIZE_BYTES / CY_ASAR_SARADC_TRIM_WORD_SIZE];
    bool status = false;

    cy_en_rram_status_t rramStatus = Cy_RRAM_NvmReadByteArray(RRAMC0, CY_ASAR_SARADC_TRIM_BASE_ADDR,
                                                               (uint8_t *)trimmData, CY_ASAR_SARADC_TRIM_SIZE_BYTES);

    if ((NULL != base) && (CY_RRAM_SUCCESS == rramStatus))
    {
        /* Get the number of trimming constants (first element of the array) */
        uint32_t numItems = trimmData[CY_ASAR_SARADC_TRIM_IDX_SIZE];

        /* Get preserved CRC (element immediately after trimming constants in the array) */
        uint32_t crc = trimmData[numItems + 1UL];

        /* Check CRC for array of trimming constants */
        bool crcOk = (ASAR_SARADC_Crc32d6a((uint8_t const *)trimmData, (numItems + 1UL) * CY_ASAR_SARADC_TRIM_WORD_SIZE,
                                            CY_ASAR_SARADC_TRIM_CRC_SEED) == crc);

        if (crcOk)
        {
            /* Comparator and sample delay trims */
            SARADC_COMP_TRIM(base)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_COMP_TRIM];
            SARADC_SAMP_TRIM(base)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SAMP_TRIM];

            /* RRAM has separate Default/Divider mode trim values for LOOP_TRIM */
            SARADC_LOOP_TRIM(base) = trimmData[CY_ASAR_SARADC_TRIM_IDX_LOOP_TRIM_DIVIDER];

            /* CALCTRL value from RRAM */
            SARADC_CALCTRL(base)     = trimmData[CY_ASAR_SARADC_TRIM_IDX_CALCTRL];

            /* Single-ended and differential offset trims */
            SARADC_SE_OFFSET(base)   = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_OFFSET];
            SARADC_DIFF_OFFSET(base) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_OFFSET];

            /* Single-ended DAC weight trims, one value per channel (0, 1) */
            SARADC_SE_DAC_WEIGHT12(base, 0) = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT12_0];
            SARADC_SE_DAC_WEIGHT12(base, 1) = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT12_1];
            SARADC_SE_DAC_WEIGHT11(base, 0) = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT11_0];
            SARADC_SE_DAC_WEIGHT11(base, 1) = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT11_1];
            SARADC_SE_DAC_WEIGHT10(base, 0) = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT10_0];
            SARADC_SE_DAC_WEIGHT10(base, 1) = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT10_1];
            SARADC_SE_DAC_WEIGHT9(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT9_0];
            SARADC_SE_DAC_WEIGHT9(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT9_1];
            SARADC_SE_DAC_WEIGHT8(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT8_0];
            SARADC_SE_DAC_WEIGHT8(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT8_1];
            SARADC_SE_DAC_WEIGHT7(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT7_0];
            SARADC_SE_DAC_WEIGHT7(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT7_1];
            SARADC_SE_DAC_WEIGHT6(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT6_0];
            SARADC_SE_DAC_WEIGHT6(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT6_1];
            SARADC_SE_DAC_WEIGHT5(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT5_0];
            SARADC_SE_DAC_WEIGHT5(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT5_1];
            SARADC_SE_DAC_WEIGHT4(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT4_0];
            SARADC_SE_DAC_WEIGHT4(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_SE_DAC_WEIGHT4_1];

            /* Differential weights trims */
            SARADC_DIFF_DAC_WEIGHT12(base, 0) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT12];
            SARADC_DIFF_DAC_WEIGHT12(base, 1) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT12];
            SARADC_DIFF_DAC_WEIGHT11(base, 0) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT11];
            SARADC_DIFF_DAC_WEIGHT11(base, 1) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT11];
            SARADC_DIFF_DAC_WEIGHT10(base, 0) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT10];
            SARADC_DIFF_DAC_WEIGHT10(base, 1) = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT10];
            SARADC_DIFF_DAC_WEIGHT9(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT9];
            SARADC_DIFF_DAC_WEIGHT9(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT9];
            SARADC_DIFF_DAC_WEIGHT8(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT8];
            SARADC_DIFF_DAC_WEIGHT8(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT8];
            SARADC_DIFF_DAC_WEIGHT7(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT7];
            SARADC_DIFF_DAC_WEIGHT7(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT7];
            SARADC_DIFF_DAC_WEIGHT6(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT6];
            SARADC_DIFF_DAC_WEIGHT6(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT6];
            SARADC_DIFF_DAC_WEIGHT5(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT5];
            SARADC_DIFF_DAC_WEIGHT5(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT5];
            SARADC_DIFF_DAC_WEIGHT4(base, 0)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT4];
            SARADC_DIFF_DAC_WEIGHT4(base, 1)  = trimmData[CY_ASAR_SARADC_TRIM_IDX_DIFF_DAC_WEIGHT4];

            status = true;
        }
    }

    return status;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_GetLinCapNum
****************************************************************************//**
*
* Read-only getter for the LIN_CAP_NUM field.
*
* \param base
* Pointer to the SARADC instance.
*
* \return
* LIN_CAP_NUM value, or 0 if base is NULL.
*
*******************************************************************************/
uint8_t Cy_ASAR_SARADC_GetLinCapNum(const SARADC_Type *base)
{
    uint8_t result = 0U;

    if (NULL != base)
    {
        result = (uint8_t)_FLD2VAL(SARADC_CALCTRL_LIN_CAP_NUM, SARADC_CALCTRL(base));
    }

    return result;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_GetSeOffset
****************************************************************************//**
*
* Returns the signed single-ended offset trim currently loaded for a channel.
*
* \param base
* Pointer to the SARADC instance.
*
* \param chan
* Channel index (0 or 1).
*
* \return
* Signed offset value, or 0 if base is NULL / chan is out of range.
*
*******************************************************************************/
int16_t Cy_ASAR_SARADC_GetSeOffset(const SARADC_Type *base, uint8_t chan)
{
    int16_t result = 0;

    if ((NULL != base) && (chan < CY_ASAR_SARADC_OFFSET_CHAN_NR))
    {
        uint32_t reg = SARADC_SE_OFFSET(base);
        uint32_t mag;
        uint32_t sign;

        if (chan == 0U)
        {
            mag  = _FLD2VAL(SARADC_SE_OFFSET_CH0_OFFSET, reg);
            sign = _FLD2VAL(SARADC_SE_OFFSET_CH0_OFFSET_SIGN, reg);
        }
        else
        {
            mag  = _FLD2VAL(SARADC_SE_OFFSET_CH1_OFFSET, reg);
            sign = _FLD2VAL(SARADC_SE_OFFSET_CH1_OFFSET_SIGN, reg);
        }

        result = (int16_t)((sign != 0U) ? -(int16_t)mag : (int16_t)mag);
    }

    return result;
}

/*******************************************************************************
* Function Name: Cy_ASAR_SARADC_GetDiffOffset
****************************************************************************//**
*
* Returns the signed differential offset trim for one channel polarity.
*
* \param base
* Pointer to the SARADC instance.
*
* \param chan
* 0 - offset for CH0 configured as the positive terminal.
* 1 - offset for CH1 configured as the positive terminal.
*
* \return
* Signed offset value, or 0 if base is NULL / chan is out of range.
*
*******************************************************************************/
int16_t Cy_ASAR_SARADC_GetDiffOffset(const SARADC_Type *base, uint8_t chan)
{
    int16_t result = 0;

    if ((NULL != base) && (chan < CY_ASAR_SARADC_OFFSET_CHAN_NR))
    {
        uint32_t reg = SARADC_DIFF_OFFSET(base);
        uint32_t mag;
        uint32_t sign;

        if (chan == 0U)
        {
            mag  = _FLD2VAL(SARADC_DIFF_OFFSET_CH0_OFFSET, reg);
            sign = _FLD2VAL(SARADC_DIFF_OFFSET_CH0_OFFSET_SIGN, reg);
        }
        else
        {
            mag  = _FLD2VAL(SARADC_DIFF_OFFSET_CH1_OFFSET, reg);
            sign = _FLD2VAL(SARADC_DIFF_OFFSET_CH1_OFFSET_SIGN, reg);
        }

        result = (int16_t)((sign != 0U) ? -(int16_t)mag : (int16_t)mag);
    }

    return result;
}


/*******************************************************************************
* Function Name: Cy_ASAR_Channel_LoadDivCoeffFromRram
****************************************************************************//**
*
* Reads the divider gain and offset trim for the given divider and mode from
* RRAM, and writes it to the CHAN_COEFF slot.
*
* \param base
* Pointer to the ASAR instance.
*
* \param coeffSel
* Coefficient slot index assigned to the channel.
*
* \param chanInSel
* Single-ended analog input selection (positive or negative input).
*
* \param mode
* \ref cy_en_asar_div_coeff_mode_t: P, N or D.
*
* \param divBypass
* true if the divider is in bypass mode for this input.
*
* \return
* \ref cy_en_asar_status_t
*
*******************************************************************************/
cy_en_asar_status_t Cy_ASAR_Channel_LoadDivCoeffFromRram(ASAR_Type *base, uint32_t coeffSel, uint32_t chanInSel,
                                                          cy_en_asar_div_coeff_mode_t mode, bool divBypass)
{
    cy_en_asar_status_t ret = CY_ASAR_SUCCESS;
    /* Buffered divider coefficient trims (address, value pairs), read from RRAM once. */
    static uint32_t divCoeffBuf[ASAR_SARADC_DIV_COEFF_NR * 2UL];
    static bool     divCoeffBufValid = false;

    if ((CY_ASAR_COEFF_SEL_DISABLED != coeffSel) && (chanInSel >= CY_ASAR_DIV_ANAIO_BASE))
    {
        uint32_t coeffIdx = coeffSel - 1U;
        uint32_t divIdx   = chanInSel - CY_ASAR_DIV_ANAIO_BASE;

        ret = CY_ASAR_BAD_PARAM;

        if ((NULL != base) &&
            (coeffIdx < CY_ASAR_MAX_COEFFICIENTS) &&
            (divIdx   < CY_ASAR_MAX_DIVIDERS))
        {
            if (!divCoeffBufValid)
            {
                divCoeffBufValid = (CY_RRAM_SUCCESS ==
                    Cy_RRAM_NvmReadByteArray(RRAMC0,
                                             CY_ASAR_SARADC_TRIM_WORD_ADDR(CY_ASAR_SARADC_TRIM_IDX_CFG_DIV_BASE),
                                             (uint8_t *)divCoeffBuf, sizeof(divCoeffBuf)));
            }

            if (divCoeffBufValid)
            {
                /* Bypass mode uses the shared bypass trim slot instead of the divider's own. */
                uint32_t trimDivIdx  = divBypass ? CY_ASAR_SARADC_DIV_BYPASS_IDX : divIdx;
                uint32_t trimWord    = divCoeffBuf[((trimDivIdx * CY_ASAR_DIV_COEFF_MODE_NR) + (uint32_t)mode) * 2UL];
                cy_stc_asar_chan_coeff_t coeff;

                /* The trim word uses the same field layout as the CHAN_COEFF register. */
                coeff.offset = (uint16_t)_FLD2VAL(ASAR_CFG_CHAN_COEFF_OFFSET, trimWord);
                coeff.gain   = (uint16_t)_FLD2VAL(ASAR_CFG_CHAN_COEFF_GAIN, trimWord);

                ret = Cy_ASAR_Channel_SetCoefficient(base, coeffIdx, &coeff);
            }
        }
    }

    return ret;
}


#if defined(__cplusplus)
}
#endif

#endif /* CY_IP_MXS22ASAR */

/* [] END OF FILE */
