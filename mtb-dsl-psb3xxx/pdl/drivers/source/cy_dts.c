/***************************************************************************//**
* \file cy_dts.c
* \version 1.0
*
* \brief
* The source code file for the DTS driver.
*
********************************************************************************
* \copyright
* (c) 2025-2026, Infineon Technologies AG or an affiliate of
* Infineon Technologies AG.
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

#include "cy_device.h"
#include <assert.h>

#if defined (CY_IP_MXS22SRSS) && defined (SRSS_DTS_PRESENT) && (SRSS_DTS_PRESENT > 0)

#include "cy_dts.h"


/*******************************************************************************
* Function Name: Cy_DTS_TempInit
****************************************************************************//**
*
* Initializes DTS to measure die temperature.
*
* \param base
* Pointer to structure describing registers
*
* \param config
* Pointer to the DTS config structure
*
* \return
* Status of the initialization request
*
*******************************************************************************/
cy_en_dts_status_t Cy_DTS_TempInit (DTS_MAIN_Type *base, cy_stc_dts_config_t *config)
{
    CY_ASSERT_L2(CY_DTS_IS_THRESHOLD_VALID(config->upperLimit));
    CY_ASSERT_L2(CY_DTS_IS_THRESHOLD_VALID(config->lowerLimit));
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    CY_ASSERT_L2(CY_DTS_IS_PERIOD_VALID(config->period));
    base->DTS_TIMER_CTL = _VAL2FLD(DTS_MAIN_DTS_TIMER_CTL_PERIOD, config->period);
#endif

    /* Program thresholds before CONFIG: in CONTINUOUS mode, writing CONFIG starts
     * conversions immediately and stale thresholds would raise spurious WARN interrupts. */
    base->DTS_THERMAL_THRESHOLDS = _VAL2FLD(DTS_MAIN_DTS_THERMAL_THRESHOLDS_UPPER_THRESHOLD, config->upperLimit) |
                 _VAL2FLD(DTS_MAIN_DTS_THERMAL_THRESHOLDS_LOWER_THRESHOLD, config->lowerLimit);

    base->DTS_CONFIG = _VAL2FLD(DTS_MAIN_DTS_CONFIG_CONVERSION_MODE, config->mode) |
                 _VAL2FLD(DTS_MAIN_DTS_CONFIG_RESOLUTION, config->resolution);

    return CY_DTS_SUCCESS;
}

/*******************************************************************************
* Function Name: Cy_DTS_TempStart
****************************************************************************//**
*
* Starts the temperature measurement (valid for single or periodic mode).
*
* \param base
* Pointer to structure describing registers
*
* \return
* Status of the start measurement request
*
*******************************************************************************/
cy_en_dts_status_t Cy_DTS_TempStart (DTS_MAIN_Type *base)
{
    cy_en_dts_status_t status = CY_DTS_CONV_IN_PROGRESS;
    uint32_t modeValue = _FLD2VAL(DTS_MAIN_DTS_CONFIG_CONVERSION_MODE, base->DTS_CONFIG);
    cy_en_dts_mode_t mode = (cy_en_dts_mode_t)modeValue;
    
    if (mode == CY_DTS_SINGLE)
    {
        if (!Cy_DTS_TempIsBusy(base))
        {
            base->DTS_CONTROL = _BOOL2FLD(DTS_MAIN_DTS_CONTROL_START_CONVERSION, true);
            status = CY_DTS_SUCCESS;
        }
    }
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    else if (mode >= CY_DTS_PERIODIC_OPPORTUNISTIC)
    {
        base->DTS_TIMER_CTL |= _BOOL2FLD(DTS_MAIN_DTS_TIMER_CTL_ENABLE, true);
        status = CY_DTS_SUCCESS;
    }
#endif
    else
    {
        status = CY_DTS_UNSUPPORTED;
    }

    return status;
}

/*******************************************************************************
* Function Name: Cy_DTS_TempStop
****************************************************************************//**
*
* Stops the temperature measurement (valid for periodic mode).
*
* \param base
* Pointer to structure describing registers
*
* \return
* Status of the stop measurement request
*
*******************************************************************************/
cy_en_dts_status_t Cy_DTS_TempStop (DTS_MAIN_Type *base)
{
    cy_en_dts_status_t status = CY_DTS_UNSUPPORTED;

#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    uint32_t modeValue = _FLD2VAL(DTS_MAIN_DTS_CONFIG_CONVERSION_MODE, base->DTS_CONFIG);
    cy_en_dts_mode_t mode = (cy_en_dts_mode_t)modeValue;
    if (mode >= CY_DTS_PERIODIC_OPPORTUNISTIC)
    {
        base->DTS_TIMER_CTL &= ~(_BOOL2FLD(DTS_MAIN_DTS_TIMER_CTL_ENABLE, true));
        status = CY_DTS_SUCCESS;
    }
#else
    (void)base;
#endif

    return status;
}


/*******************************************************************************
* Function Name: Cy_DTS_TempGetResult
****************************************************************************//**
*
* Read the result from the temperature measurement.
*
* T[C]=(RESULT/dts_nominal)-273.15
* dts_nominal=4.97 codes/K
*
* \param base
* Pointer to structure describing registers
*
* \return
* Temperature result value in degrees Celsius
*
*******************************************************************************/
int32_t Cy_DTS_TempGetResult (DTS_MAIN_Type *base)
{
    uint32_t result_raw = _FLD2VAL(DTS_MAIN_DTS_RESULT_RESULT, base->DTS_RESULT);
    uint32_t scaledResult = (result_raw * DTS_SCALE_UP) / DTS_NOMINAL;
    return ((int32_t)scaledResult - DTS_KELVIN) / (int32_t)DTS_SCALE_DOWN;
}


#if defined (SRSS_NUM_DVS) && (SRSS_NUM_DVS > 0u) || defined (CY_DOXYGEN)

/*******************************************************************************
* Function Name: Cy_DTS_VoltInit
****************************************************************************//**
*
* Initializes DTS to measure voltage.
*
* \param base
* Pointer to structure describing registers
*
* \param config
* Pointer to the DTS config structure
*
* \return
* Status of the initialization request
*
*******************************************************************************/
cy_en_dts_status_t Cy_DTS_VoltInit (DTS_MAIN_DVS_MAIN_Type *base, cy_stc_dts_config_t *config)
{
    CY_ASSERT_L2(CY_DTS_IS_THRESHOLD_VALID(config->upperLimit));
    CY_ASSERT_L2(CY_DTS_IS_THRESHOLD_VALID(config->lowerLimit));
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    CY_ASSERT_L2(CY_DTS_IS_PERIOD_VALID(config->period));
    base->DVS_TIMER_CTL = _VAL2FLD(DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_PERIOD, config->period);
#endif

    /* Program thresholds before CONFIG: in CONTINUOUS mode, writing CONFIG starts
     * conversions immediately and stale thresholds would raise spurious WARN interrupts. */
    base->DVS_THRESHOLDS = _VAL2FLD(DTS_MAIN_DVS_MAIN_DVS_THRESHOLDS_UPPER_THRESHOLD, config->upperLimit) |
                 _VAL2FLD(DTS_MAIN_DVS_MAIN_DVS_THRESHOLDS_LOWER_THRESHOLD, config->lowerLimit);

    base->DVS_CONFIG = _VAL2FLD(DTS_MAIN_DVS_MAIN_DVS_CONFIG_CONVERSION_MODE, config->mode) |
                 _VAL2FLD(DTS_MAIN_DVS_MAIN_DVS_CONFIG_RESOLUTION, config->resolution);

    return CY_DTS_SUCCESS;
}

/*******************************************************************************
* Function Name: Cy_DTS_VoltStart
****************************************************************************//**
*
* Starts the voltage measurement (valid for single or periodic mode).
*
* \param base
* Pointer to structure describing registers
*
* \return
* Status of the start measurement request
*
*******************************************************************************/
cy_en_dts_status_t Cy_DTS_VoltStart (DTS_MAIN_DVS_MAIN_Type *base)
{
    cy_en_dts_status_t status = CY_DTS_CONV_IN_PROGRESS;
    uint32_t modeValue = _FLD2VAL(DTS_MAIN_DVS_MAIN_DVS_CONFIG_CONVERSION_MODE, base->DVS_CONFIG);
    cy_en_dts_mode_t mode = (cy_en_dts_mode_t)modeValue;
    
    if (mode == CY_DTS_SINGLE)
    {
        if (!Cy_DTS_VoltIsBusy(base))
        {
            base->DVS_CONTROL = _BOOL2FLD(DTS_MAIN_DVS_MAIN_DVS_CONTROL_START_CONVERSION, true);
            status = CY_DTS_SUCCESS;
        }
    }
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    else if (mode >= CY_DTS_PERIODIC_OPPORTUNISTIC)
    {
        base->DVS_TIMER_CTL |= _BOOL2FLD(DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_ENABLE, true);
        status = CY_DTS_SUCCESS;
    }
#endif
    else
    {
        status = CY_DTS_UNSUPPORTED;
    }

    return status;
}

/*******************************************************************************
* Function Name: Cy_DTS_VoltStop
****************************************************************************//**
*
* Stops the voltage measurement (valid for periodic mode).
*
* \param base
* Pointer to structure describing registers
*
* \return
* Status of the stop measurement request
*
*******************************************************************************/
cy_en_dts_status_t Cy_DTS_VoltStop (DTS_MAIN_DVS_MAIN_Type *base)
{
    cy_en_dts_status_t status = CY_DTS_UNSUPPORTED;

#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    uint32_t modeValue = _FLD2VAL(DTS_MAIN_DVS_MAIN_DVS_CONFIG_CONVERSION_MODE, base->DVS_CONFIG);
    cy_en_dts_mode_t mode = (cy_en_dts_mode_t)modeValue;
    if (mode >= CY_DTS_PERIODIC_OPPORTUNISTIC)
    {
        base->DVS_TIMER_CTL &= ~(_BOOL2FLD(DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_ENABLE, true));
        status = CY_DTS_SUCCESS;
    }
#else
    (void)base;
#endif

    return status;
}

/*******************************************************************************
* Function Name: Cy_DTS_VoltGetResult
****************************************************************************//**
*
* Read the result from the voltage measurement.
*
* V =(RESULT/dvs_nominal)
* dvs_nominal=5.973 codes/mV
*
* \param base
* Pointer to structure describing registers
*
* \return
* Voltage result value in millivolts
*
*******************************************************************************/
uint32_t Cy_DTS_VoltGetResult (DTS_MAIN_DVS_MAIN_Type *base)
{   
    uint32_t result_raw = _FLD2VAL(DTS_MAIN_DVS_MAIN_DVS_RESULT_RESULT, base->DVS_RESULT);
    return ((result_raw * DTS_SCALE_UP) / DVS_NOMINAL) / DTS_SCALE_DOWN;
}

#endif /* defined (SRSS_NUM_DVS) && (SRSS_NUM_DVS > 0u) || defined (CY_DOXYGEN) */
#endif /* defined (CY_IP_MXS22SRSS) && defined (SRSS_DTS_PRESENT) && (SRSS_DTS_PRESENT > 0) */

/* [] END OF FILE */
