/***************************************************************************//**
* \file cybsp_dsram.c
*
* Description:
* Provides initialization code for handling deepsleep ram.
*
********************************************************************************
* \copyright
* (c) 2016-2026, Infineon Technologies AG or an affiliate of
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

#include <stdlib.h>
#include "cy_syspm.h"
#include "cy_sysclk.h"
#include "cy_svgs.h"
#include "cybsp.h"
#if defined(CY_USING_HAL)
#include "cyhal_hwmgr.h"
#include "cyhal_syspm.h"
#endif
#if ((CY_PDL_FLASH_BOOT) && (CYHAL_DRIVER_AVAILABLE_QSPI))
#include "cybsp_smif_init.h"
#endif
#if defined(CY_RTOS_AWARE) || defined(COMPONENT_RTOS_AWARE)
#include "cyabs_rtos_dsram.h"
#endif
#include "system_cat1e.h"
#include "cybsp_dsram.h"
#include "cmsis_compiler.h"

#if defined(__cplusplus)
extern "C" {
#endif



#if !defined(CYBSP_SKIP_PM_REGISTRATION)
//--------------------------------------------------------------------------------------------------
// cybsp_svgs_pm_callback
//
// BSP-level syspm callback that disables the SVGS (Supply Voltage Glitch
// Sensor) on PERI group 2 just before entering DS-RAM / Hibernate-RAM /
// Hibernate. Required on PSB3xxx so the SVGS does not trigger during entry
// into the retention low-power modes. DS-RAM and Hibernate-RAM restore on
// direct return or warmboot. Hibernate is before-only because wake is a cold
// reset; cold initialization applies the boot policy.
//--------------------------------------------------------------------------------------------------
#define CYBSP_SVGS_PREPARED (0x53564701UL)
#define CYBSP_SVGS_DISABLED (0x53564702UL)
#define CYBSP_SVGS_GATED    (0x53564703UL)

static CY_NOINIT bool cybsp_svgs_enabled_before_sleep;
static CY_NOINIT uint32_t cybsp_svgs_transition_state;

static void cybsp_svgs_restore_pm_state(void);

static void cybsp_svgs_gate_slave(void)
{
    /* Assert reset on the SVGS slave (SL_CTL2 bit) before clock-gating it
     * (SL_CTL bit). Use read-modify-write on SL_CTL2 so other slaves in the
     * group are not disturbed. Note: CY_MMIO_SVGS_PERI_NR == 0, so the
     * encoded groupNum argument is simply CY_MMIO_SVGS_GROUP_NR. */
    uint32_t ctl2 = Cy_SysClk_PeriGroupGetSlaveCtl(CY_MMIO_SVGS_GROUP_NR,
                                                   CY_SYSCLK_PERI_GROUP_SL_CTL2);
    (void)Cy_SysClk_PeriGroupSetSlaveCtl(CY_MMIO_SVGS_GROUP_NR,
                                         CY_SYSCLK_PERI_GROUP_SL_CTL2,
                                         ctl2 | (1UL << CY_MMIO_SVGS_SLAVE_NR));

    Cy_SysClk_PeriGroupSlaveDeinit(CY_MMIO_SVGS_PERI_NR,   /* = 0 */
                                   CY_MMIO_SVGS_GROUP_NR,  /* = 2 */
                                   CY_MMIO_SVGS_SLAVE_NR); /* = 5 */
}

static cy_en_syspm_status_t cybsp_svgs_pm_callback(
    cy_stc_syspm_callback_params_t *params, cy_en_syspm_callback_mode_t mode)
{
    const cy_stc_syspm_callback_t *callback = (const cy_stc_syspm_callback_t *)params->context;

    /* Hibernate has no retained restore record and runs only before entry. */
    if (CY_SYSPM_HIBERNATE == callback->type)
    {
        if (CY_SYSPM_BEFORE_TRANSITION == mode)
        {
            Cy_SVGS_Disable(SVGS);
            cybsp_svgs_gate_slave();
        }
        return CY_SYSPM_SUCCESS;
    }

    switch (mode)
    {
        case CY_SYSPM_CHECK_READY:
            if (0UL != cybsp_svgs_transition_state)
            {
                return CY_SYSPM_FAIL;
            }
            cybsp_svgs_enabled_before_sleep =
                (CY_SVGS_ENABLE == _FLD2VAL(SVGS_SVGS_MAIN_SVGS_CTL_ENABLE,
                                            SVGS->SVGS_MAIN.SVGS_CTL));
            cybsp_svgs_transition_state = CYBSP_SVGS_PREPARED;
            return CY_SYSPM_SUCCESS;

        case CY_SYSPM_CHECK_FAIL:
            if (CYBSP_SVGS_PREPARED == cybsp_svgs_transition_state)
            {
                cybsp_svgs_transition_state = 0UL;
                cybsp_svgs_enabled_before_sleep = false;
            }
            return CY_SYSPM_SUCCESS;

        case CY_SYSPM_BEFORE_TRANSITION:
            /* Must have passed CHECK_READY first; the enable-state snapshot was
             * already captured there. */
            if (CYBSP_SVGS_PREPARED != cybsp_svgs_transition_state)
            {
                return CY_SYSPM_FAIL;
            }

            Cy_SVGS_Disable(SVGS);
            cybsp_svgs_transition_state = CYBSP_SVGS_DISABLED;

            if (CY_SYSPM_DEEPSLEEP != callback->type)
            {
                cybsp_svgs_gate_slave();
                cybsp_svgs_transition_state = CYBSP_SVGS_GATED;
            }
            return CY_SYSPM_SUCCESS;

        case CY_SYSPM_AFTER_TRANSITION:
            cybsp_svgs_restore_pm_state();
            return CY_SYSPM_SUCCESS;

        default: /* Unsupported mode */
            return CY_SYSPM_FAIL;
    }
}

/* SysPm keeps a separate list per power mode. Each record uses the same
 * callback and supplies its type through the context. */
static cy_stc_syspm_callback_t cybsp_svgs_ds_cb;
static cy_stc_syspm_callback_t cybsp_svgs_dsram_cb;
static cy_stc_syspm_callback_t cybsp_svgs_hibram_cb;
static cy_stc_syspm_callback_t cybsp_svgs_hib_cb;

static cy_stc_syspm_callback_params_t cybsp_svgs_ds_params =
    { SVGS, &cybsp_svgs_ds_cb };
static cy_stc_syspm_callback_params_t cybsp_svgs_dsram_params =
    { SVGS, &cybsp_svgs_dsram_cb };
static cy_stc_syspm_callback_params_t cybsp_svgs_hibram_params =
    { SVGS, &cybsp_svgs_hibram_cb };
static cy_stc_syspm_callback_params_t cybsp_svgs_hib_params =
    { SVGS, &cybsp_svgs_hib_cb };

static cy_stc_syspm_callback_t cybsp_svgs_ds_cb =
{
    .callback       = &cybsp_svgs_pm_callback,
    .type           = CY_SYSPM_DEEPSLEEP,
    .skipMode       = 0UL,
    .callbackParams = &cybsp_svgs_ds_params,
    .prevItm        = NULL,
    .nextItm        = NULL,
    .order          = 254u
};

static cy_stc_syspm_callback_t cybsp_svgs_dsram_cb =
{
    .callback       = &cybsp_svgs_pm_callback,
    .type           = (cy_en_syspm_callback_type_t)CY_SYSPM_DEEPSLEEP_RAM,
    .skipMode       = 0UL,
    .callbackParams = &cybsp_svgs_dsram_params,
    .prevItm        = NULL,
    .nextItm        = NULL,
    .order          = 254u
};

static cy_stc_syspm_callback_t cybsp_svgs_hibram_cb =
{
    .callback       = &cybsp_svgs_pm_callback,
    .type           = (cy_en_syspm_callback_type_t)CY_SYSPM_HIBERNATE_RAM,
    .skipMode       = 0UL,
    .callbackParams = &cybsp_svgs_hibram_params,
    .prevItm        = NULL,
    .nextItm        = NULL,
    .order          = 254u
};

static cy_stc_syspm_callback_t cybsp_svgs_hib_cb =
{
    .callback       = &cybsp_svgs_pm_callback,
    .type           = CY_SYSPM_HIBERNATE,
    .skipMode       = (uint32_t)CY_SYSPM_SKIP_CHECK_READY |
                      (uint32_t)CY_SYSPM_SKIP_CHECK_FAIL |
                      (uint32_t)CY_SYSPM_SKIP_AFTER_TRANSITION,
    .callbackParams = &cybsp_svgs_hib_params,
    .prevItm        = NULL,
    .nextItm        = NULL,
    .order          = 254u
};
#endif //#if !defined(CYBSP_SKIP_PM_REGISTRATION)


/* CLK_HF root source/divider configuration captured at cold boot in
 * cybsp_warmboot_save_clk_config(). Held in SRAM, which is retained across
 * DS-RAM, so the warm-boot handler can restore the HF root muxes to the
 * DPLL-based clock tree without re-running init_cycfg_clocks() (which would
 * disable and re-lock the DPLL). */
static cy_en_clkhf_in_sources_t cybsp_warmboot_hf_source[CY_SRSS_NUM_HFROOT];
static cy_en_clkhf_dividers_t   cybsp_warmboot_hf_divider[CY_SRSS_NUM_HFROOT];

#if !defined(CYBSP_SKIP_PM_REGISTRATION)
static void cybsp_svgs_restore_pm_state(void)
{
    if ((CYBSP_SVGS_DISABLED == cybsp_svgs_transition_state) ||
        (CYBSP_SVGS_GATED == cybsp_svgs_transition_state))
    {
        if (CYBSP_SVGS_GATED == cybsp_svgs_transition_state)
        {
            Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_SVGS_PERI_NR,
                                        CY_MMIO_SVGS_GROUP_NR,
                                        CY_MMIO_SVGS_SLAVE_NR,
                                        CY_MMIO_SVGS_CLK_HF_NR);
        }
        if (cybsp_svgs_enabled_before_sleep)
        {
            Cy_SVGS_Enable(SVGS);
        }
        else
        {
            Cy_SVGS_Disable(SVGS);
        }
    }
    cybsp_svgs_enabled_before_sleep = false;
    cybsp_svgs_transition_state = 0UL;
}

//--------------------------------------------------------------------------------------------------
// cybsp_warmboot_save_clk_config
//
// Captures the active CLK_HF root source/divider settings so the warm-boot
// handler can replay them after DS-RAM (the HF root muxes are not restored by
// the warm-boot ROM). Called at cold boot once the clock tree is configured.
//--------------------------------------------------------------------------------------------------
static void cybsp_warmboot_save_clk_config(void)
{
    for (uint32_t clkHf = 0U; clkHf < CY_SRSS_NUM_HFROOT; clkHf++)
    {
        cybsp_warmboot_hf_source[clkHf]  = Cy_SysClk_ClkHfGetSource(clkHf);
        cybsp_warmboot_hf_divider[clkHf] = Cy_SysClk_ClkHfGetDivider(clkHf);
    }
}


//--------------------------------------------------------------------------------------------------
// cybsp_syspm_dsram_init
//
// Registers one SVGS callback for DeepSleep, DS-RAM, Hibernate-RAM and
// Hibernate. Hibernate retains its before-only disable/gate behavior.
// Called from cybsp_init().
//--------------------------------------------------------------------------------------------------
cy_rslt_t cybsp_syspm_dsram_init(void)
{
    bool ok = true;
    cybsp_svgs_transition_state = 0UL;
    cybsp_svgs_enabled_before_sleep = false;

    /* Snapshot the configured CLK_HF root muxes so the warm boot handler can
     * restore them after DS-RAM without re-locking the DPLL. */
    cybsp_warmboot_save_clk_config();

    ok &= Cy_SysPm_RegisterCallback(&cybsp_svgs_ds_cb);
    ok &= Cy_SysPm_RegisterCallback(&cybsp_svgs_dsram_cb);
    ok &= Cy_SysPm_RegisterCallback(&cybsp_svgs_hibram_cb);
    ok &= Cy_SysPm_RegisterCallback(&cybsp_svgs_hib_cb);

    return ok ? CY_RSLT_SUCCESS : (cy_rslt_t)(~0UL);
}
#endif //#if !defined(CYBSP_SKIP_PM_REGISTRATION)


//--------------------------------------------------------------------------------------------------
// cybsp_syspm_do_warmboot
//--------------------------------------------------------------------------------------------------
__WEAK void cybsp_syspm_do_warmboot(void)
{
    #if defined(CY_RTOS_AWARE) || defined(COMPONENT_RTOS_AWARE)
    cyabs_rtos_exit_dsram();
    #endif
}


CY_SECTION_RAMFUNC_BEGIN
//--------------------------------------------------------------------------------------------------
// cybsp_warmboot_handler
//--------------------------------------------------------------------------------------------------
void cy_warmboot_handler(void)
{
    __disable_irq();
    SystemInit_Warmboot_CAT1E_CM33();

    #if ((CY_PDL_FLASH_BOOT) && (CYHAL_DRIVER_AVAILABLE_QSPI))
    cybsp_smif_enable();
    cybsp_smif_init();
    #endif

    /* The dominant warm-boot cost is the full clock-tree relock done by
     * init_cycfg_clocks() inside init_cycfg_all() (the core DPLL_LP0 is
     * disabled and re-locked on every warm boot). When the DPLL is retained
     * across DS-RAM (still locked) we can skip the relock.
     *
     * The warm-boot ROM / SystemInit_Warmboot_CAT1E_CM33() does NOT restore
     * the CLK_HF root muxes: they come up on the boot-default source (IHO)
     * instead of the DPLL. Skipping init_cycfg_clocks() entirely therefore
     * leaves the CPU and peripheral clocks (UART baud, etc.) at the wrong
     * frequency and corrupts peripheral traffic. So replay the CLK_HF source/
     * divider configuration captured at cold boot (cybsp_warmboot_save_clk_config())
     * - cheap register writes, no relock - and then restore only the
     * peripheral/pin configuration. */
    if (Cy_SysClk_PllIsEnabled(SRSS_DPLL_LP_0_PATH_NUM))
    {
        for (uint32_t clkHf = 0U; clkHf < CY_SRSS_NUM_HFROOT; clkHf++)
        {
            Cy_SysClk_ClkHfSetDivider(clkHf, cybsp_warmboot_hf_divider[clkHf]);
            Cy_SysClk_ClkHfSetSource(clkHf, cybsp_warmboot_hf_source[clkHf]);
            if (clkHf != 0U)
            {
                Cy_SysClk_ClkHfEnable(clkHf);
            }
        }

        init_cycfg_peripheral_clocks();
        init_cycfg_system();
        init_cycfg_peripherals();
        init_cycfg_routing();
        init_cycfg_pins();
        cycfg_config_reservations();
    }
    else
    {
        init_cycfg_all();
    }
    if (Cy_SysPm_DeepSleepIoIsFrozen())
    {
        Cy_SysPm_DeepSleepIoUnfreeze();
    }
    #if !defined(CYBSP_SKIP_PM_REGISTRATION)
    cybsp_svgs_restore_pm_state();
    #endif
    cybsp_syspm_do_warmboot();
}


CY_SECTION_RAMFUNC_END

#if defined(__cplusplus)
}
#endif
