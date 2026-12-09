/***************************************************************************//**
* \file cy_dts.h
* \version 1.0
*
* \brief
* Provides an API declaration of the DTS driver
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

/**
* \addtogroup group_dts
* \{
* The DTS driver provides an API to configure and access the Die Temperature Sensor (DTS).
* It also provides an API to configure and access the Die Voltage Sensor (DVS) for devices
* that support it.
*
* The functions and other declarations used in this driver are in cy_dts.h.
* You can include cy_pdl.h to get access to all functions and declarations in the PDL.
*
* \section group_dts_features Features
*
* The DTS has an operating range from -40'C to 125'C, with a measurement accuracy of +/-.5'C. 
* The block generates a digital readout that can be converted into the die temperature in
* the region where the block is located. It also features a voltage-sensing function for 
* external input voltage with an external input 0.6V reference.
*
* Temperature-sensing (DTS) mode
* * Accuracy of +/-1.5'C at 12-bit resolution
* * 2.28 ms (max) conversion time (with 12-bit resolution)
* 
* Digital Voltage Sensing (DVS) mode
* * Uses VREF (600mV +/-2.5%)
* * 2.28 ms (max) conversion time (with 12-bit resolution)
*
* DTS enables independent temperature reading in Deep Sleep mode with low conversion energy.
* Applications include,
* * Die temperature monitoring for enhanced security purposes.
* * Bandgap reference dynamic calibration for accuracy improvement.
* * IMO/ILO dynamic calibration for accuracy improvement.
* * Retention LDO versus temperature implementation for current consumption reduction.
* * Battery voltage measurement and monitoring.
*
* \section group_dts_configuration Configuration Considerations
*
* 1. Conversion time doubles for each bit increase in resolution width.  
*    Therefore lower resolutions should be used when higher granularity is not needed.
* 2. Temperature calculation in Celsius T[C] = (RESULT/dts_nominal)-273.15 , where dts_nominal = 4.97 codes/K
* 3. Calculation for upper and lower threshold counts = dts_nominal x (T[C]+273.15), where dts_nominal = 4.97 codes/K
* 4. Conversions only start when the device is in active power mode.
* 5. Conversions in progress when DEEPSLEEP is requested will finish before the device enters DEEPSLEEP.
*
* \section group_dts_more_information More Information
*
* Refer to the technical reference manual (TRM) and the device datasheet.
*
* \section group_dts_changelog Changelog
* <table class="doxtable">
*   <tr><th>Version</th><th>Changes</th><th>Reason for Change</th></tr>
*   <tr>
*     <td>1.0</td>
*     <td>Initial version</td>
*     <td></td>
*   </tr>
* </table>
*
* \defgroup group_dts_macros Macros
* \defgroup group_dts_functions Functions
* \{
*   \defgroup group_dts_functions_temp       Temperature Measurement Functions
*   \defgroup group_dts_functions_volt       Voltage Measurement Functions
*   \defgroup group_dts_functions_interrupt  Port Interrupt Functions
* \}
* \defgroup group_dts_data_structures Data Structures
* \defgroup group_dts_enums Enumerated Types
*/

#if !defined(CY_DTS_H)
#define CY_DTS_H

#include "cy_device.h"

#if defined (CY_IP_MXS22SRSS) && defined (SRSS_DTS_PRESENT) && (SRSS_DTS_PRESENT > 0)

#include <stddef.h>
#include "cy_syslib.h"

#if defined(__cplusplus)
extern "C" {
#endif

/** \addtogroup group_dts_macros
* \{
*/

/** Driver major version */
#define CY_DTS_DRV_VERSION_MAJOR       1

/** Driver minor version */
#define CY_DTS_DRV_VERSION_MINOR       0

/** DTS driver ID */
#define CY_DTS_ID CY_PDL_DRV_ID(CY_PDL_RSLT_MODULE_DTS)

/** \} group_dts_macros */


/***************************************
*       Enumerations
***************************************/
/**
* \addtogroup group_dts_enums
* \{
*/

/** DTS Driver error codes */
typedef enum
{
    CY_DTS_SUCCESS          = 0x00U,                                    /**< Returned successful */
    CY_DTS_UNSUPPORTED      = CY_DTS_ID | CY_PDL_STATUS_ERROR | 0x01U,  /**< Operation is not supported */
    CY_DTS_CONV_IN_PROGRESS = CY_DTS_ID | CY_PDL_STATUS_ERROR | 0x02U,  /**< Conversion is in progress */
} cy_en_dts_status_t;

/** DTS conversion modes */
typedef enum
{
    CY_DTS_SINGLE                 = 0x00U, /**< Single conversion initiated by SW write */
    CY_DTS_CONTINUOUS             = 0x01U, /**< Continuous conversion when in active power mode */
    CY_DTS_OPPORTUNISTIC          = 0x02U, /**< Opportunistic single conversion when in active power mode */
    CY_DTS_PERIODIC_OPPORTUNISTIC = 0x03U, /**< Periodic opportunistic mode triggered by timer after next wake-up */
    CY_DTS_PERIODIC_DUTYCYCLED    = 0x04U, /**< Periodic (duty cycled) mode with wake-up triggered by timer */
} cy_en_dts_mode_t;

/** DTS ADC resolution */
typedef enum
{
    CY_DTS_RESOLUTION_12_BIT      = 0x00U, /**< 12-bit ADC resolution */
    CY_DTS_RESOLUTION_11_BIT      = 0x01U, /**< 11-bit ADC resolution */
    CY_DTS_RESOLUTION_10_BIT      = 0x02U, /**< 10-bit ADC resolution */
    CY_DTS_RESOLUTION_9_BIT       = 0x03U, /**< 9-bit ADC resolution */
    CY_DTS_RESOLUTION_8_BIT       = 0x04U, /**< 8-bit ADC resolution */
} cy_en_dts_resolution_t;

/** \} group_dts_enums */


/***************************************
*       Configuration Structures
***************************************/

/**
* \addtogroup group_dts_data_structures
* \{
*/

/** This structure is used to initialize a DTS */
typedef struct
{
    cy_en_dts_mode_t       mode;           /**< DTS conversion mode */
    cy_en_dts_resolution_t resolution;     /**< DTS ADC resolution */
    uint16_t               upperLimit;     /**< DTS upper threshold limit */
    uint16_t               lowerLimit;     /**< DTS lower threshold limit */
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
    uint32_t               period;         /**< Counter period value. Max period with SRSS_DTS_CNTR_WIDTH=18 (2^18 / 32.768kHz = 8 seconds) */
#endif
} cy_stc_dts_config_t;

/** \} group_dts_data_structures */

/***************************************
*        Constants
***************************************/

/** \cond INTERNAL */

#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1))
#define CY_DTS_PERIOD_MAX                   ((uint32_t)(1UL << SRSS_DTS_CNTR_WIDTH)) /* period count = 2^width */
#define CY_DTS_IS_PERIOD_VALID(period)      (period < CY_DTS_PERIOD_MAX)
#endif /* (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) */

#define CY_DTS_THRESHOLD_MAX                (DTS_MAIN_DTS_THERMAL_THRESHOLDS_UPPER_THRESHOLD_Msk + 1UL)
#define CY_DTS_IS_THRESHOLD_VALID(limit)    (limit < CY_DTS_THRESHOLD_MAX)

#define DTS_NOMINAL     (4970UL)    /* dts_gnom=4.97 codes/K */
#define DTS_KELVIN      (273150)    /* 273.15 Kelvin x 1000 */
#define DTS_SCALE_UP    (1000000UL) /* 1000 x 1000 scale up to avoid floating point operation */
#define DTS_SCALE_DOWN  (1000UL)    /* 1000 scale down to avoid floating point operation */
#define DVS_NOMINAL     (5973UL)    /* dvs_gnom= 5.973 codes/K */

#define CY_DTS_VOLT_INTR_CONV_DONE_x(num)   ((uint32_t)(1UL << (DTS_MAIN_DTS_INTR_DVS_CONV_DONE_Pos + num)) & DTS_MAIN_DTS_INTR_DVS_CONV_DONE_Msk) /**< Instance x Voltage conversion complete */
#define CY_DTS_VOLT_INTR_WARN_LOW_x(num)    ((uint32_t)(1UL << (DTS_MAIN_DTS_INTR_DVS_WARN_LOW_Pos + num)) & DTS_MAIN_DTS_INTR_DVS_WARN_LOW_Msk)/**< Instance x Low voltage warning interrupt */
#define CY_DTS_VOLT_INTR_WARN_HIGH_x(num)   ((uint32_t)(1UL << (DTS_MAIN_DTS_INTR_DVS_WARN_HIGH_Pos + num)) & DTS_MAIN_DTS_INTR_DVS_WARN_HIGH_Msk) /**< Instance x High voltage warning interrupt */

/** \endcond */


/***************************************
*        Function Constants
***************************************/

/**
* \addtogroup group_dts_macros
* \{
*/

/**
* \defgroup group_dts_interrupt Interrupt sources
* \{
* Constants used in interrupt sources
*/
#define CY_DTS_TEMP_INTR_CONV_DONE   (DTS_MAIN_DTS_INTR_DTS_CONV_DONE_Msk) /**< Temperature conversion complete */
#define CY_DTS_TEMP_INTR_WARN_LOW    (DTS_MAIN_DTS_INTR_DTS_WARN_LOW_Msk) /**< Low Temperature Warning interrupt */
#define CY_DTS_TEMP_INTR_WARN_HIGH   (DTS_MAIN_DTS_INTR_DTS_WARN_HIGH_Msk) /**< High Temperature Warning interrupt */
#define CY_DTS_VOLT_INTR_CONV_DONE   CY_DTS_VOLT_INTR_CONV_DONE_x(0) /**< Voltage conversion complete */
#define CY_DTS_VOLT_INTR_WARN_LOW    CY_DTS_VOLT_INTR_WARN_LOW_x(0) /**< Low voltage warning interrupt */
#define CY_DTS_VOLT_INTR_WARN_HIGH   CY_DTS_VOLT_INTR_WARN_HIGH_x(0) /**< High voltage warning interrupt */
/** \} */

/** \} group_dts_macros */

/***************************************
*        Function Prototypes
***************************************/

/**
* \addtogroup group_dts_functions
* \{
*/

/**
* \addtogroup group_dts_functions_temp
* \{
*/
cy_en_dts_status_t Cy_DTS_TempInit (DTS_MAIN_Type *base, cy_stc_dts_config_t *config);
cy_en_dts_status_t Cy_DTS_TempStart (DTS_MAIN_Type *base);
cy_en_dts_status_t Cy_DTS_TempStop (DTS_MAIN_Type *base);
int32_t Cy_DTS_TempGetResult (DTS_MAIN_Type *base);
__STATIC_INLINE bool Cy_DTS_TempIsBusy (DTS_MAIN_Type *base);
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) || defined (CY_DOXYGEN)
__STATIC_INLINE void Cy_DTS_TempSetPeriod (DTS_MAIN_Type *base, uint32_t period);
__STATIC_INLINE uint32_t Cy_DTS_TempGetPeriod (DTS_MAIN_Type *base);
#endif 
/** \} group_dts_functions_temp */

#if defined (SRSS_NUM_DVS) && (SRSS_NUM_DVS > 0u) || defined (CY_DOXYGEN)

/**
* \addtogroup group_dts_functions_volt
* \{
*/
cy_en_dts_status_t Cy_DTS_VoltInit (DTS_MAIN_DVS_MAIN_Type *base, cy_stc_dts_config_t *config);
cy_en_dts_status_t Cy_DTS_VoltStart (DTS_MAIN_DVS_MAIN_Type *base);
cy_en_dts_status_t Cy_DTS_VoltStop (DTS_MAIN_DVS_MAIN_Type *base);
uint32_t Cy_DTS_VoltGetResult (DTS_MAIN_DVS_MAIN_Type *base);
__STATIC_INLINE bool Cy_DTS_VoltIsBusy (DTS_MAIN_DVS_MAIN_Type *base);
#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) || defined (CY_DOXYGEN)
__STATIC_INLINE void Cy_DTS_VoltSetPeriod (DTS_MAIN_DVS_MAIN_Type *base, uint32_t period);
__STATIC_INLINE uint32_t Cy_DTS_VoltGetPeriod (DTS_MAIN_DVS_MAIN_Type *base);
#endif
/** \} group_dts_functions_volt */

#endif /* defined (SRSS_NUM_DVS) && (SRSS_NUM_DVS > 0u) || defined (CY_DOXYGEN) */

/**
* \addtogroup group_dts_functions_interrupt
* \{
*/
__STATIC_INLINE uint32_t Cy_DTS_GetInterruptStatus(DTS_MAIN_Type *base);
__STATIC_INLINE void Cy_DTS_ClearInterrupt(DTS_MAIN_Type *base, uint32_t interrupt);
__STATIC_INLINE void Cy_DTS_SetInterruptMask(DTS_MAIN_Type *base, uint32_t interrupt);
__STATIC_INLINE uint32_t Cy_DTS_GetInterruptMask(DTS_MAIN_Type *base);
__STATIC_INLINE uint32_t Cy_DTS_GetInterruptStatusMasked(DTS_MAIN_Type *base);
__STATIC_INLINE void Cy_DTS_SetInterrupt(DTS_MAIN_Type *base, uint32_t interrupt);
/** \} group_dts_functions_interrupt */

/**
* \addtogroup group_dts_functions_temp
* \{
*/

/*******************************************************************************
* Function Name: Cy_DTS_TempIsBusy
****************************************************************************//**
*
* Check the temperature measurement status
*
* \param base
* Pointer to structure describing registers
*
* \return
* Temperature measurement status
*
*******************************************************************************/
__STATIC_INLINE bool Cy_DTS_TempIsBusy (DTS_MAIN_Type *base)
{
    return _FLD2BOOL(DTS_MAIN_DTS_STATUS_BUSY, base->DTS_STATUS);
}

#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) || defined (CY_DOXYGEN)

/*******************************************************************************
* Function Name: Cy_DTS_TempSetPeriod
****************************************************************************//**
*
* Set the period value for temperature measurement (triggers wakeup from Deepsleep)
*
* Max period with SRSS_DTS_CNTR_WIDTH=18 (2^18 / 32.768kHz = 8 seconds)
*
* \param base
* Pointer to structure describing registers
*
* \param period
* Period value in counts
*
* \note
* Requires a DTS counter.
*
*******************************************************************************/
__STATIC_INLINE void Cy_DTS_TempSetPeriod (DTS_MAIN_Type *base, uint32_t period)
{
    CY_ASSERT_L2(CY_DTS_IS_PERIOD_VALID(period));
    base->DTS_TIMER_CTL = (base->DTS_TIMER_CTL & ~DTS_MAIN_DTS_TIMER_CTL_PERIOD_Msk) |
                          _VAL2FLD(DTS_MAIN_DTS_TIMER_CTL_PERIOD, period);
}

/*******************************************************************************
* Function Name: Cy_DTS_TempGetPeriod
****************************************************************************//**
*
* Get the period value for temperature measurement.
*
* Max period with SRSS_DTS_CNTR_WIDTH=18 (2^18 / 32.768kHz = 8 seconds)
*
* \note
* Requires a DTS counter.
*
* \param base
* Pointer to structure describing registers
*
* \return
* Period value in counts
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_DTS_TempGetPeriod (DTS_MAIN_Type *base)
{
    return _FLD2VAL(DTS_MAIN_DTS_TIMER_CTL_PERIOD, base->DTS_TIMER_CTL);
}

#endif /* (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) || defined (CY_DOXYGEN) */

/** \} group_dts_functions_temp */


#if defined (SRSS_NUM_DVS) && (SRSS_NUM_DVS > 0u) || defined (CY_DOXYGEN)

/**
* \addtogroup group_dts_functions_volt
* \{
*/

/*******************************************************************************
* Function Name: Cy_DTS_VoltIsBusy
****************************************************************************//**
*
* Check the voltage measurement status
*
* \param base
* Pointer to structure describing registers
*
* \return
* Whether the voltage measurement is busy
*
*******************************************************************************/
__STATIC_INLINE bool Cy_DTS_VoltIsBusy (DTS_MAIN_DVS_MAIN_Type *base)
{
    return _FLD2BOOL(DTS_MAIN_DVS_MAIN_DVS_STATUS_BUSY, base->DVS_STATUS);
}

#if (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) || defined (CY_DOXYGEN)

/*******************************************************************************
* Function Name: Cy_DTS_VoltSetPeriod
****************************************************************************//**
*
* Set the period value for voltage measurement (triggers wakeup from Deepsleep)
*
* Max period with SRSS_DTS_CNTR_WIDTH=18 (2^18 / 32.768kHz = 8 seconds)
*
* \param base
* Pointer to structure describing registers
*
* \param period
* Period value in counts
*
* \note
* Requires a DTS counter.
*
*******************************************************************************/
__STATIC_INLINE void Cy_DTS_VoltSetPeriod (DTS_MAIN_DVS_MAIN_Type *base, uint32_t period)
{
    CY_ASSERT_L2(CY_DTS_IS_PERIOD_VALID(period));
    base->DVS_TIMER_CTL = (base->DVS_TIMER_CTL & ~DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_PERIOD_Msk) |
                          _VAL2FLD(DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_PERIOD, period);
}

/*******************************************************************************
* Function Name: Cy_DTS_VoltGetPeriod
****************************************************************************//**
*
* Get the period value for voltage measurement.
*
* Max period with SRSS_DTS_CNTR_WIDTH=18 (2^18 / 32.768kHz = 8 seconds)
*
* \param base
* Pointer to structure describing registers
*
* \note
* Requires a DTS counter.
*
* \return
* Period value in counts
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_DTS_VoltGetPeriod (DTS_MAIN_DVS_MAIN_Type *base)
{
    return _FLD2VAL(DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_PERIOD, base->DVS_TIMER_CTL);
}

#endif /* (defined (SRSS_DTS_CNTR_WIDTH) && (SRSS_DTS_CNTR_WIDTH > 1)) || defined (CY_DOXYGEN) */
/** \} group_dts_functions_volt */

#endif /* defined (SRSS_NUM_DVS) && (SRSS_NUM_DVS > 0u) || defined (CY_DOXYGEN) */


/**
* \addtogroup group_dts_functions_interrupt
* \{
*/

/*******************************************************************************
* Function Name: Cy_DTS_GetInterruptStatus
****************************************************************************//**
*
* Returns the DTS interrupt status.
*
* \param base
* Pointer to structure describing registers
*
* \return
* The status of DTS interrupt. Options are detailed in \ref group_dts_interrupt macros
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_DTS_GetInterruptStatus(DTS_MAIN_Type *base)
{
    return base->DTS_INTR;
}

/*******************************************************************************
* Function Name: Cy_DTS_ClearInterrupt
****************************************************************************//**
*
* Clears the DTS interrupt status.
*
* \param base
* Pointer to structure describing registers
*
* \param interrupt
* The interrupt value. Options are detailed in \ref group_dts_interrupt macros
*
*******************************************************************************/
__STATIC_INLINE void Cy_DTS_ClearInterrupt(DTS_MAIN_Type *base, uint32_t interrupt)
{
    base->DTS_INTR = interrupt;
    /* This dummy reading is necessary here. It provides a guarantee that the 
    interrupt is cleared at returning from this function. */
    (void) base->DTS_INTR;
}

/*******************************************************************************
* Function Name: Cy_DTS_SetInterruptMask
****************************************************************************//**
*
* Sets the DTS interrupt mask.
*
* \param base
* Pointer to structure describing registers
*
* \param interrupt
* The interrupt mask value. Options are detailed in \ref group_dts_interrupt macros
*
*******************************************************************************/
__STATIC_INLINE void Cy_DTS_SetInterruptMask(DTS_MAIN_Type *base, uint32_t interrupt)
{
    base->DTS_INTR_MASK = interrupt;
}

/*******************************************************************************
* Function Name: Cy_DTS_GetInterruptMask
****************************************************************************//**
*
* Gets the DTS interrupt mask.
*
* \param base
* Pointer to structure describing registers
*
* \return
* The interrupt mask value. Options are detailed in \ref group_dts_interrupt macros
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_DTS_GetInterruptMask(DTS_MAIN_Type *base)
{
    return base->DTS_INTR_MASK;
}

/*******************************************************************************
* Function Name: Cy_DTS_GetInterruptStatusMasked
****************************************************************************//**
*
* Returns the logical AND of the corresponding INTR and INTR_MASK fields
* in a single-load operation for the DTS interrupt.
*
* \param base
* Pointer to structure describing registers
*
* \return
* The interrupt status masked with configured mask value.
* Options are detailed in \ref group_dts_interrupt macros
*
*******************************************************************************/
__STATIC_INLINE uint32_t Cy_DTS_GetInterruptStatusMasked(DTS_MAIN_Type *base)
{
    return base->DTS_INTR_MASKED;
}

/*******************************************************************************
* Function Name: Cy_DTS_SetInterrupt
****************************************************************************//**
*
* Sets the DTS interrupt directly through CPU register write.
*
* \param base
* Pointer to structure describing registers
*
* \param interrupt
* The interrupt value. Options are detailed in \ref group_dts_interrupt macros
*
*******************************************************************************/
__STATIC_INLINE void Cy_DTS_SetInterrupt(DTS_MAIN_Type *base, uint32_t interrupt)
{
    base->DTS_INTR_SET = interrupt;
}

/** \} group_dts_functions_interrupt */

/** \} group_dts_functions */

#if defined(__cplusplus)
}
#endif

#endif /* defined (CY_IP_MXS22SRSS) && defined (SRSS_DTS_PRESENT) && (SRSS_DTS_PRESENT > 0) */

#endif /* CY_DTS_H */

/** \} group_dts */

/* [] END OF FILE */
