/***************************************************************************//**
* \file system_psb3xxx.c
* \version 1.0
*
* \brief Device system header implementation file.
*
********************************************************************************
* \copyright
* Copyright 2016-2025 Cypress Semiconductor Corporation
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

#include <stdbool.h>
#include "system_cat1e.h"
#include "cy_syslib.h"
#include "cy_sysclk.h"
#include "cy_syspm_pdcm.h"

/*******************************************************************************
* SystemCoreClockUpdate()
*******************************************************************************/

/** Default HFClk frequency in Hz */
#define CY_CLK_HFCLK0_FREQ_HZ_DEFAULT       (24000000UL)

/** Default PeriClk frequency in Hz */
#define CY_CLK_PERICLK_FREQ_HZ_DEFAULT      (24000000UL)

/** Default system core frequency in Hz */
#define CY_CLK_SYSTEM_FREQ_HZ_DEFAULT       (24000000UL)

/** Holds the CLK_HF0 system core clock. */
uint32_t SystemCoreClock = CY_CLK_SYSTEM_FREQ_HZ_DEFAULT;

/** Holds the HFClk0 clock frequency. Updated by /ref SystemCoreClockUpdate(). */
uint32_t cy_Hfclk0FreqHz  = CY_CLK_HFCLK0_FREQ_HZ_DEFAULT;

/** Holds the PeriClk clock frequency. Updated by /ref SystemCoreClockUpdate(). */
uint32_t cy_PeriClkFreqHz = CY_CLK_PERICLK_FREQ_HZ_DEFAULT;

/** Holds the AHB frequency. Updated by /ref SystemCoreClockUpdate(). */
uint32_t cy_AhbFreqHz = CY_CLK_SYSTEM_FREQ_HZ_DEFAULT;

/*******************************************************************************
* SystemCoreClockUpdate (void)
*******************************************************************************/

/* Do not use these definitions directly in your application */
#define CY_DELAY_MS_OVERFLOW_THRESHOLD  (0x8000u)
#define CY_DELAY_1K_THRESHOLD           (1000u)
#define CY_DELAY_1K_MINUS_1_THRESHOLD   (CY_DELAY_1K_THRESHOLD - 1u)
#define CY_DELAY_1M_THRESHOLD           (1000000u)
#define CY_DELAY_1M_MINUS_1_THRESHOLD   (CY_DELAY_1M_THRESHOLD - 1u)
uint32_t cy_delayFreqHz   = CY_CLK_SYSTEM_FREQ_HZ_DEFAULT;

uint32_t cy_delayFreqKhz  = (CY_CLK_SYSTEM_FREQ_HZ_DEFAULT + CY_DELAY_1K_MINUS_1_THRESHOLD) /
                            CY_DELAY_1K_THRESHOLD;

uint32_t cy_delayFreqMhz  = ((CY_CLK_SYSTEM_FREQ_HZ_DEFAULT + CY_DELAY_1M_MINUS_1_THRESHOLD) /
                            CY_DELAY_1M_THRESHOLD);

/* SRSS_PWR_TRIM_BOD_CTL.BOD_DS_DC_OFF[26:24]: BOD deepsleep duty-cycle-off
 * control. Cleared to 0 to keep the BOD enabled during deepsleep. */
#define SRSS_PWR_TRIM_BOD_CTL_BOD_DS_DC_OFF_Msk     (0x07000000UL)

#if defined(CY_PDL_TZ_ENABLED)
/*******************************************************************************
* Function Name: System_ConfigureOpmacPwmProfiles
****************************************************************************//**
*
* Configures the OPMAC profiles to PWM mode for better power efficiency.
*
*******************************************************************************/
static void System_ConfigureOpmacPwmProfiles(void)
{
    /* Fields to overwrite. CORE_INDEX is intentionally excluded so its
     * default (reset/trim) value is retained.
     */
    static const uint32_t PROFILE_MSK = OPMAC_MAIN_DEVICE_DECODE_PROFILE_INDEX_Msk |
                                        OPMAC_MAIN_DEVICE_DECODE_PROFILE_LOAD_Msk  |
                                        OPMAC_MAIN_DEVICE_DECODE_PROFILE_MODE_Msk;

    static const uint32_t PROFILE_PWM = _VAL2FLD(OPMAC_MAIN_DEVICE_DECODE_PROFILE_INDEX, 5UL)      | /* 1.02V */
                                        _VAL2FLD(OPMAC_MAIN_DEVICE_DECODE_PROFILE_LOAD, 4UL)       | /* 20 mA */
                                        _VAL2FLD(OPMAC_MAIN_DEVICE_DECODE_PROFILE_MODE, 7UL);        /* PWM mode */

    OPMAC_MAIN_DEVICE0_DECODE0->PROFILE = (OPMAC_MAIN_DEVICE0_DECODE0->PROFILE & ~PROFILE_MSK) | PROFILE_PWM;
    OPMAC_MAIN_DEVICE0_DECODE1->PROFILE = (OPMAC_MAIN_DEVICE0_DECODE1->PROFILE & ~PROFILE_MSK) | PROFILE_PWM;
    OPMAC_MAIN_DEVICE0_DECODE2->PROFILE = (OPMAC_MAIN_DEVICE0_DECODE2->PROFILE & ~PROFILE_MSK) | PROFILE_PWM;
    OPMAC_MAIN_DEVICE1_DECODE0->PROFILE = (OPMAC_MAIN_DEVICE1_DECODE0->PROFILE & ~PROFILE_MSK) | PROFILE_PWM;
    OPMAC_MAIN_DEVICE1_DECODE1->PROFILE = (OPMAC_MAIN_DEVICE1_DECODE1->PROFILE & ~PROFILE_MSK) | PROFILE_PWM;

    OPMAC_MAIN->MODE_LOAD_THRESHOLD = 0UL;
    OPMAC_MAIN->DS_PROFILE = 0UL;
}
#endif /* defined(CY_PDL_TZ_ENABLED) */

void SystemInit_CAT1E_CM33(void)
{
#if defined(CY_PDL_TZ_ENABLED)
    Cy_SysClk_ClkHfSetDivider(0U, CY_SYSCLK_CLKHF_NO_DIVIDE);

    /* Release reset for all groups IP except group 0 and group 3 (BTSS) */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(1, CY_SYSCLK_PERI_GROUP_SL_CTL2, 0x0U); /* typecast void to suppress a compiler warning about unused return value */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(2, CY_SYSCLK_PERI_GROUP_SL_CTL2, 0x0U); /* typecast void to suppress a compiler warning about unused return value */

    (void)Cy_SysClk_PeriGroupSetSlaveCtl(1, CY_SYSCLK_PERI_GROUP_SL_CTL, 0xFFFFFFFFU); /* typecast void to suppress a compiler warning about unused return value */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(2, CY_SYSCLK_PERI_GROUP_SL_CTL, 0xFFFFFFFFU); /* typecast void to suppress a compiler warning about unused return value */

    /* Low-power optimizations */
    CY_SET_REG32(SRSS_CLK_WCO_TEST, SRSS_CLK_WCO_TEST_ECO_AUX_DIS);
    /* Keep the BOD enabled in deepsleep: clear only BOD_DS_DC_OFF[26:24],
     * preserving all other fields at their current value. */
    CY_SET_REG32(SRSS_PWR_TRIM_BOD_CTL,
                 CY_GET_REG32(SRSS_PWR_TRIM_BOD_CTL) & ~SRSS_PWR_TRIM_BOD_CTL_BOD_DS_DC_OFF_Msk);
#endif /* defined(CY_PDL_TZ_ENABLED) */

    Cy_PDL_Init(CY_DEVICE_CFG);
    Cy_SystemInit();

#if defined(CY_PDL_TZ_ENABLED)
    System_ConfigureOpmacPwmProfiles();
#endif /* defined(CY_PDL_TZ_ENABLED) */

#if !defined(COMPONENT_NON_SECURE_DEVICE)
    SystemCoreClockUpdate();
#endif /* !defined(COMPONENT_NON_SECURE_DEVICE) */
}

#define CY_NVIC_REG_COUNT               CY_SYSLIB_DIV_ROUNDUP(MXCM33_SYSTEM_INT_NR, 32) /* NVIC.ISER register is 32 bit and each bit corresponds to an IRQ */
#define CY_NVIC_IPR_REG_COUNT           MXCM33_SYSTEM_INT_NR /* NVIC.IPR register is 8 bit and each register corresponds to an IRQ */

uint32_t nvicStoreRestore[CY_NVIC_REG_COUNT];
uint32_t nvicIPRStoreRestore[CY_NVIC_IPR_REG_COUNT];
uint32_t scbSHPR3StoreRestore;
#define SCB_SHPR3_REG     ( *( ( volatile uint32_t * ) 0xe000ed20 ) )

/*******************************************************************************
* Function Name: System_Store_NVIC_Reg
****************************************************************************//**
*
* Stores the NVIC register before Deepsleep RAM:
*
*******************************************************************************/
CY_SECTION_RAMFUNC_BEGIN
void System_Store_NVIC_Reg(void)
{
    for (uint8_t idx = 0; idx < CY_NVIC_REG_COUNT; idx++)
    {
        nvicStoreRestore[idx] = NVIC->ISER[idx];
    }

    for (uint8_t idx = 0; idx < CY_NVIC_IPR_REG_COUNT; idx++)
    {
        nvicIPRStoreRestore[idx] = NVIC->IPR[idx];
    }

    scbSHPR3StoreRestore = SCB_SHPR3_REG;
}
CY_SECTION_RAMFUNC_END


/*******************************************************************************
* Function Name: System_Restore_NVIC_Reg
****************************************************************************//**
*
* Restores the NVIC register After Deepsleep RAM Wakeup i.e. Warmboot:
*
*******************************************************************************/
CY_SECTION_RAMFUNC_BEGIN
void System_Restore_NVIC_Reg(void)
{
    for (uint8_t idx = 0; idx < CY_NVIC_REG_COUNT; idx++)
    {
        NVIC->ISER[idx] = nvicStoreRestore[idx];
    }

    for (uint8_t idx = 0; idx < CY_NVIC_IPR_REG_COUNT; idx++)
    {
        NVIC->IPR[idx] = nvicIPRStoreRestore[idx];
    }

    SCB_SHPR3_REG = scbSHPR3StoreRestore;
}
CY_SECTION_RAMFUNC_END

CY_SECTION_RAMFUNC_BEGIN
/*******************************************************************************
* Function Name: SystemInit_Warmboot_CAT1E_CM33
****************************************************************************//**
*
* Prepares the system to work after warmboot:
* - Intializes Vector Table
* - Enables all the IP's through Slave Control Registers
* - Unfreezes the IO's
*
*******************************************************************************/
void SystemInit_Warmboot_CAT1E_CM33()
{
    #if defined(CY_PDL_TZ_ENABLED)
    SCB->VTOR = (uint32_t)__s_vector_table_rw;
    #else
    SCB->VTOR = (uint32_t)__ns_vector_table_rw;
    #endif

#if defined(CY_PDL_TZ_ENABLED)
    /* Release reset for all groups IP except group 0 */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(1, CY_SYSCLK_PERI_GROUP_SL_CTL2, 0x0U); /* typecast void to suppress a compiler warning about unused return value */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(2, CY_SYSCLK_PERI_GROUP_SL_CTL2, 0x0U); /* typecast void to suppress a compiler warning about unused return value */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(3, CY_SYSCLK_PERI_GROUP_SL_CTL2, 0x0U); /* typecast void to suppress a compiler warning about unused return value */

    (void)Cy_SysClk_PeriGroupSetSlaveCtl(1, CY_SYSCLK_PERI_GROUP_SL_CTL, 0xFFFFFFFFU); /* typecast void to suppress a compiler warning about unused return value */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(2, CY_SYSCLK_PERI_GROUP_SL_CTL, 0xFFFFFFFFU); /* typecast void to suppress a compiler warning about unused return value */
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(3, CY_SYSCLK_PERI_GROUP_SL_CTL, 0xFFFFFFFFU); /* typecast void to suppress a compiler warning about unused return value */

    /* Low-power optimizations */
    CY_SET_REG32(SRSS_CLK_WCO_TEST, SRSS_CLK_WCO_TEST_ECO_AUX_DIS);
    /* Keep the BOD enabled in deepsleep: clear only BOD_DS_DC_OFF[26:24],
     * preserving all other fields at their current value. */
    CY_SET_REG32(SRSS_PWR_TRIM_BOD_CTL,
                 CY_GET_REG32(SRSS_PWR_TRIM_BOD_CTL) & ~SRSS_PWR_TRIM_BOD_CTL_BOD_DS_DC_OFF_Msk);
    System_ConfigureOpmacPwmProfiles();

    if (Cy_SysPm_IoIsFrozen())
    {
        Cy_SysPm_IoUnfreeze();
    }
#endif /* defined(CY_PDL_TZ_ENABLED) */

    cy_WakeupFromWarmBootStatus = true;
}
CY_SECTION_RAMFUNC_END

void SystemInit(void)
{
    SystemInit_CAT1E_CM33();
};

/*******************************************************************************
* Function Name: Cy_SystemInit
****************************************************************************//**
*
* The function is called during device startup.
*
*******************************************************************************/
__WEAK void Cy_SystemInit(void)
{
     /* Empty weak function.
     */
    __NOP(); /* No operation */
}

/*******************************************************************************
* Function Name: SystemCoreClockUpdate
*******************************************************************************/
void SystemCoreClockUpdate (void)
{
    uint32_t pathFreqHz;
    uint32_t clkHfPath;

    /* Get frequency for the high-frequency clock # 0 */
    clkHfPath = CY_SYSCLK_CLK_CORE_HF_PATH_NUM;

    pathFreqHz = Cy_SysClk_ClkHfGetFrequency(clkHfPath);

    SystemCoreClock = pathFreqHz;

    cy_Hfclk0FreqHz = pathFreqHz;

    cy_PeriClkFreqHz = pathFreqHz;

    cy_AhbFreqHz = pathFreqHz;

    /* Sets clock frequency for Delay API */
    cy_delayFreqHz = SystemCoreClock;
    cy_delayFreqMhz = (uint32_t)((cy_delayFreqHz + CY_DELAY_1M_MINUS_1_THRESHOLD) / CY_DELAY_1M_THRESHOLD);
    cy_delayFreqKhz = (cy_delayFreqHz + CY_DELAY_1K_MINUS_1_THRESHOLD) / CY_DELAY_1K_THRESHOLD;
}

/*******************************************************************************
* Function Name: SystemCoreClockSetup
*******************************************************************************/
void SystemCoreClockSetup (uint32_t systemCoreClk_freq_hz, uint32_t ahb_freq_hz)
{
    SystemCoreClock = systemCoreClk_freq_hz;

    /* Sets clock frequency for Delay API */
    cy_delayFreqHz = SystemCoreClock;
    cy_delayFreqMhz = (uint32_t)((cy_delayFreqHz + CY_DELAY_1M_MINUS_1_THRESHOLD) / CY_DELAY_1M_THRESHOLD);
    cy_delayFreqKhz = (cy_delayFreqHz + CY_DELAY_1K_MINUS_1_THRESHOLD) / CY_DELAY_1K_THRESHOLD;

    cy_AhbFreqHz = ahb_freq_hz;
}