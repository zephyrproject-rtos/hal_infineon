/***************************************************************************//**
* \file system_cat1e.h
* \version 1.0
*
* \brief CAT1E Device system header file.
*
********************************************************************************
* \copyright
* Copyright 2016-2024 Cypress Semiconductor Corporation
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


#ifndef _SYSTEM_CAT1E_H_
#define _SYSTEM_CAT1E_H_

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
* Include files
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#define CY_SYSTEM_CPU_M33          1UL

/*******************************************************************************
* Global preprocessor symbols/macros ('define')
*******************************************************************************/

/**
* \addtogroup group_system_config_system_macro_cm33
* \{
*/
#if (CY_SYSTEM_CPU_M33 == 1UL) || defined(CY_DOXYGEN)
    /** The Cortex-M33 startup driver identifier */
    #define CY_STARTUP_M33_ID               ((uint32_t)((uint32_t)((0x0EU) & 0x3FFFU) << 18U))
#endif /* (CY_SYSTEM_CPU_M33 == 1UL) */
/** \} group_system_config_system_macro_cm33 */

/**
 * \brief Initializes the system.
 *
 * This function is responsible for performing the necessary system initialization
 * at startup. It is typically called before main() and sets up system clocks,
 * memory, and other core hardware features.
 */
void SystemInit(void);

/**
 * \brief Performs warm boot initialization for CAT1E CM33.
 *
 * This function is called during a warm boot sequence to reinitialize
 * system components specific to the CAT1E CM33 core.
 */
extern void SystemInit_Warmboot_CAT1E_CM33(void);

/**
 * \brief Stores the current NVIC register state.
 *
 * This function saves the current state of the Nested Vectored Interrupt Controller (NVIC)
 * registers, which can be restored later, for example, after a low-power mode or reset.
 */
extern void System_Store_NVIC_Reg(void);

/**
 * \brief Restores the NVIC register state.
 *
 * This function restores the NVIC registers from a previously saved state,
 * typically after waking up from a low-power mode or reset.
 */
extern void System_Restore_NVIC_Reg(void);

/**
 * \brief Initializes the CAT1E CM33 system.
 *
 * This function performs system initialization specific to the CAT1E CM33 core.
 */
extern void SystemInit_CAT1E_CM33(void);

/** 
 * \brief Update information about system clocks.
 *
 * Gets core clock frequency and updates /ref SystemCoreClock,
 * and /ref cy_AhbFreqHz.
 *
 * Updates global variables used by the Cy_SysLib_Delay(),
 * Cy_SysLib_DelayUs(), and Cy_SysLib_DelayCycles().
 */
extern void SystemCoreClockUpdate(void);

/** 
 * \brief Performs custom system initialization.
 *
 * The function is called during device startup. This is a weak function that
 * by default does nothing. It can be overridden to add custom steps to SystemInit
 */
extern void Cy_SystemInit(void);

/** 
 * \brief Populates system clock frequency variables with the provided values.
 * Sets the startup clock frequencies of /ref SystemCoreClock,
 * and /ref cy_AhbFreqHz variables.
 *
 * \param systemCoreClk_freq_hz
 * Frequency in Hz for the System Core Clock (e.g. Cortex-M33)
 *
 * \param ahb_freq_hz
 * Frequency in Hz of the AHB source
 *
 * \note This API does not take into account any run-time clock frequency updates.
 * Should any updates occur, /ref SystemCoreClockUpdate must be called afterwards
 * on the CM33_NS.
 */
extern void SystemCoreClockSetup (uint32_t systemCoreClk_freq_hz, uint32_t ahb_freq_hz);


extern uint32_t cy_delayFreqHz;
extern uint32_t cy_delayFreqKhz;
extern uint32_t cy_delayFreqMhz;

extern uint32_t SystemCoreClock;
extern uint32_t cy_Hfclk0FreqHz;
extern uint32_t cy_PeriClkFreqHz;
extern uint32_t cy_AhbFreqHz;
extern bool cy_WakeupFromWarmBootStatus;

#ifdef __cplusplus
}
#endif

#endif /* _SYSTEM_CAT1E_H_ */


/* [] END OF FILE */



