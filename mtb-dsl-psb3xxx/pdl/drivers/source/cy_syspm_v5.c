/***************************************************************************//**
* \file cy_syspm_v4.c
* \version 5.170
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

#if defined (CY_IP_MXS22SRSS)&& (CY_IP_MXS22SRSS_VERSION == 2 )

#include "cy_syspm.h"
#include "cy_syspm_ppu.h"
#include "cy_syspm_pdcm.h"
#include "cy_syspm_regb.h"
#include "cy_rram.h"
#include "cy_ipc_sema.h"
#if defined(COMPONENT_SECURE_DEVICE) && defined(CYCFG_PROTECTION_SE_ENABLE)
#include "ifx_se_platform.h"
#endif /* defined(COMPONENT_SECURE_DEVICE) && defined(CYCFG_PROTECTION_SE_ENABLE) */
//#include "cy_secure_services.h"

/* MISRA C-2023 Rule 8.4: prototypes for externally-linked functions the
 * MXS22SRSS VERSION 2 cy_syspm.h does not declare. Declarations only. */
cy_en_syspm_status_t             Cy_SysPm_CoreBuckSetVoltage(cy_en_syspm_core_buck_voltage_t voltage);
cy_en_syspm_core_buck_voltage_t  Cy_SysPm_CoreBuckGetVoltage(void);
void                             Cy_SysPm_CoreBuckSetMode(cy_en_syspm_core_buck_mode_t mode);
cy_en_syspm_core_buck_mode_t     Cy_SysPm_CoreBuckGetMode(void);
cy_en_syspm_status_t             Cy_SysPm_CoreBuckDpslpSetVoltage(cy_en_syspm_core_buck_voltage_t voltage);
cy_en_syspm_core_buck_voltage_t  Cy_SysPm_CoreBuckDpslpGetVoltage(void);
void                             Cy_SysPm_CoreBuckDpslpSetMode(cy_en_syspm_core_buck_mode_t mode);
cy_en_syspm_core_buck_mode_t     Cy_SysPm_CoreBuckDpslpGetMode(void);
void                             Cy_SysPm_CoreBuckDpslpEnableOverride(bool enable);
bool                             Cy_SysPm_CoreBuckDpslpIsOverrideEnabled(void);
void                             Cy_SysPm_CoreBuckSetProfile(cy_en_syspm_core_buck_profile_t profile);
cy_en_syspm_core_buck_profile_t  Cy_SysPm_CoreBuckGetProfile(void);
cy_en_syspm_status_t             Cy_SysPm_CoreBuckStatus(void);
cy_en_syspm_status_t             Cy_SysPm_RetLdoStatus(void);
cy_en_syspm_status_t             Cy_SysPm_RetLdoConfigure(cy_stc_syspm_retldo_params_t *retLdoParam);
cy_en_syspm_status_t             Cy_SysPm_SramLdoStatus(void);
cy_en_syspm_status_t             Cy_SysPm_SramLdoEnable(bool enable);
void                             Cy_SysPm_SramLdoSetVoltage(cy_en_syspm_sramldo_voltage_t voltage);
cy_en_syspm_sramldo_voltage_t    Cy_SysPm_SramLdoGetVoltage(void);
cy_en_syspm_status_t             Cy_SysPm_SramLdoConfigure(cy_stc_syspm_sramldo_params_t *sramLdoParam);
void                             Cy_SysPm_StoreDSContext_Wfi(void);

#if (CY_IP_MXS22SRSS_VERSION_MINOR == 1)
/* cy_syspm.h omits this prototype only for VERSION 2 MINOR 1. */
cy_en_syspm_status_t             Cy_SysPm_SystemEnterUlp(void);
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR == 1) */

/*******************************************************************************
*       Internal Functions
*******************************************************************************/


/*******************************************************************************
*       Internal Defines
*******************************************************************************/
#if(CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)
/* The define for number of callback roots */
#define CALLBACK_ROOT_NR                (CY_SYSPM_MAX_CALLBACK_INDEX_PLUS_1)
#else
/* The define for number of callback roots */
#define CALLBACK_ROOT_NR                (8U)
#endif

#if (CY_IP_MXS22SRSS_VERSION == 2) /* ADDED MANUALLY */
/* The mask to unlock the Hibernate power mode */
#define HIBERNATE_UNLOCK_VAL                 ((uint32_t) 0x3Au << PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_UNLOCK_Pos)

#if  (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)
/* SRSS 2.1: Freeze bit is set by the HW on entering Hibernate */
#define SET_HIBERNATE_MODE                   ((HIBERNATE_UNLOCK_VAL |\
                                               PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_Msk))
#else
/* The mask to set the Hibernate power mode */
#define SET_HIBERNATE_MODE                   ((HIBERNATE_UNLOCK_VAL |\
                                               PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_FREEZE_Msk |\
                                               PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_Msk))
#endif

/* The mask to retain the Hibernate power mode status */
#define HIBERNATE_RETAIN_STATUS_MASK         (PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Msk)

/** The mask for the Hibernate wakeup sources */
#define HIBERNATE_WAKEUP_MASK               ((PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_SRC_Msk |\
                                              PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_CSV_BAK_Msk |\
                                              PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_RTC_Msk |\
                                              PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_WDT_Msk))

/** The define to update the token to indicate the transition into Hibernate */
#define HIBERNATE_TOKEN                    ((uint32_t) CY_SYSLIB_HIBERNATE_TOKEN << PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Pos)
/** The define to update the token to indicate the transition into DS OFF */
#define DS_OFF_TOKEN                       ((uint32_t)CY_SYSLIB_DEEP_SLEEP_OFF_TOKEN << PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Pos)

#else /* (CY_IP_MXS22SRSS_VERSION == 2) */
/* The mask to unlock the Hibernate power mode */
#define HIBERNATE_UNLOCK_VAL                 ((uint32_t) 0x3Au << SRSS_PWR_HIBERNATE_UNLOCK_Pos)

/* The mask to set the Hibernate power mode */
#define SET_HIBERNATE_MODE                   ((HIBERNATE_UNLOCK_VAL |\
                                               SRSS_PWR_HIBERNATE_FREEZE_Msk |\
                                               SRSS_PWR_HIBERNATE_HIBERNATE_Msk))

/* The mask to retain the Hibernate power mode status */
#define HIBERNATE_RETAIN_STATUS_MASK         ((SRSS_PWR_HIBERNATE_TOKEN_Msk |\
                                               SRSS_PWR_HIBERNATE_MASK_HIBALARM_Msk |\
                                               SRSS_PWR_HIBERNATE_MASK_HIBWDT_Msk |\
                                               SRSS_PWR_HIBERNATE_POLARITY_HIBPIN_Msk |\
                                               SRSS_PWR_HIBERNATE_MASK_HIBPIN_Msk))

/** The mask for the Hibernate wakeup sources */
#define HIBERNATE_WAKEUP_MASK               ((SRSS_PWR_HIB_WAKE_CTL_HIB_WAKE_SRC_Msk |\
                                              SRSS_PWR_HIB_WAKE_CTL_HIB_WAKE_CSV_BAK_Msk |\
                                              SRSS_PWR_HIB_WAKE_CTL_HIB_WAKE_RTC_Msk |\
                                              SRSS_PWR_HIB_WAKE_CTL_HIB_WAKE_WDT_Msk))

/** The define to update the token to indicate the transition into Hibernate */
#define HIBERNATE_TOKEN                    ((uint32_t) CY_SYSLIB_HIBERNATE_TOKEN << SRSS_PWR_HIBERNATE_TOKEN_Pos)
/** The define to update the token to indicate the transition into DS OFF */
#define DS_OFF_TOKEN                       ((uint32_t)CY_SYSLIB_DEEP_SLEEP_OFF_TOKEN << SRSS_PWR_HIBERNATE_TOKEN_Pos)

#endif /* (CY_IP_MXS22SRSS_VERSION == 2) */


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

/* The internal define of the tries number in the
* CoreBuck and LDO status functions
*/
#define CY_SYSPM_CBUCK_BUSY_RETRY_COUNT         (100000U)
#define CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_US      (1U)
#define CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_MS      (1U) /*ADDED MANUALLY */

/* SRAM TRIM Values
*/
#define RAM_TRIM_VAL_A      0x0000000AU
#define RAM_TRIM_VAL_B      0x0000000BU
#define RAM_TRIM_VAL_C      0x0000000CU
#define RAM_TRIM_VAL_F      0x0000000FU
#define RAM_TRIM_VAL_1B     0x0000001BU
#define RAM_TRIM_VAL_2D     0x0000002DU
#define RAM_TRIM_VAL_3F     0x0000003FU
#define RAM_TRIM_VAL_202    0x00000202U
#define RAM_TRIM_VAL_203    0x00000203U
#define RAM_TRIM_VAL_204    0x00000204U
#define RAM_TRIM_VAL_206    0x00000206U
#define RAM_TRIM_VAL_207    0x00000207U
#define RAM_TRIM_VAL_20A    0x0000020AU
#define RAM_TRIM_VAL_20B    0x0000020BU
#define RAM_TRIM_VAL_20C    0x0000020CU
#define RAM_TRIM_VAL_20F    0x0000020FU
#define RAM_TRIM_VAL_21A    0x0000021AU
#define RAM_TRIM_VAL_21B    0x0000021BU
#define RAM_TRIM_VAL_21F    0x0000021FU
#define RAM_TRIM_VAL_22D    0x0000022DU
#define RAM_TRIM_VAL_23D    0x0000023DU
#define RAM_TRIM_VAL_23F    0x0000023FU
#define RAM_TRIM_VAL_342    0x00000342U
#define RAM_TRIM_VAL_343    0x00000343U
#define RAM_TRIM_VAL_603    0x00000603U
#define RAM_TRIM_VAL_604    0x00000604U
#define RAM_TRIM_VAL_605    0x00000605U
#define RAM_TRIM_VAL_606    0x00000606U
#define RAM_TRIM_VAL_607    0x00000607U
#define RAM_TRIM_VAL_60B    0x0000060BU
#define RAM_TRIM_VAL_60C    0x0000060CU
#define RAM_TRIM_VAL_60D    0x0000060DU
#define RAM_TRIM_VAL_60F    0x0000060FU
#define RAM_TRIM_VAL_61B    0x0000061BU
#define RAM_TRIM_VAL_61C    0x0000061CU
#define RAM_TRIM_VAL_61D    0x0000061DU
#define RAM_TRIM_VAL_61F    0x0000061FU
#define RAM_TRIM_VAL_62D    0x0000062DU
#define RAM_TRIM_VAL_63D    0x0000063DU
#define RAM_TRIM_VAL_63F    0x0000063FU
#define RAM_TRIM_VAL_743    0x00000743U
#define RAM_TRIM_VAL_E1F    0x00000E1FU
#define RAM_TRIM_VAL_E3F    0x00000E3FU
#define RAM_TRIM_VAL_1E3F   0x00001E3FU

/* Clock HF macros */
#define SYSPM_CLOCK_HF0_INDEX  0U
#define SYSPM_CLOCK_HF1_INDEX  1U
#define SYSPM_CLOCK_HF10_INDEX 10U

#if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)

/** Defines the maximum number of entries in the context table */
#define CY_SYSPM_HIB_RAM_CONTEXT_MAX_ENTRIES            99U

/** Defines the RRAM address at which the context table is stored.
 * TODO: Check if this address can be autogenerated and included in a header
 * that can be shared between BOOTROM and PDL
*/
#define CY_SYSPM_CONTEXT_TABLE_RRAM_ADDRESS            0x32008467UL

/* The mask to unlock the Hibernate power mode */
#define CY_SYSPM_HIBERNATE_UNLOCK_VAL                  ((uint32_t) 0x3AU << PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_UNLOCK_Pos)

/** The define to update the token to indicate the transition into Hibernate RAM */
#define CY_SYSPM_HIBERNATE_RAM_TOKEN                   ((uint32_t) CY_SYSLIB_HIBERNATE_RAM_TOKEN << PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Pos)

/** The define to set the Hibernate RAM mode. Set both the HIB_RAM and HIBERNATE bit to 1  */
#define CY_SYSPM_SET_HIBERNATE_RAM_MODE                ( CY_SYSPM_HIBERNATE_UNLOCK_VAL |\
                                                         PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIB_RAM_Msk| \
                                                         PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_Msk )

/** Mask used to XOR the Context Data Value */
#define CY_SYSPM_CONTEXT_DATA_VALUE_MASK                0xA5C35A3CUL

/** SRAM controller whose retention map must be captured for HIB-RAM. SRAM0
 * holds the BOOT_ROM CSTACK (block 0) and the application retained data. */
#define CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM                 (CY_SYSPM_SRAM0_MEMORY)

/** Mask used to compare register addresses irrespective of the secure /
 * non-secure alias (bit 28). */
#define CY_SYSPM_HIBRAM_ADDR_ALIAS_MASK                 (~SECURE_ALIAS_OFFSET)

/** Alias-independent address of the SRAM0 PWR_MACRO_CTL register. */
#define CY_SYSPM_HIBRAM_PWR_MACRO_CTL_ADDR              (((uint32_t)&MXSRAMC_PWR_MACRO_CTL(CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM)) & CY_SYSPM_HIBRAM_ADDR_ALIAS_MASK)

/** Alias-independent address of the SRAM0 PWR_MACRO_CTL_LOCK register. */
#define CY_SYSPM_HIBRAM_PWR_MACRO_CTL_LOCK_ADDR         (((uint32_t)&MXSRAMC_PWR_MACRO_CTL_LOCK(CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM)) & CY_SYSPM_HIBRAM_ADDR_ALIAS_MASK)

/** PWR_MACRO_CTL bit for SRAM macro/block 0. 0 = block retained (ON). BOOT_ROM
 * needs block 0 (its CSTACK) retained while it runs the context restore flow. */
#define CY_SYSPM_HIBRAM_SRAM_BLOCK0_MSK                 (0x1UL)

/** Expected PWR_MACRO_CTL_LOCK read-back after BOOT_ROM writes CLR0 to the
 * default-locked register (bit 0 cleared, bit 1 still set = 0b10). BOOT_ROM
 * folds this read-back (not the written key) into its integrity pattern. */
#define CY_SYSPM_HIBRAM_LOCK_READBACK_AFTER_CLR0        (0x2UL)

/** Expected PWR_MACRO_CTL_LOCK read-back after BOOT_ROM writes CLR1 (both lock
 * bits cleared = 0b00). Folded into the integrity pattern in place of CLR1. */
#define CY_SYSPM_HIBRAM_LOCK_READBACK_AFTER_CLR1        (0x0UL)
#endif

/*******************************************************************************
*       Internal Variables
*******************************************************************************/

/* Array of the callback roots */
static cy_stc_syspm_callback_t* pmCallbackRoot[CALLBACK_ROOT_NR] = {0};

/* The array of the pointers to failed callback */
static cy_stc_syspm_callback_t* failedCallback[CALLBACK_ROOT_NR] = {0};

/** Holds DeepSleepMode. Updated by \ref Cy_SysPm_DeepSleepUpdate(). */
static uint32_t cy_DeepSleepMode = (uint32_t)CY_SYSPM_MODE_DEEPSLEEP;


#if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)


/*******************************************************************************
*    Secure Aware Support
*******************************************************************************/
#if defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG)
typedef struct {
    cy_en_syspm_status_t retVal;
} cy_pdl_syspm_srf_status_out_t;

typedef struct {
    cy_en_syspm_waitfor_t waitFor;
} cy_pdl_syspm_srf_cpuentersleep_in_t;

typedef struct {
    cy_en_syspm_waitfor_t waitFor;
} cy_pdl_syspm_srf_cpuenterdeepsleep_in_t;

typedef struct {
    uint32_t mode;
} cy_pdl_syspm_srf_getprogrammedpwrmode_out_t;

typedef struct {
    uint32_t mode;
} cy_pdl_syspm_srf_setpwrmode_in_t;

typedef struct {
    bool retVal;
} cy_pdl_syspm_srf_islpmready_out_t;
#endif

#if defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG)
#if defined(CY_IP_MXCM55)
__WEAK mtb_srf_permission_s_t mtb_pdl_syspm_srf_cm55_permissions[] =
{
    {
        .base = MXCM55,
        .sub_block = 0,
        .write_allowed = true,
    },
};
#endif /* defined(CY_IP_MXCM55) */

__WEAK mtb_srf_permission_s_t mtb_pdl_syspm_srf_pwrmode_permissions[] =
{
    {
        .base = (void*)CY_PPU_MAIN_BASE,
        .sub_block = 0,
        .write_allowed = false,
    },
#if defined(CY_PPU_PD1_BASE)
    {
        .base = (void*)CY_PPU_PD1_BASE,
        .sub_block = 0,
        .write_allowed = true,
    },
#endif /* defined(CY_PPU_PD1_BASE) */
#if defined(CY_PPU_APPCPU_BASE)
    {
        .base = (void*)CY_PPU_APPCPU_BASE,
        .sub_block = 0,
        .write_allowed = true,
    },
#endif /* defined(CY_PPU_APPCPU_BASE) */
#if defined(CY_PPU_APPCPUSS_BASE)
    {
        .base = (void*)CY_PPU_APPCPUSS_BASE,
        .sub_block = 0,
        .write_allowed = true,
    },
#endif /* defined(CY_PPU_APPCPUSS_BASE) */
};

cy_rslt_t cy_pdl_syspm_srf_cpuentersleep_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_cpuentersleep_in_t input;
    cy_pdl_syspm_srf_status_out_t output;
    status = mtb_srf_copy_input_value(&input, sizeof(input), inputs_ns);
    if (status != CY_RSLT_SUCCESS)
        return status;
    output.retVal = Cy_SysPm_CpuEnterSleep(input.waitFor);
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}


cy_rslt_t cy_pdl_syspm_srf_cpuenterdeepsleep_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_cpuenterdeepsleep_in_t input;
    cy_pdl_syspm_srf_status_out_t output;
    status = mtb_srf_copy_input_value(&input, sizeof(input), inputs_ns);
    if (status != CY_RSLT_SUCCESS)
        return status;
    output.retVal = Cy_SysPm_CpuEnterDeepSleep(input.waitFor);
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}


cy_rslt_t cy_pdl_syspm_srf_systementerhibernate_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_status_out_t output;
    output.retVal = Cy_SysPm_SystemEnterHibernate();
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}

cy_rslt_t cy_pdl_syspm_srf_getprogrammedpwrmode_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_getprogrammedpwrmode_out_t output;
    output.mode = (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)((inputs_ns->request).base));
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}

cy_rslt_t cy_pdl_syspm_srf_setpwrmode_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(outputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_setpwrmode_in_t input;
    status = mtb_srf_copy_input_value(&input, sizeof(input), inputs_ns);
    if (status != CY_RSLT_SUCCESS)
        return status;
    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)((inputs_ns->request).base), (uint32_t)input.mode);

    return status;
}

cy_rslt_t cy_pdl_syspm_srf_islpmready_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_islpmready_out_t output;
    output.retVal = Cy_SysPm_IsLpmReady();
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}

#if defined(CY_IP_MXCM55)
cy_rslt_t cy_pdl_syspm_srf_syscm55enable_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(outputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_syscm55enable_in_t input;
    status = mtb_srf_copy_input_value(&input, sizeof(input), inputs_ns);
    if (status != CY_RSLT_SUCCESS)
        return status;
    Cy_SysCM55Enable(
        #if defined(_CY_PDL_SYSPM_PPC_SECURED_MXCM55_CM55) && (_CY_PDL_SYSPM_PPC_SECURED_MXCM55_CM55)
        (MXCM55_Type *)((inputs_ns->request).base),
        #else
        (MXCM55_Type *)GET_NSALIAS_ADDRESS((inputs_ns->request).base),
        #endif
        input.vectorTableOffset,
        input.dbgMode,
        input.waitus);

    return status;
}

cy_rslt_t cy_pdl_syspm_srf_syscm55reset_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(outputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_syscm55reset_in_t input;
    status = mtb_srf_copy_input_value(&input, sizeof(input), inputs_ns);
    if (status != CY_RSLT_SUCCESS)
        return status;
    Cy_SysCM55Reset(
        #if defined(_CY_PDL_SYSPM_PPC_SECURED_MXCM55_CM55) && (_CY_PDL_SYSPM_PPC_SECURED_MXCM55_CM55)
        (MXCM55_Type *)((inputs_ns->request).base),
        #else
        (MXCM55_Type *)GET_NSALIAS_ADDRESS((inputs_ns->request).base),
        #endif
        input.waitus);

    return status;
}

cy_rslt_t cy_pdl_syspm_srf_syscm55disable_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ns);
    CY_UNUSED_PARAMETER(outputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    Cy_SysCM55Disable();
    return (cy_rslt_t)CY_RSLT_SUCCESS;
}
#endif /* defined(CY_IP_MXCM55) */

cy_rslt_t cy_pdl_syspm_srf_systransinitiate_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_status_out_t output;
    output.retVal = Cy_SysPm_SystemTransitionInitiate();
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}

cy_rslt_t cy_pdl_syspm_srf_systransfinalize_impl_s(mtb_srf_input_ns_t* inputs_ns,
                                            mtb_srf_output_ns_t* outputs_ns,
                                            mtb_srf_invec_ns_t* inputs_ptr_ns,
                                            uint8_t inputs_ptr_cnt_ns,
                                            mtb_srf_outvec_ns_t* outputs_ptr_ns,
                                            uint8_t outputs_ptr_cnt_ns)
{
    CY_UNUSED_PARAMETER(inputs_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_ns);
    CY_UNUSED_PARAMETER(inputs_ptr_cnt_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_ns);
    CY_UNUSED_PARAMETER(outputs_ptr_cnt_ns);

    cy_rslt_t status;
    cy_pdl_syspm_srf_status_out_t output;
    output.retVal = Cy_SysPm_SystemTransitionFinalize();
    status = mtb_srf_copy_output_value(outputs_ns, &output, sizeof(output));

    return status;
}

/* All operations for the SYSPM submodule of the PDL module */
mtb_srf_op_s_t _cy_pdl_syspm_srf_operations[] =
{
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_CPUENTERSLEEP,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_cpuentersleep_impl_s,
        .input_values_len = sizeof(cy_pdl_syspm_srf_cpuentersleep_in_t),
        .output_values_len = sizeof(cy_pdl_syspm_srf_status_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
        .num_allowed = 0UL,
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_CPUENTERDEEPSLEEP,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_cpuenterdeepsleep_impl_s,
        .input_values_len = sizeof(cy_pdl_syspm_srf_cpuenterdeepsleep_in_t),
        .output_values_len = sizeof(cy_pdl_syspm_srf_status_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
      .num_allowed = 0UL,
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SYSTEMENTERHIBERNATE,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_systementerhibernate_impl_s,
        .input_values_len = 0UL,
        .output_values_len = sizeof(cy_pdl_syspm_srf_status_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
        .num_allowed = 0UL,
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_GETPROGRAMMEDPWRMODE,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_getprogrammedpwrmode_impl_s,
        .input_values_len = 0UL,
        .output_values_len = sizeof(cy_pdl_syspm_srf_getprogrammedpwrmode_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = mtb_pdl_syspm_srf_pwrmode_permissions,
        .num_allowed = (sizeof(mtb_pdl_syspm_srf_pwrmode_permissions)/sizeof(mtb_pdl_syspm_srf_pwrmode_permissions[0]))
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SETPWRMODE,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_setpwrmode_impl_s,
        .input_values_len = sizeof(cy_pdl_syspm_srf_setpwrmode_in_t),
        .output_values_len = 0UL,
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = mtb_pdl_syspm_srf_pwrmode_permissions,
        .num_allowed = (sizeof(mtb_pdl_syspm_srf_pwrmode_permissions)/sizeof(mtb_pdl_syspm_srf_pwrmode_permissions[0]))
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_ISLPMREADY,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_islpmready_impl_s,
        .input_values_len = 0UL,
        .output_values_len = sizeof(cy_pdl_syspm_srf_islpmready_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
        .num_allowed = 0UL,
    },
#if defined(CY_IP_MXCM55)
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SYSCM55ENABLE,
        .write_required = true,
        .impl = cy_pdl_syspm_srf_syscm55enable_impl_s,
        .input_values_len = sizeof(cy_pdl_syspm_srf_syscm55enable_in_t),
        .output_values_len = 0UL,
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = mtb_pdl_syspm_srf_cm55_permissions,
        .num_allowed = (sizeof(mtb_pdl_syspm_srf_cm55_permissions)/sizeof(mtb_pdl_syspm_srf_cm55_permissions[0]))
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SYSCM55RESET,
        .write_required = true,
        .impl = cy_pdl_syspm_srf_syscm55reset_impl_s,
        .input_values_len = sizeof(cy_pdl_syspm_srf_syscm55reset_in_t),
        .output_values_len = 0UL,
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = mtb_pdl_syspm_srf_cm55_permissions,
        .num_allowed = (sizeof(mtb_pdl_syspm_srf_cm55_permissions)/sizeof(mtb_pdl_syspm_srf_cm55_permissions[0]))
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SYSCM55DISABLE,
        .write_required = true,
        .impl = cy_pdl_syspm_srf_syscm55disable_impl_s,
        .input_values_len = 0UL,
        .output_values_len = 0UL,
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
        .num_allowed = 0UL,
    },
#endif /* defined(CY_IP_MXCM55) */
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SYSTRANSINITIATE,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_systransinitiate_impl_s,
        .input_values_len = 0UL,
        .output_values_len = sizeof(cy_pdl_syspm_srf_status_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
        .num_allowed = 0UL,
    },
    {
        .module_id = MTB_SRF_MODULE_PDL,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .op_id = CY_PDL_SYSPM_OP_SYSTRANSFINALIZE,
        .write_required = false,
        .impl = cy_pdl_syspm_srf_systransfinalize_impl_s,
        .input_values_len = 0UL,
        .output_values_len = sizeof(cy_pdl_syspm_srf_status_out_t),
        .input_len ={ 0UL, 0UL, 0UL },
        .needs_copy = { false, false, false },
        .output_len ={ 0UL, 0UL, 0UL },
        .allowed_rsc = NULL,
        .num_allowed = 0UL,
    },
};
#endif /* defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) */

/*******************************************************************************
* Function Name: Cy_SysPm_HibernateRamContextTableAddress
****************************************************************************//**
*
* This function gets the address at which the context table is stored in RRAM
*
*
* \return
* \ref the RRAM address at which context table is stored
*
*******************************************************************************/
static uint32_t Cy_SysPm_HibernateRamContextTableAddress(void)
{
    #if defined (COMPONENT_SECURE_DEVICE)
    cy_en_syslib_lcs_mode_t lcsMode = Cy_SysLib_GetDeviceLCS(SRSS_LCS_DATA_BASE);
    if ((lcsMode == CY_SYSLIB_LCS_VIRGIN) || (lcsMode == CY_SYSLIB_LCS_SORT)||
                (lcsMode == CY_SYSLIB_LCS_PROVISIONED))
    {
        /* Access using the secure alias */
        return  GET_ALIAS_ADDRESS(CY_SYSPM_CONTEXT_TABLE_RRAM_ADDRESS);
    }
    #endif
    /* Access using the non-secure alias */
    return GET_NSALIAS_ADDRESS(CY_SYSPM_CONTEXT_TABLE_RRAM_ADDRESS);
}


/*******************************************************************************
* Function Name: Cy_SysPm_HibernateRamContextOverrideValue
****************************************************************************//**
*
* Invoked by \ref Cy_SysPm_HibernateRamContextSave() for every entry in the
* HIB-RAM Context Restore Address table. It forces a specific value to be
* stored to SRAM (and folded into the checksum) instead of the live register
* read value for registers whose read value differs from the value BOOT_ROM
* must write back on wakeup.
*
* This handles the SRAM retention for the PWR_MACRO_CTL_LOCK / PWR_MACRO_CTL
* registers:
*  - The two PWR_MACRO_CTL_LOCK entries are forced to the hard-coded unlock
*    keys (CLR0 then CLR1) so BOOT_ROM can unlock the control register during
*    restore.
*  - The PWR_MACRO_CTL entry keeps the application-programmed retention map but
*    forces block 0 (BOOT_ROM CSTACK) to remain retained.
* All other entries return the read value unchanged.
*
* \param regAddress  Address of the register read from the context table.
* \param entryIndex  Zero-based index of the entry within the table. Index 0
*                    marks the first entry of a fresh save pass and is used to
*                    reset the per-pass lock-write sequence counter.
* \param readValue   Value read from \p regAddress by the PDL.
*
* \return The value to store to SRAM for this entry.
*
*******************************************************************************/
static uint32_t Cy_SysPm_HibernateRamContextOverrideValue(const volatile uint32_t* regAddress, uint32_t entryIndex, uint32_t readValue)
{
    /* Tracks which of the two PWR_MACRO_CTL_LOCK writes is being processed. */
    static uint32_t lockWriteCount = 0U;
    uint32_t dataValue = readValue;
    uint32_t regAddr = (uint32_t)regAddress & CY_SYSPM_HIBRAM_ADDR_ALIAS_MASK;

    /* Reset the per-pass lock sequence counter at the start of a new save pass. */
    if (entryIndex == 0U)
    {
        lockWriteCount = 0U;
    }

    if (regAddr == CY_SYSPM_HIBRAM_PWR_MACRO_CTL_LOCK_ADDR)
    {
        /* The lock register read value is not its write value: force the two
         * hard-coded unlock keys in sequence. BOOT_ROM will issue these two
         * writes to unlock PWR_MACRO_CTL before programming the retention map. */
        lockWriteCount++;
        dataValue = (lockWriteCount == 1U) ? MXSRAMC_PWR_MACRO_CTL_LOCK_CLR0 :
                                             MXSRAMC_PWR_MACRO_CTL_LOCK_CLR1;
    }
    else if (regAddr == CY_SYSPM_HIBRAM_PWR_MACRO_CTL_ADDR)
    {
        /* PWR_MACRO_CTL is readable only while unlocked. The application's
         * Cy_SysPm_SetSRAMMacroPwrMode() re-locks it (SET01) after programming
         * the retention map, so the value read by the caller (readValue) while
         * locked is 0. Unlock (CLR0, CLR1), read the live retention map, then
         * re-lock (SET01), mirroring the access sequence used by
         * Cy_SysPm_SetSRAMMacroPwrModeInline. */
        uint32_t liveValue;
        MXSRAMC_PWR_MACRO_CTL_LOCK(CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM) = MXSRAMC_PWR_MACRO_CTL_LOCK_CLR0;
        MXSRAMC_PWR_MACRO_CTL_LOCK(CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM) = MXSRAMC_PWR_MACRO_CTL_LOCK_CLR1;
        liveValue = MXSRAMC_PWR_MACRO_CTL(CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM);
        MXSRAMC_PWR_MACRO_CTL_LOCK(CY_SYSPM_HIBRAM_RETAIN_SRAM_NUM) = MXSRAMC_PWR_MACRO_CTL_LOCK_SET01;

        /* Keep the application-programmed retention map (0 = retained, 1 = off)
         * but force block 0 (BOOT_ROM CSTACK) to be retained so BOOT_ROM does
         * not power it down mid-restore and crash. */
        dataValue = liveValue & ~CY_SYSPM_HIBRAM_SRAM_BLOCK0_MSK;
    }
    else
    {
        /* No override: store the value read from the register. */
    }

    return dataValue;
}

/*******************************************************************************
* Function Name: Cy_SysPm_HibernateRamContextChecksumValue
****************************************************************************//**
*
* Returns the value BOOT_ROM will read BACK from the register after it writes
* the stored value during context restore. BOOT_ROM accumulates its integrity
* pattern from these read-back values, so the running checksum built by
* \ref Cy_SysPm_HibernateRamContextSave() must use the read-back value, not the
* written value, otherwise the pattern will not reconcile and restore aborts.
*
* For most registers the read-back equals the written value. The
* PWR_MACRO_CTL_LOCK register is the exception: it is write-1-to-clear and does
* not read back its write key. Starting from the default-locked state (0b11):
*  - after writing CLR0 the register reads 0b10 (=2)
*  - after writing CLR1 the register reads 0b00 (=0)
*
* \param regAddress  Address of the register for this entry.
* \param entryIndex  Zero-based index of the entry. Index 0 resets the per-pass
*                    lock sequence counter.
* \param storedValue Value stored to SRAM (the value BOOT_ROM writes).
*
* \return The value BOOT_ROM will read back and fold into its integrity pattern.
*
*******************************************************************************/
static uint32_t Cy_SysPm_HibernateRamContextChecksumValue(const volatile uint32_t* regAddress, uint32_t entryIndex, uint32_t storedValue)
{
    /* Tracks which of the two PWR_MACRO_CTL_LOCK writes is being processed. */
    static uint32_t lockReadbackCount = 0U;
    uint32_t readbackValue = storedValue;
    uint32_t regAddr = (uint32_t)regAddress & CY_SYSPM_HIBRAM_ADDR_ALIAS_MASK;

    /* Reset the per-pass lock sequence counter at the start of a new save pass. */
    if (entryIndex == 0U)
    {
        lockReadbackCount = 0U;
    }

    if (regAddr == CY_SYSPM_HIBRAM_PWR_MACRO_CTL_LOCK_ADDR)
    {
        /* The lock register does not read back its write key. BOOT_ROM folds
         * the post-write read-back into the checksum, so mirror that here:
         * CLR0 -> reads 0b10, CLR1 -> reads 0b00. */
        lockReadbackCount++;
        readbackValue = (lockReadbackCount == 1U) ? CY_SYSPM_HIBRAM_LOCK_READBACK_AFTER_CLR0 :
                                                    CY_SYSPM_HIBRAM_LOCK_READBACK_AFTER_CLR1;
    }
    /* PWR_MACRO_CTL and all other registers read back the written value once
     * the lock (if any) is open, so the stored value is used unchanged. */

    return readbackValue;
}

/*******************************************************************************
* Function Name: Cy_SysPm_HibernateRamContextSave
****************************************************************************//**
*
* This function reads the context table from the RRAM and saves the context info
* starting from the specified SRAM Address
*
* Context table specifies a set of MMIO register addresses whose value is to be
* stored in the SRAM before entering the HIB_RAM. On wake, BOOT_ROM reads
* these values and performs the context restore
*
* \return
* \ref cy_en_syspm_status_t
*
*******************************************************************************/
static cy_en_syspm_status_t Cy_SysPm_HibernateRamContextSave(void)
{
    uint32_t  rramReadVal;
    uint32_t* sramAddress;
    uint32_t  numEntries = 0;
    uint32_t  totalValue = 0;
    uint32_t  rramReadAddr = Cy_SysPm_HibernateRamContextTableAddress();

    /** Context table contains,
     * 1. The sram address to start writing the context data
     * 2. Number of register address entries,
     * 3. The list of register address */

    /* Reading the SRAM address to which context info is to be stored */
    if(CY_RRAM_SUCCESS != Cy_RRAM_NvmReadByteArray(RRAMC0, rramReadAddr,
                                (uint8_t*)&rramReadVal,sizeof(rramReadVal)))
    {
        return CY_SYSPM_FAIL;
    }
    sramAddress = (uint32_t*)rramReadVal;
    rramReadAddr += sizeof(rramReadVal);

    /* Read the number of context table entries */
    if( CY_RRAM_SUCCESS != Cy_RRAM_NvmReadByteArray(RRAMC0, rramReadAddr,
                            (uint8_t*)&numEntries,sizeof(numEntries)))
    {
        return CY_SYSPM_FAIL;
    }

    /* Validate the number of entries */
    if(( numEntries == 0U) || (numEntries > CY_SYSPM_HIB_RAM_CONTEXT_MAX_ENTRIES))
    {
        return CY_SYSPM_FAIL;
    }
    rramReadAddr += sizeof(rramReadVal);

    /* Use a pointer to access the array elements - avoid VLA for MISRA compliance */
    /* SRAM address array size is (numEntries+1)*2 to store register value/masked
       register value plus total value and masked total value */
    uint32_t *sramAddressArray = (uint32_t *)sramAddress;

    /* Proceed with the context save if any entries specified */
    /* Read the register address one by one */
    for( size_t index = 0; index < numEntries; index++)
    {
        volatile uint32_t* regAddress1;
        volatile uint32_t* regAddress2;
        uint32_t value1;
        uint32_t value2;
        uint32_t dataValue;

        /* Read once */
        if( CY_RRAM_SUCCESS != Cy_RRAM_NvmReadByteArray(RRAMC0, rramReadAddr, (uint8_t*)&rramReadVal,sizeof(rramReadVal)))
        {
            return CY_SYSPM_FAIL;
        }
        regAddress1 = (volatile uint32_t*)rramReadVal;
        /* Read twice  */
        if( CY_RRAM_SUCCESS != Cy_RRAM_NvmReadByteArray(RRAMC0, rramReadAddr, (uint8_t*)&rramReadVal,sizeof(rramReadVal)))
        {
            return CY_SYSPM_FAIL;
        }
        regAddress2 = (volatile uint32_t *)rramReadVal;
        /* Check if the register address read in the first and second attempt matches */
        if( regAddress1 != regAddress2)
        {
            return CY_SYSPM_FAIL;
        }
        /* Read the value from the register address once */
        value1 = *(regAddress1);
        /* Read the value from the register address twice */
        value2 = *(regAddress1);
        /* Check if the value read in the first and second attempt matches */
        if( value1 != value2 )
        {
            return CY_SYSPM_FAIL;
        }
        /* Force a specific value for registers whose read value differs from
         * the value BOOT_ROM must restore (the SRAM PWR_MACRO_CTL_LOCK /
         * PWR_MACRO_CTL entries). For all other entries the read value is
         * returned unchanged. This is the value BOOT_ROM writes on restore. */
        dataValue = Cy_SysPm_HibernateRamContextOverrideValue(regAddress1, (uint32_t)index, value1);
        /* Write the data value to SRAM  */
        sramAddressArray[index*2U] = dataValue;
        /* Write the data value XOR'd with mask to SRAM */
        sramAddressArray[(index*2U)+1U] = dataValue ^ CY_SYSPM_CONTEXT_DATA_VALUE_MASK;
        /* BOOT_ROM accumulates its integrity pattern from the value it reads
         * BACK after writing each register. For the PWR_MACRO_CTL_LOCK entries
         * the read-back differs from the written key (write-1-to-clear), so
         * fold the expected read-back - not the written value - into the
         * running sum so the pattern reconciles during restore. */
        totalValue += Cy_SysPm_HibernateRamContextChecksumValue(regAddress1, (uint32_t)index, dataValue);
        rramReadAddr += sizeof(rramReadVal);
    }
    /* Write the total sum of all the values to SRAM */
    sramAddressArray[numEntries*2U] = totalValue;

    /* Write the total sum of all the values XOR'd with mask to SRAM */
    sramAddressArray[(numEntries*2U)+1U] = totalValue ^ CY_SYSPM_CONTEXT_DATA_VALUE_MASK;
    return CY_SYSPM_SUCCESS;
}

/*******************************************************************************
* Function Name: Cy_SysPm_SetHibernateRamBits
****************************************************************************//**
*
* Sets the Hibernate RAM and Hibernate bit. This bit specifies that the System
* desires to go to Hibernate RAM power mode
*
*******************************************************************************/

static void Cy_SysPm_SetHibernateRamBits(void)
{
    /* Preserve the token that will be retained through a wakeup sequence.
    * This could be used by Cy_SysLib_GetResetReason() to differentiate
    * Wakeup from a general reset event.
    * Preserve the wakeup source(s) configuration.
    */
    SRSS_PWR_HIBERNATE = (SRSS_PWR_HIBERNATE | CY_SYSPM_HIBERNATE_RAM_TOKEN);

    /* First write */
    SRSS_PWR_HIBERNATE |= CY_SYSPM_SET_HIBERNATE_RAM_MODE;

    /* The second write unlocks */
    SRSS_PWR_HIBERNATE |= CY_SYSPM_SET_HIBERNATE_RAM_MODE;

    /* Third write sets HIB_RAM and HIBERNATE bit */
    SRSS_PWR_HIBERNATE |= CY_SYSPM_SET_HIBERNATE_RAM_MODE;

    /* Read register to make sure it is settled */
    (void) SRSS_PWR_HIBERNATE;
}
#endif /* defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1) */

void Cy_SysPm_DeepSleepSetup(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{
    cy_DeepSleepMode = (uint32_t) deepSleepMode;
}

void Cy_SysPm_DeepSleepUpdate(void)
{
    cy_DeepSleepMode = (uint32_t) Cy_SysPm_GetDeepSleepMode();
    // Currently CM33_S doesn't reference cy_DeepSleepMode (avoid compiler error)
    CY_UNUSED_PARAMETER(cy_DeepSleepMode);
}

void Cy_SysPm_Init(void)
{
    if(CY_SYSPM_WARM_BOOT_MODE != Cy_SysPm_GetBootMode())
    {
        /* Set Default mode to DEEPSLEEP */
        (void)Cy_SysPm_SetDeepSleepMode(CY_SYSPM_MODE_DEEPSLEEP);
    }

#if !defined (CY_PDL_TZ_ENABLED)
    cy_en_ipcsema_status_t ipcStatus;
    /* Initialize IP Semaphore */
    ipcStatus = Cy_IPC_Sema_Init(IPC0_SEMA_CH_NUM, 0UL, NULL);
    CY_ASSERT_L2(CY_IPC_SEMA_SUCCESS == ipcStatus);
    (void) ipcStatus; /* Suppress 'unused variable' warning */
#endif
}

cy_en_syspm_status_t Cy_SysPm_CpuEnterSleep(cy_en_syspm_waitfor_t waitFor)
{
    uint32_t interruptState;
    uint32_t cbSleepRootIdx = (uint32_t) CY_SYSPM_SLEEP;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;

    CY_ASSERT_L3(CY_SYSPM_IS_WAIT_FOR_VALID(waitFor));

    /* Call registered callback functions with CY_SYSPM_CHECK_READY parameter */
    if (pmCallbackRoot[cbSleepRootIdx] != NULL)
    {
        retVal = Cy_SysPm_ExecuteCallback(CY_SYSPM_SLEEP, CY_SYSPM_CHECK_READY);
    }

    /* The CPU can switch into the Sleep power mode only when
    *  all executed registered callback functions with the CY_SYSPM_CHECK_READY
    *  parameter return CY_SYSPM_SUCCESS.
    */
    if(retVal == CY_SYSPM_SUCCESS)
    {
        #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55)
        mtb_srf_invec_ns_t* inVec = NULL;
        mtb_srf_outvec_ns_t* outVec = NULL;
        cy_rslt_t result = CY_RSLT_SUCCESS;

        result = mtb_srf_pool_allocate(&cy_pdl_srf_default_pool, &inVec, &outVec, CY_PDL_SYSPM_SRF_POOL_TIMEOUT);
        if (result != CY_RSLT_SUCCESS)
        {
            return CY_SYSPM_FAIL;
        }
        #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55) */

        /* Call the registered callback functions with
        * CY_SYSPM_BEFORE_TRANSITION parameter
        */
        interruptState = Cy_SysLib_EnterCriticalSection();
        if (pmCallbackRoot[cbSleepRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_SLEEP, CY_SYSPM_BEFORE_TRANSITION);
        }

        #if defined(COMPONENT_SECURE_DEVICE) || !defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) || (CY_CPU_CORTEX_M55)
        /* The CPU enters the Sleep power mode upon execution of WFI/WFE */
        SCB_SCR &= (uint32_t) ~SCB_SCR_SLEEPDEEP_Msk;
        __DSB();                   /* Ensure completion of memory access */

        if(waitFor != CY_SYSPM_WAIT_FOR_EVENT)
        {
            __WFI();
        }
        else
        {
            __WFE();
        }

        /* Clear SCB_SCR_SLEEPDEEP flag */
        SCB_SCR &= (uint32_t) ~SCB_SCR_SLEEPDEEP_Msk;
        #else
        mtb_srf_output_ns_t* output = NULL;
        cy_pdl_syspm_srf_cpuentersleep_in_t input_args;
        cy_pdl_syspm_srf_status_out_t output_args;
        input_args.waitFor = waitFor;
        cy_pdl_invoke_srf_args invoke_args =
        {
            .inVec = inVec,
            .outVec = outVec,
            .output_ptr = &output,
            .op_id = CY_PDL_SYSPM_OP_CPUENTERSLEEP,
            .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
            .base = NULL,
            .sub_block = 0UL,
            .input_base = (uint8_t*)&input_args,
            .input_len = sizeof(input_args),
            .output_base = (uint8_t*)&output_args,
            .output_len = sizeof(output_args),
            .invec_bases = NULL,
            .invec_sizes = 0UL,
            .outvec_bases = NULL,
            .outvec_sizes = 0UL
        };
        result = _Cy_PDL_Invoke_SRF(&invoke_args);
        CY_ASSERT_L2(result == CY_RSLT_SUCCESS);
        memcpy(&output_args, &(output->output_values[0]), sizeof(output_args));
        retVal = output_args.retVal;
        #endif /* defined(COMPONENT_SECURE_DEVICE) || !defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) || (CY_CPU_CORTEX_M55) */

        Cy_SysLib_ExitCriticalSection(interruptState);

        /* Call the registered callback functions with the
        *  CY_SYSPM_AFTER_TRANSITION parameter
        */
        if (pmCallbackRoot[cbSleepRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_SLEEP, CY_SYSPM_AFTER_TRANSITION);
        }

        #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55)
        result = mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
        CY_ASSERT_L2(result == CY_RSLT_SUCCESS);
        CY_UNUSED_PARAMETER(result);
        #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55) */
    }
    else
    {
        /* Execute callback functions with the CY_SYSPM_CHECK_FAIL parameter to
        *  undo everything done in the callback with the CY_SYSPM_CHECK_READY
        *  parameter
        */
        (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_SLEEP, CY_SYSPM_CHECK_FAIL);
        retVal = CY_SYSPM_FAIL;
    }
    return retVal;
}

#if (CY_IP_MXS22SRSS_VERSION < 2) /*ADDED MANUALLY*/
cy_en_syspm_status_t Cy_SysPm_SetSysDeepSleepMode(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    switch(deepSleepMode)
    {
        case CY_SYSPM_MODE_DEEPSLEEP:
        {
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE, (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM0_BASE, (uint32_t)CY_SYSTEM_SRAM0_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM1_BASE, (uint32_t)CY_SYSTEM_SRAM1_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPU_BASE, (uint32_t)CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR &= ~(SCS_CPPWR_SU10_Msk);
#endif

            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        case CY_SYSPM_MODE_DEEPSLEEP_RAM:
        {
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE, (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM0_BASE, (uint32_t)CY_SYSTEM_SRAM0_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM1_BASE, (uint32_t)CY_SYSTEM_SRAM1_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPU_BASE, (uint32_t)CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR |= SCS_CPPWR_SU10_Msk;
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
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE, (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM0_BASE, (uint32_t)CY_SYSTEM_SRAM0_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SRAM1_BASE, (uint32_t)CY_SYSTEM_SRAM1_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SYSCPU_BASE, (uint32_t)CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR |= SCS_CPPWR_SU10_Msk;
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
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

cy_en_syspm_deep_sleep_mode_t Cy_SysPm_GetSysDeepSleepMode(void)
{
    uint32_t mode;
    cy_en_syspm_deep_sleep_mode_t deepSleepMode;

    #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG)
    cy_rslt_t retVal = CY_RSLT_SUCCESS;
    mtb_srf_invec_ns_t* inVec = NULL;
    mtb_srf_outvec_ns_t* outVec = NULL;

    retVal = mtb_srf_pool_allocate(&cy_pdl_srf_default_pool, &inVec, &outVec, CY_PDL_SYSPM_SRF_POOL_TIMEOUT);
    CY_ASSERT_L2(retVal == CY_RSLT_SUCCESS);

    mtb_srf_output_ns_t* output = NULL;
    cy_pdl_syspm_srf_getprogrammedpwrmode_out_t output_args;
    cy_pdl_invoke_srf_args invoke_args =
    {
        .inVec = inVec,
        .outVec = outVec,
        .output_ptr = &output,
        .op_id = CY_PDL_SYSPM_OP_GETPROGRAMMEDPWRMODE,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .base = (void*)CY_PPU_MAIN_BASE,
        .sub_block = 0UL,
        .input_base = NULL,
        .input_len = 0UL,
        .output_base = (uint8_t*)&output_args,
        .output_len = sizeof(output_args),
        .invec_bases = NULL,
        .invec_sizes = 0UL,
        .outvec_bases = NULL,
        .outvec_sizes = 0UL
    };
    retVal = _Cy_PDL_Invoke_SRF(&invoke_args);
    CY_ASSERT_L2(retVal == CY_RSLT_SUCCESS);
    memcpy((void*)&output_args, (void*)&(output->output_values[0]), sizeof(output_args));
    mode = output_args.mode;

    retVal = mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
    CY_ASSERT_L2(retVal == CY_RSLT_SUCCESS);
    CY_UNUSED_PARAMETER(retVal);
    #else
    mode = (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE);
    #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) */

    switch(mode)
    {
        case (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP;
        }
        break;

        case (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_RAM_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_RAM;
        }
        break;

        case (uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_OFF_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_OFF;
        }
        break;

        default:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_NONE;
        }
        break;
    }

    return deepSleepMode;
}

#if (CY_IP_MXS22SRSS_VERSION < 2)
cy_en_syspm_status_t Cy_SysPm_SetAppDeepSleepMode(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    switch(deepSleepMode)
    {
        case CY_SYSPM_MODE_DEEPSLEEP:
        {
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD1_BASE, (uint32_t)CY_SYSTEM_PD1_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE, (uint32_t)CY_SYSTEM_APPCPU_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPUSS_BASE, (uint32_t)CY_SYSTEM_APPCPUSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR &= ~(SCS_CPPWR_SU10_Msk);
#endif
            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        case CY_SYSPM_MODE_DEEPSLEEP_RAM:
        {
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD1_BASE, (uint32_t)CY_SYSTEM_PD1_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE, (uint32_t)CY_SYSTEM_APPCPU_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPUSS_BASE, (uint32_t)CY_SYSTEM_APPCPUSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR |= SCS_CPPWR_SU10_Msk;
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
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD1_BASE, (uint32_t)CY_SYSTEM_PD1_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE, (uint32_t)CY_SYSTEM_APPCPU_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPUSS_BASE, (uint32_t)CY_SYSTEM_APPCPUSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR |= SCS_CPPWR_SU10_Msk;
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

cy_en_syspm_deep_sleep_mode_t Cy_SysPm_GetAppDeepSleepMode(void)
{
    uint32_t mode;
    cy_en_syspm_deep_sleep_mode_t deepSleepMode;

    mode = (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_PD1_BASE);

    switch(mode)
    {
        case (uint32_t)CY_SYSTEM_PD1_PPU_DEEPSLEEP_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP;
        }
        break;

        case (uint32_t)CY_SYSTEM_PD1_PPU_DEEPSLEEP_RAM_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_RAM;
        }
        break;

        case (uint32_t)CY_SYSTEM_PD1_PPU_DEEPSLEEP_OFF_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_OFF;
        }
        break;

        default:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_NONE;
        }
        break;
    }

    return deepSleepMode;
}
#endif /* (CY_IP_MXS22SRSS_VERSION < 2) */

#if (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 2) /*ADDED MANUALLY*/ /* should be replaced by device specific check */
/* PD1 PPU policies are identical (OFF) for DEEPSLEEP_RAM and DEEPSLEEP_OFF, so the
 * last mode requested through Cy_SysPm_SetAppDeepSleepMode() is kept to tell them apart. */
static cy_en_syspm_deep_sleep_mode_t cy_AppDeepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_NONE;

cy_en_syspm_status_t Cy_SysPm_SetAppDeepSleepMode(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    switch(deepSleepMode)
    {
        case CY_SYSPM_MODE_DEEPSLEEP:
        {
            /* PD1 power domains: PD_APPSS, APPSS, PD_APPCPU, PD_U85, PD_GFXSS, PD_ISP, PD_VDEC, PD_VENC */
            #if defined(CY_PPU_PD_APPSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_APPSS_BASE,  (uint32_t)CY_SYSTEM_PD_APPSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_APPSS_BASE */
            #if defined(CY_PPU_APPSS_BASE)
                if (cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_APPSS_BASE) == PPU_V1_MODE_ON )
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPSS_BASE,     (uint32_t)CY_SYSTEM_APPSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_APPSS_BASE */
            #if defined(CY_PPU_APPCPU_BASE)
                if (cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE) == PPU_V1_MODE_ON )
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE,    (uint32_t)CY_SYSTEM_APPCPU_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_APPCPU_BASE */
            #if defined(CY_PPU_U85_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_MXU85_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_MXU85_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_U85_BASE,       (uint32_t)CY_SYSTEM_PD_U85_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_U85_BASE */
            #if defined(CY_PPU_GFXSS_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_GFXSS_GPU_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_GFXSS_GPU_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_GFXSS_BASE,     (uint32_t)CY_SYSTEM_PD_GFXSS_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_GFXSS_BASE */
            #if defined(CY_PPU_ISP_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_CSI_ISP_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_CSI_ISP_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_ISP_BASE,       (uint32_t)CY_SYSTEM_PD_ISP_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_ISP_BASE */
            #if defined(CY_PPU_VDEC_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_VDEC_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_VDEC_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_VDEC_BASE,      (uint32_t)CY_SYSTEM_PD_VDEC_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_VDEC_BASE */
            #if defined(CY_PPU_VENC_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_VENC_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_VENC_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_VENC_BASE,      (uint32_t)CY_SYSTEM_PD_VENC_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_VENC_BASE */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR &= ~(SCS_CPPWR_SU10_Msk);
#endif
            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        case CY_SYSPM_MODE_DEEPSLEEP_RAM:
        {
            /* PD1 power domains: PD_APPSS, APPSS, PD_APPCPU, PD_U85, PD_GFXSS, PD_ISP, PD_VDEC, PD_VENC */
            #if defined(CY_PPU_PD_APPSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_APPSS_BASE,  (uint32_t)CY_SYSTEM_PD_APPSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_APPSS_BASE */
            #if defined(CY_PPU_APPSS_BASE)
                if (cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_APPSS_BASE) == PPU_V1_MODE_ON )
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPSS_BASE,     (uint32_t)CY_SYSTEM_APPSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_APPSS_BASE */
            #if defined(CY_PPU_APPCPU_BASE)
                if (cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE) == PPU_V1_MODE_ON )
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE,    (uint32_t)CY_SYSTEM_APPCPU_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_APPCPU_BASE */
            #if defined(CY_PPU_U85_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_MXU85_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_MXU85_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_U85_BASE,       (uint32_t)CY_SYSTEM_PD_U85_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_U85_BASE */
            #if defined(CY_PPU_GFXSS_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_GFXSS_GPU_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_GFXSS_GPU_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_GFXSS_BASE,     (uint32_t)CY_SYSTEM_PD_GFXSS_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_GFXSS_BASE */
            #if defined(CY_PPU_ISP_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_CSI_ISP_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_CSI_ISP_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_ISP_BASE,       (uint32_t)CY_SYSTEM_PD_ISP_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_ISP_BASE */
            #if defined(CY_PPU_VDEC_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_VDEC_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_VDEC_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_VDEC_BASE,      (uint32_t)CY_SYSTEM_PD_VDEC_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_VDEC_BASE */
            #if defined(CY_PPU_VENC_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_VENC_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_VENC_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_VENC_BASE,      (uint32_t)CY_SYSTEM_PD_VENC_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_VENC_BASE */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR |= SCS_CPPWR_SU10_Msk;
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
            /* PD1 power domains: PD_APPSS, APPSS, PD_APPCPU, PD_U85, PD_GFXSS, PD_ISP, PD_VDEC, PD_VENC */
            #if defined(CY_PPU_PD_APPSS_BASE)
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_PD_APPSS_BASE,  (uint32_t)CY_SYSTEM_PD_APPSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            #endif /* CY_PPU_PD_APPSS_BASE */
            #if defined(CY_PPU_APPSS_BASE)
                if (cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_APPSS_BASE) == PPU_V1_MODE_ON )
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPSS_BASE,     (uint32_t)CY_SYSTEM_APPSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_APPSS_BASE */
            #if defined(CY_PPU_APPCPU_BASE)
                if (cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE) == PPU_V1_MODE_ON )
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_APPCPU_BASE,    (uint32_t)CY_SYSTEM_APPCPU_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_APPCPU_BASE */
            #if defined(CY_PPU_U85_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_MXU85_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_MXU85_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_U85_BASE,       (uint32_t)CY_SYSTEM_PD_U85_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_U85_BASE */
            #if defined(CY_PPU_GFXSS_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_GFXSS_GPU_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_GFXSS_GPU_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_GFXSS_BASE,     (uint32_t)CY_SYSTEM_PD_GFXSS_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_GFXSS_BASE */
            #if defined(CY_PPU_ISP_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_CSI_ISP_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_CSI_ISP_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_ISP_BASE,       (uint32_t)CY_SYSTEM_PD_ISP_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_ISP_BASE */
            #if defined(CY_PPU_VDEC_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_VDEC_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_VDEC_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_VDEC_BASE,      (uint32_t)CY_SYSTEM_PD_VDEC_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_VDEC_BASE */
            #if defined(CY_PPU_VENC_BASE)
                if (Cy_SysClk_IsPeriGroupSlaveCtlSet(CY_MMIO_VENC_GROUP_NR, CY_SYSCLK_PERI_GROUP_SL_CTL , CY_MMIO_VENC_SLAVE_NR))
                {
                    (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_VENC_BASE,      (uint32_t)CY_SYSTEM_PD_VENC_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
                }
            #endif /* CY_PPU_VENC_BASE */

#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33) || (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
            SCS_CPPWR |= SCS_CPPWR_SU10_Msk;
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

    if (CY_SYSPM_SUCCESS == retVal)
    {
        cy_AppDeepSleepMode = deepSleepMode;
    }
    return retVal;
}

cy_en_syspm_deep_sleep_mode_t Cy_SysPm_GetAppDeepSleepMode(void)
{
    uint32_t mode;
    cy_en_syspm_deep_sleep_mode_t deepSleepMode;

    /* The application (PD1) mode is programmed in PD_APPSS by Cy_SysPm_SetAppDeepSleepMode().
     * PD_CORESS belongs to the system (PD0) and is set by Cy_SysPm_SetSysDeepSleepMode(). */
    mode = (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_PD_APPSS_BASE);

    switch(mode)
    {
        case (uint32_t)CY_SYSTEM_PD_APPSS_PPU_DEEPSLEEP_MODE:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP;
        }
        break;

        case (uint32_t)CY_SYSTEM_PD_APPSS_PPU_DEEPSLEEP_OFF_MODE:
        {
            /* Same PD_APPSS policy for DEEPSLEEP_RAM and DEEPSLEEP_OFF: use the mode set by this
             * image, else (set by another image, e.g. the secure init) follow the system mode. */
            if ((CY_SYSPM_MODE_DEEPSLEEP_RAM == cy_AppDeepSleepMode) || (CY_SYSPM_MODE_DEEPSLEEP_OFF == cy_AppDeepSleepMode))
            {
                deepSleepMode = cy_AppDeepSleepMode;
            }
            else if ((uint32_t)CY_SYSTEM_PD_CORESS_PPU_DEEPSLEEP_RAM_MODE ==
                     (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_PD_CORESS_BASE))
            {
                deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_RAM;
            }
            else
            {
                deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_OFF;
            }
        }
        break;

        default:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_NONE;
        }
        break;
    }

    return deepSleepMode;
}
#endif /* (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 2) */

cy_en_syspm_status_t Cy_SysPm_SetDeepSleepMode(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{

    #if  (!defined(CY_USE_RPC_CALL) || (CY_USE_RPC_CALL == 0))|| defined (COMPONENT_SECURE_DEVICE)
#if (defined (CY_CPU_CORTEX_M33) && CY_CPU_CORTEX_M33)
    return Cy_SysPm_SetSysDeepSleepMode(deepSleepMode);
#elif (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
    return Cy_SysPm_SetAppDeepSleepMode(deepSleepMode);
#else
    return Cy_SysPm_SetSysDeepSleepMode(deepSleepMode);
#endif
#else
    cy_rpc_service_args_t rpcInputArgs, rpcOutputArgs;
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    rpcInputArgs.argc = 4;
    rpcInputArgs.argv[0] = (uint32_t)CY_SECURE_SERVICE_TYPE_PM;
    rpcInputArgs.argv[1] = (uint32_t)CY_SECURE_SERVICE_PM_SET_DS_MODE;
    rpcInputArgs.argv[2] = (uint32_t)__CORTEX_M;/* coreID */
    rpcInputArgs.argv[3] = (uint32_t)deepSleepMode;
    cy_rpc_invec_t in_vec[] = {
        { .base = &rpcInputArgs, .len = sizeof(rpcInputArgs) },
    };

    cy_rpc_outvec_t out_vec[] = {
            { .base = &rpcOutputArgs, .len = sizeof(rpcOutputArgs) },
    };
    rpcOutputArgs.argc = 0; /* updated in secure side */

    Cy_SecureServices_RPC(in_vec, CY_RPC_IOVEC_LEN(in_vec), out_vec, CY_RPC_IOVEC_LEN(out_vec));
    if (rpcOutputArgs.argc == 1)
    {
      retVal = rpcOutputArgs.argv[0];
    }
    return retVal;
#endif
}

cy_en_syspm_status_t Cy_SysPm_SetPPUDeepSleepMode(uint32_t ppu, uint32_t mode)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    if(cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)ppu) == PPU_V1_MODE_ON)
    {
        (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)ppu, (uint32_t)mode); /* Suppress a compiler warning about unused return value */
        retVal = CY_SYSPM_SUCCESS;
    }
    return retVal;
}

#if defined (CY_IP_MXSOCMEM) && !((CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 2)) /* ADDED MANUALLY */ /* should be replaced by device specific check */
cy_en_syspm_status_t Cy_SysPm_SetSOCMEMDeepSleepMode(cy_en_syspm_deep_sleep_mode_t deepSleepMode)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;

    switch(deepSleepMode)
    {
        case CY_SYSPM_MODE_DEEPSLEEP:
        {
            if(cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_SOCMEM_BASE) == PPU_V1_MODE_ON)
            {
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SOCMEM_BASE, (uint32_t)CY_SYSTEM_SOCMEM_PPU_DEEPSLEEP_MODE); /* Suppress a compiler warning about unused return value */
            }
            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        case CY_SYSPM_MODE_DEEPSLEEP_RAM:
        {
            if(cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_SOCMEM_BASE) == PPU_V1_MODE_ON)
            {
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SOCMEM_BASE, (uint32_t)CY_SYSTEM_SOCMEM_PPU_DEEPSLEEP_RAM_MODE); /* Suppress a compiler warning about unused return value */
            }
            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        case CY_SYSPM_MODE_DEEPSLEEP_OFF:
        {
            if(cy_pd_ppu_get_power_mode((struct ppu_v1_reg *)CY_PPU_SOCMEM_BASE) == PPU_V1_MODE_ON)
            {
                (void)cy_pd_ppu_set_power_mode((struct ppu_v1_reg *)CY_PPU_SOCMEM_BASE, (uint32_t)CY_SYSTEM_SOCMEM_PPU_DEEPSLEEP_OFF_MODE); /* Suppress a compiler warning about unused return value */
            }
            retVal = CY_SYSPM_SUCCESS;
        }
        break;

        default:
            retVal = CY_SYSPM_BAD_PARAM;
        break;
    }
    return retVal;
}
#endif


cy_en_syspm_deep_sleep_mode_t Cy_SysPm_GetDeepSleepMode(void)
{
    cy_en_syspm_deep_sleep_mode_t deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP;
#if (!defined(CY_USE_RPC_CALL) || (CY_USE_RPC_CALL == 0)) || defined (COMPONENT_SECURE_DEVICE)

    uint32_t mode;

#if (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 2)
    mode = (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_PD_CORESS_BASE);
#else
    mode = (uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_MAIN_BASE);

#if (defined (CY_CPU_CORTEX_M55) && CY_CPU_CORTEX_M55)
    mode |= ((uint32_t)cy_pd_ppu_get_programmed_power_mode((struct ppu_v1_reg *)CY_PPU_PD1_BASE) << 8U);
#endif
#endif
    switch(mode)
    {
        case CY_SYSTEM_DEEPSLEEP_PPU_MODES:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP;
        }
        break;

        case CY_SYSTEM_DEEPSLEEP_RAM_PPU_MODES:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_RAM;
        }
        break;

        case CY_SYSTEM_DEEPSLEEP_OFF_PPU_MODES:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_OFF;
        }
        break;

        default:
        {
            deepSleepMode = CY_SYSPM_MODE_DEEPSLEEP_NONE;
        }
        break;
    }

#else
    cy_rpc_service_args_t rpcInputArgs, rpcOutputArgs;

    rpcInputArgs.argc = 3;
    rpcInputArgs.argv[0] = (uint32_t)CY_SECURE_SERVICE_TYPE_PM;
    rpcInputArgs.argv[1] = (uint32_t)CY_SECURE_SERVICE_PM_GET_DS_MODE;
    rpcInputArgs.argv[2] = (uint32_t)__CORTEX_M;/* coreID */

    cy_rpc_invec_t in_vec[] = {
        { .base = &rpcInputArgs, .len = sizeof(rpcInputArgs) },
    };
    cy_rpc_outvec_t out_vec[] = {
        { .base = &rpcOutputArgs, .len = sizeof(rpcOutputArgs) },
    };

    rpcOutputArgs.argc = 0; /* updated in secure side */

    Cy_SecureServices_RPC(in_vec, CY_RPC_IOVEC_LEN(in_vec), out_vec, CY_RPC_IOVEC_LEN(out_vec));
    if (rpcOutputArgs.argc == 1)
    {
      deepSleepMode = rpcOutputArgs.argv[0];
    }
#endif
    return deepSleepMode;
}

cy_en_syspm_boot_mode_t Cy_SysPm_GetBootMode(void)
{
    uint32_t resCause, resCause2, resCauseExt;
    cy_en_syspm_boot_mode_t deepSleepWakeMode = CY_SYSPM_POR_BOOT_MODE;

    resCause = SRSS_RES_CAUSE;
    resCause2 = SRSS_RES_CAUSE2;
    resCauseExt = SRSS_RES_CAUSE_EXTEND;

    if((resCause == 0UL) && (resCause2 == 0UL) && (resCauseExt == 0UL))
    {
        switch(Cy_SysPm_GetDeepSleepMode())
        {
            case CY_SYSPM_MODE_DEEPSLEEP_RAM:
            {
                deepSleepWakeMode = CY_SYSPM_WARM_BOOT_MODE;
            }
            break;

            case CY_SYSPM_MODE_DEEPSLEEP_OFF:
            {
                deepSleepWakeMode = CY_SYSPM_COLD_BOOT_MODE;
            }
            break;

            default:
            {
                deepSleepWakeMode = CY_SYSPM_POR_BOOT_MODE;
            }
            break;
        }

    }

    return ((cy_en_syspm_boot_mode_t)deepSleepWakeMode);
}

/*Weak declaration allows for both RTOS and non-RTOS based
 * implementation to handle any context store before WFI
 * This PDL implements a weak handler for non-RTOS based deep sleep */
__WEAK void Cy_SysPm_StoreDSContext_Wfi(void)
{
    __WFI();
}

/*Weak declaration allows for both RTOS and non-RTOS based
 * implementation to handle any RRAM macro restore needed after
 * WFI wakes the CPU from DeepSleep */
__WEAK void Cy_SysPm_DeepSleepWfi(void)
{
    __WFI();
}

static cy_en_syspm_status_t Cy_SysPm_CpuEnterDeepSleepOrHibernateRam(bool isHibRam, uint32_t sleepRootIdx,cy_en_syspm_waitfor_t waitFor)
{
    uint32_t interruptState;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;

    //Check if LPM is ready
    #if !(!defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG))
    if(!Cy_SysPm_IsLpmReady())
    {
        retVal = CY_SYSPM_FAIL;
    }
    else
    #endif
    {
        /* Call the registered callback functions with the CY_SYSPM_CHECK_READY
        *  parameter
        */
        if (pmCallbackRoot[sleepRootIdx] != NULL)
        {
            retVal = Cy_SysPm_ExecuteCallback((cy_en_syspm_callback_type_t)sleepRootIdx, CY_SYSPM_CHECK_READY);
        }

        /* The CPU can switch into the Deep Sleep power mode only when
        *  all executed registered callback functions with the CY_SYSPM_CHECK_READY
        *  parameter return CY_SYSPM_SUCCESS
        */
        if (retVal == CY_SYSPM_SUCCESS)
        {
            #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55)
            mtb_srf_invec_ns_t* inVec = NULL;
            mtb_srf_outvec_ns_t* outVec = NULL;
            cy_rslt_t result = CY_RSLT_SUCCESS;

            result = mtb_srf_pool_allocate(&cy_pdl_srf_default_pool, &inVec, &outVec, CY_PDL_SYSPM_SRF_POOL_TIMEOUT);
            if (result != CY_RSLT_SUCCESS)
            {
                return CY_SYSPM_FAIL;
            }
            #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55) */
            /* Call the registered callback functions with the
            * CY_SYSPM_BEFORE_TRANSITION parameter
            */
            interruptState = Cy_SysLib_EnterCriticalSection();
            if (pmCallbackRoot[sleepRootIdx] != NULL)
            {
                (void) Cy_SysPm_ExecuteCallback((cy_en_syspm_callback_type_t)sleepRootIdx, CY_SYSPM_BEFORE_TRANSITION);
            }

#if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)
            if (isHibRam)
            {
#if defined (CORE_NAME_CM33_0)
                SCS_CPPWR |= (SCS_ENABLE_CPPWR_SU10_SU11);
                __DSB();                   /* Ensure completion of memory access */
#endif
                /* Perform the context save */
                if( CY_SYSPM_SUCCESS != Cy_SysPm_HibernateRamContextSave())
                {
                    /* Perform hards reset if the context save is not success */
                    Cy_SysPm_TriggerXRes();
                }
                /* Clear Previous Wakeup Reasons */
                Cy_SysPm_ClearHibernateWakeupCause();

                /* Setup the HIB_RAM and HIBERNATE bits to indicate that the system
                desires to go to HIB_RAM power mode  */
                Cy_SysPm_SetHibernateRamBits();
            }
#endif /* defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1) */
            #if defined(COMPONENT_SECURE_DEVICE) || !defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) || (CY_CPU_CORTEX_M55)
            /* This could be used by Cy_SysLib_GetResetReason() to differentiate
            * Wakeup from a general reset event.
            */
            if ((uint32_t)CY_SYSPM_MODE_DEEPSLEEP_OFF == sleepRootIdx)
            {
                SRSS_PWR_HIBERNATE = (SRSS_PWR_HIBERNATE  | DS_OFF_TOKEN);
            }
            /* The CPU enters Deep Sleep mode upon execution of WFI/WFE
             * use Cy_SysPm_SetDeepSleepMode to set various deepsleep modes */
            SCB_SCR |= SCB_SCR_SLEEPDEEP_Msk;
            __DSB();                   /* Ensure completion of memory access */

#if defined (CORE_NAME_CM33_0)
            /* Disable FPU for CM33-NS for DS-RAM/DS-OFF Entry to work*/
            if(((uint32_t)CY_SYSPM_MODE_DEEPSLEEP_RAM == sleepRootIdx) || ((uint32_t)CY_SYSPM_MODE_DEEPSLEEP_OFF == sleepRootIdx)
            #if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)
                || ((uint32_t)CY_SYSPM_HIBERNATE_RAM == sleepRootIdx)
            #endif
        )
            {
                SCS_CPPWR |= (SCS_ENABLE_CPPWR_SU10_SU11);
                SCB_CPACR &= ~(SCB_NS_CPACR_CP10_CP11_ENABLE);
                __DSB();                   /* Ensure completion of memory access */
            }
#endif
        #if (defined (CY_IP_MXS22SRSS_VERSION) && defined (CY_IP_MXS22SRSS_VERSION_MINOR)) && \
             ((CY_IP_MXS22SRSS_VERSION == 1) && (CY_IP_MXS22SRSS_VERSION_MINOR == 0))
            Cy_SysPm_SetRamTrimsPreDs();
        #endif /* ((CY_IP_MXS22SRSS_VERSION == 1) && (CY_IP_MXS22SRSS_VERSION_MINOR == 0)) */
            if(waitFor != CY_SYSPM_WAIT_FOR_EVENT)
            {
                if(((uint32_t)CY_SYSPM_MODE_DEEPSLEEP_RAM == sleepRootIdx) ||\
                   ((uint32_t)CY_SYSPM_HIBERNATE_RAM == sleepRootIdx))
                {
                    Cy_SysLib_ClearResetReason();
                    Cy_SysPm_StoreDSContext_Wfi();
                }
                else
                {
                    Cy_SysPm_DeepSleepWfi();
                }
            }
            else
            {
                __WFE();
            }
        #if (defined (CY_IP_MXS22SRSS_VERSION) && defined (CY_IP_MXS22SRSS_VERSION_MINOR)) && \
             ((CY_IP_MXS22SRSS_VERSION == 1) && (CY_IP_MXS22SRSS_VERSION_MINOR == 0))
            Cy_SysPm_SetRamTrimsPostDs();
        #endif /* ((CY_IP_MXS22SRSS_VERSION == 1) && (CY_IP_MXS22SRSS_VERSION_MINOR == 0)) */

            /* Clear SCB_SCR_SLEEPDEEP flag */
            SCB_SCR &= (uint32_t) ~SCB_SCR_SLEEPDEEP_Msk;

#if defined (CORE_NAME_CM33_0)
            /* Re-enable FPU for CM33-NS after DS-RAM/DS-OFF Exit */
            if(((uint32_t)CY_SYSPM_MODE_DEEPSLEEP_RAM == sleepRootIdx) || ((uint32_t)CY_SYSPM_MODE_DEEPSLEEP_OFF == sleepRootIdx)
            #if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)
                || ((uint32_t)CY_SYSPM_HIBERNATE_RAM == sleepRootIdx)
            #endif
        )
            {
                SCS_CPPWR &= ~(SCS_ENABLE_CPPWR_SU10_SU11);
                SCB_CPACR |= SCB_NS_CPACR_CP10_CP11_ENABLE;
                __DSB();                   /* Ensure completion of memory access */
                __ISB();
            }
#endif

            #else
            mtb_srf_output_ns_t* output = NULL;
            cy_pdl_syspm_srf_cpuenterdeepsleep_in_t input_args;
            cy_pdl_syspm_srf_status_out_t output_args;
            input_args.waitFor = waitFor;
            cy_pdl_invoke_srf_args invoke_args =
            {
                .inVec = inVec,
                .outVec = outVec,
                .output_ptr = &output,
                .op_id = CY_PDL_SYSPM_OP_CPUENTERDEEPSLEEP,
                .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
                .base = NULL,
                .sub_block = 0UL,
                .input_base = (uint8_t*)&input_args,
                .input_len = sizeof(input_args),
                .output_base = (uint8_t*)&output_args,
                .output_len = sizeof(output_args),
                .invec_bases = NULL,
                .invec_sizes = 0UL,
                .outvec_bases = NULL,
                .outvec_sizes = 0UL
            };
            result = _Cy_PDL_Invoke_SRF(&invoke_args);
            CY_ASSERT_L2(result == CY_RSLT_SUCCESS);
            memcpy(&output_args, &(output->output_values[0]), sizeof(output_args));
            retVal = output_args.retVal;
            #endif /* defined(COMPONENT_SECURE_DEVICE) || !defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) || (CY_CPU_CORTEX_M55) */

            Cy_SysLib_ExitCriticalSection(interruptState);

            /* Call the registered callback functions with the CY_SYSPM_AFTER_TRANSITION
            *  parameter
            */
            if (pmCallbackRoot[sleepRootIdx] != NULL)
            {
                (void) Cy_SysPm_ExecuteCallback((cy_en_syspm_callback_type_t)sleepRootIdx, CY_SYSPM_AFTER_TRANSITION);
            }
            #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55)
            result = mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
            CY_ASSERT_L2(result == CY_RSLT_SUCCESS);
            CY_UNUSED_PARAMETER(result);
            #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55) */
        }
        else
        {
            /* Execute callback functions with the CY_SYSPM_CHECK_FAIL parameter to
            *  undo everything done in the callback with the CY_SYSPM_CHECK_READY
            *  parameter
            */
            if (pmCallbackRoot[sleepRootIdx] != NULL)
            {
                (void) Cy_SysPm_ExecuteCallback((cy_en_syspm_callback_type_t)sleepRootIdx, CY_SYSPM_CHECK_FAIL);
            }
        }
    }
    return retVal;
}

cy_en_syspm_status_t Cy_SysPm_CpuEnterDeepSleep(cy_en_syspm_waitfor_t waitFor)
{
    #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG)
    uint32_t cbDeepSleepRootIdx = cy_DeepSleepMode;
    #else
    uint32_t cbDeepSleepRootIdx = (uint32_t) Cy_SysPm_GetDeepSleepMode();
    #endif

    CY_ASSERT_L3(CY_SYSPM_IS_WAIT_FOR_VALID(waitFor));
    CY_ASSERT_L3(CY_SYSPM_IS_DEEPSLEEP_MODE_VALID(cbDeepSleepRootIdx));

    return Cy_SysPm_CpuEnterDeepSleepOrHibernateRam(false, cbDeepSleepRootIdx, waitFor);
}

cy_en_syspm_status_t Cy_SysPm_SystemEnterHibernate(void)
{
    uint32_t interruptState;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;
    uint32_t cbHibernateRootIdx = (uint32_t) CY_SYSPM_HIBERNATE;
    /* Call the registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter
    */
    if (pmCallbackRoot[cbHibernateRootIdx] != NULL)
    {
        retVal = Cy_SysPm_ExecuteCallback(CY_SYSPM_HIBERNATE, CY_SYSPM_CHECK_READY);
    }

    /* The system can switch into Hibernate power mode only when
    *  all executed registered callback functions with CY_SYSPM_CHECK_READY
    *  parameter return CY_SYSPM_SUCCESS.
    */
    if(retVal == CY_SYSPM_SUCCESS)
    {
        #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55)
        mtb_srf_invec_ns_t* inVec = NULL;
        mtb_srf_outvec_ns_t* outVec = NULL;
        cy_rslt_t result = CY_RSLT_SUCCESS;

        result = mtb_srf_pool_allocate(&cy_pdl_srf_default_pool, &inVec, &outVec, CY_PDL_SYSPM_SRF_POOL_TIMEOUT);
        if (result != CY_RSLT_SUCCESS)
        {
            return CY_SYSPM_FAIL;
        }
        #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55) */
        /* Call registered callback functions with CY_SYSPM_BEFORE_TRANSITION
        *  parameter
        */
        interruptState = Cy_SysLib_EnterCriticalSection();
        if (pmCallbackRoot[cbHibernateRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_HIBERNATE, CY_SYSPM_BEFORE_TRANSITION);
        }

        #if defined(COMPONENT_SECURE_DEVICE) || !defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) || (CY_CPU_CORTEX_M55)
        /* Preserve the token that will be retained through a wakeup sequence.
         * This could be used by Cy_SysLib_GetResetReason() to differentiate
         * Wakeup from a general reset event.
         * Preserve the wakeup source(s) configuration.
         */
        SRSS_PWR_HIBERNATE = (SRSS_PWR_HIBERNATE  | HIBERNATE_TOKEN);

        /* Clear Previous Wakeup Reasons */
        Cy_SysPm_ClearHibernateWakeupCause();

        /* Disable overriding by the peripherals the next pin-freeze command */
        SRSS_PWR_HIBERNATE |= SET_HIBERNATE_MODE;

        /* The second write causes freezing of I/O cells to save the I/O-cell state */
        SRSS_PWR_HIBERNATE |= SET_HIBERNATE_MODE;

        /* Third write cause system to enter Hibernate */
        SRSS_PWR_HIBERNATE |= SET_HIBERNATE_MODE;

        /* Read register to make sure it is settled */
        (void) SRSS_PWR_HIBERNATE;

        SCB_SCR |= SCB_SCR_SLEEPDEEP_Msk;
        __DSB();

#if defined (CORE_NAME_CM33_0)
        /* Disable FPU (CP10/CP11) so the CPU core can fully power down for Hibernate */
        SCS_CPPWR |= (SCS_ENABLE_CPPWR_SU10_SU11);
        SCB_CPACR &= ~(SCB_NS_CPACR_CP10_CP11_ENABLE);
        __DSB();                   /* Ensure completion of memory access */
#endif

        /* Wait for transition */
        __WFI();

#if defined (CORE_NAME_CM33_0)
        SCS_CPPWR &= ~(SCS_ENABLE_CPPWR_SU10_SU11);
        SCB_CPACR |= SCB_NS_CPACR_CP10_CP11_ENABLE;
        __DSB();                   /* Ensure completion of memory access */
        __ISB();
#endif
        /* The callback function calls with the CY_SYSPM_AFTER_TRANSITION
        * parameter in the Hibernate power mode are not applicable as system
        * wake-up was made on system reboot.
        */

        /* A wakeup from Hibernate is performed by toggling of the wakeup
        * pins, or WDT matches, or Backup domain alarm expires. This depends on
        * what item is configured in the Hibernate register. After a wakeup
        * event, a normal Boot procedure occurs.
        * There is no need to exit from the critical section.
        */
       #else
        mtb_srf_output_ns_t* output = NULL;
        cy_pdl_syspm_srf_status_out_t output_args;
        cy_pdl_invoke_srf_args invoke_args =
        {
            .inVec = inVec,
            .outVec = outVec,
            .output_ptr = &output,
            .op_id = CY_PDL_SYSPM_OP_SYSTEMENTERHIBERNATE,
            .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
            .base = NULL,
            .sub_block = 0UL,
            .input_base = NULL,
            .input_len = 0UL,
            .output_base = (uint8_t*)&output_args,
            .output_len = sizeof(output_args),
            .invec_bases = NULL,
            .invec_sizes = 0UL,
            .outvec_bases = NULL,
            .outvec_sizes = 0UL
        };
        result = _Cy_PDL_Invoke_SRF(&invoke_args);
        CY_ASSERT_L2(result == CY_RSLT_SUCCESS);
        CY_UNUSED_PARAMETER(result);
        memcpy(&output_args, &(output->output_values[0]), sizeof(output_args));
        retVal = output_args.retVal;
        #endif /* defined(COMPONENT_SECURE_DEVICE) || !defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) || (CY_CPU_CORTEX_M55) */

        Cy_SysLib_ExitCriticalSection(interruptState);
        /* Call the registered callback functions with the CY_SYSPM_AFTER_TRANSITION parameter */
        if (pmCallbackRoot[cbHibernateRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_HIBERNATE, CY_SYSPM_AFTER_TRANSITION);
        }

        #if !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55)
        result = mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
        CY_ASSERT_L2(result == CY_RSLT_SUCCESS);
        CY_UNUSED_PARAMETER(result);
        #endif /* !defined(COMPONENT_SECURE_DEVICE) && defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG) && !(CY_CPU_CORTEX_M55) */
    }
    else
    {
        /* Execute callback functions with the CY_SYSPM_CHECK_FAIL parameter to
        * undo everything done in the callback with the CY_SYSPM_CHECK_READY
        * parameter. The return value should be CY_SYSPM_SUCCESS.
        */
        (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_HIBERNATE, CY_SYSPM_CHECK_FAIL);
        retVal = CY_SYSPM_FAIL;
    }
    return retVal;
}

#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
cy_en_syspm_status_t Cy_SysPm_SystemSetMinRegulatorCurrent(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_CANCELED;

    /* Check if the power circuits are ready to enter into regulator minimum
    *  current mode
    */
    if (Cy_SysPm_IsLpmReady())
    {
        SRSS_PWR_CTL2 |= (SRSS_PWR_CTL2_BGREF_LPMODE_Msk |
                          SRSS_PWR_CTL2_PORBOD_LPMODE_Msk);

        /* This wait time allows the circuits to remove their dependence on
        *  the Active mode circuits, such as active Reference
        */
        Cy_SysLib_DelayUs(SET_MIN_CURRENT_MODE_DELAY_US);

        /* Disable active reference */
        SRSS_PWR_CTL2 |= SRSS_PWR_CTL2_REFSYS_VBUF_DIS_Msk;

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
    SRSS_PWR_CTL2 &= (uint32_t)~(SRSS_PWR_CTL2_REFSYS_VBUF_DIS_Msk      |
                                 SRSS_PWR_CTL2_PORBOD_LPMODE_Msk);

    /* This wait time allows setting active Reference */
    Cy_SysLib_DelayUs(ACT_REF_SETTLE_DELAY_US);

    while ((0U == _FLD2VAL(SRSS_PWR_CTL2_REFSYS_VREF_OK, SRSS_PWR_CTL2)) && (0U != timeOut))
    {
        timeOut--;
    }

    if (0U != timeOut)
    {
        /* Disable the low-power for Bandgap reference circuit */
        SRSS_PWR_CTL2 &= (uint32_t) ~SRSS_PWR_CTL2_BGREF_LPMODE_Msk;

        /* Delay to finally set the normal current mode */
        Cy_SysLib_DelayUs(SET_NORMAL_CURRENT_MODE_DELAY_US);

        retVal= CY_SYSPM_SUCCESS;
    }

    return retVal;

}


// bool Cy_SysPm_SystemIsMinRegulatorCurrentSet(void)
// {
//     return ((0U == _FLD2VAL(SRSS_PWR_CTL2_REFSYS_VBUF_DIS, SRSS_PWR_CTL2)) ? false : true);
// }
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

cy_en_syspm_status_t Cy_SysPm_LdoSetMode(cy_en_syspm_ldo_mode_t mode)
{
    CY_ASSERT_L3(CY_SYSPM_IS_LDO_MODE_VALID(mode));

    cy_en_syspm_status_t retVal = CY_SYSPM_CANCELED;

    switch (mode)
    {
        case CY_SYSPM_LDO_MODE_NORMAL:
        {
            retVal = Cy_SysPm_SystemSetNormalRegulatorCurrent();
        }
        break;

        case CY_SYSPM_LDO_MODE_MIN:
        {
            retVal = Cy_SysPm_SystemSetMinRegulatorCurrent();
        }
        break;

        default:
            retVal = CY_SYSPM_FAIL;
        break;
    }

    return retVal;
}
#if 0
cy_en_syspm_ldo_mode_t Cy_SysPm_LdoGetMode(void)
{
    cy_en_syspm_ldo_mode_t retVal;

    if (Cy_SysPm_SystemIsMinRegulatorCurrentSet())
    {
        retVal = CY_SYSPM_LDO_MODE_MIN;
    }
    else
    {
        retVal = CY_SYSPM_LDO_MODE_NORMAL;
    }

    return retVal;
}

void Cy_SysPm_CpuSleepOnExit(bool enable)
{
    if(enable)
    {
        /* Enable sleep-on-exit feature */
        SCB_SCR |= SCB_SCR_SLEEPONEXIT_Msk;
    }
    else
    {
        /* Disable sleep-on-exit feature */
        SCB_SCR &= (uint32_t) ~(SCB_SCR_SLEEPONEXIT_Msk);
    }
}
#endif
#if (CY_IP_MXS22SRSS_VERSION < 2)

void Cy_SysPm_SetHibernateWakeupSource(uint32_t wakeupSource)
{
    CY_ASSERT_L3(CY_SYSPM_IS_WAKE_UP_SOURCE_VALID(wakeupSource));

    uint32_t polarityMask = 0U;
    uint32_t wakeSrcMask = 0U;

    /* LPCOMP0 & LPCOMP1 */
    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP0_MASK;
    }

    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP1_MASK;
    }

    /* PIN0 & PIN1 */
    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_PIN0_MASK;
    }

    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_PIN1_MASK;
    }

    /* RTC */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_RTC_ALARM))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_RTC_MASK;
    }

    /* WDT */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_WDT))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_WDT_MASK;
    }

    /* Polarity Mask */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP0_POLARITY_HIGH_MASK;
    }

    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP1_POLARITY_HIGH_MASK;
    }

    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK;
    }

    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK;
    }

    SRSS_PWR_HIB_WAKE_CTL = (SRSS_PWR_HIB_WAKE_CTL | wakeSrcMask);
    SRSS_PWR_HIB_WAKE_CTL2 = (SRSS_PWR_HIB_WAKE_CTL2 | polarityMask);

    /* Read registers to make sure it is settled */
    (void) SRSS_PWR_HIB_WAKE_CTL;
    (void) SRSS_PWR_HIB_WAKE_CTL2;

}

void Cy_SysPm_ClearHibernateWakeupSource(uint32_t wakeupSource)
{
    CY_ASSERT_L3(CY_SYSPM_IS_WAKE_UP_SOURCE_VALID(wakeupSource));

    uint32_t polarityMask = 0U;
    uint32_t wakeSrcMask = 0U;

    /* LPCOMP0 & LPCOMP1 */
    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP0_MASK;
    }

    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP1_MASK;
    }

    /* PIN0 & PIN1 */
    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_PIN0_MASK;
    }

    if ((0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_LOW)) || (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH)))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_PIN1_MASK;
    }

    /* RTC */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_RTC_ALARM))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_RTC_MASK;
    }

    /* WDT */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_WDT))
    {
        wakeSrcMask |= CY_SYSPM_HIB_WAKEUP_WDT_MASK;
    }

    /* Polarity Mask */
    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP0_POLARITY_HIGH_MASK;
    }

    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_LPCOMP1_POLARITY_HIGH_MASK;
    }

    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK;
    }

    if (0U != (wakeupSource & (uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH))
    {
        polarityMask |= CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK;
    }

    SRSS_PWR_HIB_WAKE_CTL = (SRSS_PWR_HIB_WAKE_CTL & (~wakeSrcMask));
    SRSS_PWR_HIB_WAKE_CTL2 = (SRSS_PWR_HIB_WAKE_CTL2 & (~polarityMask));

    /* Read registers to make sure it is settled */
    (void) SRSS_PWR_HIB_WAKE_CTL;
    (void) SRSS_PWR_HIB_WAKE_CTL2;
}

cy_en_syspm_hibernate_wakeup_source_t Cy_SysPm_GetHibernateWakeupCause(void)
{
    uint32_t wakeupCause;
    uint32_t wakeupCausePolarity;

    wakeupCause = SRSS_PWR_HIB_WAKE_CAUSE;

    wakeupCausePolarity = (wakeupCause & (uint32_t)(CY_SYSPM_HIB_WAKEUP_LPCOMP0_POLARITY_HIGH_MASK |
                                          CY_SYSPM_HIB_WAKEUP_LPCOMP1_POLARITY_HIGH_MASK |
                                          CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK    |
                                          CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK ));

    switch(wakeupCause)
    {
        case CY_SYSPM_HIB_WAKEUP_PIN0_POS:
        {
            if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_PIN0_POLARITY_HIGH_MASK))
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_PIN0_HIGH);
            }
            else
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_PIN0_LOW);
            }
        }
        break;

        case CY_SYSPM_HIB_WAKEUP_PIN1_POS:
        {
            if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_PIN1_POLARITY_HIGH_MASK))
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_PIN1_HIGH);
            }
            else
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_PIN1_LOW);
            }
        }
        break;

        case CY_SYSPM_HIB_WAKEUP_LPCOMP0_POS:
        {
            if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_LPCOMP0_POLARITY_HIGH_MASK))
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_HIGH);
            }
            else
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_LPCOMP0_LOW);
            }
        }
        break;

        case CY_SYSPM_HIB_WAKEUP_LPCOMP1_POS:
        {
            if (0U != (wakeupCausePolarity & (uint32_t)CY_SYSPM_HIB_WAKEUP_LPCOMP1_POLARITY_HIGH_MASK))
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_HIGH);
            }
            else
            {
                wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_LPCOMP1_LOW);
            }
        }
        break;

        case CY_SYSPM_HIB_WAKEUP_RTC_MASK:
        {
            wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_RTC_ALARM);
        }
        break;

        case CY_SYSPM_HIB_WAKEUP_WDT_MASK:
        {
            wakeupCause = ((uint32_t)CY_SYSPM_HIBERNATE_WDT);
        }
        break;

        default:
            CY_ASSERT_L2(false);
        break;
    }

    return (cy_en_syspm_hibernate_wakeup_source_t)wakeupCause;
}

// void Cy_SysPm_ClearHibernateWakeupCause(void)
// {
//     uint32_t temp = SRSS_PWR_HIB_WAKE_CAUSE;
//     SRSS_PWR_HIB_WAKE_CAUSE = temp;
// }
#endif

cy_en_syspm_status_t Cy_SysPm_CoreBuckSetVoltage(cy_en_syspm_core_buck_voltage_t voltage)
{
    CY_ASSERT_L2(CY_SYSPM_IS_CORE_BUCK_VOLTAGE_VALID(voltage));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_CBUCK_CTL, SRSS_PWR_CBUCK_CTL_CBUCK_VSEL, voltage);
    return Cy_SysPm_CoreBuckStatus();
#else
    CY_UNUSED_PARAMETER(voltage);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    return CY_SYSPM_SUCCESS;
}

cy_en_syspm_core_buck_voltage_t Cy_SysPm_CoreBuckGetVoltage(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    uint32_t regValue = _FLD2VAL(SRSS_PWR_CBUCK_CTL_CBUCK_VSEL, SRSS_PWR_CBUCK_CTL);
    return (cy_en_syspm_core_buck_voltage_t)regValue;
#else
    uint32_t regValue = _FLD2VAL(PWRCTL_MAIN_HV_PWR_CTL2_BGREF_LPMODE, SRSS_PWR_CBUCK_CTL);
    return (cy_en_syspm_core_buck_voltage_t)regValue;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

void Cy_SysPm_CoreBuckSetMode(cy_en_syspm_core_buck_mode_t mode)
{
    CY_ASSERT_L2(CY_SYSPM_IS_CORE_BUCK_MODE_VALID(mode));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_CBUCK_CTL, SRSS_PWR_CBUCK_CTL_CBUCK_MODE, mode);
#else
    CY_UNUSED_PARAMETER(mode);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

cy_en_syspm_core_buck_mode_t Cy_SysPm_CoreBuckGetMode(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    uint32_t regValue = _FLD2VAL(SRSS_PWR_CBUCK_CTL_CBUCK_MODE, SRSS_PWR_CBUCK_CTL);
    return (cy_en_syspm_core_buck_mode_t)regValue;
#else
    uint32_t regValue = _FLD2VAL(PWRCTL_MAIN_HV_PWR_CTL2_BGREF_LPMODE, SRSS_PWR_CBUCK_CTL);
    return (cy_en_syspm_core_buck_mode_t)regValue;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

cy_en_syspm_status_t Cy_SysPm_CoreBuckDpslpSetVoltage(cy_en_syspm_core_buck_voltage_t voltage)
{
    CY_ASSERT_L2(CY_SYSPM_IS_CORE_BUCK_VOLTAGE_VALID(voltage));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_CBUCK_DPSLP_CTL, SRSS_PWR_CBUCK_DPSLP_CTL_CBUCK_DPSLP_VSEL, voltage);
    return Cy_SysPm_CoreBuckStatus();

#else
    CY_UNUSED_PARAMETER(voltage);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

    return CY_SYSPM_SUCCESS;
}

cy_en_syspm_core_buck_voltage_t Cy_SysPm_CoreBuckDpslpGetVoltage(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    uint32_t regValue = _FLD2VAL(SRSS_PWR_CBUCK_DPSLP_CTL_CBUCK_DPSLP_VSEL, SRSS_PWR_CBUCK_DPSLP_CTL);
    return (cy_en_syspm_core_buck_voltage_t)regValue;
#else
    /* Returning a default value  */
    return CY_SYSPM_CORE_BUCK_VOLTAGE_0_80V;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

void Cy_SysPm_CoreBuckDpslpSetMode(cy_en_syspm_core_buck_mode_t mode)
{
    CY_ASSERT_L2(CY_SYSPM_IS_CORE_BUCK_MODE_VALID(mode));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_CBUCK_DPSLP_CTL, SRSS_PWR_CBUCK_DPSLP_CTL_CBUCK_DPSLP_MODE, mode);
#else
    CY_UNUSED_PARAMETER(mode);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}
cy_en_syspm_core_buck_mode_t Cy_SysPm_CoreBuckDpslpGetMode(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    uint32_t regValue = _FLD2VAL(SRSS_PWR_CBUCK_DPSLP_CTL_CBUCK_DPSLP_MODE, SRSS_PWR_CBUCK_DPSLP_CTL);
    return (cy_en_syspm_core_buck_mode_t)regValue;
#else
    /* Returning a default value  */
    return CY_SYSPM_CORE_BUCK_MODE_HP;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

void Cy_SysPm_CoreBuckDpslpEnableOverride(bool enable)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_CBUCK_DPSLP_CTL, SRSS_PWR_CBUCK_DPSLP_CTL_CBUCK_DPSLP_OVERRIDE, ((enable) ? 1UL : 0UL));
#else
    CY_UNUSED_PARAMETER(enable);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

bool Cy_SysPm_CoreBuckDpslpIsOverrideEnabled(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    return (_FLD2BOOL(SRSS_PWR_CBUCK_DPSLP_CTL_CBUCK_DPSLP_OVERRIDE, SRSS_PWR_CBUCK_DPSLP_CTL)? true : false);
#else
    return true;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

void Cy_SysPm_CoreBuckSetProfile(cy_en_syspm_core_buck_profile_t profile)
{
    CY_ASSERT_L2(CY_SYSPM_IS_CORE_BUCK_PROFILE_VALID(profile));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_CBUCK_CTL2, SRSS_PWR_CBUCK_CTL2_CBUCK_PROFILE, profile);
#else
    CY_UNUSED_PARAMETER(profile);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

cy_en_syspm_core_buck_profile_t Cy_SysPm_CoreBuckGetProfile(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    uint32_t regValue = _FLD2VAL(SRSS_PWR_CBUCK_CTL2_CBUCK_PROFILE, SRSS_PWR_CBUCK_CTL2);
    return (cy_en_syspm_core_buck_profile_t)regValue;
#elif (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR == 1)
    /* Returning based on the Core LDO voltage  */
    cy_en_syspm_cldo_voltage_t voltage = Cy_SysPm_CLDOGetVoltage();
    /* HP voltage is 0.9V, LP voltage is 0.8V  */
    if (voltage >= CY_SYSPM_CLDO_VOLTAGE_0_90V && CY_SYSPM_CLDO_VOLTAGE_INVALID != voltage)
    {
        return CY_SYSPM_CORE_BUCK_PROFILE_HP;
    }
    else
    {
        return CY_SYSPM_CORE_BUCK_PROFILE_LP;
    }
#else
    /* Returning a default value  */
    return CY_SYSPM_CORE_BUCK_PROFILE_SKIP;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

cy_en_syspm_status_t Cy_SysPm_CoreBuckStatus(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_TIMEOUT;
    uint32_t syspmCbuckRetry = CY_SYSPM_CBUCK_BUSY_RETRY_COUNT;
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    while((_FLD2VAL(SRSS_PWR_CBUCK_STATUS_PMU_DONE, SRSS_PWR_CBUCK_STATUS) == 0U) && (syspmCbuckRetry != 0U))
    {
        syspmCbuckRetry--;
        Cy_SysLib_Delay(CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_MS);
    }
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    if(syspmCbuckRetry != 0UL)
    {
        retVal = CY_SYSPM_SUCCESS;
    }

    return retVal;
}

cy_en_syspm_status_t Cy_SysPm_RetLdoStatus(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_TIMEOUT;
    uint32_t syspmCbuckRetry = CY_SYSPM_CBUCK_BUSY_RETRY_COUNT;
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    while((_FLD2VAL(SRSS_PWR_CBUCK_STATUS_RETLDO_DONE, SRSS_PWR_CBUCK_STATUS) == 0U) && (syspmCbuckRetry != 0U))
    {
        syspmCbuckRetry--;
        Cy_SysLib_Delay(CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_MS);
    }
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    if(syspmCbuckRetry != 0UL)
    {
        retVal = CY_SYSPM_SUCCESS;
    }

    return retVal;
}


cy_en_syspm_status_t Cy_SysPm_RetLdoConfigure(cy_stc_syspm_retldo_params_t *retLdoParam)
{
    CY_ASSERT_L2(CY_SYSPM_IS_RETLDO_VOLTAGE_VALID(retLdoParam->activeVoltSel));
    CY_ASSERT_L2(CY_SYSPM_IS_RETLDO_VOLTAGE_VALID(retLdoParam->deepsleepVoltSel));
    CY_ASSERT_L2(CY_SYSPM_IS_RETLDO_GAIN_VALID(retLdoParam->activeGain));
    CY_ASSERT_L2(CY_SYSPM_IS_RETLDO_GAIN_VALID(retLdoParam->deepsleepGain));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_RETLDO_CTL, SRSS_PWR_RETLDO_CTL_RETLDO_LVL, retLdoParam->activeVoltSel);
    CY_REG32_CLR_SET(SRSS_PWR_RETLDO_CTL, SRSS_PWR_RETLDO_CTL_RETLDO_GAIN, retLdoParam->activeGain);

    CY_REG32_CLR_SET(SRSS_PWR_RETLDO_CTL, SRSS_PWR_RETLDO_CTL_RETLDO_LVL_DPSLP, retLdoParam->deepsleepVoltSel);
    CY_REG32_CLR_SET(SRSS_PWR_RETLDO_CTL, SRSS_PWR_RETLDO_CTL_RETLDO_GAIN_DPSLP, retLdoParam->deepsleepGain);
#else
    CY_UNUSED_PARAMETER(retLdoParam);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    return Cy_SysPm_RetLdoStatus();
}


cy_en_syspm_status_t Cy_SysPm_SramLdoStatus(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_TIMEOUT;
    uint32_t syspmCbuckRetry = CY_SYSPM_CBUCK_BUSY_RETRY_COUNT;
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    while((_FLD2VAL(SRSS_PWR_CBUCK_STATUS_SRAMLDO_DONE, SRSS_PWR_CBUCK_STATUS) == 0U) && (syspmCbuckRetry != 0U))
    {
        syspmCbuckRetry--;
        Cy_SysLib_Delay(CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_MS);
    }
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    if(syspmCbuckRetry != 0UL)
    {
        retVal = CY_SYSPM_SUCCESS;
    }

    return retVal;
}

cy_en_syspm_status_t Cy_SysPm_SramLdoEnable(bool enable)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_SRAMLDO_CTL, SRSS_PWR_SRAMLDO_CTL_SRAMLDO_EN, (enable ? 1U : 0U));
#else
    CY_UNUSED_PARAMETER(enable);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

    return Cy_SysPm_SramLdoStatus();
}

void Cy_SysPm_SramLdoSetVoltage(cy_en_syspm_sramldo_voltage_t voltage)
{
    CY_ASSERT_L2(CY_SYSPM_IS_SRAMLDO_VOLTAGE_VALID(voltage));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_SRAMLDO_CTL, SRSS_PWR_SRAMLDO_CTL_SRAMLDO_VOUT, voltage);
#else
    CY_UNUSED_PARAMETER(voltage);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

cy_en_syspm_sramldo_voltage_t Cy_SysPm_SramLdoGetVoltage(void)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    uint32_t regValue = _FLD2VAL(SRSS_PWR_SRAMLDO_CTL_SRAMLDO_VOUT, SRSS_PWR_SRAMLDO_CTL);
    return (cy_en_syspm_sramldo_voltage_t)regValue;
#else
    /* Returning a default value  */
    return CY_SYSPM_SRAMLDO_VOLTAGE_0_80V;
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
}

cy_en_syspm_status_t Cy_SysPm_SramLdoConfigure(cy_stc_syspm_sramldo_params_t *sramLdoParam)
{
    CY_ASSERT_L2(CY_SYSPM_IS_SRAMLDO_VOLTAGE_VALID(sramLdoParam->sramLdoVoltSel));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_SRAMLDO_CTL, SRSS_PWR_SRAMLDO_CTL_SRAMLDO_EN, (sramLdoParam->sramLdoEnable ? 1U : 0U));

    CY_REG32_CLR_SET(SRSS_PWR_SRAMLDO_CTL, SRSS_PWR_SRAMLDO_CTL_SRAMLDO_DPSLP_EN, (sramLdoParam->deepsleepSramLdoEnable ? 1U : 0U));

    CY_REG32_CLR_SET(SRSS_PWR_SRAMLDO_CTL, SRSS_PWR_SRAMLDO_CTL_SRAMLDO_VOUT, sramLdoParam->sramLdoVoltSel);
#else
    CY_UNUSED_PARAMETER(sramLdoParam);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    return Cy_SysPm_SramLdoStatus();
}
#if 0
cy_en_syspm_status_t Cy_SysPm_MiscLdoStatus(void)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_TIMEOUT;
    uint32_t syspmCbuckRetry = CY_SYSPM_CBUCK_BUSY_RETRY_COUNT;
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    while((_FLD2VAL(SRSS_PWR_CBUCK_STATUS_MISCLDO_DONE, SRSS_PWR_CBUCK_STATUS) == 0U) && (syspmCbuckRetry != 0U))
    {
        syspmCbuckRetry--;
        Cy_SysLib_Delay(CY_SYSPM_CBUCK_BUSY_RETRY_DELAY_MS);
    }
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    if(syspmCbuckRetry != 0UL)
    {
        retVal = CY_SYSPM_SUCCESS;
    }

    return retVal;
}


cy_en_syspm_status_t Cy_SysPm_MiscLdoConfigure(cy_stc_syspm_miscldo_params_t *miscLdoParam)
{
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_VOLTAGE_VALID(miscLdoParam->miscLdoVoltSel));
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_VCCACT_TRIM_VALID(miscLdoParam->miscLdoVaccActTrimSel));
    CY_ASSERT_L2(CY_SYSPM_IS_MISCLDO_MODE_VALID(miscLdoParam->miscLdoMode));
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_EN, (miscLdoParam->miscLdoEnable ? 1U : 0U));

    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_MODE, miscLdoParam->miscLdoMode);

    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_VOUT, miscLdoParam->miscLdoVoltSel);

    CY_REG32_CLR_SET(SRSS_PWR_MISCLDO_CTL, SRSS_PWR_MISCLDO_CTL_MISCLDO_VCCACT_TRIM, miscLdoParam->miscLdoVaccActTrimSel);
#else
    CY_UNUSED_PARAMETER(miscLdoParam);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
    return Cy_SysPm_MiscLdoStatus();
}
#endif
bool Cy_SysPm_RegisterCallback(cy_stc_syspm_callback_t* handler)
{
    bool retVal = false;

    /* Verify the input parameters. */
    if ((handler != NULL) && (handler->callbackParams != NULL) && (handler->callback != NULL))
    {
        uint32_t callbackRootIdx = (uint32_t) handler->type;

        /* If the callback list is not empty. */
        if (pmCallbackRoot[callbackRootIdx] != NULL)
        {
            cy_stc_syspm_callback_t* curCallback = pmCallbackRoot[callbackRootIdx];
            cy_stc_syspm_callback_t* insertPos  = curCallback;

            /* Find the callback after which the new callback is to be
             * inserted. Ensure the given callback has not been registered.
             */
            while ((NULL != curCallback->nextItm) && (curCallback != handler))
            {
                curCallback = curCallback->nextItm;
                /* Callbacks with the same order value are stored in the order
                 * they are registered.
                 */
                if (curCallback->order <= handler->order)
                {
                    insertPos = curCallback;
                }
            }
            /* If the callback has not been registered. */
            if (curCallback != handler)
            {
                /* If the callback is to be inserted at the beginning of the list. */
                if ((insertPos->prevItm == NULL) && (handler->order < insertPos->order))
                {
                    handler->nextItm = insertPos;
                    handler->prevItm = NULL;
                    handler->nextItm->prevItm = handler;
                    pmCallbackRoot[callbackRootIdx] = handler;
                }
                else
                {
                    handler->nextItm = insertPos->nextItm;
                    handler->prevItm = insertPos;

                    /* If the callback is not inserted at the end of the list. */
                    if (handler->nextItm != NULL)
                    {
                        handler->nextItm->prevItm = handler;
                    }
                    insertPos->nextItm = handler;
                }
                retVal = true;
            }
        }
        else
        {
            /* The callback list is empty. */
            pmCallbackRoot[callbackRootIdx] = handler;
            handler->nextItm = NULL;
            handler->prevItm = NULL;
            retVal = true;
        }
    }
    return retVal;
}

bool Cy_SysPm_UnregisterCallback(cy_stc_syspm_callback_t const *handler)
{
    bool retVal = false;

    if (handler != NULL)
    {
        uint32_t callbackRootIdx = (uint32_t) handler->type;
        cy_stc_syspm_callback_t* curCallback = pmCallbackRoot[callbackRootIdx];

        /* Search requested callback item in the linked list */
        while (curCallback != NULL)
        {
            /* Requested callback is found */
            if (curCallback == handler)
            {
                retVal = true;
                break;
            }

            /* Go to next callback item in the linked list */
            curCallback = curCallback->nextItm;
        }

        if (retVal)
        {
            /* Requested callback is first in the list */
            if (pmCallbackRoot[callbackRootIdx] == handler)
            {
                /* Check whether this the only callback registered */
                if (pmCallbackRoot[callbackRootIdx]->nextItm != NULL)
                {
                    pmCallbackRoot[callbackRootIdx] = pmCallbackRoot[callbackRootIdx]->nextItm;
                    pmCallbackRoot[callbackRootIdx]->prevItm = NULL;
                }
                else
                {
                    /* We had only one callback */
                    pmCallbackRoot[callbackRootIdx] = NULL;
                }
            }
            else
            {
                /* Update links of related to unregistered callback items */
                curCallback->prevItm->nextItm = curCallback->nextItm;

                if (curCallback->nextItm != NULL)
                {
                    curCallback->nextItm->prevItm = curCallback->prevItm;
                }
            }
        }
    }

    return retVal;
}

cy_en_syspm_status_t Cy_SysPm_ExecuteCallback(cy_en_syspm_callback_type_t type, cy_en_syspm_callback_mode_t mode)
{
    CY_ASSERT_L3(CY_SYSPM_IS_CALLBACK_TYPE_VALID(type));
    CY_ASSERT_L3(CY_SYSPM_IS_CALLBACK_MODE_VALID(mode));

    static cy_stc_syspm_callback_t* lastExecutedCallback = NULL;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;
    cy_stc_syspm_callback_t* curCallback = pmCallbackRoot[(uint32_t) type];
    cy_stc_syspm_callback_params_t curParams;

    if ((mode == CY_SYSPM_BEFORE_TRANSITION) || (mode == CY_SYSPM_CHECK_READY))
    {
        /* Execute registered callbacks with order from first registered to the
        *  last registered. Stop executing if CY_SYSPM_FAIL was returned in
        *  CY_SYSPM_CHECK_READY mode
        */
        while ((curCallback != NULL) && ((retVal != CY_SYSPM_FAIL) || (mode != CY_SYSPM_CHECK_READY)))
        {
            /* The modes defined in the .skipMode element are not executed */
            if (0UL == ((uint32_t) mode & curCallback->skipMode))
            {
                /* Update elements for local callback parameter values */
                curParams.base = curCallback->callbackParams->base;
                curParams.context = curCallback->callbackParams->context;

                retVal = curCallback->callback(&curParams, mode);

                /* Update callback pointer with value of executed callback.
                * Such update is required to execute further callbacks in
                * backward order after exit from LP mode or to undo
                * configuration after callback returned fail: from last called
                * to first registered.
                */
                lastExecutedCallback = curCallback;
            }
            curCallback = curCallback->nextItm;
        }

        if (mode == CY_SYSPM_CHECK_READY)
        {
            /* Update the pointer to  the failed callback with the result of the callback execution.
            *  If the callback fails, the value of the pointer will be updated
            *  with the address of the callback which returned CY_SYSPM_FAIL, else,
            *  it will be updated with NULL.
            */
            if(retVal == CY_SYSPM_FAIL)
            {
                failedCallback[(uint32_t) type] = lastExecutedCallback;
            }
            else
            {
                failedCallback[(uint32_t) type] = NULL;
            }
        }
    }
    else
    {
        /* Execute registered callbacks with order from lastCallback or last
        * executed to the first registered callback. Such a flow is required if
        * a previous callback function returned CY_SYSPM_FAIL or a previous
        * callback mode was CY_SYSPM_BEFORE_TRANSITION. Such an order is
        * required to undo configurations in correct backward order.
        */
        if (mode != CY_SYSPM_CHECK_FAIL)
        {
            while (curCallback->nextItm != NULL)
            {
                curCallback = curCallback->nextItm;
            }
        }
        else
        {
            /* Skip last executed callback that returns CY_SYSPM_FAIL, as this
            *  callback already knows that it failed.
            */
            curCallback = lastExecutedCallback;

            if (curCallback != NULL)
            {
                curCallback = curCallback->prevItm;
            }
        }

        /* Execute callback functions with required type and mode */
        while (curCallback != NULL)
        {
            /* The modes defined in the .skipMode element are not executed */
            if (0UL == ((uint32_t) mode & curCallback->skipMode))
            {
                /* Update elements for local callback parameter values */
                curParams.base = curCallback->callbackParams->base;
                curParams.context = curCallback->callbackParams->context;

                retVal = curCallback->callback(&curParams, mode);
            }
            curCallback = curCallback->prevItm;
        }
    }

    return retVal;
}

cy_stc_syspm_callback_t* Cy_SysPm_GetFailedCallback(cy_en_syspm_callback_type_t type)
{
    return failedCallback[(uint32_t) type];
}

#if !((CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR == 1))
//TODO: Move this to be not under SRSS2.1 once the mercury is also updated
void Cy_SysPm_IoUnfreeze(void)
{
    uint32_t interruptState;
    interruptState = Cy_SysLib_EnterCriticalSection();

    /* Preserve the last reset reason and wakeup polarity. Then, unfreeze I/O:
     * write PWR_HIBERNATE.FREEZE=0, .UNLOCK=0x3A, .HIBERANTE=0
     */
    SRSS_PWR_HIBERNATE = (SRSS_PWR_HIBERNATE & HIBERNATE_RETAIN_STATUS_MASK) | HIBERNATE_UNLOCK_VAL;

    /* Lock the Hibernate mode:
    * write PWR_HIBERNATE.HIBERNATE=0, UNLOCK=0x00, HIBERANTE=0
    */
    SRSS_PWR_HIBERNATE &= HIBERNATE_RETAIN_STATUS_MASK;

    /* Read register to make sure it is settled */
    (void) SRSS_PWR_HIBERNATE;

    Cy_SysLib_ExitCriticalSection(interruptState);
}
#endif /* !((CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR == 1)) */

#if (CY_IP_MXS22SRSS_VERSION < 2)

bool Cy_SysPm_IoIsFrozen(void)
{
    return (0U != _FLD2VAL(SRSS_PWR_HIBERNATE_FREEZE, SRSS_PWR_HIBERNATE));
}

void Cy_SysPm_DeepSleepIoUnfreeze(void)
{
    uint32_t interruptState;
    interruptState = Cy_SysLib_EnterCriticalSection();

    /* Unfreeze IO's which are frozen during DEEPSLEEP-RAM/OFF
    * Entry
    */
    /* For PD0 */
    SRSS_PWR_CTL2 |= SRSS_PWR_CTL2_FREEZE_DPSLP_Msk;

    /* For PD1 */
    SRSS_PWR_CTL2 |= SRSS_PWR_CTL2_FREEZE_DPSLP_PD1_Msk;

    Cy_SysLib_ExitCriticalSection(interruptState);
}

bool Cy_SysPm_DeepSleepIoIsFrozen(void)
{
    return ((0U != _FLD2VAL(SRSS_PWR_CTL2_FREEZE_DPSLP, SRSS_PWR_CTL2)) || (0U != _FLD2VAL(SRSS_PWR_CTL2_FREEZE_DPSLP_PD1, SRSS_PWR_CTL2)));
}
#endif // (CY_IP_MXS22SRSS_VERSION < 2)
#if 0
void Cy_SysPm_CpuSendWakeupEvent(void)
{
    __SEV();
}
#endif

#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
bool Cy_SysPm_IsLpmReady(void)
{
    return (_FLD2BOOL(SRSS_PWR_CTL_LPM_READY, SRSS_PWR_CTL)? true : false);
}
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

#if defined (CY_IP_MXSOCMEM)

cy_en_syspm_status_t Cy_SysPm_SetSOCMemPartActivePwrMode(cy_en_syspm_socmem_sram_partition_index_t socmemSramPartNum, cy_en_syspm_socmem_sram_pwr_mode_t socmemSramPwrMode)
{
    CY_ASSERT_L3((socmemSramPwrMode == CY_SYSPM_SOCMEM_SRAM_ACTIVE_MODE_ON) || (socmemSramPwrMode == CY_SYSPM_SOCMEM_SRAM_ACTIVE_MODE_OFF));
    CY_ASSERT_L3((uint32_t)socmemSramPartNum < CY_SOCMEM_PARTITION_NR);

    /* Unlock PWR Partition Control */
    /* Clear bit 0(CLR0)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR0;
    /* Clear bit 1(CLR1)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR1;

    switch(socmemSramPwrMode)
    {
        case CY_SYSPM_SOCMEM_SRAM_ACTIVE_MODE_ON:
        {
            CY_REG32_CLR_SET(SOCMEM_PWR_PARTITION_CTL(socmemSramPartNum), SOCMEM_PWR_PARTITION_CTL_ACT_OFF,  0UL);
        }
        break;

        case CY_SYSPM_SOCMEM_SRAM_ACTIVE_MODE_OFF:
        {
            CY_REG32_CLR_SET(SOCMEM_PWR_PARTITION_CTL(socmemSramPartNum), SOCMEM_PWR_PARTITION_CTL_ACT_OFF,  1UL);
        }
        break;

        default:
        {
            CY_ASSERT_L3(false);
        }
        break;
    }

    /* Wait for the PWR_DONE status */
    while(!_FLD2BOOL(SOCMEM_PWR_STATUS_PWR_DONE, SOCMEM_PWR_STATUS)){}

    /* Lock PWR Partition Control(Set SET01) */
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_SET01;

    return CY_SYSPM_SUCCESS;
}

cy_en_syspm_status_t Cy_SysPm_SetSOCMemPartDsPwrMode(cy_en_syspm_socmem_sram_partition_index_t socmemSramPartNum, cy_en_syspm_socmem_sram_pwr_mode_t socmemSramPwrMode)
{
    CY_ASSERT_L3((socmemSramPwrMode == CY_SYSPM_SOCMEM_SRAM_DS_MODE_RET_ON) || (socmemSramPwrMode == CY_SYSPM_SOCMEM_SRAM_DS_MODE_RET_OFF));
    CY_ASSERT_L3((uint32_t)socmemSramPartNum < CY_SOCMEM_PARTITION_NR);

    /* Unlock PWR Partition Control */
    /* Clear bit 0(CLR0)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR0;
    /* Clear bit 1(CLR1)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR1;

    switch(socmemSramPwrMode)
    {
        case CY_SYSPM_SOCMEM_SRAM_DS_MODE_RET_ON:
        {
            CY_REG32_CLR_SET(SOCMEM_PWR_PARTITION_CTL(socmemSramPartNum), SOCMEM_PWR_PARTITION_CTL_RET_OFF,  0UL);
        }
        break;

        case CY_SYSPM_SOCMEM_SRAM_DS_MODE_RET_OFF:
        {
            CY_REG32_CLR_SET(SOCMEM_PWR_PARTITION_CTL(socmemSramPartNum), SOCMEM_PWR_PARTITION_CTL_RET_OFF,  1UL);
        }
        break;

        default:
        {
            CY_ASSERT_L3(false);
        }
        break;
    }

    /* Lock PWR Partition Control(Set SET01) */
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_SET01;

    return CY_SYSPM_SUCCESS;
}


cy_en_syspm_socmem_sram_pwr_mode_t Cy_SysPm_GetSOCMemSramPartActivePwrMode(cy_en_syspm_socmem_sram_partition_index_t socmemSramPartNum)
{
    cy_en_syspm_socmem_sram_pwr_mode_t value;

    CY_ASSERT_L3((uint32_t)socmemSramPartNum < CY_SOCMEM_PARTITION_NR);

    /* Unlock PWR Partition Control */
    /* Clear bit 0(CLR0)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR0;
    /* Clear bit 1(CLR1)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR1;


    value = (((SOCMEM_PWR_PARTITION_CTL(socmemSramPartNum) & (SOCMEM_PWR_PARTITION_CTL_ACT_OFF_Msk)) != 0UL) ? CY_SYSPM_SOCMEM_SRAM_ACTIVE_MODE_OFF:CY_SYSPM_SOCMEM_SRAM_ACTIVE_MODE_ON);

    /* Lock PWR Partition Control(Set SET01) */
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_SET01;

    return value;
}

cy_en_syspm_socmem_sram_pwr_mode_t Cy_SysPm_GetSOCMemSramPartDsPwrMode(cy_en_syspm_socmem_sram_partition_index_t socmemSramPartNum)
{
    cy_en_syspm_socmem_sram_pwr_mode_t value;

    CY_ASSERT_L3((uint32_t)socmemSramPartNum < CY_SOCMEM_PARTITION_NR);

    /* Unlock PWR Partition Control */
    /* Clear bit 0(CLR0)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR0;
    /* Clear bit 1(CLR1)*/
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_CLR1;


    value = (((SOCMEM_PWR_PARTITION_CTL(socmemSramPartNum) & (SOCMEM_PWR_PARTITION_CTL_RET_OFF_Msk)) != 0UL) ? CY_SYSPM_SOCMEM_SRAM_DS_MODE_RET_OFF:CY_SYSPM_SOCMEM_SRAM_DS_MODE_RET_ON);

    /* Lock PWR Partition Control(Set SET01) */
    SOCMEM_PWR_PARTITION_CTL_LOCK = SOCMEM_PWR_PARTITION_CTL_LOCK_SET01;

    return value;
}
#endif //defined (CY_IP_MXSOCMEM)

/* This API is an inline version of Cy_SysPm_SetSRAMMacroPwrMode */
__STATIC_FORCEINLINE cy_en_syspm_status_t Cy_SysPm_SetSRAMMacroPwrModeInline(cy_en_syspm_sram_index_t sramNum, uint32_t sramMacroNum, cy_en_syspm_sram_pwr_mode_t sramPwrMode)
{
    CY_ASSERT_L3((sramNum == CY_SYSPM_SRAM0_MEMORY) || (sramNum == CY_SYSPM_SRAM1_MEMORY));
    CY_ASSERT_L3((sramPwrMode == CY_SYSPM_SRAM_PWR_MODE_ON) || (sramPwrMode == CY_SYSPM_SRAM_PWR_MODE_OFF));
    CY_ASSERT_L3(sramMacroNum < CY_CPUSS_RAMC_MACRO_NR(sramNum));

    /* Unlock PWR MACRO Control */
    /* Clear bit 0(CLR0)*/
    MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum) = MXSRAMC_PWR_MACRO_CTL_LOCK_CLR0;
    /* Clear bit 1(CLR1)*/
    MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum) = MXSRAMC_PWR_MACRO_CTL_LOCK_CLR1;

    if(sramPwrMode == CY_SYSPM_SRAM_PWR_MODE_ON)
    {
        /* Enable the Macro Number */
        MXSRAMC_PWR_MACRO_CTL(sramNum) &= ~(0x1UL << (uint32_t)sramMacroNum);
    }
    else
    {
        /* Disable the Macro Number */
        MXSRAMC_PWR_MACRO_CTL(sramNum) |= (0x1UL << (uint32_t)sramMacroNum);
    }
    /* Wait for the PWR_DONE status */
    while(!_FLD2BOOL(RAMC_STATUS_PWR_DONE, MXSRAMC_STATUS(sramNum))){}

    /* Lock PWR MACRO Control(Set SET01) */
    MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum) = MXSRAMC_PWR_MACRO_CTL_LOCK_SET01;

    return CY_SYSPM_SUCCESS;
}

cy_en_syspm_status_t Cy_SysPm_SetSRAMMacroPwrMode(cy_en_syspm_sram_index_t sramNum, uint32_t sramMacroNum, cy_en_syspm_sram_pwr_mode_t sramPwrMode)
{
    return Cy_SysPm_SetSRAMMacroPwrModeInline(sramNum, sramMacroNum, sramPwrMode);
}

cy_en_syspm_sram_pwr_mode_t Cy_SysPm_GetSRAMMacroPwrMode(cy_en_syspm_sram_index_t sramNum, uint32_t sramMacroNum)
{
    cy_en_syspm_sram_pwr_mode_t value;

    CY_ASSERT_L3((sramNum == CY_SYSPM_SRAM0_MEMORY) || (sramNum == CY_SYSPM_SRAM1_MEMORY));
    CY_ASSERT_L3(sramMacroNum < CY_CPUSS_RAMC_MACRO_NR(sramNum));

    /* Unlock PWR MACRO Control */
    /* Clear bit 0(CLR0)*/
    MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum) = MXSRAMC_PWR_MACRO_CTL_LOCK_CLR0;
    /* Clear bit 1(CLR1)*/
    MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum) = MXSRAMC_PWR_MACRO_CTL_LOCK_CLR1;

    value = (((MXSRAMC_PWR_MACRO_CTL(sramNum) & (0x1UL << (uint32_t)sramMacroNum)) != 0UL) ? CY_SYSPM_SRAM_PWR_MODE_OFF:CY_SYSPM_SRAM_PWR_MODE_ON);

    /* Lock PWR MACRO Control(Set SET01) */
    MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum) = MXSRAMC_PWR_MACRO_CTL_LOCK_SET01;

    return value;

}


cy_en_syspm_status_t Cy_SysPm_SetSRAMPwrMode(cy_en_syspm_sram_index_t sramNum, cy_en_syspm_sram_pwr_mode_t sramPwrMode)
{
    uint8_t macroNum;
    CY_ASSERT_L3((sramNum == CY_SYSPM_SRAM0_MEMORY) || (sramNum == CY_SYSPM_SRAM1_MEMORY));
    CY_ASSERT_L3((sramPwrMode == CY_SYSPM_SRAM_PWR_MODE_ON) || (sramPwrMode == CY_SYSPM_SRAM_PWR_MODE_OFF));

    for(macroNum = 0; (macroNum < CY_CPUSS_RAMC_MACRO_NR(sramNum));macroNum++)
    {
        (void)Cy_SysPm_SetSRAMMacroPwrMode(sramNum, (uint32_t)macroNum, sramPwrMode);
    }

    return CY_SYSPM_SUCCESS;
}

#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
void Cy_SysPm_TriggerSoftReset(void)
{
    SRSS_RES_SOFT_CTL = SRSS_RES_SOFT_CTL_TRIGGER_SOFT_Msk;
}

void Cy_SysPm_TriggerXRes(void)
{
    SRSS_RES_PXRES_CTL = SRSS_RES_PXRES_CTL_PXRES_TRIGGER_Msk;
}
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

#if (CY_IP_MXS22SRSS_VERSION_MINOR <= 1)
bool Cy_SysPm_IsSystemLp(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_SYSTEM_LP) != 0U);
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR <= 1) */

bool Cy_SysPm_IsSystemUlp(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_SYSTEM_ULP) != 0U);
}

bool Cy_SysPm_IsSystemHp(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_SYSTEM_HP) != 0U);
}

static void Cy_SysPm_SetTrimRamCtl(uint8_t index, uint32_t trimValue)
{
#if (CY_IP_MXS22SRSS_VERSION < 2) /* ADDED MANUALLY */
    SRSS_TRIM_RAM_CTL(index) = trimValue;
#else
    CY_UNUSED_PARAMETER(index);
    CY_UNUSED_PARAMETER(trimValue);
#endif // (CY_IP_MXS22SRSS_VERSION < 2)

}

static void Cy_SysPm_SystemEnterHpToDs(void)
{
    uint32_t clkHfMask = Cy_SysClk_ClkHfAllGetMask();
    /* HP to DS Sequence */
    /* HP->DS(1) */
    /* Change HP frequency to 50MHz */
    Cy_SysClk_ClkHfEnableDirectMuxWithMask(clkHfMask, true);

    /* HP->DS(2) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_60B);

    /* HP->DS(3) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_E1F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_61F);

    /* HP->DS(4) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_1E3F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_E3F);

    /* HP->DS(5) */
    /* Change frequency to 4MHz */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_DIVIDE_BY_12); */
}

#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
static void Cy_SysPm_SystemEnterDsToHp(void)
{
    uint32_t clkHfMask = Cy_SysClk_ClkHfAllGetMask();
    /* DS to HP Sequence */
    /* DS->HP(2) */
    /* Change frequency to 50MHz */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_NO_DIVIDE); */

    /* DS->HP(3) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_E1F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_61F);

    /* DS->HP(4) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_60B);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_20B);

    /* DS->HP(5) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_202);

    /* DS->HP(6) */
    /* Change frequency to HP Frequency */
    Cy_SysClk_ClkHfEnableDirectMuxWithMask(clkHfMask, false);
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */

#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
static void Cy_SysPm_SystemEnterLpToDs(void)
{
    uint32_t clkHfMask = Cy_SysClk_ClkHfAllGetMask();
    /* LP to DS Sequence */
    /* LP->DS(1) */
    /* Change LP frequency to 50MHz */
    Cy_SysClk_ClkHfEnableDirectMuxWithMask(clkHfMask, true);

    /* LP->DS(2) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_60D);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_60D);

    /* LP->DS(3) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_E1F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_61F);

    /* LP->DS(4) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_1E3F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_E3F);

    /* LP->DS(5) */
    /* Change frequency to 4MHz */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_DIVIDE_BY_12); */
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */

#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
static void Cy_SysPm_SystemEnterDsToLp(void)
{
    uint32_t clkHfMask = Cy_SysClk_ClkHfAllGetMask();
    /* DS to LP Sequence */
    /* DS->LP(2) */
    /* Change frequency to 50MHz */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_NO_DIVIDE); */

    /* DS->LP(3) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_E1F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_61F);

    /* DS->LP(4) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_60D);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_60D);

    /* DS->LP(5) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_604);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_604);

    /* DS->LP(6) */
    /* Change frequency to LP Frequency */
    Cy_SysClk_ClkHfEnableDirectMuxWithMask(clkHfMask, false);
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */

static void Cy_SysPm_SystemEnterUlpToDs(void)
{
    uint32_t clkHfMask = Cy_SysClk_ClkHfAllGetMask();

    /* ULP to DS Sequence */
    /* ULP->DS(1) */
    /* Change ULP frequency to 25MHz */
    Cy_SysClk_ClkHfEnableDirectMuxWithMask(clkHfMask, true);
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_DIVIDE_BY_2); */

    /* ULP->DS(2) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_60F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_60F);

    /* ULP->DS(3) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_E1F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_61F);

    /* ULP->DS(4) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_1E3F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_E3F);

    /* ULP->DS(5) */
    /* Change frequency to 4MHz */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_DIVIDE_BY_12); */
}

#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
static void Cy_SysPm_SystemEnterDsToUlp(void)
{
    uint32_t clkHfMask = Cy_SysClk_ClkHfAllGetMask();
    /* DS to ULP Sequence */
    /* DS->ULP(2) */
    /* Change frequency to 25MHz */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_DIVIDE_BY_2); */

    /* DS->ULP(3) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_E1F);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_61F);

    /* DS->ULP(4) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_60B);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_60B);

    /* DS->ULP(5) */
    Cy_SysPm_SetTrimRamCtl(2U, RAM_TRIM_VAL_603);
    Cy_SysPm_SetTrimRamCtl(4U, RAM_TRIM_VAL_603);

    /* DS->ULP(6) */
    /* Change frequency to ULP Frequency */
    /* Revisit this code during B0 */
    /* Cy_SysClk_ClkHfEnableDividerWithMask(clkHfMask, CY_SYSCLK_CLKHF_NO_DIVIDE); */
    Cy_SysClk_ClkHfEnableDirectMuxWithMask(clkHfMask, false);
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */

void Cy_SysPm_SetRamTrimsPreDs(void)
{
#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
    while (CY_IPC_SEMA_STATUS_LOCKED == Cy_IPC_Sema_Status(CY_SYSPM_SEMA_NUM_MULTI_CORE)){}
    (void)Cy_IPC_Sema_Set(CY_SYSPM_SEMA_NUM_MULTI_CORE, false);
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */
#if (CY_CPU_CORTEX_M33)
    if(Cy_SysPm_Cm55IsDeepSleep())
#endif
#if (CY_CPU_CORTEX_M55)
    if(Cy_SysPm_Cm33IsDeepSleep())
#endif
    {
        if(Cy_SysPm_IsSystemHp())
        {
            Cy_SysPm_SystemEnterHpToDs();
        }
#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
        else if(Cy_SysPm_IsSystemLp())
        {
            Cy_SysPm_SystemEnterLpToDs();
        }
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */
        else if(Cy_SysPm_IsSystemUlp())
        {
            Cy_SysPm_SystemEnterUlpToDs();
        }
        else
        {
            /* Do Nothing */
        }
    }
#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
    (void)Cy_IPC_Sema_Clear(CY_SYSPM_SEMA_POST_TRIM_STATUS, false);

    (void)Cy_IPC_Sema_Clear(CY_SYSPM_SEMA_NUM_MULTI_CORE, false);
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */
}

void Cy_SysPm_SetRamTrimsPostDs(void)
{
#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
    while (CY_IPC_SEMA_STATUS_LOCKED == Cy_IPC_Sema_Status(CY_SYSPM_SEMA_NUM_MULTI_CORE)){}
    (void)Cy_IPC_Sema_Set(CY_SYSPM_SEMA_NUM_MULTI_CORE, false);

    if (CY_IPC_SEMA_STATUS_UNLOCKED == Cy_IPC_Sema_Status(CY_SYSPM_SEMA_POST_TRIM_STATUS)){}
    {
        if(Cy_SysPm_IsSystemHp())
        {
            Cy_SysPm_SystemEnterDsToHp();
        }
#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
        else if(Cy_SysPm_IsSystemLp())
        {
            Cy_SysPm_SystemEnterDsToLp();
        }
#endif
        else if(Cy_SysPm_IsSystemUlp())
        {
            Cy_SysPm_SystemEnterDsToUlp();
        }
        else
        {
            /* Do Nothing */
        }

        (void)Cy_IPC_Sema_Set(CY_SYSPM_SEMA_POST_TRIM_STATUS, false);
    }

    (void)Cy_IPC_Sema_Clear(CY_SYSPM_SEMA_NUM_MULTI_CORE, false);
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */
}

cy_en_syspm_status_t Cy_SysPm_SystemTransitionInitiate(void)
{
    #ifdef CYCFG_PROTECTION_SE_ENABLE
    #if defined(COMPONENT_SECURE_DEVICE)
    ifx_se_status_t status = ifx_se_disable(NULL);
    return IFX_SE_IS_STATUS_SUCCESS(status) ? CY_SYSPM_SUCCESS : CY_SYSPM_FAIL;

    #elif defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG)
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;
    mtb_srf_invec_ns_t* inVec = NULL;
    mtb_srf_outvec_ns_t* outVec = NULL;
    cy_rslt_t result = mtb_srf_pool_allocate(&cy_pdl_srf_default_pool, &inVec, &outVec, CY_PDL_SYSPM_SRF_POOL_TIMEOUT);
    if (result != CY_RSLT_SUCCESS)
    {
        return CY_SYSPM_FAIL;
    }
    mtb_srf_output_ns_t* output = NULL;
    cy_pdl_syspm_srf_status_out_t output_args;
    cy_pdl_invoke_srf_args invoke_args =
    {
        .inVec = inVec,
        .outVec = outVec,
        .output_ptr = &output,
        .op_id = CY_PDL_SYSPM_OP_SYSTRANSINITIATE,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .base = NULL,
        .sub_block = 0UL,
        .input_base = NULL,
        .input_len = 0UL,
        .output_base = (uint8_t*)&output_args,
        .output_len = sizeof(output_args),
        .invec_bases = NULL,
        .invec_sizes = 0UL,
        .outvec_bases = NULL,
        .outvec_sizes = 0UL
    };
    result = _Cy_PDL_Invoke_SRF(&invoke_args);
    if(result != CY_RSLT_SUCCESS)
    {
        mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
        return CY_SYSPM_FAIL;
    }
    memcpy(&output_args, &(output->output_values[0]), sizeof(output_args));
    retVal = output_args.retVal;
    result = mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
    if(result != CY_RSLT_SUCCESS)
    {
        return CY_SYSPM_FAIL;
    }
    return retVal;
    #else
    return CY_SYSPM_FAIL;
    #endif /* COMPONENT_SECURE_DEVICE */
    #else
    return CY_SYSPM_SUCCESS;
    #endif /* CYCFG_PROTECTION_SE_ENABLE */
}

cy_en_syspm_status_t Cy_SysPm_SystemTransitionFinalize(void)
{
    #ifdef CYCFG_PROTECTION_SE_ENABLE
    #if defined(COMPONENT_SECURE_DEVICE)
    ifx_se_status_t status = ifx_se_enable(NULL);
    return IFX_SE_IS_STATUS_SUCCESS(status) ? CY_SYSPM_SUCCESS : CY_SYSPM_FAIL;

    #elif defined(CY_PDL_SYSPM_ENABLE_SRF_INTEG)
    cy_en_syspm_status_t retVal = CY_SYSPM_FAIL;
    mtb_srf_invec_ns_t* inVec = NULL;
    mtb_srf_outvec_ns_t* outVec = NULL;
    cy_rslt_t result = mtb_srf_pool_allocate(&cy_pdl_srf_default_pool, &inVec, &outVec, CY_PDL_SYSPM_SRF_POOL_TIMEOUT);
    if (result != CY_RSLT_SUCCESS)
    {
        return CY_SYSPM_FAIL;
    }
    mtb_srf_output_ns_t* output = NULL;
    cy_pdl_syspm_srf_status_out_t output_args;
    cy_pdl_invoke_srf_args invoke_args =
    {
        .inVec = inVec,
        .outVec = outVec,
        .output_ptr = &output,
        .op_id = CY_PDL_SYSPM_OP_SYSTRANSFINALIZE,
        .submodule_id = CY_PDL_SECURE_SUBMODULE_SYSPM,
        .base = NULL,
        .sub_block = 0UL,
        .input_base = NULL,
        .input_len = 0UL,
        .output_base = (uint8_t*)&output_args,
        .output_len = sizeof(output_args),
        .invec_bases = NULL,
        .invec_sizes = 0UL,
        .outvec_bases = NULL,
        .outvec_sizes = 0UL
    };
    result = _Cy_PDL_Invoke_SRF(&invoke_args);
    if(result != CY_RSLT_SUCCESS)
    {
        mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
        return CY_SYSPM_FAIL;
    }
    memcpy(&output_args, &(output->output_values[0]), sizeof(output_args));
    retVal = output_args.retVal;
    result = mtb_srf_pool_free(&cy_pdl_srf_default_pool, inVec, outVec);
    if(result != CY_RSLT_SUCCESS)
    {
        return CY_SYSPM_FAIL;
    }
    return retVal;
    #else
    return CY_SYSPM_FAIL;
    #endif /* COMPONENT_SECURE_DEVICE */
    #else
    return CY_SYSPM_SUCCESS;
    #endif /* CYCFG_PROTECTION_SE_ENABLE */
}

cy_en_syspm_status_t Cy_SysPm_SystemEnterHp(void)
{
    uint32_t interruptState;
    uint32_t cbLpRootIdx = (uint32_t) CY_SYSPM_HP;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;

    /* Call the registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter
    */
    if (pmCallbackRoot[cbLpRootIdx] != NULL)
    {
        retVal = Cy_SysPm_ExecuteCallback(CY_SYSPM_HP, CY_SYSPM_CHECK_READY);
    }

    /* The system can switch into LP only when
    * all executed registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter return CY_SYSPM_SUCCESS
    */
    if (retVal == CY_SYSPM_SUCCESS)
    {

        /* Call the registered callback functions with the
        * CY_SYSPM_BEFORE_TRANSITION parameter
        */
        interruptState = Cy_SysLib_EnterCriticalSection();
        if (pmCallbackRoot[cbLpRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_HP, CY_SYSPM_BEFORE_TRANSITION);
        }

        #if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
        if(Cy_SysPm_IsSystemLp())
        {
           (void) Cy_SysPm_SystemTransitionLpToHp();
        }
        else
        #endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */
        {
            /*Block added to avoid MISRA errors */
        }

        Cy_SysLib_ExitCriticalSection(interruptState);

        /* Call the registered callback functions with the
        * CY_SYSPM_AFTER_TRANSITION parameter
        */
        if (pmCallbackRoot[cbLpRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_HP, CY_SYSPM_AFTER_TRANSITION);
        }
    }
    else
    {
        /* Execute callback functions with the CY_SYSPM_CHECK_FAIL parameter to
        * undo everything done in the callback with the CY_SYSPM_CHECK_READY
        * parameter
        */
        (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_HP, CY_SYSPM_CHECK_FAIL);
        retVal = CY_SYSPM_FAIL;
    }

    return retVal;
}

cy_en_syspm_status_t Cy_SysPm_SystemEnterUlp(void)
{
    uint32_t interruptState;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;
    uint32_t cbUlpRootIdx = (uint32_t) CY_SYSPM_ULP;

    /* Call the registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter
    */
    if (pmCallbackRoot[cbUlpRootIdx] != NULL)
    {
        retVal = Cy_SysPm_ExecuteCallback(CY_SYSPM_ULP, CY_SYSPM_CHECK_READY);
    }

    /* The system can switch into the ULP only when
    * all executed registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter return CY_SYSPM_SUCCESS
    */
    if (retVal == CY_SYSPM_SUCCESS)
    {
        /* Call the registered callback functions with the
        * CY_SYSPM_BEFORE_TRANSITION parameter
        */
        interruptState = Cy_SysLib_EnterCriticalSection();
        if (pmCallbackRoot[cbUlpRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_ULP, CY_SYSPM_BEFORE_TRANSITION);
        }

        Cy_SysLib_ExitCriticalSection(interruptState);

        /* Call the registered callback functions with the
        * CY_SYSPM_AFTER_TRANSITION parameter
        */
        if (pmCallbackRoot[cbUlpRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_ULP, CY_SYSPM_AFTER_TRANSITION);
        }
    }
    else
    {
        /* Execute callback functions with the CY_SYSPM_CHECK_FAIL parameter to
        * undo everything done in the callback with the CY_SYSPM_CHECK_READY
        * parameter
        */
        (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_ULP, CY_SYSPM_CHECK_FAIL);
        retVal = CY_SYSPM_FAIL;
    }

    return retVal;
}

#if (CY_IP_MXS22SRSS_VERSION_MINOR != 2)
cy_en_syspm_status_t Cy_SysPm_SystemEnterLp(void)
{
    uint32_t interruptState;
    cy_en_syspm_status_t retVal = CY_SYSPM_SUCCESS;
    uint32_t cbUlpRootIdx = (uint32_t) CY_SYSPM_LP;

    /* Call the registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter
    */
    if (pmCallbackRoot[cbUlpRootIdx] != NULL)
    {
        retVal = Cy_SysPm_ExecuteCallback(CY_SYSPM_LP, CY_SYSPM_CHECK_READY);
    }

    /* The system can switch into the ULP only when
    * all executed registered callback functions with the
    * CY_SYSPM_CHECK_READY parameter return CY_SYSPM_SUCCESS
    */
    if (retVal == CY_SYSPM_SUCCESS)
    {
        /* Call the registered callback functions with the
        * CY_SYSPM_BEFORE_TRANSITION parameter
        */
        interruptState = Cy_SysLib_EnterCriticalSection();
        if (pmCallbackRoot[cbUlpRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_LP, CY_SYSPM_BEFORE_TRANSITION);
        }

        if(Cy_SysPm_IsSystemHp())
        {
           (void) Cy_SysPm_SystemTransitionHpToLp();
        }
        else
        {
            /*Block added to avoid MISRA errors */
        }

        Cy_SysLib_ExitCriticalSection(interruptState);

        /* Call the registered callback functions with the
        * CY_SYSPM_AFTER_TRANSITION parameter
        */
        if (pmCallbackRoot[cbUlpRootIdx] != NULL)
        {
            (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_LP, CY_SYSPM_AFTER_TRANSITION);
        }
    }
    else
    {
        /* Execute callback functions with the CY_SYSPM_CHECK_FAIL parameter to
        * undo everything done in the callback with the CY_SYSPM_CHECK_READY
        * parameter
        */
        (void) Cy_SysPm_ExecuteCallback(CY_SYSPM_LP, CY_SYSPM_CHECK_FAIL);
        retVal = CY_SYSPM_FAIL;
    }

    return retVal;
}
#endif /* (CY_IP_MXS22SRSS_VERSION_MINOR != 2) */


uint32_t Cy_SysPm_ReadStatus(void)
{
    uint32_t pmStatus = 0UL;

    /* Check whether the device is in ULP/LP/HP mode by reading
    *  the core buck profile:
    *  - 0.7V (nominal) - System ULP mode
    *  - 0.8V (nominal) - System LP mode
    *  - 0.9V (nominal) - System HP mode
    */

    /* Read current active regulator */
    /* Current active regulator is LDO */
    if (Cy_SysPm_CoreBuckGetProfile() == CY_SYSPM_CORE_BUCK_PROFILE_LP)
    {
        pmStatus |= CY_SYSPM_STATUS_SYSTEM_LP;
    }
    else if (Cy_SysPm_CoreBuckGetProfile() == CY_SYSPM_CORE_BUCK_PROFILE_ULP)
    {
        pmStatus |= CY_SYSPM_STATUS_SYSTEM_ULP;
    }
    else
    {
        pmStatus |= CY_SYSPM_STATUS_SYSTEM_HP;
    }
#if defined(CY_IP_MXCM33)
    /* Check whether CM33 is in the deep sleep mode*/
    if((0u != _FLD2VAL(MXCM33_CM33_STATUS_SLEEPING, MXCM33_CM33_STATUS)) &&
       (0u != _FLD2VAL(MXCM33_CM33_STATUS_SLEEPDEEP, MXCM33_CM33_STATUS)))
    {
        pmStatus |= (uint32_t) CY_SYSPM_STATUS_CM33_DEEPSLEEP;
    }
    /* Check whether CM33 is in the sleep mode*/
    else if (0u != _FLD2VAL(MXCM33_CM33_STATUS_SLEEPING, MXCM33_CM33_STATUS))
    {
        pmStatus |= CY_SYSPM_STATUS_CM33_SLEEP;
    }
    else
    {
        pmStatus |= CY_SYSPM_STATUS_CM33_ACTIVE;
    }
#endif // defined(CY_IP_MXCM33)

#if defined(CY_IP_MXCM55)
    /* Check whether CM55 is in the deep sleep mode*/
    if((0u != _FLD2VAL(MXCM55_CM55_STATUS_SLEEPING, MXCM55_CM55_STATUS)) &&
       (0u != _FLD2VAL(MXCM55_CM55_STATUS_SLEEPDEEP, MXCM55_CM55_STATUS)))
    {
        pmStatus |= (uint32_t) CY_SYSPM_STATUS_CM55_DEEPSLEEP;
    }
    /* Check whether CM33 is in the sleep mode*/
    else if (0u != _FLD2VAL(MXCM55_CM55_STATUS_SLEEPING, MXCM55_CM55_STATUS))
    {
        pmStatus |= CY_SYSPM_STATUS_CM55_SLEEP;
    }
    else
    {
        pmStatus |= CY_SYSPM_STATUS_CM55_ACTIVE;
    }
#endif // defined(CY_IP_MXCM55)
    return pmStatus;
}
#if 0
bool Cy_SysPm_Cm33IsActive(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_CM33_ACTIVE) != 0u);
}

bool Cy_SysPm_Cm33IsSleep(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_CM33_SLEEP) != 0u);
}

bool Cy_SysPm_Cm33IsDeepSleep(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_CM33_DEEPSLEEP) != 0u);
}

bool Cy_SysPm_Cm55IsActive(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_CM55_ACTIVE) != 0u);
}

bool Cy_SysPm_Cm55IsSleep(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_CM55_SLEEP) != 0u);
}

bool Cy_SysPm_Cm55IsDeepSleep(void)
{
    return((Cy_SysPm_ReadStatus() & CY_SYSPM_STATUS_CM55_DEEPSLEEP) != 0u);
}
#endif
#if defined (CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)

cy_en_syspm_status_t Cy_SysPm_SetHibernateRamMode(void)
{
    /* Other configurations same as that of Deep Sleep RAM */
    return Cy_SysPm_SetDeepSleepMode(CY_SYSPM_MODE_DEEPSLEEP_RAM);
}

cy_en_syspm_status_t Cy_SysPm_SystemEnterHibernateRam(cy_en_syspm_waitfor_t waitFor)
{
    cy_en_syspm_status_t retVal = CY_SYSPM_INVALID_STATE;
    uint32_t cbDeepSleepRootIdx = (uint32_t) Cy_SysPm_GetDeepSleepMode();

    CY_ASSERT_L3(CY_SYSPM_IS_WAIT_FOR_VALID(waitFor));

    /* Check if the deep sleep mode is set to CY_SYSPM_MODE_DEEPSLEEP_RAM */
    if( cbDeepSleepRootIdx == (uint32_t)CY_SYSPM_MODE_DEEPSLEEP_RAM )
    {
        retVal = Cy_SysPm_CpuEnterDeepSleepOrHibernateRam(true, (uint32_t)CY_SYSPM_HIBERNATE_RAM, waitFor);
    }
    return retVal;
}

#if (CY_IP_MXS22SRSS_VERSION_MINOR == 1)

/* Timeout for voltage transition polling (in iterations) */
#define CY_SYSPM_PWR_TARGET_TIMEOUT     (10000UL)

/* PWR_READ_TARGET bitfield masks */
#define CY_SYSPM_PWR_READ_TARGET_NEW_TARGET_Msk   (0x8000UL)  /* Bit 15 */
#define CY_SYSPM_PWR_READ_TARGET_CORE_INDEX_Msk   (0x3UL)     /* Bits [1:0] */

/* Target voltage index values read from PWR_READ_TARGET */
#define CY_SYSPM_TARGET_VOLTAGE_0_8V    (0x2UL)
#define CY_SYSPM_TARGET_VOLTAGE_0_9V    (0x3UL)

/* HF0 pre-divider values */
#define CY_SYSPM_HF0_PREDIV_192MHZ     (0x80000000UL)
#define CY_SYSPM_HF0_PREDIV_96MHZ      (0x80000100UL)

cy_en_syspm_status_t Cy_SysPm_SystemTransitionLpToHp(void)
{
    uint32_t timeout;

    const PMU_AUX_Type * pmuAuxBase = PMU_AUX;
    OPMAC_MAIN_Type    * opmacBase  = OPMAC_MAIN;

    Cy_SysPm_CLDOSetTargetVoltageIndex(CY_SYSPM_DEVICE_MCU, 2, CY_SYSPM_CLDO_INDEX_LP);

    /* RMAP (Switch to 0.9V) */
    (void)Cy_SysPm_PDResourceMapEnable(CY_PD_PDCM_SYSCPUSS, PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_POWER_MODE_Msk, false);
    (void)Cy_SysPm_PDResourceMapEnable(CY_PD_PDCM_SYSCPUSS, (uint32_t)CY_SYSPM_PD_RESOURCE_POWER_MODE_0, true);

    timeout = CY_SYSPM_PWR_TARGET_TIMEOUT;

    while ((0UL == (pmuAuxBase->PWR_READ_TARGET & CY_SYSPM_PWR_READ_TARGET_NEW_TARGET_Msk)) && (timeout > 0UL))
    {
        timeout--;
    }

    /* Wait for bit 15 to go low - transition complete */
    timeout = CY_SYSPM_PWR_TARGET_TIMEOUT;
    while ((0UL != (pmuAuxBase->PWR_READ_TARGET & CY_SYSPM_PWR_READ_TARGET_NEW_TARGET_Msk)) && (timeout > 0UL))
    {
        timeout--;
    }

    /* Check bits[1:0] == 0x3 - confirms 0.9V */
    timeout = CY_SYSPM_PWR_TARGET_TIMEOUT;
    while ((CY_SYSPM_TARGET_VOLTAGE_0_9V != (pmuAuxBase->PWR_READ_TARGET & CY_SYSPM_PWR_READ_TARGET_CORE_INDEX_Msk)) && (timeout > 0UL))
    {
        timeout--;
    }

    /* HP mode TRIM values - gradual stepping */
    opmacBase->TRIM_INIT[0] = 0x7C2U;
    opmacBase->TRIM_INIT[0] = 0x6C2U;
    opmacBase->TRIM_INIT[0] = 0x2C2U;

    opmacBase->TRIM_INIT[1] = 0x605U;
    opmacBase->TRIM_INIT[1] = 0x607U;
    opmacBase->TRIM_INIT[1] = 0x603U;
    opmacBase->TRIM_INIT[1] = 0x60BU;
    opmacBase->TRIM_INIT[1] = 0x20BU;

    opmacBase->TRIM_INIT[2] = 0x0U;

    /* Change RRAM to HP mode */
    Cy_RRAM_SetVoltageMode(RRAMC0, CY_RRAM_VMODE_HP);

    return CY_SYSPM_SUCCESS;
}

cy_en_syspm_status_t Cy_SysPm_SystemTransitionHpToLp(void)
{
    //Configure Pre Divider (HF0) to 96Mhz
    uint32_t timeout;

    const PMU_AUX_Type * pmuAuxBase = PMU_AUX;
    OPMAC_MAIN_Type    * opmacBase  = OPMAC_MAIN;

    /* Change RRAM to LP mode */
    Cy_RRAM_SetVoltageMode(RRAMC0, CY_RRAM_VMODE_LP);

    /* MF mode TRIM values - gradual stepping */
    opmacBase->TRIM_INIT[0] = 0x2C6U;
    opmacBase->TRIM_INIT[0] = 0x3C6U;
    opmacBase->TRIM_INIT[0] = 0x7C6U;

    opmacBase->TRIM_INIT[1] = 0x20AU;
    opmacBase->TRIM_INIT[1] = 0x208U;
    opmacBase->TRIM_INIT[1] = 0x20CU;
    opmacBase->TRIM_INIT[1] = 0x204U;
    opmacBase->TRIM_INIT[1] = 0x604U;

    opmacBase->TRIM_INIT[2] = 0x0U;

    (void)Cy_SysPm_PDResourceMapEnable(CY_PD_PDCM_SYSCPUSS, (PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_POWER_MODE_Msk), false);
    (void)Cy_SysPm_PDResourceMapEnable(CY_PD_PDCM_SYSCPUSS, (uint32_t)CY_SYSPM_PD_RESOURCE_POWER_MODE_1, true);

    /* Poll PWR_READ_TARGET for 0.8V confirmation */
    /* Wait for bit 15 (PMU_NEW_TARGET) to go high - transition started */
    timeout = CY_SYSPM_PWR_TARGET_TIMEOUT;
    while ((0UL == (pmuAuxBase->PWR_READ_TARGET & CY_SYSPM_PWR_READ_TARGET_NEW_TARGET_Msk)) && (timeout > 0UL))
    {
        timeout--;
    }

    /* Wait for bit 15 to go low - transition complete */
    timeout = CY_SYSPM_PWR_TARGET_TIMEOUT;
    while ((0UL != (pmuAuxBase->PWR_READ_TARGET & CY_SYSPM_PWR_READ_TARGET_NEW_TARGET_Msk)) && (timeout > 0UL))
    {
        timeout--;
    }

    /* Check bits[1:0] == 0x2 - confirms 0.8V */
    timeout = CY_SYSPM_PWR_TARGET_TIMEOUT;
    while ((CY_SYSPM_TARGET_VOLTAGE_0_8V != (pmuAuxBase->PWR_READ_TARGET & CY_SYSPM_PWR_READ_TARGET_CORE_INDEX_Msk)) && (timeout > 0UL))
    {
        timeout--;
    }

    return CY_SYSPM_SUCCESS;

}
#endif // (CY_IP_MXS22SRSS_VERSION_MINOR == 1)
#endif /* defined(CY_IP_MXS22SRSS) && (CY_IP_MXS22SRSS_VERSION == 2) && (CY_IP_MXS22SRSS_VERSION_MINOR >= 1)*/

#endif /* CY_IP_MXS22SRSS */
/* [] END OF FILE */
