/***************************************************************************//**
* \file cy_syspm_srip.c
* \version 5.120
*
* This driver provides the source code for API power management.
*
********************************************************************************
* \copyright
(c) 2016-2026, Infineon Technologies AG or an affiliate of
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
#include "cy_sysclk.h"

#if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2)

#include "cy_syspm.h"

#include "cy_syspm_ppu.h"

#include "cy_rram.h"

//#include "cy_secure_services.h"

/*******************************************************************************
*       Internal Functions
*******************************************************************************/


/*******************************************************************************
*       Internal Defines
*******************************************************************************/
/* The wait time for transition into the minimum regulator current mode
*/
#define SET_MIN_CURRENT_MODE_DELAY_US        (1U)

/* The wait delay time that occurs before the active reference is settled.
*  Intermediate delay is used in transition into the normal regulator current
*  mode, it should be two IHO cycles, which is (2 x 1/50000000)
*  = 1 micro second(Approximated)
*/
#define ACT_REF_SETTLE_DELAY_US              (1U)

/* The wait delay time that occurs after the active reference is settled.
*  Final delay is used in transition into the normal regulator current mode
*/
#define SET_NORMAL_CURRENT_MODE_DELAY_US     (1U)

/* The internal define of the tries number in the
* Cy_SysPm_SystemSetMinRegulatorCurrent() function
*/
#define WAIT_DELAY_TRIES                (100U)

/* The 1us-step timeout for the MXS22SRSS v2.x MISCLDO ready (DONE) poll */
#define MISCLDO_READY_TIMEOUT_US             (1000U)

/* The mask to retain the Hibernate power mode status */
#define HIBERNATE_RETAIN_STATUS_MASK         (PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Msk)

/* The mask to unlock the Hibernate power mode */
#define HIBERNATE_UNLOCK_VAL                 ((uint32_t) 0x3Au << PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_UNLOCK_Pos)
/*******************************************************************************
*       Internal Variables
*******************************************************************************/
#if (CY_IP_MXS22SRSS_VERSION_MINOR == 1)
static void Cy_SysPm_GetHibernateWakeupSourcePolarityMask(uint32_t wakeupSource, uint32_t* wakeupSourceMask,uint32_t* polarityMask)
{
    CY_ASSERT_L3(CY_SYSPM_IS_WAKE_UP_SOURCE_VALID(wakeupSource));

    *wakeupSourceMask = 0;
    *polarityMask = 0;

    /* PIN0 */
    if (0U != (wakeupSource & ((uint32_t)CY_SYSPM_HIBERNATE_PIN0_LOW|(uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH)))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_PIN0_MASK;
    }

    /* PIN1 */
    if (0U != (wakeupSource & ((uint32_t)CY_SYSPM_HIBERNATE_PIN1_LOW|(uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH)))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_PIN1_MASK;
    }

	#if (CY_IP_MXS22SRSS_VERSION_MINOR <= 1)//PLEASE REVIEW
    /* PIN2 */
    if (0U != (wakeupSource & ((uint32_t)CY_SYSPM_HIBERNATE_PIN2_LOW|(uint32_t)CY_SYSPM_HIBERNATE_PIN2_HIGH)))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_PIN2_MASK;
    }

    /* PIN3 */
    if (0U != (wakeupSource & ((uint32_t)CY_SYSPM_HIBERNATE_PIN3_LOW|(uint32_t)CY_SYSPM_HIBERNATE_PIN3_HIGH)))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_PIN3_MASK;
    }

    /* BTSS */
    if (0U != (wakeupSource & ((uint32_t)CY_SYSPM_HIBERNATE_BTSS_LOW|(uint32_t)CY_SYSPM_HIBERNATE_BTSS_HIGH)))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_BTSS_MASK;
    }

    /* WDT0 */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_WDT0))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_WDT0_MASK;
    }

    /* WDT1 */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_WDT1))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_WDT1_MASK;
    }
	#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR <= 1) */
    /* RTC */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_RTC_ALARM))
    {
        *wakeupSourceMask |= CY_SYSPM_HIB_WAKEUP_RTC_MASK;
    }

    /* Polarity Mask - PIN0 */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH))
    {
        *polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK;
    }

    /* Polarity Mask - PIN1 */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH))
    {
        *polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK;
    }

	#if (CY_IP_MXS22SRSS_VERSION_MINOR <= 1)
    /* Polarity Mask - PIN2 */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN2_HIGH))
    {
        *polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN2_POLARITY_HIGH_MASK;
    }

    /* Polarity Mask - PIN3 */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN3_HIGH))
    {
        *polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN3_POLARITY_HIGH_MASK;
    }

    /* Polarity Mask - BTSS */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_BTSS_HIGH))
    {
        *polarityMask |= CY_SYSPM_HIB_WAKEUP_BTSS_POLARITY_HIGH_MASK;
    }
	#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR <= 1) */
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR == 1) */
cy_en_syspm_status_t Cy_SysPm_SetSysDeepSleepMode(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    switch(deepSleepMode)
    {
        case CY_SYSPM_MODE_DEEPSLEEP:
        {
                /* PD0 power domains: PD_SRSS, PD_CORESS, PD_MEM, PD_M0SEC, PD_LPPASS, SYSCPUSS */
            #if defined(CY_PPU_PD_SRSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_SRSS_BASE,   (uint32_t)CY_SYSTEM_PD_SRSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_SRSS_BASE */
            #if defined(CY_PPU_PD_CORESS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_CORESS_BASE, (uint32_t)CY_SYSTEM_PD_CORESS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_CORESS_BASE */
            #if defined(CY_PPU_PD_MEM_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_MEM_BASE,    (uint32_t)CY_SYSTEM_PD_MEM_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_MEM_BASE */
            #if defined(CY_PPU_PD_M0SEC_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_M0SEC_BASE,  (uint32_t)CY_SYSTEM_PD_M0SEC_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_M0SEC_BASE */
            #if defined(CY_PPU_PD_LPPASS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_LPPASS_BASE, (uint32_t)CY_SYSTEM_PD_LPPASS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_LPPASS_BASE */

            #if defined(CY_PPU_MAIN_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE, (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_MAIN_BASE */
            #if defined (RAMC_PPU0_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM0_BASE, (uint32_t)CY_SYSTEM_SRAM0_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM1_BASE, (uint32_t)CY_SYSTEM_SRAM1_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined(CY_PPU_SYSCPU_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPU_BASE, (uint32_t)CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_SYSCPU_BASE */
            #if defined(CY_PPU_SYSCPUSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPUSS_BASE, (uint32_t)CY_SYSTEM_SYSCPUSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_SYSCPUSS_BASE */

            #if defined (CY_PPU_RRAM_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_RRAM_BASE, (uint32_t)CY_SYSTEM_RRAM_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined (CY_PPU_BTSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_BTSS_BASE, (uint32_t)CY_SYSTEM_BTSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined (CY_PPU_WIFI_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_WIFI_BASE, (uint32_t)CY_SYSTEM_WIFI_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif


#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR &= ~(SCS_ENABLE_CPPWR_SU10_SU11);
#endif

            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        case CY_SYSPM_MODE_DEEPSLEEP_RAM:
        {
                /* PD0 power domains: PD_SRSS, PD_CORESS, PD_MEM, PD_M0SEC, PD_LPPASS, SYSCPUSS */
            #if defined(CY_PPU_PD_SRSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_SRSS_BASE,   (uint32_t)CY_SYSTEM_PD_SRSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_SRSS_BASE */
            #if defined(CY_PPU_PD_CORESS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_CORESS_BASE, (uint32_t)CY_SYSTEM_PD_CORESS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_CORESS_BASE */
            #if defined(CY_PPU_PD_MEM_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_MEM_BASE,    (uint32_t)CY_SYSTEM_PD_MEM_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_MEM_BASE */
            /* PD_M0SEC is intentionally not updated here: it has a dynamic PPU and no PDCM dependency keeps
             * it ON, so a lower policy would power the idle SE down while the system is still running and
             * hang the device. The application lowers PD_M0SEC via a SysPm DEEPSLEEP_RAM/DEEPSLEEP_OFF
             * callback right before WFI. */
            #if defined(CY_PPU_PD_LPPASS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_LPPASS_BASE, (uint32_t)CY_SYSTEM_PD_LPPASS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_LPPASS_BASE */

            #if defined(CY_PPU_MAIN_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE, (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_MAIN_BASE */
            #if defined (RAMC_PPU0_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM0_BASE, (uint32_t)CY_SYSTEM_SRAM0_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM1_BASE, (uint32_t)CY_SYSTEM_SRAM1_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined(CY_PPU_SYSCPU_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPU_BASE, (uint32_t)CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_SYSCPU_BASE */
            #if defined(CY_PPU_SYSCPUSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPUSS_BASE, (uint32_t)CY_SYSTEM_SYSCPUSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_SYSCPUSS_BASE */

            #if defined (CY_PPU_RRAM_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_RRAM_BASE, (uint32_t)CY_SYSTEM_RRAM_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined (CY_PPU_BTSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_BTSS_BASE, (uint32_t)CY_SYSTEM_BTSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined (CY_PPU_WIFI_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_WIFI_BASE, (uint32_t)CY_SYSTEM_WIFI_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR &= ~(SCS_ENABLE_CPPWR_SU10_SU11);
#endif


#if (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            MEM_CTL_MSCR &= ~(MEMSYSCTL_MSCR_ICACTIVE_Msk);
            MEM_CTL_MSCR &= ~(MEMSYSCTL_MSCR_DCACTIVE_Msk);
            EWIC_EWCI_ASCR &= ~(EWIC_EWIC_ASCR_ASPU_Msk);
#endif

            retVal = CY_SYSPM_SUCCESS;
        }

        break;

        case CY_SYSPM_MODE_DEEPSLEEP_OFF:
        {
                /* PD0 power domains: PD_SRSS, PD_CORESS, PD_MEM, PD_M0SEC, PD_LPPASS, SYSCPUSS */
            #if defined(CY_PPU_PD_SRSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_SRSS_BASE,   (uint32_t)CY_SYSTEM_PD_SRSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_SRSS_BASE */
            #if defined(CY_PPU_PD_CORESS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_CORESS_BASE, (uint32_t)CY_SYSTEM_PD_CORESS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_CORESS_BASE */
            #if defined(CY_PPU_PD_MEM_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_MEM_BASE,    (uint32_t)CY_SYSTEM_PD_MEM_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_MEM_BASE */
            /* PD_M0SEC is intentionally not updated here: it has a dynamic PPU and no PDCM dependency keeps
             * it ON, so a lower policy would power the idle SE down while the system is still running and
             * hang the device. The application lowers PD_M0SEC via a SysPm DEEPSLEEP_RAM/DEEPSLEEP_OFF
             * callback right before WFI. */
            #if defined(CY_PPU_PD_LPPASS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_LPPASS_BASE, (uint32_t)CY_SYSTEM_PD_LPPASS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_LPPASS_BASE */

            #if defined(CY_PPU_MAIN_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE, (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_MAIN_BASE */
                #if defined (RAMC_PPU0_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM0_BASE, (uint32_t)CY_SYSTEM_SRAM0_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM1_BASE, (uint32_t)CY_SYSTEM_SRAM1_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                #endif
            #if defined(CY_PPU_SYSCPU_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPU_BASE, (uint32_t)CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_SYSCPU_BASE */
            #if defined(CY_PPU_SYSCPUSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPUSS_BASE, (uint32_t)CY_SYSTEM_SYSCPUSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_SYSCPUSS_BASE */

            #if defined (CY_PPU_RRAM_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_RRAM_BASE, (uint32_t)CY_SYSTEM_RRAM_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined (CY_PPU_BTSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_BTSS_BASE, (uint32_t)CY_SYSTEM_BTSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif
            #if defined (CY_PPU_WIFI_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_WIFI_BASE, (uint32_t)CY_SYSTEM_WIFI_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR &= ~(SCS_ENABLE_CPPWR_SU10_SU11);
#endif
#if (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            MEM_CTL_MSCR &= ~(MEMSYSCTL_MSCR_ICACTIVE_Msk);
            MEM_CTL_MSCR &= ~(MEMSYSCTL_MSCR_DCACTIVE_Msk);
            EWIC_EWCI_ASCR &= ~(EWIC_EWIC_ASCR_ASPU_Msk);
#endif

            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        default:
            retVal = CY_SYSPM_BAD_PARAM;
        break;
    }
    return retVal;
}

cy_en_syspm_status_t Cy_SysPm_SystemSetMinRegulatorCurrent(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_CANCELED;

    /* Check if the power circuits are ready to enter into regulator minimum
    *  current mode
    */
    if (Cy_SysPm_IsLpmReady())
    {
        SRSS_PWR_CTL2 |= (PWRCTL_MAIN_HV_PWR_CTL2_BGREF_LPMODE_Msk |
                          PWRCTL_MAIN_HV_PWR_CTL2_PORBOD_LPMODE_Msk);
        /* This wait time allows the circuits to remove their dependence on
        *  the Active mode circuits, such as active Reference
        */
        Cy_SysLib_DelayUs(SET_MIN_CURRENT_MODE_DELAY_US);

        /* Disable active reference */
        SRSS_PWR_CTL2 |= PWRCTL_MAIN_HV_PWR_CTL2_REFSYS_VBUF_DIS_Msk;

        retVal = CY_SYSPM_SUCCESS;
    }

    return retVal;


}

cy_en_syspm_status_t Cy_SysPm_SystemSetNormalRegulatorCurrent(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_TIMEOUT;

    uint32_t timeOut = WAIT_DELAY_TRIES;

    /* Configure the regulator normal current mode for the POR/BOD circuits
    *  and for the Voltage References
    */

    /* Bring Regulators Power Circuit out of LPMODE */
    SRSS_PWR_CTL2 &= (uint32_t)~(PWRCTL_MAIN_HV_PWR_CTL2_REFSYS_VBUF_DIS_Msk |
                                 PWRCTL_MAIN_HV_PWR_CTL2_PORBOD_LPMODE_Msk);

    /* This wait time allows setting active Reference */
    Cy_SysLib_DelayUs(ACT_REF_SETTLE_DELAY_US);


    if (0U != timeOut)
    {
        /* Disable the low-power for Bandgap reference circuit */
        SRSS_PWR_CTL2 &= (uint32_t) ~PWRCTL_MAIN_HV_PWR_CTL2_BGREF_LPMODE_Msk;

        /* Delay to finally set the normal current mode */
        Cy_SysLib_DelayUs(SET_NORMAL_CURRENT_MODE_DELAY_US);

        retVal= CY_SYSPM_SUCCESS;
    }

    return retVal;

}







#if (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR == 1)
//TODO: Move under SRSS2.1 once the mercury is also updated
void Cy_SysPm_IoUnfreeze(void)
{
    uint32_t interruptState;
    interruptState = Cy_SysLib_EnterCriticalSection();

    /* Preserve the last reset reason
     * write PWR_HIBERNATE.UNLOCK=0x3A, .HIBERANTE=0, .HIB_RAM=0
     */
    SRSS_PWR_HIBERNATE = (SRSS_PWR_HIBERNATE & HIBERNATE_RETAIN_STATUS_MASK) | HIBERNATE_UNLOCK_VAL;

    /* Lock the Hibernate mode:
    * write PWR_HIBERNATE.HIBERNATE=0, UNLOCK=0x00, HIBERANTE=0, .HIB_RAM=0
    */
    SRSS_PWR_HIBERNATE &= HIBERNATE_RETAIN_STATUS_MASK;

    /* Read register to make sure it is settled */
    (void) SRSS_PWR_HIBERNATE;

    /* Unfreeze IO */
    SRSS_PWR_FREEZE &= (uint32_t)~PWRCTL_MAIN_HV_HIBERNATE_PWR_FREEZE_FREEZE_Msk;

    Cy_SysLib_ExitCriticalSection(interruptState);
}
#endif /* (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR == 1) */

void Cy_SysPm_DeepSleepIoUnfreeze(void)
{
    uint32_t interruptState;
    interruptState = Cy_SysLib_EnterCriticalSection();

    /* Unfreeze IO's which are frozen during DEEPSLEEP-RAM/OFF
    * Entry
    */
    /* For all GPIOs */
    SRSS_PWR_CTL |= PWRCTL_MAIN_LV_REG_PWR_CTL_FREEZE_DPSLP_Msk;

    Cy_SysLib_ExitCriticalSection(interruptState);
}

bool Cy_SysPm_DeepSleepIoIsFrozen(void)
{
    return (0U != _FLD2VAL(PWRCTL_MAIN_LV_REG_PWR_CTL_FREEZE_DPSLP, SRSS_PWR_CTL));
}

bool Cy_SysPm_IsLpmReady(void)
{
    return (_FLD2BOOL(PWRCTL_MAIN_LV_REG_PWR_CTL_LPM_READY, SRSS_PWR_CTL)? true : false);
}

void Cy_SysPm_TriggerSoftReset(void)
{
    SRSS_RES_SOFT_CTL = RSTCTL_MAIN_LV_RES_SOFT_CTL_TRIGGER_SOFT_Msk;
}

void Cy_SysPm_TriggerXRes(void)
{
    SRSS_RES_PXRES_CTL = RSTCTL_MAIN_HV_RES_PXRES_CTL_PXRES_TRIGGER_Msk;
}
#if (CY_IP_MXS22SRSS_VERSION_MINOR == 1) || (CY_IP_MXS22SRSS_VERSION_MINOR == 2)
void Cy_SysPm_SetHibernateWakeupSource(uint32_t wakeupSource)
{
    uint32_t wakeupSourceMask = 0U;
    uint32_t polarityMask = 0U;
	#if (CY_IP_MXS22SRSS_VERSION_MINOR <=1)
   	Cy_SysPm_GetHibernateWakeupSourcePolarityMask(wakeupSource, &wakeupSourceMask, &polarityMask);
	#else
	(void) wakeupSource;
	#endif
    /* Set the wakeup polarity before setting the wake source to avoid false trigger */
    SRSS_PWR_HIB_WAKE_CTL2 = (SRSS_PWR_HIB_WAKE_CTL2 | polarityMask);
    SRSS_PWR_HIB_WAKE_CTL = (SRSS_PWR_HIB_WAKE_CTL | wakeupSourceMask);

    /* Read registers to make sure it is settled. Since the device could be setup to go to hibernate
       after this, this is a precautionary step to make sure that write is done and wakeup source
       is setup properly */
    (void) SRSS_PWR_HIB_WAKE_CTL;
    (void) SRSS_PWR_HIB_WAKE_CTL2;

}

void Cy_SysPm_ClearHibernateWakeupSource(uint32_t wakeupSource)
{
    uint32_t wakeupSourceMask = 0U;
    uint32_t polarityMask = 0U;
	#if (CY_IP_MXS22SRSS_VERSION_MINOR <=1)
    Cy_SysPm_GetHibernateWakeupSourcePolarityMask(wakeupSource, &wakeupSourceMask, &polarityMask);
	#else
	(void) wakeupSource;
	#endif
    SRSS_PWR_HIB_WAKE_CTL = (SRSS_PWR_HIB_WAKE_CTL & (~wakeupSourceMask));
    SRSS_PWR_HIB_WAKE_CTL2 = (SRSS_PWR_HIB_WAKE_CTL2 & (~polarityMask));

    /* Read registers to make sure it is settled */
    (void) SRSS_PWR_HIB_WAKE_CTL;
    (void) SRSS_PWR_HIB_WAKE_CTL2;
}

uint32_t Cy_SysPm_GetHibernateWakeupCause(void)
{
    uint32_t wakeupCause;
    uint32_t wakeupCausePolarity;
    uint32_t wakeupCausePolaritySet;

    wakeupCause = SRSS_PWR_HIB_WAKE_CAUSE;
    /* Reading from the Hibernate Wakeup Polarity Register */
    wakeupCausePolaritySet = SRSS_PWR_HIB_WAKE_CTL2;

    wakeupCausePolarity = (wakeupCausePolaritySet & (uint32_t)( CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK |
                                                     CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK
#if (CY_IP_MXS22SRSS_VERSION_MINOR <= 1)//PLEASE REVIEW 
                                                     |CY_SYSPM_HIB_WAKEUP_PIN2_POLARITY_HIGH_MASK 
                                                     |CY_SYSPM_HIB_WAKEUP_PIN3_POLARITY_HIGH_MASK 
                                                     |CY_SYSPM_HIB_WAKEUP_BTSS_POLARITY_HIGH_MASK 
#endif
																							));
    uint32_t wakeupSource = 0;
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_PIN0_POS))
    {
        if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK))
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH);
        }
        else
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN0_LOW);
        }
    }
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_PIN1_POS))
    {
        if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK))
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH);
        }
        else
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN1_LOW);
        }
    }
#if (CY_IP_MXS22SRSS_VERSION_MINOR <= 1)//PLEASE REVIEW 
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_PIN2_POS))
    {
        if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_PIN2_POLARITY_HIGH_MASK))
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN2_HIGH);
        }
        else
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN2_LOW);
        }
    }
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_PIN3_POS))
    {
        if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_PIN3_POLARITY_HIGH_MASK))
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN3_HIGH);
        }
        else
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_PIN3_LOW);
        }
    }
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_BTSS_POS))
    {
        if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_BTSS_POLARITY_HIGH_MASK))
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_BTSS_HIGH);
        }
        else
        {
            wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_BTSS_LOW);
        }
    }
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_WDT0_MASK))
    {
        wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_WDT0);
    }
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_WDT1_MASK))
    {
        wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_WDT1);
    }
 #endif /* (CY_IP_MXS22SRSS_VERSION_MINOR <= 1) */
    if(0U != (wakeupCause & CY_SYSPM_HIB_WAKEUP_RTC_MASK))
    {
        wakeupSource |= ((uint32_t)CY_SYSPM_HIBERNATE_RTC_ALARM);
    }

    return wakeupSource;
}

// void Cy_SysPm_ClearHibernateWakeupCause(void)
// {
//     uint32_t temp = SRSS_PWR_HIB_WAKE_CAUSE;
//     SRSS_PWR_HIB_WAKE_CAUSE = temp;
// }
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR == 1) || (CY_IP_MXS22SRSS_VERSION_MINOR == 2) */
#if (CY_IP_MXS22SRSS_VERSION_MINOR >= 2)
static cy_en_syspm_status_t Cy_SysPm_MiscLdoStatusMask(uint32_t miscLdoMask)
{
#if defined(CY_DEVICE_SECURE)
    uint32_t timeoutUs = MISCLDO_READY_TIMEOUT_US;

    while (timeoutUs != 0UL)
    {
        uint32_t doneMask = 0UL;

        if ((SRSS->MXS22POWER2_AUX_STRUCT.PWR_READ_MISCLDO1 &
             MXS22POWER2_AUX_PWR_READ_MISCLDO1_MISCLDO1_DONE_Msk) != 0UL)
        {
            doneMask |= CY_SYSPM_MISCLDO1_MASK;
        }

        if ((SRSS->MXS22POWER2_AUX_STRUCT.PWR_READ_MISCLDO2 &
             MXS22POWER2_AUX_PWR_READ_MISCLDO2_MISCLDO2_DONE_Msk) != 0UL)
        {
            doneMask |= CY_SYSPM_MISCLDO2_MASK;
        }

        if ((SRSS->MXS22POWER2_AUX_STRUCT.PWR_READ_MISCLDO3 &
             MXS22POWER2_AUX_PWR_READ_MISCLDO3_MISCLDO3_DONE_Msk) != 0UL)
        {
            doneMask |= CY_SYSPM_MISCLDO3_MASK;
        }

        if ((doneMask & miscLdoMask) == miscLdoMask)
        {
            return CY_SYSPM_SUCCESS;
        }

        timeoutUs--;
        Cy_SysLib_DelayUs(1U);
    }

    return CY_SYSPM_TIMEOUT;
#else
    /*
     * The MXS22POWER2_AUX MISCLDO readback registers are protected from the
     * CM55 non-secure domain. Use the documented worst-case settle time here;
     * secure firmware can use the DONE-bit polling path above.
     */
    CY_UNUSED_PARAMETER(miscLdoMask);
    Cy_SysLib_DelayUs(MISCLDO_READY_TIMEOUT_US);
    return CY_SYSPM_SUCCESS;
#endif /* defined(CY_DEVICE_SECURE) */
}

cy_en_syspm_status_t Cy_SysPm_MiscLdoConfigureSelective(cy_stc_syspm_miscldo_params_t *miscLdoParam,
                                                         uint32_t miscLdoMask)
{
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_ENABLE_MASK_VALID(miscLdoMask));

    if ((miscLdoMask & CY_SYSPM_MISCLDO1_MASK) != 0UL)
    {
        CY_REG32_CLR_SET(SRSS->MXS22POWER2_MAIN_STRUCT.PWR_MISCLDO1_0,
                         MXS22POWER2_MAIN_PWR_MISCLDO1_0_MISCLDO1_EN,
                         (miscLdoParam->miscLdoEnable ? 1U : 0U));
    }

    if ((miscLdoMask & CY_SYSPM_MISCLDO2_MASK) != 0UL)
    {
        CY_REG32_CLR_SET(SRSS->MXS22POWER2_MAIN_STRUCT.PWR_MISCLDO2_0,
                         MXS22POWER2_MAIN_PWR_MISCLDO2_0_MISCLDO2_EN,
                         (miscLdoParam->miscLdoEnable ? 1U : 0U));
    }

    if ((miscLdoMask & CY_SYSPM_MISCLDO3_MASK) != 0UL)
    {
        CY_REG32_CLR_SET(SRSS->MXS22POWER2_MAIN_STRUCT.PWR_MISCLDO3_0,
                         MXS22POWER2_MAIN_PWR_MISCLDO3_0_MISCLDO3_EN,
                         (miscLdoParam->miscLdoEnable ? 1U : 0U));
    }

    return Cy_SysPm_MiscLdoStatusMask(miscLdoMask);
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR >= 2) */
cy_en_syspm_status_t Cy_SysPm_MiscLdoConfigure(cy_stc_syspm_miscldo_params_t *miscLdoParam)
{
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_VOLTAGE_VALID(miscLdoParam->miscLdoVoltSel));
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_VCCACT_TRIM_VALID(miscLdoParam->miscLdoVaccActTrimSel));
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_MODE_VALID(miscLdoParam->miscLdoMode));
#if (CY_IP_MXS22SRSS_VERSION < 2)
    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_EN, (miscLdoParam->miscLdoEnable ? 1U : 0U));

    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_MODE, miscLdoParam->miscLdoMode);

    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_VOUT, miscLdoParam->miscLdoVoltSel);

    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_VCCACT_TRIM, miscLdoParam->miscLdoVaccActTrimSel);
#else
    /* MXS22SRSS v2.x MISCLDO1 provides only an enable control */
    CY_UNUSED_PARAMETER(miscLdoParam->miscLdoVoltSel);
    CY_UNUSED_PARAMETER(miscLdoParam->miscLdoMode);
    CY_UNUSED_PARAMETER(miscLdoParam->miscLdoVaccActTrimSel);

#if (CY_IP_MXS22SRSS_VERSION_MINOR == 2)
    /* MXS22POWER2_MAIN_STRUCT MISCLDO1 registers exist only on the v2.2 minor */
    CY_REG32_CLR_SET(SRSS->MXS22POWER2_MAIN_STRUCT.PWR_MISCLDO1_0, MXS22POWER2_MAIN_PWR_MISCLDO1_0_MISCLDO1_EN, (miscLdoParam->miscLdoEnable ? 1U : 0U));
#else
    CY_UNUSED_PARAMETER(miscLdoParam->miscLdoEnable);
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR == 2) */
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    return Cy_SysPm_MiscLdoStatus();
}

cy_en_syspm_status_t Cy_SysPm_MiscLdoStatus(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_TIMEOUT;
#if (CY_IP_MXS22SRSS_VERSION < 2)
    uint32_t syspmCbuckRetry = CY_SYSPM_CBUCK_BUSY_RETRY_COUNT;
    while((_FLD2VAL(SRSS_PWR_CBUCK_STATUS_MISCLDO_DONE, SRSS_PWR_CBUCK_STATUS) == 0U) && (syspmCbuckRetry != 0U))
    {
        syspmCbuckRetry--;
        Cy_SysLib_Delay(CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_MS);
    }

    if(syspmCbuckRetry != 0UL)
    {
        retVal = CY_SYSPM_SUCCESS;
    }
#else
    /* PWR_READ_MISCLDO1 status reg is in a secure-only PPC region; wait worst-case settle time instead of polling. */
    Cy_SysLib_DelayUs(MISCLDO_READY_TIMEOUT_US);
    retVal = CY_SYSPM_SUCCESS;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

    return retVal;
}
#endif /* CY_IP_MXS22SRSS && CY_IP_MXS22SRSS_VERSION == 2 */

/* [] END OF FILE */
