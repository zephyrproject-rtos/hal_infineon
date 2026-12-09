/***************************************************************************//**
* \file startup_cat1e.c
* \version 1.0
*
* \brief Common startup file for CAT1E devices. This file provides
* definitions for secure and non-secure vector table.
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

#if defined (CY_IP_M33SYSCPUSS)

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#include "startup_cat1e.h"
#include "cy_syslib.h"
#include "cmsis_compiler.h"
#include "cy_syspm.h"


/*----------------------------------------------------------------------------
  External References
 *----------------------------------------------------------------------------*/
extern unsigned int __INITIAL_SP;
extern unsigned int __STACK_LIMIT;

#if defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
extern uint32_t __STACK_SEAL;
#endif

extern __NO_RETURN void __PROGRAM_START(void);

#if defined(__ARMCC_VERSION)
#if defined(CY_PDL_TZ_ENABLED)
cy_israddress_cat1e __s_vector_table_rw[VECTORTABLE_SIZE] __attribute__( ( section(".bss.noinit.RESET_RAM"))) __attribute__((aligned(VECTORTABLE_ALIGN)));
#else
cy_israddress_cat1e __ns_vector_table_rw[VECTORTABLE_SIZE] __attribute__( ( section(".bss.noinit.RESET_RAM"))) __attribute__((aligned(VECTORTABLE_ALIGN)));
#endif
#elif defined (__GNUC__)
#if defined(CY_PDL_TZ_ENABLED)
cy_israddress_cat1e __s_vector_table_rw[VECTORTABLE_SIZE] __attribute__( ( section(".ram_vectors"))) __attribute__((aligned(VECTORTABLE_ALIGN)));
#else
cy_israddress_cat1e __ns_vector_table_rw[VECTORTABLE_SIZE] __attribute__( ( section(".ram_vectors"))) __attribute__((aligned(VECTORTABLE_ALIGN)));
#endif
#elif defined (__ICCARM__)
#if defined(CY_PDL_TZ_ENABLED)
cy_israddress_cat1e __s_vector_table_rw[VECTORTABLE_SIZE]  __attribute__( ( section(".intvec_ram"))) __attribute__((aligned(VECTORTABLE_ALIGN)));
#else
cy_israddress_cat1e __ns_vector_table_rw[VECTORTABLE_SIZE] __attribute__( ( section(".intvec_ram"))) __attribute__((aligned(VECTORTABLE_ALIGN)));
#endif
#else
    #error "An unsupported toolchain"
#endif  /* (__ARMCC_VERSION) */

/*----------------------------------------------------------------------------
  Internal References
 *----------------------------------------------------------------------------*/
__NO_RETURN void Reset_Handler (void);
void SysLib_FaultHandler(uint32_t const *faultStackAddr);
void Default_Handler(void);
void FpuEnable_S(void);
__WEAK void arom_init(void);

void SysLib_FaultHandler(uint32_t const *faultStackAddr)
{
    Cy_SysLib_FaultHandler(faultStackAddr);
}

/*----------------------------------------------------------------------------
  Default Handler for Exceptions / Interrupts
 *----------------------------------------------------------------------------*/
void Default_Handler(void)
{
    while(1);
}

/*----------------------------------------------------------------------------
  Exception / Interrupt Handler
 *----------------------------------------------------------------------------*/
void NMIException_Handler(void);
void HardFault_Handler(void);
void InterruptHandler(void);
__WEAK void cy_toolchain_init(void);


// Exception Vector Table & Handlers
//----------------------------------------------------------------
void NMIException_Handler(void)
{
    __asm volatile(
        "bkpt #10\n"
        "B .\n"
    );
}

void HardFault_Handler(void)
{
    __asm (
        "MRS R0, CONTROL\n"
        "TST R0, #2\n"
        "ITE EQ\n"
        "MRSEQ R0, MSP\n"
        "MRSNE R0, PSP\n"
        "B SysLib_FaultHandler\n"
    );
}


void InterruptHandler(void)
{
    __asm volatile(
        "bkpt #1\n"
        "B .\n"
    );
}

void MemManage_Handler      (void) __attribute__ ((weak, alias("Default_Handler")));
void BusFault_Handler       (void) __attribute__ ((weak, alias("HardFault_Handler")));
void UsageFault_Handler     (void) __attribute__ ((weak, alias("HardFault_Handler")));
 void SVC_Handler            (void) __attribute__ ((weak, alias("HardFault_Handler")));
void DebugMon_Handler       (void) __attribute__ ((weak, alias("Default_Handler")));
void PendSV_Handler         (void) __attribute__ ((weak, alias("Default_Handler")));
void SysTick_Handler        (void) __attribute__ ((weak, alias("Default_Handler")));

void Interrupt0_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt1_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt2_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt3_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt4_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt5_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt6_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt7_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt8_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));
void Interrupt9_Handler     (void) __attribute__ ((weak, alias("InterruptHandler")));

/*----------------------------------------------------------------------------
  Exception / Interrupt Vector table
 *----------------------------------------------------------------------------*/

const cy_israddress __Vectors[VECTORTABLE_SIZE];

#if defined ( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif

const cy_israddress __Vectors[VECTORTABLE_SIZE] __VECTOR_TABLE_ATTRIBUTE  = {
  (cy_israddress)(&__INITIAL_SP),                          /*     Initial Stack Pointer */
  (cy_israddress)Reset_Handler,                            /*     Reset Handler */
#if defined(IFX_SE_SYSCALL_HANDLER_ADDR)
  (cy_israddress)IFX_SE_SYSCALL_HANDLER_ADDR,              /* -14 NMI Handler (RT Service syscall) */
#else
  (cy_israddress)NMIException_Handler,                     /* -14 NMI Handler */
#endif
  (cy_israddress)HardFault_Handler,                        /* -13 Hard Fault Handler */
  (cy_israddress)MemManage_Handler,                        /* -12 MPU Fault Handler */
  (cy_israddress)BusFault_Handler,                         /* -11 Bus Fault Handler */
  (cy_israddress)UsageFault_Handler,                       /* -10 Usage Fault Handler */
  0,                                                       /*  -9 Secure Fault Handler */
  0,                                                       /*     Reserved */
  0,                                                       /*     Reserved */
  0,                                                       /*     Reserved */
  (cy_israddress)SVC_Handler,                              /*  -5 SVCall Handler */
  0,                                                       /*  -4 Debug Monitor Handler */
  0,                                        /*     Reserved */
  (cy_israddress)PendSV_Handler,                           /*  -2 PendSV Handler */
  (cy_israddress)SysTick_Handler,                          /*  -1 SysTick Handler */

  /* Interrupts */
  (cy_israddress)Interrupt0_Handler,                       /*   0 Interrupt 0 */
  (cy_israddress)Interrupt1_Handler,                       /*   1 Interrupt 1 */
  (cy_israddress)Interrupt2_Handler,                       /*   2 Interrupt 2 */
  (cy_israddress)Interrupt3_Handler,                       /*   3 Interrupt 3 */
  (cy_israddress)Interrupt4_Handler,                       /*   4 Interrupt 4 */
  (cy_israddress)Interrupt5_Handler,                       /*   5 Interrupt 5 */
  (cy_israddress)Interrupt6_Handler,                       /*   6 Interrupt 6 */
  (cy_israddress)Interrupt7_Handler,                       /*   7 Interrupt 7 */
  (cy_israddress)Interrupt8_Handler,                       /*   8 Interrupt 8 */
  (cy_israddress)Interrupt9_Handler,                       /*   9 Interrupt 9 */
                                            /* Interrupts 10 .. 480 are left out */

};

#if defined ( __GNUC__ )
#pragma GCC diagnostic pop
#endif

/* Provide empty __WEAK implementation for the low-level initialization
   routine required by the RTOS-enabled applications.
   clib-support library provides FreeRTOS-specific implementation:
   https://github.com/Infineon/clib-support */
__WEAK void cy_toolchain_init(void)
{
}

/* Provide empty __WEAK implementation for Warmboot Handler */
__WEAK void cy_warmboot_handler(void)
{
}


#if defined(__GNUC__) && !defined(__ARMCC_VERSION)
/* GCC: newlib crt0 _start executes software_init_hook.
   The cy_toolchain_init hook provided by clib-support library must execute
   after static data initialization and before static constructors. */
void software_init_hook();
void software_init_hook()
{
    cy_toolchain_init();
}
#endif /* defined(__GNUC__) && !defined(__ARMCC_VERSION) */

#if (!defined(__SAUREGION_PRESENT)) || (defined(__SAUREGION_PRESENT) && (__SAUREGION_PRESENT==0u)) || (defined(__SAUREGION_PRESENT) && defined(CY_PDL_TZ_ENABLED))
/* SCB->CPACR */
#define SCB_CPACR_CP10_CP11_ENABLE      (0xFUL << 20u)

/*----------------------------------------------------------------------------
  Enables the FPU for Secure mode
 *----------------------------------------------------------------------------*/
void FpuEnable_S(void)
{
#if defined (__FPU_USED) && (__FPU_USED == 1U)
    uint32_t  interruptState;
    interruptState = __get_PRIMASK();
    __disable_irq();
    SCB->CPACR |= SCB_CPACR_CP10_CP11_ENABLE;
    __DSB();
    __ISB();
    __set_PRIMASK(interruptState);
#endif /* (__FPU_USED) && (__FPU_USED == 1U) */
}
#endif

/*----------------------------------------------------------------------------
  Reset Handler called on controller reset
 *----------------------------------------------------------------------------*/
__NO_RETURN void Reset_Handler(void)
{
#if !defined(COMPONENT_NON_SECURE_DEVICE)
    if((CY_SYSPM_WARM_BOOT_MODE == Cy_SysPm_GetBootMode()))
    {
        cy_warmboot_handler();
    }

    /* If last was DS-RAM and a reset is detected, IO needs to be unfreezed */
    if (Cy_SysPm_DeepSleepIoIsFrozen())
    {
        Cy_SysPm_DeepSleepIoUnfreeze();
    }

    /* If last was Hibernate, IO needs to be unfreezed */
    if (Cy_SysPm_IoIsFrozen())
    {
        Cy_SysPm_IoUnfreeze();
    }
#endif /* !defined(COMPONENT_NON_SECURE_DEVICE) */

#if (!defined(__SAUREGION_PRESENT)) || (defined(__SAUREGION_PRESENT) && (__SAUREGION_PRESENT==0u)) || (defined(__SAUREGION_PRESENT) && defined(CY_PDL_TZ_ENABLED))
        /* Enable FPU */
        FpuEnable_S();
#else
        __disable_irq();
#endif

    for (uint32_t count = 0; count < VECTORTABLE_SIZE; count++)
    {
#if defined(CY_PDL_TZ_ENABLED)
        __s_vector_table_rw[count] =__Vectors[count];
#else
        __ns_vector_table_rw[count] =__Vectors[count];
#endif
    }

#if defined(CY_PDL_TZ_ENABLED)
        SCB->VTOR = (uint32_t)__s_vector_table_rw;
#else
        SCB->VTOR = (uint32_t)__ns_vector_table_rw;
#endif

    __DMB();

    __set_MSPLIM((uint32_t)(&__STACK_LIMIT));

    SystemInit();

    __PROGRAM_START();
}
#endif
