/***************************************************************************//**
* PSB3112 device header with secure MMIO offsets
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

#ifndef _PSB3112_S_H_
#define _PSB3112_S_H_

/**
* \addtogroup group_device PSB3112
* \{
*/

/**
* \addtogroup Configuration_of_CMSIS
* \{
*/

/*******************************************************************************
*                         Interrupt Number Definition
*******************************************************************************/

typedef enum {
  /* ARM Cortex-M33 Core Interrupt Numbers */
  Reset_IRQn                        = -15,      /*!< -15 Reset Vector, invoked on Power up and warm reset */
  NonMaskableInt_IRQn               = -14,      /*!< -14 Non maskable Interrupt, cannot be stopped or preempted */
  HardFault_IRQn                    = -13,      /*!< -13 Hard Fault, all classes of Fault */
  MemoryManagement_IRQn             = -12,      /*!< -12 Memory Management, MPU mismatch, including Access Violation and No Match */
  BusFault_IRQn                     = -11,      /*!< -11 Bus Fault, Pre-Fetch-, Memory Access Fault, other address/memory related Fault */
  UsageFault_IRQn                   = -10,      /*!< -10 Usage Fault, i.e. Undef Instruction, Illegal State Transition */
  SecureFault_IRQn                  =  -9,      /*!<  -9 Secure Fault Interrupt */
  SVCall_IRQn                       =  -5,      /*!<  -5 System Service Call via SVC instruction */
  DebugMonitor_IRQn                 =  -4,      /*!<  -4 Debug Monitor */
  PendSV_IRQn                       =  -2,      /*!<  -2 Pendable request for system service */
  SysTick_IRQn                      =  -1,      /*!<  -1 System Tick Timer */
  /* PSB3112 Peripheral Interrupt Numbers */
  iocl_interrupt_gpio_IRQn          =   0,      /*!<   0 [DeepSleep] GPIO All Ports */
  iocl_interrupts_gpio_0_IRQn       =   1,      /*!<   1 [DeepSleep] GPIO Port Interrupt #0 */
  iocl_interrupts_gpio_1_IRQn       =   2,      /*!<   2 [DeepSleep] GPIO Port Interrupt #1 */
  iocl_interrupts_gpio_2_IRQn       =   3,      /*!<   3 [DeepSleep] GPIO Port Interrupt #2 */
  iocl_interrupts_gpio_3_IRQn       =   4,      /*!<   4 [DeepSleep] GPIO Port Interrupt #3 */
  iocl_interrupts_gpio_4_IRQn       =   5,      /*!<   5 [DeepSleep] GPIO Port Interrupt #4 */
  iocl_interrupts_gpio_5_IRQn       =   6,      /*!<   6 [DeepSleep] GPIO Port Interrupt #5 */
  iocl_interrupt_sec_gpio_IRQn      =   7,      /*!<   7 [DeepSleep] GPIO All Ports */
  iocl_interrupts_sec_gpio_0_IRQn   =   8,      /*!<   8 [DeepSleep] GPIO Port Secure Interrupt #0 */
  iocl_interrupts_sec_gpio_1_IRQn   =   9,      /*!<   9 [DeepSleep] GPIO Port Secure Interrupt #1 */
  iocl_interrupts_sec_gpio_2_IRQn   =  10,      /*!<  10 [DeepSleep] GPIO Port Secure Interrupt #2 */
  iocl_interrupts_sec_gpio_3_IRQn   =  11,      /*!<  11 [DeepSleep] GPIO Port Secure Interrupt #3 */
  iocl_interrupts_sec_gpio_4_IRQn   =  12,      /*!<  12 [DeepSleep] GPIO Port Secure Interrupt #4 */
  iocl_interrupts_sec_gpio_5_IRQn   =  13,      /*!<  13 [DeepSleep] GPIO Port Secure Interrupt #5 */
  m33syscpuss_interrupts_ipc_dpslp_0_IRQn =  14, /*!<  14 [DeepSleep] cpuss Inter Process Communication Interrupt #0 */
  m33syscpuss_interrupts_ipc_dpslp_1_IRQn =  15, /*!<  15 [DeepSleep] cpuss Inter Process Communication Interrupt #1 */
  srss_interrupt_wdt_0_IRQn         =  16,      /*!<  16 [DeepSleep] Interrupt for WDT */
  srss_interrupt_wdt_1_IRQn         =  17,      /*!<  17 [DeepSleep] Interrupt for WDT */
  srss_interrupt_rtc_IRQn           =  18,      /*!<  18 [DeepSleep] Interrupt from RTC */
  btss_interrupt_btss_IRQn          =  19,      /*!<  19 [DeepSleep]  */
  btss_interrupt_btss_exception_IRQn =  20,     /*!<  20 [DeepSleep]  */
  iocl_interrupt_vdd_IRQn           =  21,      /*!<  21 [DeepSleep]  */
  srss_interrupt_dts_IRQn           =  22,      /*!<  22 [DeepSleep]  */
  srss_interrupt_wco_IRQn           =  23,      /*!<  23 [DeepSleep]  */
  m33syscpuss_interrupts_fault_0_IRQn =  24,    /*!<  24 [DeepSleep]  */
  m33syscpuss_interrupts_fault_1_IRQn =  25,    /*!<  25 [DeepSleep]  */
  m33syscpuss_interrupts_fault_2_IRQn =  26,    /*!<  26 [DeepSleep]  */
  srss_interrupt_IRQn               =  27,      /*!<  27 [Active] Other combined Interrupts for srss (LVD, CLKCAL) */
  srss_interrupt_ppu_0_IRQn         =  28,      /*!<  28 [Active] PPU Interrupt */
  srss_interrupt_ppu_1_IRQn         =  29,      /*!<  29 [Active] PPU Interrupt */
  m33syscpuss_interrupt_ppu_cpuss_IRQn =  30,   /*!<  30 [Active] cpuss[0] PPU Interrupt */
  m33syscpuss_interrupts_cm33_0_cti_0_IRQn =  31, /*!<  31 [Active]  */
  m33syscpuss_interrupts_cm33_0_cti_1_IRQn =  32, /*!<  32 [Active]  */
  m33syscpuss_interrupt_cm33_0_fp_IRQn =  33,   /*!<  33 [Active] CM33 0 Floating Point Interrupt */
  m33syscpuss_interrupts_dw0_0_IRQn =  34,      /*!<  34 [Active] cpuss[0] DataWire #0, Channel #0 */
  m33syscpuss_interrupts_dw0_1_IRQn =  35,      /*!<  35 [Active] cpuss[0] DataWire #0, Channel #1 */
  m33syscpuss_interrupts_dw0_2_IRQn =  36,      /*!<  36 [Active] cpuss[0] DataWire #0, Channel #2 */
  m33syscpuss_interrupts_dw0_3_IRQn =  37,      /*!<  37 [Active] cpuss[0] DataWire #0, Channel #3 */
  m33syscpuss_interrupts_dw0_4_IRQn =  38,      /*!<  38 [Active] cpuss[0] DataWire #0, Channel #4 */
  m33syscpuss_interrupts_dw0_5_IRQn =  39,      /*!<  39 [Active] cpuss[0] DataWire #0, Channel #5 */
  m33syscpuss_interrupts_dw0_6_IRQn =  40,      /*!<  40 [Active] cpuss[0] DataWire #0, Channel #6 */
  m33syscpuss_interrupts_dw0_7_IRQn =  41,      /*!<  41 [Active] cpuss[0] DataWire #0, Channel #7 */
  m33syscpuss_interrupts_dw0_8_IRQn =  42,      /*!<  42 [Active] cpuss[0] DataWire #0, Channel #8 */
  m33syscpuss_interrupts_dw0_9_IRQn =  43,      /*!<  43 [Active] cpuss[0] DataWire #0, Channel #9 */
  m33syscpuss_interrupts_dw0_10_IRQn =  44,     /*!<  44 [Active] cpuss[0] DataWire #0, Channel #10 */
  m33syscpuss_interrupts_dw0_11_IRQn =  45,     /*!<  45 [Active] cpuss[0] DataWire #0, Channel #11 */
  m33syscpuss_interrupts_dw0_12_IRQn =  46,     /*!<  46 [Active] cpuss[0] DataWire #0, Channel #12 */
  m33syscpuss_interrupts_dw0_13_IRQn =  47,     /*!<  47 [Active] cpuss[0] DataWire #0, Channel #13 */
  m33syscpuss_interrupts_dw0_14_IRQn =  48,     /*!<  48 [Active] cpuss[0] DataWire #0, Channel #14 */
  m33syscpuss_interrupts_dw0_15_IRQn =  49,     /*!<  49 [Active] cpuss[0] DataWire #0, Channel #15 */
  canfd_0_interrupts0_0_IRQn        =  50,      /*!<  50 [Active] CAN #0, Interrupt0, Channel#0 */
  canfd_0_interrupts1_0_IRQn        =  51,      /*!<  51 [Active] CAN #0, Interrupt1, Channel#0 */
  canfd_0_interrupts0_1_IRQn        =  52,      /*!<  52 [Active] CAN #0, Interrupt0, Channel#1 */
  canfd_0_interrupts1_1_IRQn        =  53,      /*!<  53 [Active] CAN #0, Interrupt1, Channel#1 */
  canfd_0_interrupt0_IRQn           =  54,      /*!<  54 [Active] Bitwise OR of interrupts0 */
  canfd_0_interrupt1_IRQn           =  55,      /*!<  55 [Active] Bitwise OR of interrupts1 */
  m33syscpuss_interrupt_msc_IRQn    =  56,      /*!<  56 [Active]  */
  crypto_interrupt_IRQn             =  57,      /*!<  57 [Active] Crypto Interrupt */
  tcpwm_0_interrupts_0_IRQn         =  58,      /*!<  58 [Active] TCPWM #0, Counter #0 */
  tcpwm_0_interrupts_1_IRQn         =  59,      /*!<  59 [Active] TCPWM #0, Counter #1 */
  tcpwm_0_interrupts_256_IRQn       =  60,      /*!<  60 [Active] TCPWM #0, Counter #256 */
  tcpwm_0_interrupts_257_IRQn       =  61,      /*!<  61 [Active] TCPWM #0, Counter #257 */
  tcpwm_0_interrupts_258_IRQn       =  62,      /*!<  62 [Active] TCPWM #0, Counter #258 */
  tcpwm_0_interrupts_259_IRQn       =  63,      /*!<  63 [Active] TCPWM #0, Counter #259 */
  tcpwm_0_interrupts_260_IRQn       =  64,      /*!<  64 [Active] TCPWM #0, Counter #260 */
  tcpwm_0_interrupts_261_IRQn       =  65,      /*!<  65 [Active] TCPWM #0, Counter #261 */
  tcpwm_0_interrupts_262_IRQn       =  66,      /*!<  66 [Active] TCPWM #0, Counter #262 */
  scb_0_interrupt_IRQn              =  67,      /*!<  67 [Active] Serial Communication Block #0 */
  scb_1_interrupt_IRQn              =  68,      /*!<  68 [Active] Serial Communication Block #1 */
  scb_2_interrupt_IRQn              =  69,      /*!<  69 [Active] Serial Communication Block #2 */
  scb_3_interrupt_IRQn              =  70,      /*!<  70 [Active] Serial Communication Block #3 */
  scb_4_interrupt_IRQn              =  71,      /*!<  71 [Active] Serial Communication Block #4 */
  smif_interrupt_normal_IRQn        =  72,      /*!<  72 [Active] Serial Memory Interface interrupt */
  smif_interrupt_mpc_IRQn           =  73,      /*!<  73 [Active] Serial Memory Interface interrupt */
  asar_interrupt_asar_range_IRQn    =  74,      /*!<  74 [Active]  */
  asar_interrupt_asar_result_IRQn   =  75,      /*!<  75 [Active]  */
  asar_interrupt_asar_error_IRQn    =  76,      /*!<  76 [Active]  */
  asar_interrupt_asar_fifo_IRQn     =  77,      /*!<  77 [Active]  */
  asar_interrupt_asar_ranges_0_IRQn =  78,      /*!<  78 [Active]  */
  asar_interrupt_asar_ranges_1_IRQn =  79,      /*!<  79 [Active]  */
  asar_interrupt_asar_ranges_2_IRQn =  80,      /*!<  80 [Active]  */
  asar_interrupt_asar_ranges_3_IRQn =  81,      /*!<  81 [Active]  */
  asar_interrupt_asar_prim_eos_IRQn =  82,      /*!<  82 [Active]  */
  asar_interrupt_asar_sec_eos_IRQn  =  83,      /*!<  83 [Active]  */
  asar_interrupt_asar_prim_result_ovf_IRQn =  84, /*!<  84 [Active]  */
  asar_interrupt_asar_prim_tr_col_IRQn =  85,   /*!<  85 [Active]  */
  asar_interrupt_asar_sec_result_ovf_IRQn =  86, /*!<  86 [Active]  */
  asar_interrupt_asar_sec_tr_col_IRQn =  87,    /*!<  87 [Active]  */
  asar_interrupt_asar_fifo_level_0_IRQn =  88,  /*!<  88 [Active]  */
  asar_interrupt_asar_fifo_level_1_IRQn =  89,  /*!<  89 [Active]  */
  asar_interrupt_asar_fifo_level_2_IRQn =  90,  /*!<  90 [Active]  */
  asar_interrupt_asar_fifo_level_3_IRQn =  91,  /*!<  91 [Active]  */
  asar_interrupt_asar_fifo_ovf_0_IRQn =  92,    /*!<  92 [Active]  */
  asar_interrupt_asar_fifo_ovf_1_IRQn =  93,    /*!<  93 [Active]  */
  asar_interrupt_asar_fifo_ovf_2_IRQn =  94,    /*!<  94 [Active]  */
  asar_interrupt_asar_fifo_ovf_3_IRQn =  95,    /*!<  95 [Active]  */
  asar_interrupt_asar_fifo_unf_0_IRQn =  96,    /*!<  96 [Active]  */
  asar_interrupt_asar_fifo_unf_1_IRQn =  97,    /*!<  97 [Active]  */
  asar_interrupt_asar_fifo_unf_2_IRQn =  98,    /*!<  98 [Active]  */
  asar_interrupt_asar_fifo_unf_3_IRQn =  99,    /*!<  99 [Active]  */
  tdm_0_interrupts_tx_IRQn          = 100,      /*!< 100 [Active]  */
  tdm_0_interrupts_rx_IRQn          = 101,      /*!< 101 [Active]  */
  mxtrng_rng_interrupt_level_IRQn   = 102,      /*!< 102 [Active]  */
  pdm_0_interrupts_0_IRQn           = 103,      /*!< 103 [Active]  */
  pdm_0_interrupts_1_IRQn           = 104,      /*!< 104 [Active]  */
  mxaes_mxaes_level_int_IRQn        = 105,      /*!< 105 [Active]  */
  mxace64_ace_interrupt_level_IRQn  = 106,      /*!< 106 [Active]  */
  svgs_interrupt_IRQn               = 107,      /*!< 107 [Active]  */
  srss_interrupt_ppu_2_IRQn         = 108,      /*!< 108 [Active] PPU Interrupt */
  unconnected_IRQn                  = 1023      /*!< 1023 Unconnected */
} IRQn_Type;


/*******************************************************************************
*                    Processor and Core Peripheral Section
*******************************************************************************/

/* Configuration of the ARM Cortex-M33 Processor and Core Peripherals */
#define __CM33_REV                      0x0001U /*!< CM33 Core Revision */
#define __NVIC_PRIO_BITS                3       /*!< Number of Bits used for Priority Levels */
#define __Vendor_SysTickConfig          0       /*!< Set to 1 if different SysTick Config is used */
#define __VTOR_PRESENT                  1       /*!< Set to 1 if CPU supports Vector Table Offset Register */
#define __MPU_PRESENT                   1       /*!< MPU present or not */
#define __FPU_PRESENT                   1       /*!< FPU present or not */
#define __CM0P_PRESENT                  0       /*!< CM0P present or not */
#define __DTCM_PRESENT                  0       /*!< Data Tightly Coupled Memory is present or not */
#define __ICACHE_PRESENT                0       /*!< Instruction Cache present or not */
#define __DCACHE_PRESENT                0       /*!< Data Cache present or not */
#define __DSP_PRESENT                   1       /*!< DSP extension present or not */
#define __SAUREGION_PRESENT             1       /*!< SAU regions present or not */

/** \} Configuration_of_CMSIS */

#include "core_cm33.h"                          /*!< ARM Cortex-M33 processor and core peripherals */


/* Memory Blocks */
#define CY_ROM_BASE                     0x10800000UL
#define CY_ROM_CBUS_BASE                0x10800000UL
#define CY_ROM_SIZE                     0x00010000UL
#define CY_ROM_NS_SBUS_BASE             0x00800000UL
#define CY_ROM_NS_CBUS_BASE             0x00800000UL
#define CY_ROM_S_SBUS_BASE              0x10800000UL
#define CY_ROM_S_CBUS_BASE              0x10800000UL
#define CY_RRAM_BASE                    0x32000000UL
#define CY_RRAM_CBUS_BASE               0x12000000UL
#define CY_RRAM_SIZE                    0x00100000UL
#define CY_RRAM_NS_SBUS_BASE            0x22000000UL
#define CY_RRAM_NS_CBUS_BASE            0x02000000UL
#define CY_RRAM_S_SBUS_BASE             0x32000000UL
#define CY_RRAM_S_CBUS_BASE             0x12000000UL
#define CY_CAN0MRAM_BASE                0x5C850000UL
#define CY_CAN0MRAM_CBUS_BASE           0x5C850000UL
#define CY_CAN0MRAM_SIZE                0x00010000UL
#define CY_CAN0MRAM_NS_SBUS_BASE        0x4C850000UL
#define CY_CAN0MRAM_NS_CBUS_BASE        0x4C850000UL
#define CY_CAN0MRAM_S_SBUS_BASE         0x5C850000UL
#define CY_CAN0MRAM_S_CBUS_BASE         0x5C850000UL
#define CY_MXS22BTSS_ROM_2_0_BASE       0x5D000000UL
#define CY_MXS22BTSS_ROM_2_0_CBUS_BASE  0x7D000000UL
#define CY_MXS22BTSS_ROM_2_0_SIZE       0x00080000UL
#define CY_MXS22BTSS_ROM_2_0_NS_SBUS_BASE 0x4D000000UL
#define CY_MXS22BTSS_ROM_2_0_NS_CBUS_BASE 0x6D000000UL
#define CY_MXS22BTSS_ROM_2_0_S_SBUS_BASE 0x5D000000UL
#define CY_MXS22BTSS_ROM_2_0_S_CBUS_BASE 0x7D000000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_BASE 0x5D600000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_CBUS_BASE 0x7D600000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_SIZE 0x00040000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_NS_SBUS_BASE 0x4D600000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_NS_CBUS_BASE 0x6D600000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_S_SBUS_BASE 0x5D600000UL
#define CY_MXS22BTSS_PATCH_RAM_2_0_S_CBUS_BASE 0x7D600000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_BASE   0x5D700000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_CBUS_BASE 0x7D700000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_SIZE   0x00010000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_NS_SBUS_BASE 0x4D700000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_NS_CBUS_BASE 0x6D700000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_S_SBUS_BASE 0x5D700000UL
#define CY_MXS22BTSS_SYS_RAM_2_0_S_CBUS_BASE 0x7D700000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_BASE   0x5D710000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_CBUS_BASE 0x7D710000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_SIZE   0x00010000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_NS_SBUS_BASE 0x4D710000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_NS_CBUS_BASE 0x6D710000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_S_SBUS_BASE 0x5D710000UL
#define CY_MXS22BTSS_SYS_RAM_2_1_S_CBUS_BASE 0x7D710000UL
#define CY_MXS22BTSS_2_0_BASE           0x5D900000UL
#define CY_MXS22BTSS_2_0_CBUS_BASE      0x7D900000UL
#define CY_MXS22BTSS_2_0_SIZE           0x000A0000UL
#define CY_MXS22BTSS_2_0_NS_SBUS_BASE   0x4D900000UL
#define CY_MXS22BTSS_2_0_NS_CBUS_BASE   0x6D900000UL
#define CY_MXS22BTSS_2_0_S_SBUS_BASE    0x5D900000UL
#define CY_MXS22BTSS_2_0_S_CBUS_BASE    0x7D900000UL
#define CY_MXS22BTSS_RW_BASE            0x5DA00000UL
#define CY_MXS22BTSS_RW_CBUS_BASE       0x7DA00000UL
#define CY_MXS22BTSS_RW_SIZE            0x00000200UL
#define CY_MXS22BTSS_RW_NS_SBUS_BASE    0x4DA00000UL
#define CY_MXS22BTSS_RW_NS_CBUS_BASE    0x6DA00000UL
#define CY_MXS22BTSS_RW_S_SBUS_BASE     0x5DA00000UL
#define CY_MXS22BTSS_RW_S_CBUS_BASE     0x7DA00000UL
#define CY_MXS22BTSS_R_BASE             0x5DA00200UL
#define CY_MXS22BTSS_R_CBUS_BASE        0x7DA00200UL
#define CY_MXS22BTSS_R_SIZE             0x00000200UL
#define CY_MXS22BTSS_R_NS_SBUS_BASE     0x4DA00200UL
#define CY_MXS22BTSS_R_NS_CBUS_BASE     0x6DA00200UL
#define CY_MXS22BTSS_R_S_SBUS_BASE      0x5DA00200UL
#define CY_MXS22BTSS_R_S_CBUS_BASE      0x7DA00200UL
#define CY_MXS22BTSS_SEC_BASE           0x5DA00400UL
#define CY_MXS22BTSS_SEC_CBUS_BASE      0x7DA00400UL
#define CY_MXS22BTSS_SEC_SIZE           0x00000200UL
#define CY_MXS22BTSS_SEC_NS_SBUS_BASE   0x4DA00400UL
#define CY_MXS22BTSS_SEC_NS_CBUS_BASE   0x6DA00400UL
#define CY_MXS22BTSS_SEC_S_SBUS_BASE    0x5DA00400UL
#define CY_MXS22BTSS_SEC_S_CBUS_BASE    0x7DA00400UL
#define CY_XIP_BASE                     0x70000000UL
#define CY_XIP_CBUS_BASE                0x18000000UL
#define CY_XIP_SIZE                     0x04000000UL
#define CY_XIP_NS_SBUS_BASE             0x60000000UL
#define CY_XIP_NS_CBUS_BASE             0x08000000UL
#define CY_XIP_S_SBUS_BASE              0x70000000UL
#define CY_XIP_S_CBUS_BASE              0x18000000UL
#define CY_BTSS_BASE                    0x74000000UL
#define CY_BTSS_CBUS_BASE               0x1C000000UL
#define CY_BTSS_SIZE                    0x00200000UL
#define CY_BTSS_NS_SBUS_BASE            0x64000000UL
#define CY_BTSS_NS_CBUS_BASE            0x0C000000UL
#define CY_BTSS_S_SBUS_BASE             0x74000000UL
#define CY_BTSS_S_CBUS_BASE             0x1C000000UL
#define CY_SRAM_BASE                    0x34000000UL
#define CY_SRAM_CBUS_BASE               0x14000000UL
#define CY_SRAM_SIZE                    0x00040000UL
#define CY_SRAM_NS_SBUS_BASE            0x24000000UL
#define CY_SRAM_NS_CBUS_BASE            0x04000000UL
#define CY_SRAM_S_SBUS_BASE             0x34000000UL
#define CY_SRAM_S_CBUS_BASE             0x14000000UL


/* IP List */
#define CY_IP_MXS22ASAR                 1u
#define CY_IP_MXS22ASAR_INSTANCES       1u
#define CY_IP_MXS22ASAR_VERSION         2u
#define CY_IP_MXS22ASAR_VERSION_MINOR   0u
#define CY_IP_MXS22BTSS                 1u
#define CY_IP_MXS22BTSS_INSTANCES       1u
#define CY_IP_MXS22BTSS_VERSION         2u
#define CY_IP_MXS22BTSS_VERSION_MINOR   0u
#define CY_IP_MXTTCANFD                 1u
#define CY_IP_MXTTCANFD_INSTANCES       1u
#define CY_IP_MXTTCANFD_VERSION         4u
#define CY_IP_MXTTCANFD_VERSION_MINOR   0u
#define CY_IP_MXCRYPTO                  1u
#define CY_IP_MXCRYPTO_INSTANCES        1u
#define CY_IP_MXCRYPTO_VERSION          2u
#define CY_IP_MXCRYPTO_VERSION_MINOR    1u
#define CY_IP_MXDEBUG600                1u
#define CY_IP_MXDEBUG600_INSTANCES      1u
#define CY_IP_MXDEBUG600_VERSION        1u
#define CY_IP_MXDEBUG600_VERSION_MINOR  3u
#define CY_IP_MXDFT                     1u
#define CY_IP_MXDFT_INSTANCES           1u
#define CY_IP_MXDFT_VERSION             3u
#define CY_IP_MXDFT_VERSION_MINOR       1u
#define CY_IP_IOCL                      1u
#define CY_IP_IOCL_INSTANCES            1u
#define CY_IP_IOCL_VERSION              1u
#define CY_IP_IOCL_VERSION_MINOR        0u
#define CY_IP_M33SYSCPUSS               1u
#define CY_IP_M33SYSCPUSS_INSTANCES     1u
#define CY_IP_M33SYSCPUSS_VERSION       4u
#define CY_IP_M33SYSCPUSS_VERSION_MINOR 1u
#define CY_IP_MXACE64                   1u
#define CY_IP_MXACE64_INSTANCES         1u
#define CY_IP_MXACE64_VERSION           2u
#define CY_IP_MXACE64_VERSION_MINOR     0u
#define CY_IP_MXAES                     1u
#define CY_IP_MXAES_INSTANCES           1u
#define CY_IP_MXAES_VERSION             2u
#define CY_IP_MXAES_VERSION_MINOR       2u
#define CY_IP_MXCM33                    1u
#define CY_IP_MXCM33_INSTANCES          1u
#define CY_IP_MXCM33_VERSION            2u
#define CY_IP_MXCM33_VERSION_MINOR      1u
#define CY_IP_MXDW                      1u
#define CY_IP_MXDW_INSTANCES            1u
#define CY_IP_MXDW_VERSION              1u
#define CY_IP_MXDW_VERSION_MINOR        0u
#define CY_IP_MXFAULT                   1u
#define CY_IP_MXFAULT_INSTANCES         1u
#define CY_IP_MXFAULT_VERSION           1u
#define CY_IP_MXFAULT_VERSION_MINOR     0u
#define CY_IP_MXIPC                     1u
#define CY_IP_MXIPC_INSTANCES           1u
#define CY_IP_MXIPC_VERSION             1u
#define CY_IP_MXIPC_VERSION_MINOR       0u
#define CY_IP_MXPROMC                   1u
#define CY_IP_MXPROMC_INSTANCES         1u
#define CY_IP_MXPROMC_VERSION           2u
#define CY_IP_MXPROMC_VERSION_MINOR     1u
#define CY_IP_MXSRAMC                   1u
#define CY_IP_MXSRAMC_INSTANCES         1u
#define CY_IP_MXSRAMC_VERSION           3u
#define CY_IP_MXSRAMC_VERSION_MINOR     0u
#define CY_IP_MXTRNG                    1u
#define CY_IP_MXTRNG_INSTANCES          1u
#define CY_IP_MXTRNG_VERSION            1u
#define CY_IP_MXTRNG_VERSION_MINOR      0u
#define CY_IP_MXPDM                     1u
#define CY_IP_MXPDM_INSTANCES           1u
#define CY_IP_MXPDM_VERSION             1u
#define CY_IP_MXPDM_VERSION_MINOR       1u
#define CY_IP_MXSPERI                   1u
#define CY_IP_MXSPERI_INSTANCES         1u
#define CY_IP_MXSPERI_VERSION           2u
#define CY_IP_MXSPERI_VERSION_MINOR     2u
#define CY_IP_MXSPERI_TR                1u
#define CY_IP_MXSPERI_TR_INSTANCES      1u
#define CY_IP_MXSPERI_TR_VERSION        2u
#define CY_IP_MXSPERI_TR_VERSION_MINOR  2u
#define CY_IP_MXS22RRAMC                1u
#define CY_IP_MXS22RRAMC_INSTANCES      1u
#define CY_IP_MXS22RRAMC_VERSION        2u
#define CY_IP_MXS22RRAMC_VERSION_MINOR  1u
#define CY_IP_MXS22SCB                  1u
#define CY_IP_MXS22SCB_INSTANCES        5u
#define CY_IP_MXS22SCB_VERSION          1u
#define CY_IP_MXS22SCB_VERSION_MINOR    0u
#define CY_IP_MXSMIF                    1u
#define CY_IP_MXSMIF_INSTANCES          1u
#define CY_IP_MXSMIF_VERSION            3u
#define CY_IP_MXSMIF_VERSION_MINOR      1u
#define CY_IP_MXS22SRSS                 1u
#define CY_IP_MXS22SRSS_INSTANCES       1u
#define CY_IP_MXS22SRSS_VERSION         2u
#define CY_IP_MXS22SRSS_VERSION_MINOR   1u
#define CY_IP_MXS22SVGS                 1u
#define CY_IP_MXS22SVGS_INSTANCES       1u
#define CY_IP_MXS22SVGS_VERSION         1u
#define CY_IP_MXS22SVGS_VERSION_MINOR   0u
#define CY_IP_MXTCPWM                   1u
#define CY_IP_MXTCPWM_INSTANCES         1u
#define CY_IP_MXTCPWM_VERSION           2u
#define CY_IP_MXTCPWM_VERSION_MINOR     0u
#define CY_IP_MXTDM                     1u
#define CY_IP_MXTDM_INSTANCES           1u
#define CY_IP_MXTDM_VERSION             3u
#define CY_IP_MXTDM_VERSION_MINOR       0u

#define CY_DEVICE_PSB3
#define CY_DEVICE_SERIES_PSB3XXX
#define CY_DEVICE_IFX_SECURITY_EPC3
#define CY_PDL_TZ_ENABLED
#define CY_SILICON_ID                   0xEFC4111FUL
#define CY_HF_CLK_MAX_FREQ              192000000UL


#include "system_cat1e.h"

#include "psb3_config.h"
#include "gpio_psb3_drqfn_68.h"

/*******************************************************************************
*                                     PERI
*******************************************************************************/

#define PERI0_BASE                              0x5C000000UL
#define PERI0                                   ((PERI_Type*) PERI0_BASE)                                         /* 0x5C000000 */
#define PERI0_GR0                               ((PERI_GR_Type*) &PERI0->GR[0])                                   /* 0x5C004000 */
#define PERI0_GR1                               ((PERI_GR_Type*) &PERI0->GR[1])                                   /* 0x5C004200 */
#define PERI0_GR2                               ((PERI_GR_Type*) &PERI0->GR[2])                                   /* 0x5C004400 */
#define PERI0_GR3                               ((PERI_GR_Type*) &PERI0->GR[3])                                   /* 0x5C004600 */
#define PERI0_GR4                               ((PERI_GR_Type*) &PERI0->GR[4])                                   /* 0x5C004800 */
#define PERI0_TR_GR0                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[0])                             /* 0x5C008000 */
#define PERI0_TR_GR1                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[1])                             /* 0x5C008400 */
#define PERI0_TR_GR2                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[2])                             /* 0x5C008800 */
#define PERI0_TR_GR3                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[3])                             /* 0x5C008C00 */
#define PERI0_TR_GR4                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[4])                             /* 0x5C009000 */
#define PERI0_TR_GR5                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[5])                             /* 0x5C009400 */
#define PERI0_TR_GR6                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[6])                             /* 0x5C009800 */
#define PERI0_TR_GR7                            ((PERI_TR_GR_Type*) &PERI0->TR_GR[7])                             /* 0x5C009C00 */
#define PERI0_TR_1TO1_GR0                       ((PERI_TR_1TO1_GR_Type*) &PERI0->TR_1TO1_GR[0])                   /* 0x5C00C000 */

/*******************************************************************************
*                                     PPC
*******************************************************************************/

#define PPC0_BASE                               0x5C020000UL
#define PPC0                                    ((PPC_Type*) PPC0_BASE)                                           /* 0x5C020000 */
#define PPC0_R_ADDR0                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[0])                             /* 0x5C025000 */
#define PPC0_R_ADDR1                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[1])                             /* 0x5C025004 */
#define PPC0_R_ADDR2                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[2])                             /* 0x5C025008 */
#define PPC0_R_ADDR3                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[3])                             /* 0x5C02500C */
#define PPC0_R_ADDR4                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[4])                             /* 0x5C025010 */
#define PPC0_R_ADDR5                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[5])                             /* 0x5C025014 */
#define PPC0_R_ADDR6                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[6])                             /* 0x5C025018 */
#define PPC0_R_ADDR7                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[7])                             /* 0x5C02501C */
#define PPC0_R_ADDR8                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[8])                             /* 0x5C025020 */
#define PPC0_R_ADDR9                            ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[9])                             /* 0x5C025024 */
#define PPC0_R_ADDR10                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[10])                            /* 0x5C025028 */
#define PPC0_R_ADDR11                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[11])                            /* 0x5C02502C */
#define PPC0_R_ADDR12                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[12])                            /* 0x5C025030 */
#define PPC0_R_ADDR13                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[13])                            /* 0x5C025034 */
#define PPC0_R_ADDR14                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[14])                            /* 0x5C025038 */
#define PPC0_R_ADDR15                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[15])                            /* 0x5C02503C */
#define PPC0_R_ADDR16                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[16])                            /* 0x5C025040 */
#define PPC0_R_ADDR17                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[17])                            /* 0x5C025044 */
#define PPC0_R_ADDR18                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[18])                            /* 0x5C025048 */
#define PPC0_R_ADDR19                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[19])                            /* 0x5C02504C */
#define PPC0_R_ADDR20                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[20])                            /* 0x5C025050 */
#define PPC0_R_ADDR21                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[21])                            /* 0x5C025054 */
#define PPC0_R_ADDR22                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[22])                            /* 0x5C025058 */
#define PPC0_R_ADDR23                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[23])                            /* 0x5C02505C */
#define PPC0_R_ADDR24                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[24])                            /* 0x5C025060 */
#define PPC0_R_ADDR25                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[25])                            /* 0x5C025064 */
#define PPC0_R_ADDR26                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[26])                            /* 0x5C025068 */
#define PPC0_R_ADDR27                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[27])                            /* 0x5C02506C */
#define PPC0_R_ADDR28                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[28])                            /* 0x5C025070 */
#define PPC0_R_ADDR29                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[29])                            /* 0x5C025074 */
#define PPC0_R_ADDR30                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[30])                            /* 0x5C025078 */
#define PPC0_R_ADDR31                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[31])                            /* 0x5C02507C */
#define PPC0_R_ADDR32                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[32])                            /* 0x5C025080 */
#define PPC0_R_ADDR33                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[33])                            /* 0x5C025084 */
#define PPC0_R_ADDR34                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[34])                            /* 0x5C025088 */
#define PPC0_R_ADDR35                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[35])                            /* 0x5C02508C */
#define PPC0_R_ADDR36                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[36])                            /* 0x5C025090 */
#define PPC0_R_ADDR37                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[37])                            /* 0x5C025094 */
#define PPC0_R_ADDR38                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[38])                            /* 0x5C025098 */
#define PPC0_R_ADDR39                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[39])                            /* 0x5C02509C */
#define PPC0_R_ADDR40                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[40])                            /* 0x5C0250A0 */
#define PPC0_R_ADDR41                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[41])                            /* 0x5C0250A4 */
#define PPC0_R_ADDR42                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[42])                            /* 0x5C0250A8 */
#define PPC0_R_ADDR43                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[43])                            /* 0x5C0250AC */
#define PPC0_R_ADDR44                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[44])                            /* 0x5C0250B0 */
#define PPC0_R_ADDR45                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[45])                            /* 0x5C0250B4 */
#define PPC0_R_ADDR46                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[46])                            /* 0x5C0250B8 */
#define PPC0_R_ADDR47                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[47])                            /* 0x5C0250BC */
#define PPC0_R_ADDR48                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[48])                            /* 0x5C0250C0 */
#define PPC0_R_ADDR49                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[49])                            /* 0x5C0250C4 */
#define PPC0_R_ADDR50                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[50])                            /* 0x5C0250C8 */
#define PPC0_R_ADDR51                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[51])                            /* 0x5C0250CC */
#define PPC0_R_ADDR52                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[52])                            /* 0x5C0250D0 */
#define PPC0_R_ADDR53                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[53])                            /* 0x5C0250D4 */
#define PPC0_R_ADDR54                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[54])                            /* 0x5C0250D8 */
#define PPC0_R_ADDR55                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[55])                            /* 0x5C0250DC */
#define PPC0_R_ADDR56                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[56])                            /* 0x5C0250E0 */
#define PPC0_R_ADDR57                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[57])                            /* 0x5C0250E4 */
#define PPC0_R_ADDR58                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[58])                            /* 0x5C0250E8 */
#define PPC0_R_ADDR59                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[59])                            /* 0x5C0250EC */
#define PPC0_R_ADDR60                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[60])                            /* 0x5C0250F0 */
#define PPC0_R_ADDR61                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[61])                            /* 0x5C0250F4 */
#define PPC0_R_ADDR62                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[62])                            /* 0x5C0250F8 */
#define PPC0_R_ADDR63                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[63])                            /* 0x5C0250FC */
#define PPC0_R_ADDR64                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[64])                            /* 0x5C025100 */
#define PPC0_R_ADDR65                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[65])                            /* 0x5C025104 */
#define PPC0_R_ADDR66                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[66])                            /* 0x5C025108 */
#define PPC0_R_ADDR67                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[67])                            /* 0x5C02510C */
#define PPC0_R_ADDR68                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[68])                            /* 0x5C025110 */
#define PPC0_R_ADDR69                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[69])                            /* 0x5C025114 */
#define PPC0_R_ADDR70                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[70])                            /* 0x5C025118 */
#define PPC0_R_ADDR71                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[71])                            /* 0x5C02511C */
#define PPC0_R_ADDR72                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[72])                            /* 0x5C025120 */
#define PPC0_R_ADDR73                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[73])                            /* 0x5C025124 */
#define PPC0_R_ADDR74                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[74])                            /* 0x5C025128 */
#define PPC0_R_ADDR75                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[75])                            /* 0x5C02512C */
#define PPC0_R_ADDR76                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[76])                            /* 0x5C025130 */
#define PPC0_R_ADDR77                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[77])                            /* 0x5C025134 */
#define PPC0_R_ADDR78                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[78])                            /* 0x5C025138 */
#define PPC0_R_ADDR79                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[79])                            /* 0x5C02513C */
#define PPC0_R_ADDR80                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[80])                            /* 0x5C025140 */
#define PPC0_R_ADDR81                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[81])                            /* 0x5C025144 */
#define PPC0_R_ADDR82                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[82])                            /* 0x5C025148 */
#define PPC0_R_ADDR83                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[83])                            /* 0x5C02514C */
#define PPC0_R_ADDR84                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[84])                            /* 0x5C025150 */
#define PPC0_R_ADDR85                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[85])                            /* 0x5C025154 */
#define PPC0_R_ADDR86                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[86])                            /* 0x5C025158 */
#define PPC0_R_ADDR87                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[87])                            /* 0x5C02515C */
#define PPC0_R_ADDR88                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[88])                            /* 0x5C025160 */
#define PPC0_R_ADDR89                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[89])                            /* 0x5C025164 */
#define PPC0_R_ADDR90                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[90])                            /* 0x5C025168 */
#define PPC0_R_ADDR91                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[91])                            /* 0x5C02516C */
#define PPC0_R_ADDR92                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[92])                            /* 0x5C025170 */
#define PPC0_R_ADDR93                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[93])                            /* 0x5C025174 */
#define PPC0_R_ADDR94                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[94])                            /* 0x5C025178 */
#define PPC0_R_ADDR95                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[95])                            /* 0x5C02517C */
#define PPC0_R_ADDR96                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[96])                            /* 0x5C025180 */
#define PPC0_R_ADDR97                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[97])                            /* 0x5C025184 */
#define PPC0_R_ADDR98                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[98])                            /* 0x5C025188 */
#define PPC0_R_ADDR99                           ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[99])                            /* 0x5C02518C */
#define PPC0_R_ADDR100                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[100])                           /* 0x5C025190 */
#define PPC0_R_ADDR101                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[101])                           /* 0x5C025194 */
#define PPC0_R_ADDR102                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[102])                           /* 0x5C025198 */
#define PPC0_R_ADDR103                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[103])                           /* 0x5C02519C */
#define PPC0_R_ADDR104                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[104])                           /* 0x5C0251A0 */
#define PPC0_R_ADDR105                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[105])                           /* 0x5C0251A4 */
#define PPC0_R_ADDR106                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[106])                           /* 0x5C0251A8 */
#define PPC0_R_ADDR107                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[107])                           /* 0x5C0251AC */
#define PPC0_R_ADDR108                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[108])                           /* 0x5C0251B0 */
#define PPC0_R_ADDR109                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[109])                           /* 0x5C0251B4 */
#define PPC0_R_ADDR110                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[110])                           /* 0x5C0251B8 */
#define PPC0_R_ADDR111                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[111])                           /* 0x5C0251BC */
#define PPC0_R_ADDR112                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[112])                           /* 0x5C0251C0 */
#define PPC0_R_ADDR113                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[113])                           /* 0x5C0251C4 */
#define PPC0_R_ADDR114                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[114])                           /* 0x5C0251C8 */
#define PPC0_R_ADDR115                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[115])                           /* 0x5C0251CC */
#define PPC0_R_ADDR116                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[116])                           /* 0x5C0251D0 */
#define PPC0_R_ADDR117                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[117])                           /* 0x5C0251D4 */
#define PPC0_R_ADDR118                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[118])                           /* 0x5C0251D8 */
#define PPC0_R_ADDR119                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[119])                           /* 0x5C0251DC */
#define PPC0_R_ADDR120                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[120])                           /* 0x5C0251E0 */
#define PPC0_R_ADDR121                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[121])                           /* 0x5C0251E4 */
#define PPC0_R_ADDR122                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[122])                           /* 0x5C0251E8 */
#define PPC0_R_ADDR123                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[123])                           /* 0x5C0251EC */
#define PPC0_R_ADDR124                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[124])                           /* 0x5C0251F0 */
#define PPC0_R_ADDR125                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[125])                           /* 0x5C0251F4 */
#define PPC0_R_ADDR126                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[126])                           /* 0x5C0251F8 */
#define PPC0_R_ADDR127                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[127])                           /* 0x5C0251FC */
#define PPC0_R_ADDR128                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[128])                           /* 0x5C025200 */
#define PPC0_R_ADDR129                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[129])                           /* 0x5C025204 */
#define PPC0_R_ADDR130                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[130])                           /* 0x5C025208 */
#define PPC0_R_ADDR131                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[131])                           /* 0x5C02520C */
#define PPC0_R_ADDR132                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[132])                           /* 0x5C025210 */
#define PPC0_R_ADDR133                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[133])                           /* 0x5C025214 */
#define PPC0_R_ADDR134                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[134])                           /* 0x5C025218 */
#define PPC0_R_ADDR135                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[135])                           /* 0x5C02521C */
#define PPC0_R_ADDR136                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[136])                           /* 0x5C025220 */
#define PPC0_R_ADDR137                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[137])                           /* 0x5C025224 */
#define PPC0_R_ADDR138                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[138])                           /* 0x5C025228 */
#define PPC0_R_ADDR139                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[139])                           /* 0x5C02522C */
#define PPC0_R_ADDR140                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[140])                           /* 0x5C025230 */
#define PPC0_R_ADDR141                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[141])                           /* 0x5C025234 */
#define PPC0_R_ADDR142                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[142])                           /* 0x5C025238 */
#define PPC0_R_ADDR143                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[143])                           /* 0x5C02523C */
#define PPC0_R_ADDR144                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[144])                           /* 0x5C025240 */
#define PPC0_R_ADDR145                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[145])                           /* 0x5C025244 */
#define PPC0_R_ADDR146                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[146])                           /* 0x5C025248 */
#define PPC0_R_ADDR147                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[147])                           /* 0x5C02524C */
#define PPC0_R_ADDR148                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[148])                           /* 0x5C025250 */
#define PPC0_R_ADDR149                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[149])                           /* 0x5C025254 */
#define PPC0_R_ADDR150                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[150])                           /* 0x5C025258 */
#define PPC0_R_ADDR151                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[151])                           /* 0x5C02525C */
#define PPC0_R_ADDR152                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[152])                           /* 0x5C025260 */
#define PPC0_R_ADDR153                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[153])                           /* 0x5C025264 */
#define PPC0_R_ADDR154                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[154])                           /* 0x5C025268 */
#define PPC0_R_ADDR155                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[155])                           /* 0x5C02526C */
#define PPC0_R_ADDR156                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[156])                           /* 0x5C025270 */
#define PPC0_R_ADDR157                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[157])                           /* 0x5C025274 */
#define PPC0_R_ADDR158                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[158])                           /* 0x5C025278 */
#define PPC0_R_ADDR159                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[159])                           /* 0x5C02527C */
#define PPC0_R_ADDR160                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[160])                           /* 0x5C025280 */
#define PPC0_R_ADDR161                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[161])                           /* 0x5C025284 */
#define PPC0_R_ADDR162                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[162])                           /* 0x5C025288 */
#define PPC0_R_ADDR163                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[163])                           /* 0x5C02528C */
#define PPC0_R_ADDR164                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[164])                           /* 0x5C025290 */
#define PPC0_R_ADDR165                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[165])                           /* 0x5C025294 */
#define PPC0_R_ADDR166                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[166])                           /* 0x5C025298 */
#define PPC0_R_ADDR167                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[167])                           /* 0x5C02529C */
#define PPC0_R_ADDR168                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[168])                           /* 0x5C0252A0 */
#define PPC0_R_ADDR169                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[169])                           /* 0x5C0252A4 */
#define PPC0_R_ADDR170                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[170])                           /* 0x5C0252A8 */
#define PPC0_R_ADDR171                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[171])                           /* 0x5C0252AC */
#define PPC0_R_ADDR172                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[172])                           /* 0x5C0252B0 */
#define PPC0_R_ADDR173                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[173])                           /* 0x5C0252B4 */
#define PPC0_R_ADDR174                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[174])                           /* 0x5C0252B8 */
#define PPC0_R_ADDR175                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[175])                           /* 0x5C0252BC */
#define PPC0_R_ADDR176                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[176])                           /* 0x5C0252C0 */
#define PPC0_R_ADDR177                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[177])                           /* 0x5C0252C4 */
#define PPC0_R_ADDR178                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[178])                           /* 0x5C0252C8 */
#define PPC0_R_ADDR179                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[179])                           /* 0x5C0252CC */
#define PPC0_R_ADDR180                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[180])                           /* 0x5C0252D0 */
#define PPC0_R_ADDR181                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[181])                           /* 0x5C0252D4 */
#define PPC0_R_ADDR182                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[182])                           /* 0x5C0252D8 */
#define PPC0_R_ADDR183                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[183])                           /* 0x5C0252DC */
#define PPC0_R_ADDR184                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[184])                           /* 0x5C0252E0 */
#define PPC0_R_ADDR185                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[185])                           /* 0x5C0252E4 */
#define PPC0_R_ADDR186                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[186])                           /* 0x5C0252E8 */
#define PPC0_R_ADDR187                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[187])                           /* 0x5C0252EC */
#define PPC0_R_ADDR188                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[188])                           /* 0x5C0252F0 */
#define PPC0_R_ADDR189                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[189])                           /* 0x5C0252F4 */
#define PPC0_R_ADDR190                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[190])                           /* 0x5C0252F8 */
#define PPC0_R_ADDR191                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[191])                           /* 0x5C0252FC */
#define PPC0_R_ADDR192                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[192])                           /* 0x5C025300 */
#define PPC0_R_ADDR193                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[193])                           /* 0x5C025304 */
#define PPC0_R_ADDR194                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[194])                           /* 0x5C025308 */
#define PPC0_R_ADDR195                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[195])                           /* 0x5C02530C */
#define PPC0_R_ADDR196                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[196])                           /* 0x5C025310 */
#define PPC0_R_ADDR197                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[197])                           /* 0x5C025314 */
#define PPC0_R_ADDR198                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[198])                           /* 0x5C025318 */
#define PPC0_R_ADDR199                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[199])                           /* 0x5C02531C */
#define PPC0_R_ADDR200                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[200])                           /* 0x5C025320 */
#define PPC0_R_ADDR201                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[201])                           /* 0x5C025324 */
#define PPC0_R_ADDR202                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[202])                           /* 0x5C025328 */
#define PPC0_R_ADDR203                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[203])                           /* 0x5C02532C */
#define PPC0_R_ADDR204                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[204])                           /* 0x5C025330 */
#define PPC0_R_ADDR205                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[205])                           /* 0x5C025334 */
#define PPC0_R_ADDR206                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[206])                           /* 0x5C025338 */
#define PPC0_R_ADDR207                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[207])                           /* 0x5C02533C */
#define PPC0_R_ADDR208                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[208])                           /* 0x5C025340 */
#define PPC0_R_ADDR209                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[209])                           /* 0x5C025344 */
#define PPC0_R_ADDR210                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[210])                           /* 0x5C025348 */
#define PPC0_R_ADDR211                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[211])                           /* 0x5C02534C */
#define PPC0_R_ADDR212                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[212])                           /* 0x5C025350 */
#define PPC0_R_ADDR213                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[213])                           /* 0x5C025354 */
#define PPC0_R_ADDR214                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[214])                           /* 0x5C025358 */
#define PPC0_R_ADDR215                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[215])                           /* 0x5C02535C */
#define PPC0_R_ADDR216                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[216])                           /* 0x5C025360 */
#define PPC0_R_ADDR217                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[217])                           /* 0x5C025364 */
#define PPC0_R_ADDR218                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[218])                           /* 0x5C025368 */
#define PPC0_R_ADDR219                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[219])                           /* 0x5C02536C */
#define PPC0_R_ADDR220                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[220])                           /* 0x5C025370 */
#define PPC0_R_ADDR221                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[221])                           /* 0x5C025374 */
#define PPC0_R_ADDR222                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[222])                           /* 0x5C025378 */
#define PPC0_R_ADDR223                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[223])                           /* 0x5C02537C */
#define PPC0_R_ADDR224                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[224])                           /* 0x5C025380 */
#define PPC0_R_ADDR225                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[225])                           /* 0x5C025384 */
#define PPC0_R_ADDR226                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[226])                           /* 0x5C025388 */
#define PPC0_R_ADDR227                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[227])                           /* 0x5C02538C */
#define PPC0_R_ADDR228                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[228])                           /* 0x5C025390 */
#define PPC0_R_ADDR229                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[229])                           /* 0x5C025394 */
#define PPC0_R_ADDR230                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[230])                           /* 0x5C025398 */
#define PPC0_R_ADDR231                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[231])                           /* 0x5C02539C */
#define PPC0_R_ADDR232                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[232])                           /* 0x5C0253A0 */
#define PPC0_R_ADDR233                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[233])                           /* 0x5C0253A4 */
#define PPC0_R_ADDR234                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[234])                           /* 0x5C0253A8 */
#define PPC0_R_ADDR235                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[235])                           /* 0x5C0253AC */
#define PPC0_R_ADDR236                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[236])                           /* 0x5C0253B0 */
#define PPC0_R_ADDR237                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[237])                           /* 0x5C0253B4 */
#define PPC0_R_ADDR238                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[238])                           /* 0x5C0253B8 */
#define PPC0_R_ADDR239                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[239])                           /* 0x5C0253BC */
#define PPC0_R_ADDR240                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[240])                           /* 0x5C0253C0 */
#define PPC0_R_ADDR241                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[241])                           /* 0x5C0253C4 */
#define PPC0_R_ADDR242                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[242])                           /* 0x5C0253C8 */
#define PPC0_R_ADDR243                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[243])                           /* 0x5C0253CC */
#define PPC0_R_ADDR244                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[244])                           /* 0x5C0253D0 */
#define PPC0_R_ADDR245                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[245])                           /* 0x5C0253D4 */
#define PPC0_R_ADDR246                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[246])                           /* 0x5C0253D8 */
#define PPC0_R_ADDR247                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[247])                           /* 0x5C0253DC */
#define PPC0_R_ADDR248                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[248])                           /* 0x5C0253E0 */
#define PPC0_R_ADDR249                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[249])                           /* 0x5C0253E4 */
#define PPC0_R_ADDR250                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[250])                           /* 0x5C0253E8 */
#define PPC0_R_ADDR251                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[251])                           /* 0x5C0253EC */
#define PPC0_R_ADDR252                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[252])                           /* 0x5C0253F0 */
#define PPC0_R_ADDR253                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[253])                           /* 0x5C0253F4 */
#define PPC0_R_ADDR254                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[254])                           /* 0x5C0253F8 */
#define PPC0_R_ADDR255                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[255])                           /* 0x5C0253FC */
#define PPC0_R_ADDR256                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[256])                           /* 0x5C025400 */
#define PPC0_R_ADDR257                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[257])                           /* 0x5C025404 */
#define PPC0_R_ADDR258                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[258])                           /* 0x5C025408 */
#define PPC0_R_ADDR259                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[259])                           /* 0x5C02540C */
#define PPC0_R_ADDR260                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[260])                           /* 0x5C025410 */
#define PPC0_R_ADDR261                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[261])                           /* 0x5C025414 */
#define PPC0_R_ADDR262                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[262])                           /* 0x5C025418 */
#define PPC0_R_ADDR263                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[263])                           /* 0x5C02541C */
#define PPC0_R_ADDR264                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[264])                           /* 0x5C025420 */
#define PPC0_R_ADDR265                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[265])                           /* 0x5C025424 */
#define PPC0_R_ADDR266                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[266])                           /* 0x5C025428 */
#define PPC0_R_ADDR267                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[267])                           /* 0x5C02542C */
#define PPC0_R_ADDR268                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[268])                           /* 0x5C025430 */
#define PPC0_R_ADDR269                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[269])                           /* 0x5C025434 */
#define PPC0_R_ADDR270                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[270])                           /* 0x5C025438 */
#define PPC0_R_ADDR271                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[271])                           /* 0x5C02543C */
#define PPC0_R_ADDR272                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[272])                           /* 0x5C025440 */
#define PPC0_R_ADDR273                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[273])                           /* 0x5C025444 */
#define PPC0_R_ADDR274                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[274])                           /* 0x5C025448 */
#define PPC0_R_ADDR275                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[275])                           /* 0x5C02544C */
#define PPC0_R_ADDR276                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[276])                           /* 0x5C025450 */
#define PPC0_R_ADDR277                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[277])                           /* 0x5C025454 */
#define PPC0_R_ADDR278                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[278])                           /* 0x5C025458 */
#define PPC0_R_ADDR279                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[279])                           /* 0x5C02545C */
#define PPC0_R_ADDR280                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[280])                           /* 0x5C025460 */
#define PPC0_R_ADDR281                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[281])                           /* 0x5C025464 */
#define PPC0_R_ADDR282                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[282])                           /* 0x5C025468 */
#define PPC0_R_ADDR283                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[283])                           /* 0x5C02546C */
#define PPC0_R_ADDR284                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[284])                           /* 0x5C025470 */
#define PPC0_R_ADDR285                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[285])                           /* 0x5C025474 */
#define PPC0_R_ADDR286                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[286])                           /* 0x5C025478 */
#define PPC0_R_ADDR287                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[287])                           /* 0x5C02547C */
#define PPC0_R_ADDR288                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[288])                           /* 0x5C025480 */
#define PPC0_R_ADDR289                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[289])                           /* 0x5C025484 */
#define PPC0_R_ADDR290                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[290])                           /* 0x5C025488 */
#define PPC0_R_ADDR291                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[291])                           /* 0x5C02548C */
#define PPC0_R_ADDR292                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[292])                           /* 0x5C025490 */
#define PPC0_R_ADDR293                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[293])                           /* 0x5C025494 */
#define PPC0_R_ADDR294                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[294])                           /* 0x5C025498 */
#define PPC0_R_ADDR295                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[295])                           /* 0x5C02549C */
#define PPC0_R_ADDR296                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[296])                           /* 0x5C0254A0 */
#define PPC0_R_ADDR297                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[297])                           /* 0x5C0254A4 */
#define PPC0_R_ADDR298                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[298])                           /* 0x5C0254A8 */
#define PPC0_R_ADDR299                          ((PPC_R_ADDR_Type*) &PPC0->R_ADDR[299])                           /* 0x5C0254AC */
#define PPC0_R_ATT0                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[0])                               /* 0x5C026000 */
#define PPC0_R_ATT1                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[1])                               /* 0x5C026004 */
#define PPC0_R_ATT2                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[2])                               /* 0x5C026008 */
#define PPC0_R_ATT3                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[3])                               /* 0x5C02600C */
#define PPC0_R_ATT4                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[4])                               /* 0x5C026010 */
#define PPC0_R_ATT5                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[5])                               /* 0x5C026014 */
#define PPC0_R_ATT6                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[6])                               /* 0x5C026018 */
#define PPC0_R_ATT7                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[7])                               /* 0x5C02601C */
#define PPC0_R_ATT8                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[8])                               /* 0x5C026020 */
#define PPC0_R_ATT9                             ((PPC_R_ATT_Type*) &PPC0->R_ATT[9])                               /* 0x5C026024 */
#define PPC0_R_ATT10                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[10])                              /* 0x5C026028 */
#define PPC0_R_ATT11                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[11])                              /* 0x5C02602C */
#define PPC0_R_ATT12                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[12])                              /* 0x5C026030 */
#define PPC0_R_ATT13                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[13])                              /* 0x5C026034 */
#define PPC0_R_ATT14                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[14])                              /* 0x5C026038 */
#define PPC0_R_ATT15                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[15])                              /* 0x5C02603C */
#define PPC0_R_ATT16                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[16])                              /* 0x5C026040 */
#define PPC0_R_ATT17                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[17])                              /* 0x5C026044 */
#define PPC0_R_ATT18                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[18])                              /* 0x5C026048 */
#define PPC0_R_ATT19                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[19])                              /* 0x5C02604C */
#define PPC0_R_ATT20                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[20])                              /* 0x5C026050 */
#define PPC0_R_ATT21                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[21])                              /* 0x5C026054 */
#define PPC0_R_ATT22                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[22])                              /* 0x5C026058 */
#define PPC0_R_ATT23                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[23])                              /* 0x5C02605C */
#define PPC0_R_ATT24                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[24])                              /* 0x5C026060 */
#define PPC0_R_ATT25                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[25])                              /* 0x5C026064 */
#define PPC0_R_ATT26                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[26])                              /* 0x5C026068 */
#define PPC0_R_ATT27                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[27])                              /* 0x5C02606C */
#define PPC0_R_ATT28                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[28])                              /* 0x5C026070 */
#define PPC0_R_ATT29                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[29])                              /* 0x5C026074 */
#define PPC0_R_ATT30                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[30])                              /* 0x5C026078 */
#define PPC0_R_ATT31                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[31])                              /* 0x5C02607C */
#define PPC0_R_ATT32                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[32])                              /* 0x5C026080 */
#define PPC0_R_ATT33                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[33])                              /* 0x5C026084 */
#define PPC0_R_ATT34                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[34])                              /* 0x5C026088 */
#define PPC0_R_ATT35                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[35])                              /* 0x5C02608C */
#define PPC0_R_ATT36                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[36])                              /* 0x5C026090 */
#define PPC0_R_ATT37                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[37])                              /* 0x5C026094 */
#define PPC0_R_ATT38                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[38])                              /* 0x5C026098 */
#define PPC0_R_ATT39                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[39])                              /* 0x5C02609C */
#define PPC0_R_ATT40                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[40])                              /* 0x5C0260A0 */
#define PPC0_R_ATT41                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[41])                              /* 0x5C0260A4 */
#define PPC0_R_ATT42                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[42])                              /* 0x5C0260A8 */
#define PPC0_R_ATT43                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[43])                              /* 0x5C0260AC */
#define PPC0_R_ATT44                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[44])                              /* 0x5C0260B0 */
#define PPC0_R_ATT45                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[45])                              /* 0x5C0260B4 */
#define PPC0_R_ATT46                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[46])                              /* 0x5C0260B8 */
#define PPC0_R_ATT47                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[47])                              /* 0x5C0260BC */
#define PPC0_R_ATT48                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[48])                              /* 0x5C0260C0 */
#define PPC0_R_ATT49                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[49])                              /* 0x5C0260C4 */
#define PPC0_R_ATT50                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[50])                              /* 0x5C0260C8 */
#define PPC0_R_ATT51                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[51])                              /* 0x5C0260CC */
#define PPC0_R_ATT52                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[52])                              /* 0x5C0260D0 */
#define PPC0_R_ATT53                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[53])                              /* 0x5C0260D4 */
#define PPC0_R_ATT54                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[54])                              /* 0x5C0260D8 */
#define PPC0_R_ATT55                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[55])                              /* 0x5C0260DC */
#define PPC0_R_ATT56                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[56])                              /* 0x5C0260E0 */
#define PPC0_R_ATT57                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[57])                              /* 0x5C0260E4 */
#define PPC0_R_ATT58                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[58])                              /* 0x5C0260E8 */
#define PPC0_R_ATT59                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[59])                              /* 0x5C0260EC */
#define PPC0_R_ATT60                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[60])                              /* 0x5C0260F0 */
#define PPC0_R_ATT61                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[61])                              /* 0x5C0260F4 */
#define PPC0_R_ATT62                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[62])                              /* 0x5C0260F8 */
#define PPC0_R_ATT63                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[63])                              /* 0x5C0260FC */
#define PPC0_R_ATT64                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[64])                              /* 0x5C026100 */
#define PPC0_R_ATT65                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[65])                              /* 0x5C026104 */
#define PPC0_R_ATT66                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[66])                              /* 0x5C026108 */
#define PPC0_R_ATT67                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[67])                              /* 0x5C02610C */
#define PPC0_R_ATT68                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[68])                              /* 0x5C026110 */
#define PPC0_R_ATT69                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[69])                              /* 0x5C026114 */
#define PPC0_R_ATT70                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[70])                              /* 0x5C026118 */
#define PPC0_R_ATT71                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[71])                              /* 0x5C02611C */
#define PPC0_R_ATT72                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[72])                              /* 0x5C026120 */
#define PPC0_R_ATT73                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[73])                              /* 0x5C026124 */
#define PPC0_R_ATT74                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[74])                              /* 0x5C026128 */
#define PPC0_R_ATT75                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[75])                              /* 0x5C02612C */
#define PPC0_R_ATT76                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[76])                              /* 0x5C026130 */
#define PPC0_R_ATT77                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[77])                              /* 0x5C026134 */
#define PPC0_R_ATT78                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[78])                              /* 0x5C026138 */
#define PPC0_R_ATT79                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[79])                              /* 0x5C02613C */
#define PPC0_R_ATT80                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[80])                              /* 0x5C026140 */
#define PPC0_R_ATT81                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[81])                              /* 0x5C026144 */
#define PPC0_R_ATT82                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[82])                              /* 0x5C026148 */
#define PPC0_R_ATT83                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[83])                              /* 0x5C02614C */
#define PPC0_R_ATT84                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[84])                              /* 0x5C026150 */
#define PPC0_R_ATT85                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[85])                              /* 0x5C026154 */
#define PPC0_R_ATT86                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[86])                              /* 0x5C026158 */
#define PPC0_R_ATT87                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[87])                              /* 0x5C02615C */
#define PPC0_R_ATT88                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[88])                              /* 0x5C026160 */
#define PPC0_R_ATT89                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[89])                              /* 0x5C026164 */
#define PPC0_R_ATT90                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[90])                              /* 0x5C026168 */
#define PPC0_R_ATT91                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[91])                              /* 0x5C02616C */
#define PPC0_R_ATT92                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[92])                              /* 0x5C026170 */
#define PPC0_R_ATT93                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[93])                              /* 0x5C026174 */
#define PPC0_R_ATT94                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[94])                              /* 0x5C026178 */
#define PPC0_R_ATT95                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[95])                              /* 0x5C02617C */
#define PPC0_R_ATT96                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[96])                              /* 0x5C026180 */
#define PPC0_R_ATT97                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[97])                              /* 0x5C026184 */
#define PPC0_R_ATT98                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[98])                              /* 0x5C026188 */
#define PPC0_R_ATT99                            ((PPC_R_ATT_Type*) &PPC0->R_ATT[99])                              /* 0x5C02618C */
#define PPC0_R_ATT100                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[100])                             /* 0x5C026190 */
#define PPC0_R_ATT101                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[101])                             /* 0x5C026194 */
#define PPC0_R_ATT102                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[102])                             /* 0x5C026198 */
#define PPC0_R_ATT103                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[103])                             /* 0x5C02619C */
#define PPC0_R_ATT104                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[104])                             /* 0x5C0261A0 */
#define PPC0_R_ATT105                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[105])                             /* 0x5C0261A4 */
#define PPC0_R_ATT106                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[106])                             /* 0x5C0261A8 */
#define PPC0_R_ATT107                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[107])                             /* 0x5C0261AC */
#define PPC0_R_ATT108                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[108])                             /* 0x5C0261B0 */
#define PPC0_R_ATT109                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[109])                             /* 0x5C0261B4 */
#define PPC0_R_ATT110                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[110])                             /* 0x5C0261B8 */
#define PPC0_R_ATT111                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[111])                             /* 0x5C0261BC */
#define PPC0_R_ATT112                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[112])                             /* 0x5C0261C0 */
#define PPC0_R_ATT113                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[113])                             /* 0x5C0261C4 */
#define PPC0_R_ATT114                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[114])                             /* 0x5C0261C8 */
#define PPC0_R_ATT115                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[115])                             /* 0x5C0261CC */
#define PPC0_R_ATT116                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[116])                             /* 0x5C0261D0 */
#define PPC0_R_ATT117                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[117])                             /* 0x5C0261D4 */
#define PPC0_R_ATT118                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[118])                             /* 0x5C0261D8 */
#define PPC0_R_ATT119                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[119])                             /* 0x5C0261DC */
#define PPC0_R_ATT120                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[120])                             /* 0x5C0261E0 */
#define PPC0_R_ATT121                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[121])                             /* 0x5C0261E4 */
#define PPC0_R_ATT122                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[122])                             /* 0x5C0261E8 */
#define PPC0_R_ATT123                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[123])                             /* 0x5C0261EC */
#define PPC0_R_ATT124                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[124])                             /* 0x5C0261F0 */
#define PPC0_R_ATT125                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[125])                             /* 0x5C0261F4 */
#define PPC0_R_ATT126                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[126])                             /* 0x5C0261F8 */
#define PPC0_R_ATT127                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[127])                             /* 0x5C0261FC */
#define PPC0_R_ATT128                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[128])                             /* 0x5C026200 */
#define PPC0_R_ATT129                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[129])                             /* 0x5C026204 */
#define PPC0_R_ATT130                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[130])                             /* 0x5C026208 */
#define PPC0_R_ATT131                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[131])                             /* 0x5C02620C */
#define PPC0_R_ATT132                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[132])                             /* 0x5C026210 */
#define PPC0_R_ATT133                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[133])                             /* 0x5C026214 */
#define PPC0_R_ATT134                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[134])                             /* 0x5C026218 */
#define PPC0_R_ATT135                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[135])                             /* 0x5C02621C */
#define PPC0_R_ATT136                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[136])                             /* 0x5C026220 */
#define PPC0_R_ATT137                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[137])                             /* 0x5C026224 */
#define PPC0_R_ATT138                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[138])                             /* 0x5C026228 */
#define PPC0_R_ATT139                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[139])                             /* 0x5C02622C */
#define PPC0_R_ATT140                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[140])                             /* 0x5C026230 */
#define PPC0_R_ATT141                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[141])                             /* 0x5C026234 */
#define PPC0_R_ATT142                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[142])                             /* 0x5C026238 */
#define PPC0_R_ATT143                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[143])                             /* 0x5C02623C */
#define PPC0_R_ATT144                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[144])                             /* 0x5C026240 */
#define PPC0_R_ATT145                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[145])                             /* 0x5C026244 */
#define PPC0_R_ATT146                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[146])                             /* 0x5C026248 */
#define PPC0_R_ATT147                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[147])                             /* 0x5C02624C */
#define PPC0_R_ATT148                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[148])                             /* 0x5C026250 */
#define PPC0_R_ATT149                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[149])                             /* 0x5C026254 */
#define PPC0_R_ATT150                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[150])                             /* 0x5C026258 */
#define PPC0_R_ATT151                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[151])                             /* 0x5C02625C */
#define PPC0_R_ATT152                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[152])                             /* 0x5C026260 */
#define PPC0_R_ATT153                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[153])                             /* 0x5C026264 */
#define PPC0_R_ATT154                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[154])                             /* 0x5C026268 */
#define PPC0_R_ATT155                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[155])                             /* 0x5C02626C */
#define PPC0_R_ATT156                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[156])                             /* 0x5C026270 */
#define PPC0_R_ATT157                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[157])                             /* 0x5C026274 */
#define PPC0_R_ATT158                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[158])                             /* 0x5C026278 */
#define PPC0_R_ATT159                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[159])                             /* 0x5C02627C */
#define PPC0_R_ATT160                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[160])                             /* 0x5C026280 */
#define PPC0_R_ATT161                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[161])                             /* 0x5C026284 */
#define PPC0_R_ATT162                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[162])                             /* 0x5C026288 */
#define PPC0_R_ATT163                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[163])                             /* 0x5C02628C */
#define PPC0_R_ATT164                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[164])                             /* 0x5C026290 */
#define PPC0_R_ATT165                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[165])                             /* 0x5C026294 */
#define PPC0_R_ATT166                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[166])                             /* 0x5C026298 */
#define PPC0_R_ATT167                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[167])                             /* 0x5C02629C */
#define PPC0_R_ATT168                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[168])                             /* 0x5C0262A0 */
#define PPC0_R_ATT169                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[169])                             /* 0x5C0262A4 */
#define PPC0_R_ATT170                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[170])                             /* 0x5C0262A8 */
#define PPC0_R_ATT171                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[171])                             /* 0x5C0262AC */
#define PPC0_R_ATT172                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[172])                             /* 0x5C0262B0 */
#define PPC0_R_ATT173                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[173])                             /* 0x5C0262B4 */
#define PPC0_R_ATT174                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[174])                             /* 0x5C0262B8 */
#define PPC0_R_ATT175                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[175])                             /* 0x5C0262BC */
#define PPC0_R_ATT176                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[176])                             /* 0x5C0262C0 */
#define PPC0_R_ATT177                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[177])                             /* 0x5C0262C4 */
#define PPC0_R_ATT178                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[178])                             /* 0x5C0262C8 */
#define PPC0_R_ATT179                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[179])                             /* 0x5C0262CC */
#define PPC0_R_ATT180                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[180])                             /* 0x5C0262D0 */
#define PPC0_R_ATT181                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[181])                             /* 0x5C0262D4 */
#define PPC0_R_ATT182                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[182])                             /* 0x5C0262D8 */
#define PPC0_R_ATT183                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[183])                             /* 0x5C0262DC */
#define PPC0_R_ATT184                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[184])                             /* 0x5C0262E0 */
#define PPC0_R_ATT185                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[185])                             /* 0x5C0262E4 */
#define PPC0_R_ATT186                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[186])                             /* 0x5C0262E8 */
#define PPC0_R_ATT187                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[187])                             /* 0x5C0262EC */
#define PPC0_R_ATT188                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[188])                             /* 0x5C0262F0 */
#define PPC0_R_ATT189                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[189])                             /* 0x5C0262F4 */
#define PPC0_R_ATT190                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[190])                             /* 0x5C0262F8 */
#define PPC0_R_ATT191                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[191])                             /* 0x5C0262FC */
#define PPC0_R_ATT192                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[192])                             /* 0x5C026300 */
#define PPC0_R_ATT193                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[193])                             /* 0x5C026304 */
#define PPC0_R_ATT194                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[194])                             /* 0x5C026308 */
#define PPC0_R_ATT195                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[195])                             /* 0x5C02630C */
#define PPC0_R_ATT196                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[196])                             /* 0x5C026310 */
#define PPC0_R_ATT197                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[197])                             /* 0x5C026314 */
#define PPC0_R_ATT198                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[198])                             /* 0x5C026318 */
#define PPC0_R_ATT199                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[199])                             /* 0x5C02631C */
#define PPC0_R_ATT200                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[200])                             /* 0x5C026320 */
#define PPC0_R_ATT201                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[201])                             /* 0x5C026324 */
#define PPC0_R_ATT202                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[202])                             /* 0x5C026328 */
#define PPC0_R_ATT203                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[203])                             /* 0x5C02632C */
#define PPC0_R_ATT204                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[204])                             /* 0x5C026330 */
#define PPC0_R_ATT205                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[205])                             /* 0x5C026334 */
#define PPC0_R_ATT206                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[206])                             /* 0x5C026338 */
#define PPC0_R_ATT207                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[207])                             /* 0x5C02633C */
#define PPC0_R_ATT208                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[208])                             /* 0x5C026340 */
#define PPC0_R_ATT209                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[209])                             /* 0x5C026344 */
#define PPC0_R_ATT210                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[210])                             /* 0x5C026348 */
#define PPC0_R_ATT211                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[211])                             /* 0x5C02634C */
#define PPC0_R_ATT212                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[212])                             /* 0x5C026350 */
#define PPC0_R_ATT213                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[213])                             /* 0x5C026354 */
#define PPC0_R_ATT214                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[214])                             /* 0x5C026358 */
#define PPC0_R_ATT215                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[215])                             /* 0x5C02635C */
#define PPC0_R_ATT216                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[216])                             /* 0x5C026360 */
#define PPC0_R_ATT217                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[217])                             /* 0x5C026364 */
#define PPC0_R_ATT218                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[218])                             /* 0x5C026368 */
#define PPC0_R_ATT219                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[219])                             /* 0x5C02636C */
#define PPC0_R_ATT220                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[220])                             /* 0x5C026370 */
#define PPC0_R_ATT221                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[221])                             /* 0x5C026374 */
#define PPC0_R_ATT222                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[222])                             /* 0x5C026378 */
#define PPC0_R_ATT223                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[223])                             /* 0x5C02637C */
#define PPC0_R_ATT224                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[224])                             /* 0x5C026380 */
#define PPC0_R_ATT225                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[225])                             /* 0x5C026384 */
#define PPC0_R_ATT226                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[226])                             /* 0x5C026388 */
#define PPC0_R_ATT227                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[227])                             /* 0x5C02638C */
#define PPC0_R_ATT228                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[228])                             /* 0x5C026390 */
#define PPC0_R_ATT229                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[229])                             /* 0x5C026394 */
#define PPC0_R_ATT230                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[230])                             /* 0x5C026398 */
#define PPC0_R_ATT231                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[231])                             /* 0x5C02639C */
#define PPC0_R_ATT232                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[232])                             /* 0x5C0263A0 */
#define PPC0_R_ATT233                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[233])                             /* 0x5C0263A4 */
#define PPC0_R_ATT234                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[234])                             /* 0x5C0263A8 */
#define PPC0_R_ATT235                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[235])                             /* 0x5C0263AC */
#define PPC0_R_ATT236                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[236])                             /* 0x5C0263B0 */
#define PPC0_R_ATT237                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[237])                             /* 0x5C0263B4 */
#define PPC0_R_ATT238                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[238])                             /* 0x5C0263B8 */
#define PPC0_R_ATT239                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[239])                             /* 0x5C0263BC */
#define PPC0_R_ATT240                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[240])                             /* 0x5C0263C0 */
#define PPC0_R_ATT241                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[241])                             /* 0x5C0263C4 */
#define PPC0_R_ATT242                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[242])                             /* 0x5C0263C8 */
#define PPC0_R_ATT243                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[243])                             /* 0x5C0263CC */
#define PPC0_R_ATT244                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[244])                             /* 0x5C0263D0 */
#define PPC0_R_ATT245                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[245])                             /* 0x5C0263D4 */
#define PPC0_R_ATT246                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[246])                             /* 0x5C0263D8 */
#define PPC0_R_ATT247                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[247])                             /* 0x5C0263DC */
#define PPC0_R_ATT248                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[248])                             /* 0x5C0263E0 */
#define PPC0_R_ATT249                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[249])                             /* 0x5C0263E4 */
#define PPC0_R_ATT250                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[250])                             /* 0x5C0263E8 */
#define PPC0_R_ATT251                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[251])                             /* 0x5C0263EC */
#define PPC0_R_ATT252                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[252])                             /* 0x5C0263F0 */
#define PPC0_R_ATT253                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[253])                             /* 0x5C0263F4 */
#define PPC0_R_ATT254                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[254])                             /* 0x5C0263F8 */
#define PPC0_R_ATT255                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[255])                             /* 0x5C0263FC */
#define PPC0_R_ATT256                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[256])                             /* 0x5C026400 */
#define PPC0_R_ATT257                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[257])                             /* 0x5C026404 */
#define PPC0_R_ATT258                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[258])                             /* 0x5C026408 */
#define PPC0_R_ATT259                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[259])                             /* 0x5C02640C */
#define PPC0_R_ATT260                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[260])                             /* 0x5C026410 */
#define PPC0_R_ATT261                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[261])                             /* 0x5C026414 */
#define PPC0_R_ATT262                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[262])                             /* 0x5C026418 */
#define PPC0_R_ATT263                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[263])                             /* 0x5C02641C */
#define PPC0_R_ATT264                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[264])                             /* 0x5C026420 */
#define PPC0_R_ATT265                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[265])                             /* 0x5C026424 */
#define PPC0_R_ATT266                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[266])                             /* 0x5C026428 */
#define PPC0_R_ATT267                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[267])                             /* 0x5C02642C */
#define PPC0_R_ATT268                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[268])                             /* 0x5C026430 */
#define PPC0_R_ATT269                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[269])                             /* 0x5C026434 */
#define PPC0_R_ATT270                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[270])                             /* 0x5C026438 */
#define PPC0_R_ATT271                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[271])                             /* 0x5C02643C */
#define PPC0_R_ATT272                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[272])                             /* 0x5C026440 */
#define PPC0_R_ATT273                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[273])                             /* 0x5C026444 */
#define PPC0_R_ATT274                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[274])                             /* 0x5C026448 */
#define PPC0_R_ATT275                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[275])                             /* 0x5C02644C */
#define PPC0_R_ATT276                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[276])                             /* 0x5C026450 */
#define PPC0_R_ATT277                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[277])                             /* 0x5C026454 */
#define PPC0_R_ATT278                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[278])                             /* 0x5C026458 */
#define PPC0_R_ATT279                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[279])                             /* 0x5C02645C */
#define PPC0_R_ATT280                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[280])                             /* 0x5C026460 */
#define PPC0_R_ATT281                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[281])                             /* 0x5C026464 */
#define PPC0_R_ATT282                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[282])                             /* 0x5C026468 */
#define PPC0_R_ATT283                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[283])                             /* 0x5C02646C */
#define PPC0_R_ATT284                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[284])                             /* 0x5C026470 */
#define PPC0_R_ATT285                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[285])                             /* 0x5C026474 */
#define PPC0_R_ATT286                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[286])                             /* 0x5C026478 */
#define PPC0_R_ATT287                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[287])                             /* 0x5C02647C */
#define PPC0_R_ATT288                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[288])                             /* 0x5C026480 */
#define PPC0_R_ATT289                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[289])                             /* 0x5C026484 */
#define PPC0_R_ATT290                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[290])                             /* 0x5C026488 */
#define PPC0_R_ATT291                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[291])                             /* 0x5C02648C */
#define PPC0_R_ATT292                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[292])                             /* 0x5C026490 */
#define PPC0_R_ATT293                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[293])                             /* 0x5C026494 */
#define PPC0_R_ATT294                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[294])                             /* 0x5C026498 */
#define PPC0_R_ATT295                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[295])                             /* 0x5C02649C */
#define PPC0_R_ATT296                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[296])                             /* 0x5C0264A0 */
#define PPC0_R_ATT297                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[297])                             /* 0x5C0264A4 */
#define PPC0_R_ATT298                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[298])                             /* 0x5C0264A8 */
#define PPC0_R_ATT299                           ((PPC_R_ATT_Type*) &PPC0->R_ATT[299])                             /* 0x5C0264AC */

/*******************************************************************************
*                                  PERI_PCLK
*******************************************************************************/

#define PERI_PCLK0_BASE                         0x5C040000UL
#define PERI_PCLK0                              ((PERI_PCLK_Type*) PERI_PCLK0_BASE)                               /* 0x5C040000 */
#define PERI_PCLK0_GR0                          ((PERI_PCLK_GR_Type*) &PERI_PCLK0->GR[0])                         /* 0x5C040000 */
#define PERI_PCLK0_GR1                          ((PERI_PCLK_GR_Type*) &PERI_PCLK0->GR[1])                         /* 0x5C042000 */
#define PERI_PCLK0_GR2                          ((PERI_PCLK_GR_Type*) &PERI_PCLK0->GR[2])                         /* 0x5C044000 */
#define PERI_PCLK0_GR3                          ((PERI_PCLK_GR_Type*) &PERI_PCLK0->GR[3])                         /* 0x5C046000 */

/*******************************************************************************
*                                    ICACHE
*******************************************************************************/

#define ICACHE0_BASE                            0x5C200000UL
#define ICACHE0                                 ((ICACHE_Type*) ICACHE0_BASE)                                     /* 0x5C200000 */

/*******************************************************************************
*                                  CPUSS_PPU
*******************************************************************************/

#define CPUSS_PPU_BASE                          0x5C202000UL
#define CPUSS_PPU                               ((CPUSS_PPU_Type*) CPUSS_PPU_BASE)                                /* 0x5C202000 */

/*******************************************************************************
*                                     RAMC
*******************************************************************************/

#define RAMC0_BASE                              0x5C210000UL
#define RAMC0                                   ((RAMC_Type*) RAMC0_BASE)                                         /* 0x5C210000 */
#define RAMC0_MPC0                              ((RAMC_MPC_Type*) &RAMC0->MPC[0])                                 /* 0x5C214000 */

/*******************************************************************************
*                                    PROMC
*******************************************************************************/

#define PROMC_BASE                              0x5C240000UL
#define PROMC                                   ((PROMC_Type*) PROMC_BASE)                                        /* 0x5C240000 */
#define PROMC_MPC0                              ((PROMC_MPC_Type*) &PROMC->MPC[0])                                /* 0x5C241000 */

/*******************************************************************************
*                                    MXCM33
*******************************************************************************/

#define MXCM33_BASE                             0x5C260000UL
#define MXCM33                                  ((MXCM33_Type*) MXCM33_BASE)                                      /* 0x5C260000 */

/*******************************************************************************
*                                      DW
*******************************************************************************/

#define DW0_BASE                                0x5C280000UL
#define DW0                                     ((DW_Type*) DW0_BASE)                                             /* 0x5C280000 */
#define DW0_CH_STRUCT0                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[0])                         /* 0x5C288000 */
#define DW0_CH_STRUCT1                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[1])                         /* 0x5C288040 */
#define DW0_CH_STRUCT2                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[2])                         /* 0x5C288080 */
#define DW0_CH_STRUCT3                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[3])                         /* 0x5C2880C0 */
#define DW0_CH_STRUCT4                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[4])                         /* 0x5C288100 */
#define DW0_CH_STRUCT5                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[5])                         /* 0x5C288140 */
#define DW0_CH_STRUCT6                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[6])                         /* 0x5C288180 */
#define DW0_CH_STRUCT7                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[7])                         /* 0x5C2881C0 */
#define DW0_CH_STRUCT8                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[8])                         /* 0x5C288200 */
#define DW0_CH_STRUCT9                          ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[9])                         /* 0x5C288240 */
#define DW0_CH_STRUCT10                         ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[10])                        /* 0x5C288280 */
#define DW0_CH_STRUCT11                         ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[11])                        /* 0x5C2882C0 */
#define DW0_CH_STRUCT12                         ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[12])                        /* 0x5C288300 */
#define DW0_CH_STRUCT13                         ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[13])                        /* 0x5C288340 */
#define DW0_CH_STRUCT14                         ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[14])                        /* 0x5C288380 */
#define DW0_CH_STRUCT15                         ((DW_CH_STRUCT_Type*) &DW0->CH_STRUCT[15])                        /* 0x5C2883C0 */

/*******************************************************************************
*                                    CPUSS
*******************************************************************************/

#define CPUSS_BASE                              0x5C2A0000UL
#define CPUSS                                   ((CPUSS_Type*) CPUSS_BASE)                                        /* 0x5C2A0000 */

/*******************************************************************************
*                                  MS_CTL_2_1
*******************************************************************************/

#define MS_CTL_2_1_BASE                         0x5C2A4000UL
#define MS_CTL_2_1                              ((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)                              /* 0x5C2A4000 */
#define MS0                                     ((MS_Type*) &MS_CTL_2_1->MS[0])                                   /* 0x5C2A4000 */
#define MS4                                     ((MS_Type*) &MS_CTL_2_1->MS[4])                                   /* 0x5C2A4040 */
#define MS7                                     ((MS_Type*) &MS_CTL_2_1->MS[7])                                   /* 0x5C2A4070 */
#define MS9                                     ((MS_Type*) &MS_CTL_2_1->MS[9])                                   /* 0x5C2A4090 */
#define MS29                                    ((MS_Type*) &MS_CTL_2_1->MS[29])                                  /* 0x5C2A41D0 */
#define MS31                                    ((MS_Type*) &MS_CTL_2_1->MS[31])                                  /* 0x5C2A41F0 */
#define MS_PC0                                  ((MS_PC_Type*) &MS_CTL_2_1->MS_PC[0])                             /* 0x5C2A5000 */
#define MS_PC4                                  ((MS_PC_Type*) &MS_CTL_2_1->MS_PC[4])                             /* 0x5C2A5040 */
#define MS_PC7                                  ((MS_PC_Type*) &MS_CTL_2_1->MS_PC[7])                             /* 0x5C2A5070 */
#define MS_PC9                                  ((MS_PC_Type*) &MS_CTL_2_1->MS_PC[9])                             /* 0x5C2A5090 */
#define MS_PC29                                 ((MS_PC_Type*) &MS_CTL_2_1->MS_PC[29])                            /* 0x5C2A51D0 */
#define MS_PC31                                 ((MS_PC_Type*) &MS_CTL_2_1->MS_PC[31])                            /* 0x5C2A51F0 */

/*******************************************************************************
*                                 CPUSS_SL_CTL
*******************************************************************************/

#define CPUSS_SL_CTL_BASE                       0x5C2A8000UL
#define CPUSS_SL_CTL                            ((CPUSS_SL_CTL_Type*) CPUSS_SL_CTL_BASE)                          /* 0x5C2A8000 */

/*******************************************************************************
*                                     IPC
*******************************************************************************/

#define IPC0_BASE                               0x5C2D0000UL
#define IPC0                                    ((IPC_Type*) IPC0_BASE)                                           /* 0x5C2D0000 */
#define IPC0_STRUCT0                            ((IPC_STRUCT_Type*) &IPC0->STRUCT[0])                             /* 0x5C2D0000 */
#define IPC0_STRUCT1                            ((IPC_STRUCT_Type*) &IPC0->STRUCT[1])                             /* 0x5C2D0020 */
#define IPC0_STRUCT2                            ((IPC_STRUCT_Type*) &IPC0->STRUCT[2])                             /* 0x5C2D0040 */
#define IPC0_STRUCT3                            ((IPC_STRUCT_Type*) &IPC0->STRUCT[3])                             /* 0x5C2D0060 */
#define IPC0_INTR_STRUCT0                       ((IPC_INTR_STRUCT_Type*) &IPC0->INTR_STRUCT[0])                   /* 0x5C2D1000 */
#define IPC0_INTR_STRUCT1                       ((IPC_INTR_STRUCT_Type*) &IPC0->INTR_STRUCT[1])                   /* 0x5C2D1020 */

/*******************************************************************************
*                                    FAULT
*******************************************************************************/

#define FAULT_BASE                              0x5C2E0000UL
#define FAULT                                   ((FAULT_Type*) FAULT_BASE)                                        /* 0x5C2E0000 */
#define FAULT_STRUCT0                           ((FAULT_STRUCT_Type*) &FAULT->STRUCT[0])                          /* 0x5C2E0000 */
#define FAULT_STRUCT1                           ((FAULT_STRUCT_Type*) &FAULT->STRUCT[1])                          /* 0x5C2E0100 */
#define FAULT_STRUCT2                           ((FAULT_STRUCT_Type*) &FAULT->STRUCT[2])                          /* 0x5C2E0200 */

/*******************************************************************************
*                                     SRSS
*******************************************************************************/

#define SRSS_BASE                               0x5C400000UL
#define SRSS                                    ((SRSS_Type*) SRSS_BASE)                                          /* 0x5C400000 */
#define PWRCTL_MAIN_HV                          ((PWRCTL_MAIN_HV_Type*) &SRSS->PWRCTL_MAIN_HV_STRUCT)             /* 0x5C400000 */
#define PWRCTL_MAIN_HV_HIBERNATE                ((PWRCTL_MAIN_HV_HIBERNATE_Type*) &SRSS->PWRCTL_MAIN_HV_STRUCT.HIBERNATE) /* 0x5C400100 */
#define PMU_MAIN                                ((PMU_MAIN_Type*) &SRSS->PMU_MAIN_STRUCT)                         /* 0x5C400200 */
#define RSTCTL_MAIN_HV                          ((RSTCTL_MAIN_HV_Type*) &SRSS->RSTCTL_MAIN_HV_STRUCT)             /* 0x5C400700 */
#define PILO_MAIN                               ((PILO_MAIN_Type*) &SRSS->PILO_MAIN_STRUCT)                       /* 0x5C400900 */
#define WCO_MAIN                                ((WCO_MAIN_Type*) &SRSS->WCO_MAIN_STRUCT)                         /* 0x5C400A00 */
#define RTC_MAIN                                ((RTC_MAIN_Type*) &SRSS->RTC_MAIN_STRUCT)                         /* 0x5C400B00 */
#define RTC_MAIN_RTC_ALARM0                     ((RTC_MAIN_RTC_ALARM_Type*) &SRSS->RTC_MAIN_STRUCT.RTC_ALARM[0])  /* 0x5C400B20 */
#define RTC_MAIN_RTC_ALARM1                     ((RTC_MAIN_RTC_ALARM_Type*) &SRSS->RTC_MAIN_STRUCT.RTC_ALARM[1])  /* 0x5C400B30 */
#define WDT_MAIN0                               ((WDT_MAIN_Type*) &SRSS->WDT_MAIN_STRUCT[0])                      /* 0x5C400C00 */
#define WDT_MAIN1                               ((WDT_MAIN_Type*) &SRSS->WDT_MAIN_STRUCT[1])                      /* 0x5C400C40 */
#define SUPCTL_MAIN_HV                          ((SUPCTL_MAIN_HV_Type*) &SRSS->SUPCTL_MAIN_HV_STRUCT)             /* 0x5C400E00 */
#define PMU_AUX                                 ((PMU_AUX_Type*) &SRSS->PMU_AUX_STRUCT)                           /* 0x5C402200 */
#define SUPCTL_AUX_HV                           ((SUPCTL_AUX_HV_Type*) &SRSS->SUPCTL_AUX_HV_STRUCT)               /* 0x5C402E00 */
#define OPMAC_MAIN                              ((OPMAC_MAIN_Type*) &SRSS->OPMAC_MAIN_STRUCT)                     /* 0x5C404000 */
#define OPMAC_MAIN_DEVICE0                      ((OPMAC_MAIN_DEVICE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[0])    /* 0x5C404000 */
#define OPMAC_MAIN_DEVICE1                      ((OPMAC_MAIN_DEVICE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[1])    /* 0x5C404020 */
#define OPMAC_MAIN_DEVICE2                      ((OPMAC_MAIN_DEVICE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[2])    /* 0x5C404040 */
#define OPMAC_MAIN_DEVICE3                      ((OPMAC_MAIN_DEVICE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[3])    /* 0x5C404060 */
#define OPMAC_MAIN_DEVICE0_DECODE0              ((OPMAC_MAIN_DEVICE_DECODE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[0].DECODE[0]) /* 0x5C404000 */
#define OPMAC_MAIN_DEVICE0_DECODE1              ((OPMAC_MAIN_DEVICE_DECODE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[0].DECODE[1]) /* 0x5C404004 */
#define OPMAC_MAIN_DEVICE0_DECODE2              ((OPMAC_MAIN_DEVICE_DECODE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[0].DECODE[2]) /* 0x5C404008 */
#define OPMAC_MAIN_DEVICE1_DECODE0              ((OPMAC_MAIN_DEVICE_DECODE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[1].DECODE[0]) /* 0x5C404020 */
#define OPMAC_MAIN_DEVICE1_DECODE1              ((OPMAC_MAIN_DEVICE_DECODE_Type*) &SRSS->OPMAC_MAIN_STRUCT.DEVICE[1].DECODE[1]) /* 0x5C404024 */
#define CLKCTL_MAIN                             ((CLKCTL_MAIN_Type*) &SRSS->CLKCTL_MAIN_STRUCT)                   /* 0x5C404400 */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN             ((CLKCTL_MAIN_CLKCTL_ACT_MAIN_Type*) &SRSS->CLKCTL_MAIN_STRUCT.CLKCTL_ACT_MAIN) /* 0x5C404600 */
#define DTS_MAIN                                ((DTS_MAIN_Type*) &SRSS->DTS_MAIN_STRUCT)                         /* 0x5C404800 */
#define DTS_MAIN_DVS_MAIN0                      ((DTS_MAIN_DVS_MAIN_Type*) &SRSS->DTS_MAIN_STRUCT.DVS_MAIN[0])    /* 0x5C404840 */
#define RSTCTL_MAIN_LV                          ((RSTCTL_MAIN_LV_Type*) &SRSS->RSTCTL_MAIN_LV_STRUCT)             /* 0x5C404900 */
#define COREANA_MAIN_LV                         ((COREANA_MAIN_LV_Type*) &SRSS->COREANA_MAIN_LV_STRUCT)           /* 0x5C404A00 */
#define SUPCTL_MAIN_LV                          ((SUPCTL_MAIN_LV_Type*) &SRSS->SUPCTL_MAIN_LV_STRUCT)             /* 0x5C404B00 */
#define DPLL_LP_MAIN0                           ((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[0])                     /* 0x5C404C00 */
#define DPLL_LP_AUX0                            ((DPLL_LP_AUX_Type*) &SRSS->DPLL_LP_AUX[0])                       /* 0x5C406C00 */
#define PWRCTL_MAIN_LV_REG                      ((PWRCTL_MAIN_LV_REG_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT)     /* 0x5C420000 */
#define PWRCTL_MAIN_LV_REG_PPU                  ((PWRCTL_MAIN_LV_REG_PPU_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PPU) /* 0x5C420000 */
#define PWRCTL_MAIN_LV_REG_PDC_MAIN             ((PWRCTL_MAIN_LV_REG_PDC_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDC_MAIN) /* 0x5C421000 */
#define PWRCTL_MAIN_LV_REG_PDCM0                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[0]) /* 0x5C421200 */
#define PWRCTL_MAIN_LV_REG_PDCM1                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[1]) /* 0x5C421210 */
#define PWRCTL_MAIN_LV_REG_PDCM2                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[2]) /* 0x5C421220 */
#define PWRCTL_MAIN_LV_REG_PDCM3                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[3]) /* 0x5C421230 */
#define PWRCTL_MAIN_LV_REG_PDCM4                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[4]) /* 0x5C421240 */
#define PWRCTL_MAIN_LV_REG_PDCM5                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[5]) /* 0x5C421250 */
#define PWRCTL_MAIN_LV_REG_PDCM6                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[6]) /* 0x5C421260 */
#define PWRCTL_MAIN_LV_REG_PDCM7                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[7]) /* 0x5C421270 */
#define PWRCTL_MAIN_LV_REG_PDCM8                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[8]) /* 0x5C421280 */
#define PWRCTL_MAIN_LV_REG_PDCM9                ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[9]) /* 0x5C421290 */
#define PWRCTL_MAIN_LV_REG_PDCM10               ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[10]) /* 0x5C4212A0 */
#define PWRCTL_MAIN_LV_REG_PDCM11               ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[11]) /* 0x5C4212B0 */
#define PWRCTL_MAIN_LV_REG_PDCM12               ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[12]) /* 0x5C4212C0 */
#define PWRCTL_MAIN_LV_REG_PDCM13               ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[13]) /* 0x5C4212D0 */
#define PWRCTL_MAIN_LV_REG_PDCM14               ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[14]) /* 0x5C4212E0 */
#define PWRCTL_MAIN_LV_REG_PDCM15               ((PWRCTL_MAIN_LV_REG_PDCM_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PDCM[15]) /* 0x5C4212F0 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP0        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[0]) /* 0x5C421400 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP1        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[1]) /* 0x5C421410 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP2        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[2]) /* 0x5C421420 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP3        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[3]) /* 0x5C421430 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP4        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[4]) /* 0x5C421440 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP5        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[5]) /* 0x5C421450 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP6        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[6]) /* 0x5C421460 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP7        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[7]) /* 0x5C421470 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP8        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[8]) /* 0x5C421480 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP9        ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[9]) /* 0x5C421490 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP10       ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[10]) /* 0x5C4214A0 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP11       ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[11]) /* 0x5C4214B0 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP12       ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[12]) /* 0x5C4214C0 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP13       ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[13]) /* 0x5C4214D0 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP14       ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[14]) /* 0x5C4214E0 */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP15       ((PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.RESOURCE_MAP[15]) /* 0x5C4214F0 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN0            ((PWRCTL_MAIN_LV_REG_PIK_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[0]) /* 0x5C422000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN1            ((PWRCTL_MAIN_LV_REG_PIK_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[1]) /* 0x5C424000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN2            ((PWRCTL_MAIN_LV_REG_PIK_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[2]) /* 0x5C426000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN0_PPU_PIK    ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[0].PPU_PIK) /* 0x5C422000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN1_PPU_PIK    ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[1].PPU_PIK) /* 0x5C424000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN2_PPU_PIK    ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[2].PPU_PIK) /* 0x5C426000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN0_PPU_PIK_PPU ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[0].PPU_PIK.PPU) /* 0x5C422000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN1_PPU_PIK_PPU ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[1].PPU_PIK.PPU) /* 0x5C424000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN2_PPU_PIK_PPU ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[2].PPU_PIK.PPU) /* 0x5C426000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN0_PD_CTRL_PIK ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[0].PD_CTRL_PIK) /* 0x5C423000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN1_PD_CTRL_PIK ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[1].PD_CTRL_PIK) /* 0x5C425000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN2_PD_CTRL_PIK ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[2].PD_CTRL_PIK) /* 0x5C427000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN0_PD_CTRL_PIK_PDC_MAIN ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[0].PD_CTRL_PIK.PDC_MAIN) /* 0x5C423000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN1_PD_CTRL_PIK_PDC_MAIN ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[1].PD_CTRL_PIK.PDC_MAIN) /* 0x5C425000 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN2_PD_CTRL_PIK_PDC_MAIN ((PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_Type*) &SRSS->PWRCTL_MAIN_LV_REG_STRUCT.PIK_MAIN[2].PD_CTRL_PIK.PDC_MAIN) /* 0x5C427000 */

/*******************************************************************************
*                                   DEBUG600
*******************************************************************************/

#define DEBUG600_BASE                           0x5C440000UL
#define DEBUG600                                ((DEBUG600_Type*) DEBUG600_BASE)                                  /* 0x5C440000 */

/*******************************************************************************
*                                    RRAMC
*******************************************************************************/

#define RRAMC0_BASE                             0x5C600000UL
#define RRAMC0                                  ((RRAMC_Type*) RRAMC0_BASE)                                       /* 0x5C600000 */
#define RRAMC0_RRAM_EXTRA_AREA                  ((RRAMC_RRAM_EXTRA_AREA_Type*) &RRAMC0->RRAM_EXTRA_AREA)          /* 0x5C600000 */
#define RRAMC0_RRAMC0                           ((RRAMC_RRAMC_Type*) &RRAMC0->RRAMC[0])                           /* 0x5C700000 */
#define RRAMC0_MPC0                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[0])                               /* 0x5C710000 */
#define RRAMC0_MPC1                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[1])                               /* 0x5C711000 */
#define RRAMC0_MPC2                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[2])                               /* 0x5C712000 */
#define RRAMC0_MPC3                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[3])                               /* 0x5C713000 */
#define RRAMC0_MPC4                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[4])                               /* 0x5C714000 */
#define RRAMC0_MPC5                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[5])                               /* 0x5C715000 */
#define RRAMC0_MPC6                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[6])                               /* 0x5C716000 */
#define RRAMC0_MPC7                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[7])                               /* 0x5C717000 */
#define RRAMC0_MPC8                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[8])                               /* 0x5C718000 */
#define RRAMC0_MPC9                             ((RRAMC_MPC_Type*) &RRAMC0->MPC[9])                               /* 0x5C719000 */
#define RRAMC0_MPC10                            ((RRAMC_MPC_Type*) &RRAMC0->MPC[10])                              /* 0x5C71A000 */
#define RRAMC0_MPC11                            ((RRAMC_MPC_Type*) &RRAMC0->MPC[11])                              /* 0x5C71B000 */
#define RRAMC0_MPC12                            ((RRAMC_MPC_Type*) &RRAMC0->MPC[12])                              /* 0x5C71C000 */
#define RRAMC0_MPC13                            ((RRAMC_MPC_Type*) &RRAMC0->MPC[13])                              /* 0x5C71D000 */
#define RRAMC0_MPC14                            ((RRAMC_MPC_Type*) &RRAMC0->MPC[14])                              /* 0x5C71E000 */
#define RRAMC0_MPC15                            ((RRAMC_MPC_Type*) &RRAMC0->MPC[15])                              /* 0x5C71F000 */
#define RRAMC0_RRAM_SFR0                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[0])                     /* 0x5C720000 */
#define RRAMC0_RRAM_SFR1                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[1])                     /* 0x5C721000 */
#define RRAMC0_RRAM_SFR2                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[2])                     /* 0x5C722000 */
#define RRAMC0_RRAM_SFR3                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[3])                     /* 0x5C723000 */
#define RRAMC0_RRAM_SFR4                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[4])                     /* 0x5C724000 */
#define RRAMC0_RRAM_SFR5                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[5])                     /* 0x5C725000 */
#define RRAMC0_RRAM_SFR6                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[6])                     /* 0x5C726000 */
#define RRAMC0_RRAM_SFR7                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[7])                     /* 0x5C727000 */
#define RRAMC0_RRAM_SFR8                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[8])                     /* 0x5C728000 */
#define RRAMC0_RRAM_SFR9                        ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[9])                     /* 0x5C729000 */
#define RRAMC0_RRAM_SFR10                       ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[10])                    /* 0x5C72A000 */
#define RRAMC0_RRAM_SFR11                       ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[11])                    /* 0x5C72B000 */
#define RRAMC0_RRAM_SFR12                       ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[12])                    /* 0x5C72C000 */
#define RRAMC0_RRAM_SFR13                       ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[13])                    /* 0x5C72D000 */
#define RRAMC0_RRAM_SFR14                       ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[14])                    /* 0x5C72E000 */
#define RRAMC0_RRAM_SFR15                       ((RRAMC_RRAM_SFR_Type*) &RRAMC0->RRAM_SFR[15])                    /* 0x5C72F000 */

/*******************************************************************************
*                                    HSIOM
*******************************************************************************/

#define HSIOM_BASE                              0x5C800000UL
#define HSIOM                                   ((HSIOM_Type*) HSIOM_BASE)                                        /* 0x5C800000 */
#define HSIOM_PRT0                              ((HSIOM_PRT_Type*) &HSIOM->PRT[0])                                /* 0x5C800000 */
#define HSIOM_PRT1                              ((HSIOM_PRT_Type*) &HSIOM->PRT[1])                                /* 0x5C800010 */
#define HSIOM_PRT2                              ((HSIOM_PRT_Type*) &HSIOM->PRT[2])                                /* 0x5C800020 */
#define HSIOM_PRT3                              ((HSIOM_PRT_Type*) &HSIOM->PRT[3])                                /* 0x5C800030 */
#define HSIOM_PRT4                              ((HSIOM_PRT_Type*) &HSIOM->PRT[4])                                /* 0x5C800040 */
#define HSIOM_PRT5                              ((HSIOM_PRT_Type*) &HSIOM->PRT[5])                                /* 0x5C800050 */
#define HSIOM_SEC_PRT0                          ((HSIOM_SEC_PRT_Type*) &HSIOM->SEC_PRT[0])                        /* 0x5C801000 */
#define HSIOM_SEC_PRT1                          ((HSIOM_SEC_PRT_Type*) &HSIOM->SEC_PRT[1])                        /* 0x5C801010 */
#define HSIOM_SEC_PRT2                          ((HSIOM_SEC_PRT_Type*) &HSIOM->SEC_PRT[2])                        /* 0x5C801020 */
#define HSIOM_SEC_PRT3                          ((HSIOM_SEC_PRT_Type*) &HSIOM->SEC_PRT[3])                        /* 0x5C801030 */
#define HSIOM_SEC_PRT4                          ((HSIOM_SEC_PRT_Type*) &HSIOM->SEC_PRT[4])                        /* 0x5C801040 */
#define HSIOM_SEC_PRT5                          ((HSIOM_SEC_PRT_Type*) &HSIOM->SEC_PRT[5])                        /* 0x5C801050 */
#define HSIOM_CFG                               ((HSIOM_CFG_Type*) &HSIOM->CFG)                                   /* 0x5C802000 */

/*******************************************************************************
*                                     GPIO
*******************************************************************************/

#define GPIO_BASE                               0x5C810000UL
#define GPIO                                    ((GPIO_Type*) GPIO_BASE)                                          /* 0x5C810000 */
#define GPIO_PRT0                               ((GPIO_PRT_Type*) &GPIO->PRT[0])                                  /* 0x5C810000 */
#define GPIO_PRT1                               ((GPIO_PRT_Type*) &GPIO->PRT[1])                                  /* 0x5C810080 */
#define GPIO_PRT2                               ((GPIO_PRT_Type*) &GPIO->PRT[2])                                  /* 0x5C810100 */
#define GPIO_PRT3                               ((GPIO_PRT_Type*) &GPIO->PRT[3])                                  /* 0x5C810180 */
#define GPIO_PRT4                               ((GPIO_PRT_Type*) &GPIO->PRT[4])                                  /* 0x5C810200 */
#define GPIO_PRT5                               ((GPIO_PRT_Type*) &GPIO->PRT[5])                                  /* 0x5C810280 */
#define GPIO_SUPPLY_INTERRUPT                   ((GPIO_SUPPLY_INTERRUPT_Type*) &GPIO->SUPPLY_INTERRUPT)           /* 0x5C814000 */

/*******************************************************************************
*                                    CANFD
*******************************************************************************/

#define CANFD0_BASE                             0x5C840000UL
#define CANFD0                                  ((CANFD_Type*) CANFD0_BASE)                                       /* 0x5C840000 */
#define CANFD0_CH0                              ((CANFD_CH_Type*) &CANFD0->CH[0])                                 /* 0x5C840000 */
#define CANFD0_CH1                              ((CANFD_CH_Type*) &CANFD0->CH[1])                                 /* 0x5C840200 */
#define CANFD0_CH0_M_TTCAN                      ((CANFD_CH_M_TTCAN_Type*) &CANFD0->CH[0].M_TTCAN)                 /* 0x5C840000 */
#define CANFD0_CH1_M_TTCAN                      ((CANFD_CH_M_TTCAN_Type*) &CANFD0->CH[1].M_TTCAN)                 /* 0x5C840200 */

/*******************************************************************************
*                                    TCPWM
*******************************************************************************/

#define TCPWM0_BASE                             0x5C8A0000UL
#define TCPWM0                                  ((TCPWM_Type*) TCPWM0_BASE)                                       /* 0x5C8A0000 */
#define TCPWM0_GRP0                             ((TCPWM_GRP_Type*) &TCPWM0->GRP[0])                               /* 0x5C8A0000 */
#define TCPWM0_GRP1                             ((TCPWM_GRP_Type*) &TCPWM0->GRP[1])                               /* 0x5C8A8000 */
#define TCPWM0_GRP0_CNT0                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[0].CNT[0])                    /* 0x5C8A0000 */
#define TCPWM0_GRP0_CNT1                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[0].CNT[1])                    /* 0x5C8A0080 */
#define TCPWM0_GRP1_CNT0                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[0])                    /* 0x5C8A8000 */
#define TCPWM0_GRP1_CNT1                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[1])                    /* 0x5C8A8080 */
#define TCPWM0_GRP1_CNT2                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[2])                    /* 0x5C8A8100 */
#define TCPWM0_GRP1_CNT3                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[3])                    /* 0x5C8A8180 */
#define TCPWM0_GRP1_CNT4                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[4])                    /* 0x5C8A8200 */
#define TCPWM0_GRP1_CNT5                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[5])                    /* 0x5C8A8280 */
#define TCPWM0_GRP1_CNT6                        ((TCPWM_GRP_CNT_Type*) &TCPWM0->GRP[1].CNT[6])                    /* 0x5C8A8300 */

/*******************************************************************************
*                                     SCB
*******************************************************************************/

#define SCB0_BASE                               0x5C990000UL
#define SCB1_BASE                               0x5C9A0000UL
#define SCB2_BASE                               0x5C9B0000UL
#define SCB3_BASE                               0x5C9C0000UL
#define SCB4_BASE                               0x5C9D0000UL
#define SCB0                                    ((CySCB_Type*) SCB0_BASE)                                         /* 0x5C990000 */
#define SCB1                                    ((CySCB_Type*) SCB1_BASE)                                         /* 0x5C9A0000 */
#define SCB2                                    ((CySCB_Type*) SCB2_BASE)                                         /* 0x5C9B0000 */
#define SCB3                                    ((CySCB_Type*) SCB3_BASE)                                         /* 0x5C9C0000 */
#define SCB4                                    ((CySCB_Type*) SCB4_BASE)                                         /* 0x5C9D0000 */

/*******************************************************************************
*                                     SMIF
*******************************************************************************/

#define SMIF0_BASE                              0x5CC00000UL
#define SMIF0                                   ((SMIF_STRUCT_Type*) SMIF0_BASE)                                  /* 0x5CC00000 */
#define SMIF0_SMIF_CRYPTO0                      ((SMIF_SMIF_CRYPTO_Type*) &SMIF0->SMIF_CRYPTO_BLOCK[0])           /* 0x5CC00200 */
#define SMIF0_DEVICE0                           ((SMIF_DEVICE_Type*) &SMIF0->DEVICE[0])                           /* 0x5CC00800 */
#define SMIF0_DEVICE1                           ((SMIF_DEVICE_Type*) &SMIF0->DEVICE[1])                           /* 0x5CC00880 */
#define SMIF0_MPC0                              ((SMIF_MPC_Type*) &SMIF0->MPC[0])                                 /* 0x5CC01000 */

/*******************************************************************************
*                                     ASAR
*******************************************************************************/

#define ASAR_BASE                               0x5CC10000UL
#define ASAR                                    ((ASAR_Type*) ASAR_BASE)                                          /* 0x5CC10000 */
#define ASAR_CFG                                ((ASAR_CFG_Type*) &ASAR->CFG)                                     /* 0x5CC10400 */
#define ASAR_FIFO                               ((ASAR_FIFO_Type*) &ASAR->FIFO)                                   /* 0x5CC12000 */
#define ASAR_AFE                                ((ASAR_AFE_Type*) &ASAR->AFE)                                     /* 0x5CC14000 */
#define ASAR_TR_TIMER                           ((ASAR_TR_TIMER_Type*) &ASAR->TR_TIMER)                           /* 0x5CC14800 */

/*******************************************************************************
*                                    SARADC
*******************************************************************************/

#define SARADC_BASE                             0x5CC18000UL
#define SARADC                                  ((SARADC_Type*) SARADC_BASE)                                      /* 0x5CC18000 */

/*******************************************************************************
*                                     PDM
*******************************************************************************/

#define PDM0_BASE                               0x5CC30000UL
#define PDM0                                    ((PDM_Type*) PDM0_BASE)                                           /* 0x5CC30000 */
#define PDM0_CH0                                ((PDM_CH_Type*) &PDM0->CH[0])                                     /* 0x5CC38000 */
#define PDM0_CH1                                ((PDM_CH_Type*) &PDM0->CH[1])                                     /* 0x5CC38100 */

/*******************************************************************************
*                                     TDM
*******************************************************************************/

#define TDM0_BASE                               0x5CC40000UL
#define TDM0                                    ((TDM_Type*) TDM0_BASE)                                           /* 0x5CC40000 */
#define TDM0_TDM_STRUCT0                        ((TDM_TDM_STRUCT_Type*) &TDM0->TDM_STRUCT[0])                     /* 0x5CC48000 */
#define TDM0_TDM_STRUCT0_TDM_TX_STRUCT          ((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type*) &TDM0->TDM_STRUCT[0].TDM_TX_STRUCT) /* 0x5CC48000 */
#define TDM0_TDM_STRUCT0_TDM_RX_STRUCT          ((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type*) &TDM0->TDM_STRUCT[0].TDM_RX_STRUCT) /* 0x5CC48100 */

/*******************************************************************************
*                                     SVGS
*******************************************************************************/

#define SVGS_BASE                               0x5CC50000UL
#define SVGS                                    ((SVGS_Type*) SVGS_BASE)                                          /* 0x5CC50000 */
#define SVGS_SVGS_MAIN                          ((SVGS_SVGS_MAIN_Type*) &SVGS->SVGS_MAIN)                         /* 0x5CC50000 */

/*******************************************************************************
*                                    CRYPTO
*******************************************************************************/

#define CRYPTO_BASE                             0x5E000000UL
#define CRYPTO                                  ((CRYPTO_V2_Type*) CRYPTO_BASE)                                   /* 0x5E000000 */

/*******************************************************************************
*                                    MXTRNG
*******************************************************************************/

#define MXTRNG_BASE                             0x5E010000UL
#define MXTRNG                                  ((MXTRNG_Type*) MXTRNG_BASE)                                      /* 0x5E010000 */
#define MXTRNG_USERNORMAL                       ((MXTRNG_USERNORMAL_Type*) &MXTRNG->USERNORMAL)                   /* 0x5E010000 */
#define MXTRNG_USERSECURE                       ((MXTRNG_USERSECURE_Type*) &MXTRNG->USERSECURE)                   /* 0x5E011000 */

/*******************************************************************************
*                                    MXAES
*******************************************************************************/

#define MXAES_BASE                              0x5E020000UL
#define MXAES                                   ((MXAES_Type*) MXAES_BASE)                                        /* 0x5E020000 */
#define MXAES_UNMASKED_USER_RANGE               ((MXAES_UNMASKED_USER_RANGE_Type*) &MXAES->UNMASKED_USER_RANGE)   /* 0x5E020000 */
#define MXAES_MASKED_USER_RANGE                 ((MXAES_MASKED_USER_RANGE_Type*) &MXAES->MASKED_USER_RANGE)       /* 0x5E021000 */

/*******************************************************************************
*                                   MXACE64
*******************************************************************************/

#define MXACE64_BASE                            0x5E040000UL
#define MXACE64                                 ((MXACE64_Type*) MXACE64_BASE)                                    /* 0x5E040000 */
#define MXACE64_STATUS_AND_CONTROL              ((MXACE64_STATUS_AND_CONTROL_Type*) &MXACE64->STATUS_AND_CONTROL) /* 0x5E040000 */

/** \} PSB3112 */

#endif /* _PSB3112_S_H_ */


/* [] END OF FILE */
