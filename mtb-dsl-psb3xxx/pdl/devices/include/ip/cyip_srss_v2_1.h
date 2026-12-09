/***************************************************************************//**
* SRSS IP definitions
*
********************************************************************************
* \copyright
* (c) 2016-2026, Infineon Technologies AG or an affiliate of
* Infineon Technologies AG.
*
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

#ifndef _CYIP_SRSS_V2_1_H_
#define _CYIP_SRSS_V2_1_H_

#include "cyip_headers.h"

/*******************************************************************************
*                                     SRSS
*******************************************************************************/

#define PWRCTL_MAIN_HV_HIBERNATE_SECTION_SIZE   0x00000100UL
#define PWRCTL_MAIN_HV_SECTION_SIZE             0x00000200UL
#define PMU_MAIN_SECTION_SIZE                   0x00000100UL
#define ECO_MAIN_SECTION_SIZE                   0x00000020UL
#define IMO_MAIN_SECTION_SIZE                   0x00000020UL
#define RSTCTL_MAIN_HV_SECTION_SIZE             0x00000020UL
#define ILO_MAIN_SECTION_SIZE                   0x00000020UL
#define PILO_MAIN_SECTION_SIZE                  0x00000020UL
#define WCO_MAIN_SECTION_SIZE                   0x00000020UL
#define RTC_MAIN_RTC_ALARM_SECTION_SIZE         0x00000010UL
#define RTC_MAIN_CSV_RTC_SECTION_SIZE           0x00000020UL
#define RTC_MAIN_SECTION_SIZE                   0x00000100UL
#define WDT_MAIN_SECTION_SIZE                   0x00000040UL
#define SUPCTL_MAIN_HV_SECTION_SIZE             0x00000100UL
#define PMU_AUX_SECTION_SIZE                    0x00000100UL
#define ECO_AUX_SECTION_SIZE                    0x00000020UL
#define SUPCTL_AUX_HV_SECTION_SIZE              0x00000100UL
#define OPMAC_MAIN_DEVICE_DECODE_SECTION_SIZE   0x00000004UL
#define OPMAC_MAIN_DEVICE_SECTION_SIZE          0x00000020UL
#define OPMAC_MAIN_SECTION_SIZE                 0x00000200UL
#define CLKCTL_MAIN_CSV_LF_CSV_SECTION_SIZE     0x00000010UL
#define CLKCTL_MAIN_CSV_LF_SECTION_SIZE         0x00000010UL
#define CLKCTL_MAIN_CSV_PILO_CSV_SECTION_SIZE   0x00000010UL
#define CLKCTL_MAIN_CSV_PILO_SECTION_SIZE       0x00000010UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_SECTION_SIZE 0x00000010UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_SECTION_SIZE 0x00000010UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_SECTION_SIZE 0x00000010UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_SECTION_SIZE 0x00000100UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_SECTION_SIZE 0x00000200UL
#define CLKCTL_MAIN_SECTION_SIZE                0x00000400UL
#define DTS_MAIN_DVS_MAIN_SECTION_SIZE          0x00000020UL
#define DTS_MAIN_SECTION_SIZE                   0x00000100UL
#define RSTCTL_MAIN_LV_SECTION_SIZE             0x00000020UL
#define COREANA_MAIN_LV_SECTION_SIZE            0x00000020UL
#define SUPCTL_MAIN_LV_SECTION_SIZE             0x00000020UL
#define DPLL_LP_MAIN_SECTION_SIZE               0x00000020UL
#define DPLL_HP_MAIN_SECTION_SIZE               0x00000080UL
#define MCWDT_MAIN_SECTION_SIZE                 0x00000040UL
#define DPLL_LP_AUX_SECTION_SIZE                0x00000020UL
#define PWRCTL_MAIN_LV_REG_PPU_SECTION_SIZE     0x00001000UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_SECTION_SIZE 0x00000020UL
#define PWRCTL_MAIN_LV_REG_PDCM_SECTION_SIZE    0x00000010UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_SECTION_SIZE 0x00000010UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_SECTION_SIZE 0x00001000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_SECTION_SIZE 0x00001000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_SECTION_SIZE 0x00000020UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_SECTION_SIZE 0x00000020UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_SECTION_SIZE 0x00002000UL
#define PWRCTL_MAIN_LV_REG_SECTION_SIZE         0x00010000UL
#define SRSS_SECTION_SIZE                       0x00040000UL

/**
  * \brief Hibernate Control Registers (PWRCTL_MAIN_HV_HIBERNATE)
  */
typedef struct {
  __IOM uint32_t PWR_HIBERNATE;                 /*!< 0x00000000 HIBERNATE Mode Register */
  __IOM uint32_t PWR_FREEZE;                    /*!< 0x00000004 FREEZE Register */
  __IOM uint32_t PWR_HIB_WAKE_CTL;              /*!< 0x00000008 Hibernate Wakeup Mask Register */
  __IOM uint32_t PWR_HIB_WAKE_CTL2;             /*!< 0x0000000C Hibernate Wakeup Polarity Register */
  __IOM uint32_t PWR_HIB_WAKE_CAUSE;            /*!< 0x00000010 Hibernate Wakeup Cause Register */
  __IOM uint32_t PWR_HIB_WAKE2_CTL;             /*!< 0x00000014 Hibernate Wakeup2 Mask Register */
  __IOM uint32_t PWR_HIB_WAKE2_CAUSE;           /*!< 0x00000018 Hibernate Wakeup2 Cause Register */
   __IM uint32_t RESERVED[25];
  __IOM uint32_t PWR_HIB_DATA[32];              /*!< 0x00000080 Hibernate Data Register */
} PWRCTL_MAIN_HV_HIBERNATE_Type;                /*!< Size = 256 (0x100) */

/**
  * \brief Power Control Registers (PWRCTL_MAIN_HV)
  */
typedef struct {
  __IOM uint32_t PWR_CTL2;                      /*!< 0x00000000 Power Mode Control 2 */
   __IM uint32_t RESERVED[63];
        PWRCTL_MAIN_HV_HIBERNATE_Type HIBERNATE; /*!< 0x00000100 Hibernate Control Registers */
} PWRCTL_MAIN_HV_Type;                          /*!< Size = 512 (0x200) */

/**
  * \brief PMU Registers (PMU_MAIN)
  */
typedef struct {
  __IOM uint32_t PWR_VOLTAGE_TABLE_0;           /*!< 0x00000000 PMU Voltage Table Register 0 */
  __IOM uint32_t PWR_VOLTAGE_TABLE_1;           /*!< 0x00000004 PMU Voltage Table Register 1 */
  __IOM uint32_t PWR_VOLTAGE_TABLE_2;           /*!< 0x00000008 PMU Voltage Table Register 2 */
  __IOM uint32_t PWR_VOLTAGE_TABLE_3;           /*!< 0x0000000C PMU Voltage Table Register 3 */
  __IOM uint32_t PWR_VOLTAGE_TABLE_4;           /*!< 0x00000010 PMU Voltage Table Register 4 */
  __IOM uint32_t PWR_SLEEP_TARGET;              /*!< 0x00000014 PMU Sleep Target Settings */
  __IOM uint32_t PWR_SENSE_CONTROL;             /*!< 0x00000018 PMU Voltage Sense Control */
   __IM uint32_t RESERVED[5];
  __IOM uint32_t PWR_SR_THRESHOLD;              /*!< 0x00000030 SR Thresholds */
  __IOM uint32_t PWR_SR_DTS;                    /*!< 0x00000034 SR DTS */
  __IOM uint32_t PWR_SRFREQ_WL_A;               /*!< 0x00000038 SR Frequency Control, WLAN A-channel */
  __IOM uint32_t PWR_SRFREQ_WL_B;               /*!< 0x0000003C SR Frequency Control, WLAN B-channel */
  __IOM uint32_t PWR_SRFREQ_BT_A;               /*!< 0x00000040 SR Frequency Control, BT A-channel */
  __IOM uint32_t PWR_SRFREQ_BT_B;               /*!< 0x00000044 SR Frequency Control, BT B-channel */
  __IOM uint32_t PWR_SRFREQ_DEFAULT;            /*!< 0x00000048 SR Frequency Control Defaults */
  __IOM uint32_t PWR_SRFREQ_PRIORITY;           /*!< 0x0000004C SR Frequency Control Priority */
   __IM uint32_t RESERVED1[4];
  __IOM uint32_t PWR_RETLDO_0;                  /*!< 0x00000060 RETLDO Register 0 */
  __IOM uint32_t PWR_RETLDO_1;                  /*!< 0x00000064 RETLDO Register 1 */
  __IOM uint32_t PWR_RETLDO_2;                  /*!< 0x00000068 RETLDO Register 2 */
  __IOM uint32_t PWR_SRAMLDO;                   /*!< 0x0000006C SRAMLDO Register */
  __IOM uint32_t PWR_MISCLDO1_0;                /*!< 0x00000070 MISCLDO1 Register 0 */
  __IOM uint32_t PWR_MISCLDO1_1;                /*!< 0x00000074 MISCLDO1 Register 1 */
  __IOM uint32_t PWR_MISCLDO1_2;                /*!< 0x00000078 MISCLDO1 Register 2 */
  __IOM uint32_t PWR_MISCLDO2_0;                /*!< 0x0000007C MISCLDO2 Register 0 */
  __IOM uint32_t PWR_MISCLDO2_1;                /*!< 0x00000080 MISCLDO2 Register 1 */
  __IOM uint32_t PWR_MISCLDO2_2;                /*!< 0x00000084 MISCLDO2 Register 2 */
  __IOM uint32_t PWR_MISCLDO3_0;                /*!< 0x00000088 MISCLDO3 Register 0 */
  __IOM uint32_t PWR_MISCLDO3_1;                /*!< 0x0000008C MISCLDO3 Register 1 */
  __IOM uint32_t PWR_MISCLDO3_2;                /*!< 0x00000090 MISCLDO3 Register 2 */
   __IM uint32_t RESERVED2[7];
  __IOM uint32_t PWR_PALDO_WL_0;                /*!< 0x000000B0 PALDO control #0 for WLAN */
  __IOM uint32_t PWR_PALDO_WL_1;                /*!< 0x000000B4 PALDO control #1 for WLAN */
  __IOM uint32_t PWR_PALDO_WL_2;                /*!< 0x000000B8 PALDO control #2 for WLAN */
  __IOM uint32_t PWR_PALDO_DEFAULT;             /*!< 0x000000BC PALDO default */
  __IOM uint32_t PWR_BTLDO_WL_0;                /*!< 0x000000C0 BTLDO control #0 for WLAN */
  __IOM uint32_t PWR_BTLDO_WL_1;                /*!< 0x000000C4 BTLDO control #1 for WLAN */
  __IOM uint32_t PWR_BTLDO_WL_2;                /*!< 0x000000C8 BTLDO control #2 for WLAN */
  __IOM uint32_t PWR_BTLDO_BT_0;                /*!< 0x000000CC BTLDO control #0 for BT */
  __IOM uint32_t PWR_BTLDO_BT_1;                /*!< 0x000000D0 BTLDO control #1 for BT */
  __IOM uint32_t PWR_BTLDO_BT_2;                /*!< 0x000000D4 BTLDO control #2 for BT */
  __IOM uint32_t PWR_BTLDO_DEFAULT;             /*!< 0x000000D8 BTLDO default */
   __IM uint32_t RESERVED3[9];
} PMU_MAIN_Type;                                /*!< Size = 256 (0x100) */

/**
  * \brief ECO Registers (ECO_MAIN)
  */
typedef struct {
  __IOM uint32_t CFG;                           /*!< 0x00000000 ECO Configuration Register */
  __IOM uint32_t CFG2;                          /*!< 0x00000004 ECO Configuration Register 2 */
  __IOM uint32_t CFG3;                          /*!< 0x00000008 ECO Configuration Register 3 */
   __IM uint32_t STATUS;                        /*!< 0x0000000C ECO Status Register */
   __IM uint32_t RESERVED[4];
} ECO_MAIN_Type;                                /*!< Size = 32 (0x20) */

/**
  * \brief IMO Registers (IMO_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_IMO_CONFIG;                /*!< 0x00000000 IMO Configuration */
   __IM uint32_t RESERVED[7];
} IMO_MAIN_Type;                                /*!< Size = 32 (0x20) */

/**
  * \brief Reset Control Registers (RSTCTL_MAIN_HV)
  */
typedef struct {
  __IOM uint32_t RES_CAUSE_EXTEND;              /*!< 0x00000000 Extended Reset Cause Observation Register */
  __IOM uint32_t RTC_RESET;                     /*!< 0x00000004 RTC reset register */
   __OM uint32_t RES_PXRES_CTL;                 /*!< 0x00000008 Programmable XRES Control Register */
   __IM uint32_t RESERVED[5];
} RSTCTL_MAIN_HV_Type;                          /*!< Size = 32 (0x20) */

/**
  * \brief ILO Registers (ILO_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_ILO_CONFIG;                /*!< 0x00000000 ILO Configuration */
  __IOM uint32_t CLK_TRIM_ILO_CTL;              /*!< 0x00000004 ILO Trim Register */
   __IM uint32_t RESERVED[6];
} ILO_MAIN_Type;                                /*!< Size = 32 (0x20) */

/**
  * \brief PILO Registers (PILO_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_PILO_CONFIG;               /*!< 0x00000000 Precision ILO Configuration Register */
   __IM uint32_t CLK_PILO_STATUS;               /*!< 0x00000004 Precision ILO Status Register */
   __IM uint32_t RESERVED[6];
} PILO_MAIN_Type;                               /*!< Size = 32 (0x20) */

/**
  * \brief WCO Registers (WCO_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_WCO_CONFIG;                /*!< 0x00000000 WCO Configuration Register */
   __IM uint32_t CLK_WCO_STATUS;                /*!< 0x00000004 WCO Status Register */
  __IOM uint32_t WCO_INTR;                      /*!< 0x00000008 WCO Interrupt Register */
  __IOM uint32_t WCO_INTR_SET;                  /*!< 0x0000000C WCO Interrupt Set Register */
  __IOM uint32_t WCO_INTR_MASK;                 /*!< 0x00000010 WCO Interrupt Mask Register */
   __IM uint32_t WCO_INTR_MASKED;               /*!< 0x00000014 WCO Interrupt Masked Register */
   __IM uint32_t RESERVED[2];
} WCO_MAIN_Type;                                /*!< Size = 32 (0x20) */

/**
  * \brief RTC Control Registers (RTC_MAIN_RTC_ALARM)
  */
typedef struct {
  __IOM uint32_t ALM_TIME;                      /*!< 0x00000000 Alarm Seconds, Minute, Hours, Day of Week */
  __IOM uint32_t ALM_DATE;                      /*!< 0x00000004 Alarm Day of Month, Month */
   __IM uint32_t RESERVED[2];
} RTC_MAIN_RTC_ALARM_Type;                      /*!< Size = 16 (0x10) */

/**
  * \brief RTC Clock Supervisor registers (RTC_MAIN_CSV_RTC)
  */
typedef struct {
  __IOM uint32_t REF_CTL;                       /*!< 0x00000000 Clock Supervision Reference Control */
  __IOM uint32_t REF_LIMIT;                     /*!< 0x00000004 Clock Supervision Reference Limits */
  __IOM uint32_t MON_CTL;                       /*!< 0x00000008 Clock Supervision Monitor Control */
   __IM uint32_t RESERVED;
  __IOM uint32_t REF_SEL;                       /*!< 0x00000010 Select CSV Reference clock for RTC clock */
   __IM uint32_t RESERVED1[3];
} RTC_MAIN_CSV_RTC_Type;                        /*!< Size = 32 (0x20) */

/**
  * \brief RTC Control Registers (RTC_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_RTC_CONFIG;                /*!< 0x00000000 RTC Clock Configuration Register */
  __IOM uint32_t RTC_RW;                        /*!< 0x00000004 RTC Read Write register */
  __IOM uint32_t CAL_CTL;                       /*!< 0x00000008 Oscillator calibration for absolute frequency */
   __IM uint32_t STATUS;                        /*!< 0x0000000C Status */
  __IOM uint32_t RTC_TIME;                      /*!< 0x00000010 Calendar Seconds, Minutes, Hours, Day of Week */
  __IOM uint32_t RTC_DATE;                      /*!< 0x00000014 Calendar Day of Month, Month,  Year */
   __IM uint32_t RESERVED[2];
        RTC_MAIN_RTC_ALARM_Type RTC_ALARM[8];   /*!< 0x00000020 RTC Control Registers */
  __IOM uint32_t INTR;                          /*!< 0x000000A0 Interrupt request register */
  __IOM uint32_t INTR_SET;                      /*!< 0x000000A4 Interrupt set request register */
  __IOM uint32_t INTR_MASK;                     /*!< 0x000000A8 Interrupt mask register */
   __IM uint32_t INTR_MASKED;                   /*!< 0x000000AC Interrupt masked request register */
   __IM uint32_t TICKS_MS;                      /*!< 0x000000B0 1024Hz tick counter */
   __IM uint32_t CAL_STATUS;                    /*!< 0x000000B4 Calibration status */
   __IM uint32_t RESERVED1[2];
        RTC_MAIN_CSV_RTC_Type CSV_RTC;          /*!< 0x000000C0 RTC Clock Supervisor registers */
   __IM uint32_t RESERVED2[8];
} RTC_MAIN_Type;                                /*!< Size = 256 (0x100) */

/**
  * \brief WDT A Registers (WDT_MAIN)
  */
typedef struct {
  __IOM uint32_t WDT_CTL;                       /*!< 0x00000000 Watchdog Counter Control Register (Type A) */
  __IOM uint32_t WDT_CNT;                       /*!< 0x00000004 Watchdog Counter Count Register (Type A) */
  __IOM uint32_t WDT_MATCH;                     /*!< 0x00000008 Watchdog Counter Match Register (Type A) */
  __IOM uint32_t WDT_MATCH2;                    /*!< 0x0000000C Watchdog Counter Match Register 2 (Type A) */
  __IOM uint32_t WDT_INTR;                      /*!< 0x00000010 WDT Interrupt Register */
  __IOM uint32_t WDT_INTR_SET;                  /*!< 0x00000014 WDT Interrupt Set Register */
  __IOM uint32_t WDT_INTR_MASK;                 /*!< 0x00000018 WDT Interrupt Mask Register */
   __IM uint32_t WDT_INTR_MASKED;               /*!< 0x0000001C WDT Interrupt Masked Register */
  __IOM uint32_t WDT_LOCK;                      /*!< 0x00000020 WDT Lock Register */
   __IM uint32_t WDT_STATUS;                    /*!< 0x00000024 WDT Status Register */
   __IM uint32_t RESERVED[6];
} WDT_MAIN_Type;                                /*!< Size = 64 (0x40) */

/**
  * \brief Supplemental Control Registers (SUPCTL_MAIN_HV)
  */
typedef struct {
  __IOM uint32_t BREG_SET0[4];                  /*!< 0x00000000 Backup register region 0 */
  __IOM uint32_t BREG_SET1[4];                  /*!< 0x00000010 Backup register region 1 */
  __IOM uint32_t BREG_SET2[8];                  /*!< 0x00000020 Backup register region 2 */
  __IOM uint32_t BREG_SET3[48];                 /*!< 0x00000040 Backup register region 3 */
} SUPCTL_MAIN_HV_Type;                          /*!< Size = 256 (0x100) */

/**
  * \brief PMU Registers (PMU_AUX)
  */
typedef struct {
  __IOM uint32_t PWR_CONFIG_PMU;                /*!< 0x00000000 PMU Configuration */
  __IOM uint32_t PWR_TRIM_BG_0;                 /*!< 0x00000004 PMU Trim Bandgap 0 */
  __IOM uint32_t PWR_TRIM_BG_1;                 /*!< 0x00000008 PMU Trim Bandgap 1 */
  __IOM uint32_t PWR_TEST_BG;                   /*!< 0x0000000C PMU Test Bandgap Control */
  __IOM uint32_t PWR_TEST_AMUX;                 /*!< 0x00000010 PMU Test Amux Control */
  __IOM uint32_t PWR_TEST_DMUX;                 /*!< 0x00000014 PMU Test Dmux Control */
   __IM uint32_t PWR_READ_TARGET;               /*!< 0x00000018 PMU Readonly Target */
   __IM uint32_t PWR_READ_PMU;                  /*!< 0x0000001C PMU Readonly PMU Top */
  __IOM uint32_t PWR_TRIM_OSC_0;                /*!< 0x00000020 PMU Trim Osc 0 */
  __IOM uint32_t PWR_TRIM_OSC_1;                /*!< 0x00000024 PMU Trim Osc 1 */
  __IOM uint32_t PWR_TRIM_OSC_2;                /*!< 0x00000028 PMU Trim Osc 2 */
  __IOM uint32_t PWR_TEST_OSC_0;                /*!< 0x0000002C PMU Test Osc Control 0 */
  __IOM uint32_t PWR_TEST_OSC_1;                /*!< 0x00000030 PMU Test Osc Control 1 */
   __IM uint32_t PWR_READ_OSC_0;                /*!< 0x00000034 PMU Readonly Osc 0 */
   __IM uint32_t PWR_READ_OSC_1;                /*!< 0x00000038 PMU Readonly Osc 1 */
   __IM uint32_t PWR_READ_OSC_2;                /*!< 0x0000003C PMU Readonly Osc 2 */
  __IOM uint32_t PWR_TEST_DTS;                  /*!< 0x00000040 PMU Test DTS Control */
   __IM uint32_t PWR_READ_DTS;                  /*!< 0x00000044 PMU Readonly DTS */
  __IOM uint32_t PWR_TRIM_VBAT_BOD;             /*!< 0x00000048 PMU Trim VBAT BOD */
   __IM uint32_t PWR_READ_VBAT_BOD;             /*!< 0x0000004C PMU Readonly VBAT BOD */
   __IM uint32_t RESERVED[4];
  __IOM uint32_t PWR_CONFIG_SR_0;               /*!< 0x00000060 SR Configuration 0 */
  __IOM uint32_t PWR_CONFIG_SR_1;               /*!< 0x00000064 SR Configuration 1 */
  __IOM uint32_t PWR_TRIM_SR_0;                 /*!< 0x00000068 SR Trim 0 */
  __IOM uint32_t PWR_TRIM_SR_1;                 /*!< 0x0000006C SR Trim 1 */
  __IOM uint32_t PWR_TRIM_SR_2;                 /*!< 0x00000070 SR Trim 2 */
   __IM uint32_t PWR_READ_SR;                   /*!< 0x00000074 SR Readonly */
   __IM uint32_t PWR_READ_SRFREQ;               /*!< 0x00000078 SRFreq Readonly */
   __IM uint32_t RESERVED1;
  __IOM uint32_t PWR_CONFIG_CLDO;               /*!< 0x00000080 CLDO Configuration */
   __IM uint32_t PWR_READ_CLDO;                 /*!< 0x00000084 CLDO Readonly */
  __IOM uint32_t PWR_CONFIG_RETLDO_0;           /*!< 0x00000088 RETLDO Configuration 0 */
  __IOM uint32_t PWR_CONFIG_RETLDO_1;           /*!< 0x0000008C RETLDO Configuration 1 */
   __IM uint32_t PWR_READ_RETLDO;               /*!< 0x00000090 RETLDO Readonly */
   __IM uint32_t PWR_READ_SRAMLDO;              /*!< 0x00000094 SRAMLDO Readonly */
  __IOM uint32_t PWR_CONFIG_MISCLDO1;           /*!< 0x00000098 MISCLDO1 Configuration */
   __IM uint32_t PWR_READ_MISCLDO1;             /*!< 0x0000009C MISCLDO1 Readonly */
  __IOM uint32_t PWR_CONFIG_MISCLDO2;           /*!< 0x000000A0 MISCLDO2 Configuration */
   __IM uint32_t PWR_READ_MISCLDO2;             /*!< 0x000000A4 MISCLDO2 Readonly */
  __IOM uint32_t PWR_CONFIG_MISCLDO3;           /*!< 0x000000A8 MISCLDO3 Configuration */
   __IM uint32_t PWR_READ_MISCLDO3;             /*!< 0x000000AC MISCLDO3 Readonly */
   __IM uint32_t RESERVED2[4];
  __IOM uint32_t PWR_CONFIG_LDO1P8;             /*!< 0x000000C0 LDO1P8 Configuration */
  __IOM uint32_t PWR_CONFIG_PALDO_0;            /*!< 0x000000C4 PALDO Configuration 0 */
  __IOM uint32_t PWR_CONFIG_PALDO_1;            /*!< 0x000000C8 PALDO Configuration 1 */
   __IM uint32_t PWR_READ_PALDO;                /*!< 0x000000CC PALDO Readonly */
  __IOM uint32_t PWR_CONFIG_BTLDO_0;            /*!< 0x000000D0 BTLDO Configuration 0 */
  __IOM uint32_t PWR_CONFIG_BTLDO_1;            /*!< 0x000000D4 BTLDO Configuration 1 */
   __IM uint32_t PWR_READ_BTLDO;                /*!< 0x000000D8 BTLDO Readonly */
   __IM uint32_t RESERVED3[9];
} PMU_AUX_Type;                                 /*!< Size = 256 (0x100) */

/**
  * \brief ECO Registers (ECO_AUX)
  */
typedef struct {
   __IM uint32_t RESERVED;
  __IOM uint32_t CLK_TRIM_ECO_CTL;              /*!< 0x00000004 ECO Trim Register */
   __IM uint32_t RESERVED1[6];
} ECO_AUX_Type;                                 /*!< Size = 32 (0x20) */

/**
  * \brief Supplemental Control Registers (SUPCTL_AUX_HV)
  */
typedef struct {
   __IM uint32_t RESERVED;
  __IOM uint32_t TST_XRES_SECURE;               /*!< 0x00000004 SECURE TEST and FIRMWARE TEST Key control register */
   __IM uint32_t RESERVED1[62];
} SUPCTL_AUX_HV_Type;                           /*!< Size = 256 (0x100) */

/**
  * \brief Profile Register (OPMAC_MAIN_DEVICE_DECODE)
  */
typedef struct {
  __IOM uint32_t PROFILE;                       /*!< 0x00000000 Profile Register */
} OPMAC_MAIN_DEVICE_DECODE_Type;                /*!< Size = 4 (0x4) */

/**
  * \brief Device Decode Registers (OPMAC_MAIN_DEVICE)
  */
typedef struct {
        OPMAC_MAIN_DEVICE_DECODE_Type DECODE[8]; /*!< 0x00000000 Profile Register */
} OPMAC_MAIN_DEVICE_Type;                       /*!< Size = 32 (0x20) */

/**
  * \brief OPMAC Registers (OPMAC_MAIN)
  */
typedef struct {
        OPMAC_MAIN_DEVICE_Type DEVICE[4];       /*!< 0x00000000 Device Decode Registers */
  __IOM uint32_t DS_PROFILE;                    /*!< 0x00000080 DS decode profile when no pactive selected */
   __IM uint32_t RESERVED[3];
  __IOM uint32_t MODE_LOAD_THRESHOLD;           /*!< 0x00000090 Mode load threshold for PWM and PFM */
   __IM uint32_t RESERVED1[27];
   __OM uint32_t TRIM_INIT[16];                 /*!< 0x00000100 Initial trim vector */
   __IM uint32_t TRIM_ACTUAL[16];               /*!< 0x00000140 Present trim vector */
   __OM uint32_t DS_TRIM_INIT[16];              /*!< 0x00000180 DEEPSLEEP Initial trim vector */
   __IM uint32_t DS_TRIM_ACTUAL[16];            /*!< 0x000001C0 DEEPSLEEP Present trim vector */
} OPMAC_MAIN_Type;                              /*!< Size = 512 (0x200) */

/**
  * \brief LF clock Clock Supervisor registers (CLKCTL_MAIN_CSV_LF_CSV)
  */
typedef struct {
  __IOM uint32_t REF_CTL;                       /*!< 0x00000000 Clock Supervision Reference Control */
  __IOM uint32_t REF_LIMIT;                     /*!< 0x00000004 Clock Supervision Reference Limits */
  __IOM uint32_t MON_CTL;                       /*!< 0x00000008 Clock Supervision Monitor Control */
   __IM uint32_t RESERVED;
} CLKCTL_MAIN_CSV_LF_CSV_Type;                  /*!< Size = 16 (0x10) */

/**
  * \brief CSV registers for LF clock (CLKCTL_MAIN_CSV_LF)
  */
typedef struct {
        CLKCTL_MAIN_CSV_LF_CSV_Type CSV;        /*!< 0x00000000 LF clock Clock Supervisor registers */
} CLKCTL_MAIN_CSV_LF_Type;                      /*!< Size = 16 (0x10) */

/**
  * \brief HVILO clock DeepSleep domain Clock Supervisor registers (CLKCTL_MAIN_CSV_PILO_CSV)
  */
typedef struct {
  __IOM uint32_t REF_CTL;                       /*!< 0x00000000 Clock Supervision Reference Control */
  __IOM uint32_t REF_LIMIT;                     /*!< 0x00000004 Clock Supervision Reference Limits */
  __IOM uint32_t MON_CTL;                       /*!< 0x00000008 Clock Supervision Monitor Control */
   __IM uint32_t RESERVED;
} CLKCTL_MAIN_CSV_PILO_CSV_Type;                /*!< Size = 16 (0x10) */

/**
  * \brief CSV registers for PILO clock (CLKCTL_MAIN_CSV_PILO)
  */
typedef struct {
        CLKCTL_MAIN_CSV_PILO_CSV_Type CSV;      /*!< 0x00000000 HVILO clock DeepSleep domain Clock Supervisor registers */
} CLKCTL_MAIN_CSV_PILO_Type;                    /*!< Size = 16 (0x10) */

/**
  * \brief Active domain Clock Supervisor (CSV) registers for CSV Reference clock (CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV)
  */
typedef struct {
  __IOM uint32_t REF_CTL;                       /*!< 0x00000000 Clock Supervision Reference Control */
  __IOM uint32_t REF_LIMIT;                     /*!< 0x00000004 Clock Supervision Reference Limits */
  __IOM uint32_t MON_CTL;                       /*!< 0x00000008 Clock Supervision Monitor Control */
   __IM uint32_t RESERVED;
} CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_Type; /*!< Size = 16 (0x10) */

/**
  * \brief CSV registers for the CSV Reference clock (CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF)
  */
typedef struct {
        CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_Type CSV; /*!< 0x00000000 Active domain Clock Supervisor (CSV) registers for CSV
                                                                Reference clock */
} CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_Type;     /*!< Size = 16 (0x10) */

/**
  * \brief Active domain Clock Supervisor (CSV) registers (CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV)
  */
typedef struct {
  __IOM uint32_t REF_CTL;                       /*!< 0x00000000 Clock Supervision Reference Control */
  __IOM uint32_t REF_LIMIT;                     /*!< 0x00000004 Clock Supervision Reference Limits */
  __IOM uint32_t MON_CTL;                       /*!< 0x00000008 Clock Supervision Monitor Control */
   __IM uint32_t RESERVED;
} CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_Type;  /*!< Size = 16 (0x10) */

/**
  * \brief CSV_HF_STRUCTS (CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF)
  */
typedef struct {
        CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_Type CSV[16]; /*!< 0x00000000 Active domain Clock Supervisor (CSV) registers */
} CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_Type;      /*!< Size = 256 (0x100) */

/**
  * \brief Clock Control Registers (CLKCTL_MAIN_CLKCTL_ACT_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_ECO_DIV_CONFIG;            /*!< 0x00000000 Enable and Disable for ECO Clock Divider */
  __IOM uint32_t CLK_ECO_PRESCALE;              /*!< 0x00000004 ECO Prescaler Configuration Register */
  __IOM uint32_t CSV_REF_SEL;                   /*!< 0x00000008 Select CSV Reference clock for Active domain */
   __IM uint32_t RESERVED;
        CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_Type CSV_REF; /*!< 0x00000010 CSV registers for the CSV Reference clock */
   __IM uint32_t CLK_ALTHF_CTL;                 /*!< 0x00000020 Alternate High Frequency Clock Control Register */
   __IM uint32_t RESERVED1[7];
  __IOM uint32_t CLK_PATH_SELECT[16];           /*!< 0x00000040 Clock Path Select Register */
  __IOM uint32_t CLK_ROOT_SELECT[16];           /*!< 0x00000080 Clock Root Select Register */
  __IOM uint32_t CLK_DIRECT_SELECT[16];         /*!< 0x000000C0 Clock Root Direct Select Register */
        CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_Type CSV_HF; /*!< 0x00000100 CSV_HF_STRUCTS */
} CLKCTL_MAIN_CLKCTL_ACT_MAIN_Type;             /*!< Size = 512 (0x200) */

/**
  * \brief Clock Control Registers (CLKCTL_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_OUTPUT_FAST;               /*!< 0x00000000 Fast Clock Output Select Register */
  __IOM uint32_t CLK_OUTPUT_SLOW;               /*!< 0x00000004 Slow Clock Output Select Register */
  __IOM uint32_t CLK_CAL_CNT1;                  /*!< 0x00000008 Clock Calibration Counter 1 */
   __IM uint32_t CLK_CAL_CNT2;                  /*!< 0x0000000C Clock Calibration Counter 2 */
  __IOM uint32_t CLK_SELECT;                    /*!< 0x00000010 Clock selection register */
  __IOM uint32_t CLK_MF_SELECT;                 /*!< 0x00000014 Medium Frequency Clock Select Register */
   __IM uint32_t RESERVED;
  __IOM uint32_t CLK_INTR;                      /*!< 0x0000001C CLK Interrupt Register */
  __IOM uint32_t CLK_INTR_SET;                  /*!< 0x00000020 CLK Interrupt Set Register */
  __IOM uint32_t CLK_INTR_MASK;                 /*!< 0x00000024 CLK Interrupt Mask Register */
   __IM uint32_t CLK_INTR_MASKED;               /*!< 0x00000028 CLK Interrupt Masked Register */
   __IM uint32_t RESERVED1[53];
        CLKCTL_MAIN_CSV_LF_Type CSV_LF;         /*!< 0x00000100 CSV registers for LF clock */
  __IOM uint32_t CSV_LF_REF_SEL;                /*!< 0x00000110 Select CSV Reference clock for LF clock */
   __IM uint32_t RESERVED2[3];
        CLKCTL_MAIN_CSV_PILO_Type CSV_PILO;     /*!< 0x00000120 CSV registers for PILO clock */
  __IOM uint32_t CSV_PILO_REF_SEL;              /*!< 0x00000130 Select CSV Reference clock for PILO clock */
   __IM uint32_t RESERVED3[51];
        CLKCTL_MAIN_CLKCTL_ACT_MAIN_Type CLKCTL_ACT_MAIN; /*!< 0x00000200 Clock Control Registers */
} CLKCTL_MAIN_Type;                             /*!< Size = 1024 (0x400) */

/**
  * \brief DVS (Digital Voltage Sensor) Main Registers (DTS_MAIN_DVS_MAIN)
  */
typedef struct {
  __IOM uint32_t DVS_CONFIG;                    /*!< 0x00000000 DVS Configuration Register */
  __IOM uint32_t DVS_CONTROL;                   /*!< 0x00000004 DVS Control Register */
   __IM uint32_t DVS_STATUS;                    /*!< 0x00000008 DVS Status Register */
   __IM uint32_t DVS_RESULT;                    /*!< 0x0000000C Last Voltage reading */
  __IOM uint32_t DVS_THRESHOLDS;                /*!< 0x00000010 Upper and Lower Voltage Thresholds */
  __IOM uint32_t DVS_TIMER_CTL;                 /*!< 0x00000014 DVS Periodic Timer Control Register */
   __IM uint32_t RESERVED[2];
} DTS_MAIN_DVS_MAIN_Type;                       /*!< Size = 32 (0x20) */

/**
  * \brief DTS (Die Temperature Sensor) Main Registers (DTS_MAIN)
  */
typedef struct {
  __IOM uint32_t DTS_CONFIG;                    /*!< 0x00000000 DTS Configuration Register */
  __IOM uint32_t DTS_CONTROL;                   /*!< 0x00000004 DTS Control Register */
   __IM uint32_t DTS_STATUS;                    /*!< 0x00000008 DTS Status Register */
   __IM uint32_t DTS_RESULT;                    /*!< 0x0000000C Last temperature reading */
  __IOM uint32_t DTS_THERMAL_THRESHOLDS;        /*!< 0x00000010 Upper and Lower Thermal Thresholds */
  __IOM uint32_t DTS_TIMER_CTL;                 /*!< 0x00000014 DTS Periodic Timer Control Register */
   __IM uint32_t RESERVED[6];
  __IOM uint32_t DTS_INTR;                      /*!< 0x00000030 DTS Interrupt Register */
  __IOM uint32_t DTS_INTR_SET;                  /*!< 0x00000034 DTS Interrupt Set Register */
  __IOM uint32_t DTS_INTR_MASK;                 /*!< 0x00000038 DTS Interrupt Mask Register */
   __IM uint32_t DTS_INTR_MASKED;               /*!< 0x0000003C DTS Interrupt Masked Register */
        DTS_MAIN_DVS_MAIN_Type DVS_MAIN[6];     /*!< 0x00000040 DVS (Digital Voltage Sensor) Main Registers */
} DTS_MAIN_Type;                                /*!< Size = 256 (0x100) */

/**
  * \brief Reset Control Registers (RSTCTL_MAIN_LV)
  */
typedef struct {
  __IOM uint32_t RES_CAUSE;                     /*!< 0x00000000 Reset Cause Observation Register */
  __IOM uint32_t RES_CAUSE2;                    /*!< 0x00000004 Reset Cause Observation Register 2 */
  __IOM uint32_t RES_SOFT_CTL;                  /*!< 0x00000008 Soft Reset Trigger Register */
   __IM uint32_t RESERVED[5];
} RSTCTL_MAIN_LV_Type;                          /*!< Size = 32 (0x20) */

/**
  * \brief COREANA Registers (COREANA_MAIN_LV)
  */
typedef struct {
  __IOM uint32_t CLK_IHO_CONFIG;                /*!< 0x00000000 IHO Configuration Register */
   __IM uint32_t RESERVED[7];
} COREANA_MAIN_LV_Type;                         /*!< Size = 32 (0x20) */

/**
  * \brief Supplemental Control Registers (SUPCTL_MAIN_LV)
  */
typedef struct {
  __IOM uint32_t BOOT_DLM_CTL;                  /*!< 0x00000000 Debug Control Register */
  __IOM uint32_t BOOT_DLM_CTL2;                 /*!< 0x00000004 Debug Control Register 2 */
  __IOM uint32_t BOOT_DLM_STATUS;               /*!< 0x00000008 Debug Status Register */
  __IOM uint32_t BOOT_STATUS;                   /*!< 0x0000000C Boot Execution Status Register */
  __IOM uint32_t BOOT_ENTRY;                    /*!< 0x00000010 Warm Boot Entry Address */
   __IM uint32_t DECODED_LCS_DATA;              /*!< 0x00000014 Decoded Life Cycle Stage Data Register */
   __IM uint32_t RESERVED[2];
} SUPCTL_MAIN_LV_Type;                          /*!< Size = 32 (0x20) */

/**
  * \brief DPLL_LP Registers (DPLL_LP_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_DPLL_LP_CONFIG;            /*!< 0x00000000 DPLL_LP Configuration Register */
  __IOM uint32_t CLK_DPLL_LP_CONFIG2;           /*!< 0x00000004 DPLL_LP Configuration Register 2 */
  __IOM uint32_t CLK_DPLL_LP_CONFIG3;           /*!< 0x00000008 DPLL_LP Configuration Register 3 */
  __IOM uint32_t CLK_DPLL_LP_CONFIG4;           /*!< 0x0000000C DPLL_LP Configuration Register 4 */
  __IOM uint32_t CLK_DPLL_LP_CONFIG5;           /*!< 0x00000010 DPLL_LP Configuration Register 5 */
  __IOM uint32_t CLK_DPLL_LP_CONFIG6;           /*!< 0x00000014 DPLL_LP Configuration Register 6 */
  __IOM uint32_t CLK_DPLL_LP_CONFIG7;           /*!< 0x00000018 DPLL_LP Configuration Register 7 */
  __IOM uint32_t CLK_DPLL_LP_STATUS;            /*!< 0x0000001C DPLL_LP Status Register */
} DPLL_LP_MAIN_Type;                            /*!< Size = 32 (0x20) */

/**
  * \brief DPLL_HP Registers (DPLL_HP_MAIN)
  */
typedef struct {
  __IOM uint32_t CLK_DPLL_HP_CONFIG;            /*!< 0x00000000 DPLL_HP Configuration Register */
  __IOM uint32_t CLK_DPLL_HP_CONFIG2;           /*!< 0x00000004 DPLL_HP Configuration Register 2 */
  __IOM uint32_t CLK_DPLL_HP_CONFIG3;           /*!< 0x00000008 DPLL_HP Configuration Register 3 */
  __IOM uint32_t CLK_DPLL_HP_CONFIG4;           /*!< 0x0000000C DPLL_HP Configuration Register 4 */
  __IOM uint32_t CLK_DPLL_HP_CONFIG5;           /*!< 0x00000010 DPLL_HP Configuration Register 5 */
  __IOM uint32_t CLK_DPLL_HP_TRIGMOD;           /*!< 0x00000014 DPLL_HP Trigmod SSCG Register */
  __IOM uint32_t CLK_DPLL_HP_TRIGMOD2;          /*!< 0x00000018 DPLL_HP Trigmod2 SSCG Register */
  __IOM uint32_t CLK_DPLL_HP_STATUS;            /*!< 0x0000001C DPLL_HP Status Register */
  __IOM uint32_t CLK_DPLL_HP_DUTYCAL_CTRL;      /*!< 0x00000020 DPLL_HP_User DUTYCAL Control Register */
   __IM uint32_t RESERVED[23];
} DPLL_HP_MAIN_Type;                            /*!< Size = 128 (0x80) */

/**
  * \brief MCWDT Registers in Main Region (MCWDT_MAIN)
  */
typedef struct {
  __IOM uint32_t MCWDT_CNTLOW;                  /*!< 0x00000000 Multi-Counter Watchdog Sub-counters 0/1 */
  __IOM uint32_t MCWDT_CNTHIGH;                 /*!< 0x00000004 Multi-Counter Watchdog Sub-counter 2 */
  __IOM uint32_t MCWDT_MATCH;                   /*!< 0x00000008 Multi-Counter Watchdog Counter Match Register */
  __IOM uint32_t MCWDT_CONFIG;                  /*!< 0x0000000C Multi-Counter Watchdog Counter Configuration */
  __IOM uint32_t MCWDT_CTL;                     /*!< 0x00000010 Multi-Counter Watchdog Counter Control */
  __IOM uint32_t MCWDT_INTR;                    /*!< 0x00000014 Multi-Counter Watchdog Counter Interrupt Register */
  __IOM uint32_t MCWDT_INTR_SET;                /*!< 0x00000018 Multi-Counter Watchdog Counter Interrupt Set Register */
  __IOM uint32_t MCWDT_INTR_MASK;               /*!< 0x0000001C Multi-Counter Watchdog Counter Interrupt Mask Register */
   __IM uint32_t MCWDT_INTR_MASKED;             /*!< 0x00000020 Multi-Counter Watchdog Counter Interrupt Masked Register */
  __IOM uint32_t MCWDT_LOCK;                    /*!< 0x00000024 Multi-Counter Watchdog Counter Lock Register */
  __IOM uint32_t MCWDT_LOWER_LIMIT;             /*!< 0x00000028 Multi-Counter Watchdog Counter Lower Limit Register */
   __IM uint32_t RESERVED[5];
} MCWDT_MAIN_Type;                              /*!< Size = 64 (0x40) */

/**
  * \brief DPLL_LP Registers (DPLL_LP_AUX)
  */
typedef struct {
  __IOM uint32_t CLK_TRIM_DPLL_LP_CTL;          /*!< 0x00000000 DPLL LP Trim Register */
   __IM uint32_t RESERVED;
  __IOM uint32_t CLK_TRIM_DPLL_LP_CTL3;         /*!< 0x00000008 DPLL LP Trim Register 3 */
  __IOM uint32_t CLK_TRIM_DPLL_LP_CTL4;         /*!< 0x0000000C DPLL LP Trim Register 4 */
   __IM uint32_t RESERVED1[3];
  __IOM uint32_t CLK_TRIM_DPLL_LP_TEST4;        /*!< 0x0000001C DPLL LP Test Register 4 */
} DPLL_LP_AUX_Type;                             /*!< Size = 32 (0x20) */

/**
  * \brief Power Policy Unit Registers for the main power domain (VCCACT_PD) (PWRCTL_MAIN_LV_REG_PPU)
  */
typedef struct {
  __IOM uint32_t PWPR;                          /*!< 0x00000000 Power Policy Register */
  __IOM uint32_t PMER;                          /*!< 0x00000004 Power Mode Emulation Register */
   __IM uint32_t PWSR;                          /*!< 0x00000008 Power Status Register */
   __IM uint32_t RESERVED;
   __IM uint32_t DISR;                          /*!< 0x00000010 Device Interface Input Current Status Register */
   __IM uint32_t MISR;                          /*!< 0x00000014 Miscellaneous Input Current Status Register */
   __IM uint32_t STSR;                          /*!< 0x00000018 Stored Status Register */
  __IOM uint32_t UNLK;                          /*!< 0x0000001C Unlock register */
  __IOM uint32_t PWCR;                          /*!< 0x00000020 Power Configuration Register */
  __IOM uint32_t PTCR;                          /*!< 0x00000024 Power Mode Transition Configuration Register */
   __IM uint32_t RESERVED1[2];
  __IOM uint32_t IMR;                           /*!< 0x00000030 Interrupt Mask Register */
  __IOM uint32_t AIMR;                          /*!< 0x00000034 Additional Interrupt Mask Register */
  __IOM uint32_t ISR;                           /*!< 0x00000038 Interrupt Status Register */
  __IOM uint32_t AISR;                          /*!< 0x0000003C Additional Interrupt Status Register */
  __IOM uint32_t IESR;                          /*!< 0x00000040 Input Edge Sensitivity Register */
  __IOM uint32_t OPSR;                          /*!< 0x00000044 Operating Mode Active Edge Sensitivity Register */
   __IM uint32_t RESERVED2[2];
  __IOM uint32_t FUNRR;                         /*!< 0x00000050 Functional Retention RAM Configuration Register */
  __IOM uint32_t FULRR;                         /*!< 0x00000054 Full Retention RAM Configuration Register */
  __IOM uint32_t MEMRR;                         /*!< 0x00000058 Memory Retention RAM Configuration Register */
   __IM uint32_t RESERVED3[65];
  __IOM uint32_t EDTR0;                         /*!< 0x00000160 Power Mode Entry Delay Register 0 */
  __IOM uint32_t EDTR1;                         /*!< 0x00000164 Power Mode Entry Delay Register 1 */
   __IM uint32_t RESERVED4[2];
   __IM uint32_t DCDR0;                         /*!< 0x00000170 Device Control Delay Configuration Register 0 */
   __IM uint32_t DCDR1;                         /*!< 0x00000174 Device Control Delay Configuration Register 1 */
   __IM uint32_t RESERVED5[910];
   __IM uint32_t IDR0;                          /*!< 0x00000FB0 PPU Identification Register 0 */
   __IM uint32_t IDR1;                          /*!< 0x00000FB4 PPU Identification Register 1 */
   __IM uint32_t RESERVED6[4];
   __IM uint32_t IIDR;                          /*!< 0x00000FC8 Implementation Identification Register */
   __IM uint32_t AIDR;                          /*!< 0x00000FCC Architecture Identification Register */
   __IM uint32_t PID4;                          /*!< 0x00000FD0 Implementation Defined Identification Register (PID4) */
   __IM uint32_t RESERVED7[3];
   __IM uint32_t PID0;                          /*!< 0x00000FE0 Implementation Defined Identification Register (PID0) */
   __IM uint32_t PID1;                          /*!< 0x00000FE4 Implementation Defined Identification Register (PID1) */
   __IM uint32_t PID2;                          /*!< 0x00000FE8 Implementation Defined Identification Register (PID2) */
   __IM uint32_t PID3;                          /*!< 0x00000FEC Implementation Defined Identification Register (PID3) */
   __IM uint32_t ID0;                           /*!< 0x00000FF0 Implementation Defined Identification Register (ID0) */
   __IM uint32_t ID1;                           /*!< 0x00000FF4 Implementation Defined Identification Register (ID1) */
   __IM uint32_t ID2;                           /*!< 0x00000FF8 Implementation Defined Identification Register (ID2) */
   __IM uint32_t ID3;                           /*!< 0x00000FFC Implementation Defined Identification Register (ID3) */
} PWRCTL_MAIN_LV_REG_PPU_Type;                  /*!< Size = 4096 (0x1000) */

/**
  * \brief Power Domain Controller (PWRCTL_MAIN_LV_REG_PDC_MAIN)
  */
typedef struct {
  __IOM uint32_t CFG;                           /*!< 0x00000000 Power Domain Config */
  __IOM uint32_t PWR_UP_DELAY;                  /*!< 0x00000004 Active switch weak enable to active switch strong enable delay */
   __IM uint32_t RESERVED[4];
  __IOM uint32_t PCFE;                          /*!< 0x00000018 PCFE configuration register */
   __IM uint32_t RESERVED1;
} PWRCTL_MAIN_LV_REG_PDC_MAIN_Type;             /*!< Size = 32 (0x20) */

/**
  * \brief Power Domain Dependency Sense Registers (PWRCTL_MAIN_LV_REG_PDCM)
  */
typedef struct {
  __IOM uint32_t PD_SENSE;                      /*!< 0x00000000 Power Domain Dependency Sense Register */
   __IM uint32_t PD_SPT;                        /*!< 0x00000004 Power Domain Dependency Support Register */
   __IM uint32_t RESERVED[2];
} PWRCTL_MAIN_LV_REG_PDCM_Type;                 /*!< Size = 16 (0x10) */

/**
  * \brief Power Domain Dependency Sense Registers (PWRCTL_MAIN_LV_REG_RESOURCE_MAP)
  */
typedef struct {
  __IOM uint32_t RESOURCE_SENSE;                /*!< 0x00000000 Resource Map Dependency Sense Register */
   __IM uint32_t RESOURCE_FORCE_ON;             /*!< 0x00000004 Resource Map Dependency Force Register */
   __IM uint32_t RESOURCE_CONFIG_ON;            /*!< 0x00000008 Resource Map Dependency Configuration Register */
   __IM uint32_t RESERVED;
} PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type;         /*!< Size = 16 (0x10) */

/**
  * \brief Power Policy Unit Registers for the main power domain (VCCACT_PD) (PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU)
  */
typedef struct {
  __IOM uint32_t PWPR;                          /*!< 0x00000000 Power Policy Register */
  __IOM uint32_t PMER;                          /*!< 0x00000004 Power Mode Emulation Register */
   __IM uint32_t PWSR;                          /*!< 0x00000008 Power Status Register */
   __IM uint32_t RESERVED;
   __IM uint32_t DISR;                          /*!< 0x00000010 Device Interface Input Current Status Register */
   __IM uint32_t MISR;                          /*!< 0x00000014 Miscellaneous Input Current Status Register */
   __IM uint32_t STSR;                          /*!< 0x00000018 Stored Status Register */
  __IOM uint32_t UNLK;                          /*!< 0x0000001C Unlock register */
  __IOM uint32_t PWCR;                          /*!< 0x00000020 Power Configuration Register */
  __IOM uint32_t PTCR;                          /*!< 0x00000024 Power Mode Transition Configuration Register */
   __IM uint32_t RESERVED1[2];
  __IOM uint32_t IMR;                           /*!< 0x00000030 Interrupt Mask Register */
  __IOM uint32_t AIMR;                          /*!< 0x00000034 Additional Interrupt Mask Register */
  __IOM uint32_t ISR;                           /*!< 0x00000038 Interrupt Status Register */
  __IOM uint32_t AISR;                          /*!< 0x0000003C Additional Interrupt Status Register */
  __IOM uint32_t IESR;                          /*!< 0x00000040 Input Edge Sensitivity Register */
  __IOM uint32_t OPSR;                          /*!< 0x00000044 Operating Mode Active Edge Sensitivity Register */
   __IM uint32_t RESERVED2[2];
  __IOM uint32_t FUNRR;                         /*!< 0x00000050 Functional Retention RAM Configuration Register */
  __IOM uint32_t FULRR;                         /*!< 0x00000054 Full Retention RAM Configuration Register */
  __IOM uint32_t MEMRR;                         /*!< 0x00000058 Memory Retention RAM Configuration Register */
   __IM uint32_t RESERVED3[65];
  __IOM uint32_t EDTR0;                         /*!< 0x00000160 Power Mode Entry Delay Register 0 */
  __IOM uint32_t EDTR1;                         /*!< 0x00000164 Power Mode Entry Delay Register 1 */
   __IM uint32_t RESERVED4[2];
   __IM uint32_t DCDR0;                         /*!< 0x00000170 Device Control Delay Configuration Register 0 */
   __IM uint32_t DCDR1;                         /*!< 0x00000174 Device Control Delay Configuration Register 1 */
   __IM uint32_t RESERVED5[910];
   __IM uint32_t IDR0;                          /*!< 0x00000FB0 PPU Identification Register 0 */
   __IM uint32_t IDR1;                          /*!< 0x00000FB4 PPU Identification Register 1 */
   __IM uint32_t RESERVED6[4];
   __IM uint32_t IIDR;                          /*!< 0x00000FC8 Implementation Identification Register */
   __IM uint32_t AIDR;                          /*!< 0x00000FCC Architecture Identification Register */
   __IM uint32_t PID4;                          /*!< 0x00000FD0 Implementation Defined Identification Register (PID4) */
   __IM uint32_t RESERVED7[3];
   __IM uint32_t PID0;                          /*!< 0x00000FE0 Implementation Defined Identification Register (PID0) */
   __IM uint32_t PID1;                          /*!< 0x00000FE4 Implementation Defined Identification Register (PID1) */
   __IM uint32_t PID2;                          /*!< 0x00000FE8 Implementation Defined Identification Register (PID2) */
   __IM uint32_t PID3;                          /*!< 0x00000FEC Implementation Defined Identification Register (PID3) */
   __IM uint32_t ID0;                           /*!< 0x00000FF0 Implementation Defined Identification Register (ID0) */
   __IM uint32_t ID1;                           /*!< 0x00000FF4 Implementation Defined Identification Register (ID1) */
   __IM uint32_t ID2;                           /*!< 0x00000FF8 Implementation Defined Identification Register (ID2) */
   __IM uint32_t ID3;                           /*!< 0x00000FFC Implementation Defined Identification Register (ID3) */
} PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_Type; /*!< Size = 4096 (0x1000) */

/**
  * \brief Power Policy Unit (PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK)
  */
typedef struct {
        PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_Type PPU; /*!< 0x00000000 Power Policy Unit Registers for the main power domain
                                                                (VCCACT_PD) */
} PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_Type;     /*!< Size = 4096 (0x1000) */

/**
  * \brief Power Domain Controller (PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN)
  */
typedef struct {
  __IOM uint32_t CFG;                           /*!< 0x00000000 Power Domain Config */
  __IOM uint32_t PWR_UP_DELAY;                  /*!< 0x00000004 Active switch weak enable to active switch strong enable delay */
   __IM uint32_t RESERVED[4];
  __IOM uint32_t PCFE;                          /*!< 0x00000018 PCFE configuration register */
   __IM uint32_t RESERVED1;
} PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_Type; /*!< Size = 32 (0x20) */

/**
  * \brief PD0 Power Domain Control Registers (PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK)
  */
typedef struct {
        PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_Type PDC_MAIN; /*!< 0x00000000 Power Domain Controller */
} PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_Type; /*!< Size = 32 (0x20) */

/**
  * \brief PIK registers (PWRCTL_MAIN_LV_REG_PIK_MAIN)
  */
typedef struct {
        PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_Type PPU_PIK; /*!< 0x00000000 Power Policy Unit */
        PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_Type PD_CTRL_PIK; /*!< 0x00001000 PD0 Power Domain Control Registers */
   __IM uint32_t RESERVED[1016];
} PWRCTL_MAIN_LV_REG_PIK_MAIN_Type;             /*!< Size = 8192 (0x2000) */

/**
  * \brief LV PWRCTL registers (PWRCTL_MAIN_LV_REG)
  */
typedef struct {
        PWRCTL_MAIN_LV_REG_PPU_Type PPU;        /*!< 0x00000000 Power Policy Unit Registers for the main power domain
                                                                (VCCACT_PD) */
        PWRCTL_MAIN_LV_REG_PDC_MAIN_Type PDC_MAIN; /*!< 0x00001000 Power Domain Controller */
   __IM uint32_t RESERVED[120];
        PWRCTL_MAIN_LV_REG_PDCM_Type PDCM[16];  /*!< 0x00001200 Power Domain Dependency Sense Registers */
   __IM uint32_t RESERVED1[64];
        PWRCTL_MAIN_LV_REG_RESOURCE_MAP_Type RESOURCE_MAP[16]; /*!< 0x00001400 Power Domain Dependency Sense Registers */
   __IM uint32_t RESERVED2[640];
   __IM uint32_t PDCM_HWSTAT_IN;                /*!< 0x00001F00 PPU Status input */
   __IM uint32_t RESERVED3[3];
   __IM uint32_t PDCM_PD_PRESENT;               /*!< 0x00001F10 Mask for whether a PD is present in the PDCM */
  __IOM uint32_t PWR_LVD_CTL;                   /*!< 0x00001F14 High Voltage / Low Voltage Detector (HVLVD) Configuration
                                                                Register */
   __IM uint32_t PWR_LVD_STATUS;                /*!< 0x00001F18 High Voltage / Low Voltage Detector (HVLVD) Status Register */
  __IOM uint32_t PWR_CTL;                       /*!< 0x00001F1C Power Mode Control */
   __IM uint32_t RESERVED4[56];
        PWRCTL_MAIN_LV_REG_PIK_MAIN_Type PIK_MAIN[7]; /*!< 0x00002000 PIK registers */
} PWRCTL_MAIN_LV_REG_Type;                      /*!< Size = 65536 (0x10000) */

/**
  * \brief SRSS Standard Core Registers (SRSS)
  */
typedef struct {
        PWRCTL_MAIN_HV_Type PWRCTL_MAIN_HV_STRUCT; /*!< 0x00000000 Power Control Registers */
        PMU_MAIN_Type PMU_MAIN_STRUCT;          /*!< 0x00000200 PMU Registers */
   __IM uint32_t RESERVED[64];
        ECO_MAIN_Type ECO_MAIN_STRUCT;          /*!< 0x00000400 ECO Registers */
   __IM uint32_t RESERVED1[120];
        IMO_MAIN_Type IMO_MAIN_STRUCT;          /*!< 0x00000600 IMO Registers */
   __IM uint32_t RESERVED2[56];
        RSTCTL_MAIN_HV_Type RSTCTL_MAIN_HV_STRUCT; /*!< 0x00000700 Reset Control Registers */
   __IM uint32_t RESERVED3[56];
        ILO_MAIN_Type ILO_MAIN_STRUCT;          /*!< 0x00000800 ILO Registers */
   __IM uint32_t RESERVED4[56];
        PILO_MAIN_Type PILO_MAIN_STRUCT;        /*!< 0x00000900 PILO Registers */
   __IM uint32_t RESERVED5[56];
        WCO_MAIN_Type WCO_MAIN_STRUCT;          /*!< 0x00000A00 WCO Registers */
   __IM uint32_t RESERVED6[56];
        RTC_MAIN_Type RTC_MAIN_STRUCT;          /*!< 0x00000B00 RTC Control Registers */
        WDT_MAIN_Type WDT_MAIN_STRUCT[4];       /*!< 0x00000C00 WDT A Registers */
   __IM uint32_t RESERVED7[64];
        SUPCTL_MAIN_HV_Type SUPCTL_MAIN_HV_STRUCT; /*!< 0x00000E00 Supplemental Control Registers */
   __IM uint32_t RESERVED8[1216];
        PMU_AUX_Type PMU_AUX_STRUCT;            /*!< 0x00002200 PMU Registers */
   __IM uint32_t RESERVED9[64];
        ECO_AUX_Type ECO_AUX_STRUCT;            /*!< 0x00002400 ECO Registers */
   __IM uint32_t RESERVED10[632];
        SUPCTL_AUX_HV_Type SUPCTL_AUX_HV_STRUCT; /*!< 0x00002E00 Supplemental Control Registers */
   __IM uint32_t RESERVED11[1088];
        OPMAC_MAIN_Type OPMAC_MAIN_STRUCT;      /*!< 0x00004000 OPMAC Registers */
   __IM uint32_t RESERVED12[128];
        CLKCTL_MAIN_Type CLKCTL_MAIN_STRUCT;    /*!< 0x00004400 Clock Control Registers */
        DTS_MAIN_Type DTS_MAIN_STRUCT;          /*!< 0x00004800 DTS (Die Temperature Sensor) Main Registers */
        RSTCTL_MAIN_LV_Type RSTCTL_MAIN_LV_STRUCT; /*!< 0x00004900 Reset Control Registers */
   __IM uint32_t RESERVED13[56];
        COREANA_MAIN_LV_Type COREANA_MAIN_LV_STRUCT; /*!< 0x00004A00 COREANA Registers */
   __IM uint32_t RESERVED14[56];
        SUPCTL_MAIN_LV_Type SUPCTL_MAIN_LV_STRUCT; /*!< 0x00004B00 Supplemental Control Registers */
   __IM uint32_t RESERVED15[56];
        DPLL_LP_MAIN_Type DPLL_LP_MAIN[15];     /*!< 0x00004C00 DPLL_LP Registers */
   __IM uint32_t RESERVED16[136];
        DPLL_HP_MAIN_Type DPLL_HP_MAIN[15];     /*!< 0x00005000 DPLL_HP Registers */
   __IM uint32_t RESERVED17[32];
        MCWDT_MAIN_Type MCWDT_MAIN[4];          /*!< 0x00005800 MCWDT Registers in Main Region */
   __IM uint32_t RESERVED18[1216];
        DPLL_LP_AUX_Type DPLL_LP_AUX[15];       /*!< 0x00006C00 DPLL_LP Registers */
   __IM uint32_t RESERVED19[25736];
        PWRCTL_MAIN_LV_REG_Type PWRCTL_MAIN_LV_REG_STRUCT; /*!< 0x00020000 LV PWRCTL registers */
} SRSS_Type;                                    /*!< Size = 196608 (0x30000) */


/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIBERNATE */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_TOKEN_Msk 0xFFUL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_UNLOCK_Pos 8UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_UNLOCK_Msk 0xFF00UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIB_BOD_EN_Pos 24UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIB_BOD_EN_Msk 0x1000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIB_RAM_Pos 28UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIB_RAM_Msk 0x10000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_DISABLE_Pos 30UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_DISABLE_Msk 0x40000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_Pos 31UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIBERNATE_HIBERNATE_Msk 0x80000000UL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_FREEZE */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_FREEZE_FREEZE_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_FREEZE_FREEZE_Msk 0x1UL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIB_WAKE_CTL */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_SRC_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_SRC_Msk 0xFFFFFFUL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_WDT_Pos 24UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_WDT_Msk 0xF000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_RTC_Pos 30UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL_HIB_WAKE_RTC_Msk 0x40000000UL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIB_WAKE_CTL2 */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL2_HIB_WAKE_SRC_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CTL2_HIB_WAKE_SRC_Msk 0xFFFFFFUL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIB_WAKE_CAUSE */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CAUSE_HIB_WAKE_SRC_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CAUSE_HIB_WAKE_SRC_Msk 0xFFFFFFUL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CAUSE_HIB_WAKE_WDT_Pos 24UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CAUSE_HIB_WAKE_WDT_Msk 0xF000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CAUSE_HIB_WAKE_RTC_Pos 30UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE_CAUSE_HIB_WAKE_RTC_Msk 0x40000000UL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIB_WAKE2_CTL */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CTL_HIB_WAKE_SRC_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CTL_HIB_WAKE_SRC_Msk 0xFFFFFFUL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CTL_HIB_WAKE_WDT_Pos 24UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CTL_HIB_WAKE_WDT_Msk 0xF000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CTL_HIB_WAKE_RTC_Pos 30UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CTL_HIB_WAKE_RTC_Msk 0x40000000UL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIB_WAKE2_CAUSE */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CAUSE_HIB_WAKE_SRC_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CAUSE_HIB_WAKE_SRC_Msk 0xFFFFFFUL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CAUSE_HIB_WAKE_WDT_Pos 24UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CAUSE_HIB_WAKE_WDT_Msk 0xF000000UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CAUSE_HIB_WAKE_RTC_Pos 30UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_WAKE2_CAUSE_HIB_WAKE_RTC_Msk 0x40000000UL
/* PWRCTL_MAIN_HV_HIBERNATE.PWR_HIB_DATA */
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_DATA_HIB_DATA_Pos 0UL
#define PWRCTL_MAIN_HV_HIBERNATE_PWR_HIB_DATA_HIB_DATA_Msk 0xFFFFFFFFUL


/* PWRCTL_MAIN_HV.PWR_CTL2 */
#define PWRCTL_MAIN_HV_PWR_CTL2_BOD_ENDEEP_Pos  1UL
#define PWRCTL_MAIN_HV_PWR_CTL2_BOD_ENDEEP_Msk  0x2UL
#define PWRCTL_MAIN_HV_PWR_CTL2_REFSYS_VBUF_DIS_Pos 20UL
#define PWRCTL_MAIN_HV_PWR_CTL2_REFSYS_VBUF_DIS_Msk 0x100000UL
#define PWRCTL_MAIN_HV_PWR_CTL2_PORBOD_LPMODE_Pos 27UL
#define PWRCTL_MAIN_HV_PWR_CTL2_PORBOD_LPMODE_Msk 0x8000000UL
#define PWRCTL_MAIN_HV_PWR_CTL2_BGREF_LPMODE_Pos 28UL
#define PWRCTL_MAIN_HV_PWR_CTL2_BGREF_LPMODE_Msk 0x10000000UL


/* PMU_MAIN.PWR_VOLTAGE_TABLE_0 */
#define PMU_MAIN_PWR_VOLTAGE_TABLE_0_VOLTAGE_INDEX_CORE_0_Pos 0UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_0_VOLTAGE_INDEX_CORE_0_Msk 0x3FUL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_0_VOLTAGE_INDEX_SR_0_Pos 8UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_0_VOLTAGE_INDEX_SR_0_Msk 0x3F00UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_0_VOLTAGE_INDEX_CORE_0_SRAMLDO_Pos 16UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_0_VOLTAGE_INDEX_CORE_0_SRAMLDO_Msk 0x10000UL
/* PMU_MAIN.PWR_VOLTAGE_TABLE_1 */
#define PMU_MAIN_PWR_VOLTAGE_TABLE_1_VOLTAGE_INDEX_CORE_1_Pos 0UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_1_VOLTAGE_INDEX_CORE_1_Msk 0x3FUL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_1_VOLTAGE_INDEX_SR_1_Pos 8UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_1_VOLTAGE_INDEX_SR_1_Msk 0x3F00UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_1_VOLTAGE_INDEX_CORE_1_SRAMLDO_Pos 16UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_1_VOLTAGE_INDEX_CORE_1_SRAMLDO_Msk 0x10000UL
/* PMU_MAIN.PWR_VOLTAGE_TABLE_2 */
#define PMU_MAIN_PWR_VOLTAGE_TABLE_2_VOLTAGE_INDEX_CORE_2_Pos 0UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_2_VOLTAGE_INDEX_CORE_2_Msk 0x3FUL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_2_VOLTAGE_INDEX_SR_2_Pos 8UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_2_VOLTAGE_INDEX_SR_2_Msk 0x3F00UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_2_VOLTAGE_INDEX_CORE_2_SRAMLDO_Pos 16UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_2_VOLTAGE_INDEX_CORE_2_SRAMLDO_Msk 0x10000UL
/* PMU_MAIN.PWR_VOLTAGE_TABLE_3 */
#define PMU_MAIN_PWR_VOLTAGE_TABLE_3_VOLTAGE_INDEX_CORE_3_Pos 0UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_3_VOLTAGE_INDEX_CORE_3_Msk 0x3FUL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_3_VOLTAGE_INDEX_SR_3_Pos 8UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_3_VOLTAGE_INDEX_SR_3_Msk 0x3F00UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_3_VOLTAGE_INDEX_CORE_3_SRAMLDO_Pos 16UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_3_VOLTAGE_INDEX_CORE_3_SRAMLDO_Msk 0x10000UL
/* PMU_MAIN.PWR_VOLTAGE_TABLE_4 */
#define PMU_MAIN_PWR_VOLTAGE_TABLE_4_VOLTAGE_INDEX_SR_4_Pos 0UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_4_VOLTAGE_INDEX_SR_4_Msk 0x3FUL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_4_VOLTAGE_INDEX_SR_5_Pos 8UL
#define PMU_MAIN_PWR_VOLTAGE_TABLE_4_VOLTAGE_INDEX_SR_5_Msk 0x3F00UL
/* PMU_MAIN.PWR_SLEEP_TARGET */
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_CORE_TARGET_INDEX_Pos 0UL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_CORE_TARGET_INDEX_Msk 0x3UL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_SR_TARGET_INDEX_Pos 2UL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_SR_TARGET_INDEX_Msk 0x1CUL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_SR_TARGET_LOAD_Pos 5UL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_SR_TARGET_LOAD_Msk 0xFE0UL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_SR_TARGET_MODE_Pos 12UL
#define PMU_MAIN_PWR_SLEEP_TARGET_SLEEP_SR_TARGET_MODE_Msk 0x7000UL
/* PMU_MAIN.PWR_SENSE_CONTROL */
#define PMU_MAIN_PWR_SENSE_CONTROL_RLADDER_MUX_SELECT_Pos 0UL
#define PMU_MAIN_PWR_SENSE_CONTROL_RLADDER_MUX_SELECT_Msk 0x3UL
#define PMU_MAIN_PWR_SENSE_CONTROL_PALDO_OVERRIDE_Pos 2UL
#define PMU_MAIN_PWR_SENSE_CONTROL_PALDO_OVERRIDE_Msk 0x4UL
#define PMU_MAIN_PWR_SENSE_CONTROL_BTLDO_OVERRIDE_Pos 3UL
#define PMU_MAIN_PWR_SENSE_CONTROL_BTLDO_OVERRIDE_Msk 0x8UL
/* PMU_MAIN.PWR_SR_THRESHOLD */
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_2SLICE_Pos 0UL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_2SLICE_Msk 0x3FUL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_3SLICE_Pos 6UL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_3SLICE_Msk 0xFC0UL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_4SLICE_Pos 12UL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_4SLICE_Msk 0x3F000UL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_5SLICE_Pos 18UL
#define PMU_MAIN_PWR_SR_THRESHOLD_CURRENT_THRESHOLD_5SLICE_Msk 0xFC0000UL
#define PMU_MAIN_PWR_SR_THRESHOLD_SR_POK_THRESHOLD_Pos 24UL
#define PMU_MAIN_PWR_SR_THRESHOLD_SR_POK_THRESHOLD_Msk 0x3F000000UL
/* PMU_MAIN.PWR_SR_DTS */
#define PMU_MAIN_PWR_SR_DTS_SR_DTS_LIMIT_Pos    0UL
#define PMU_MAIN_PWR_SR_DTS_SR_DTS_LIMIT_Msk    0x3FUL
#define PMU_MAIN_PWR_SR_DTS_SR_DTSTOVOLT_SLOPE_Pos 8UL
#define PMU_MAIN_PWR_SR_DTS_SR_DTSTOVOLT_SLOPE_Msk 0x1F00UL
#define PMU_MAIN_PWR_SR_DTS_SR_DTSTOVOLT_OFFSET_Pos 16UL
#define PMU_MAIN_PWR_SR_DTS_SR_DTSTOVOLT_OFFSET_Msk 0x1FF0000UL
/* PMU_MAIN.PWR_SRFREQ_WL_A */
#define PMU_MAIN_PWR_SRFREQ_WL_A_BG_CHOP_DISABLE_Pos 0UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_BG_CHOP_DISABLE_Msk 0x1UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_OSC4M_FREQ_SEL_Pos 1UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_OSC4M_FREQ_SEL_Msk 0x2UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_SR_FSW_DIV2_Pos 2UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_SR_FSW_DIV2_Msk 0x4UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_SR_MAINCOMP_HYST_Pos 3UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_SR_MAINCOMP_HYST_Msk 0x18UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_SR_LPCOMP_HYST_Pos 5UL
#define PMU_MAIN_PWR_SRFREQ_WL_A_SR_LPCOMP_HYST_Msk 0x60UL
/* PMU_MAIN.PWR_SRFREQ_WL_B */
#define PMU_MAIN_PWR_SRFREQ_WL_B_BG_CHOP_DISABLE_Pos 0UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_BG_CHOP_DISABLE_Msk 0x1UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_OSC4M_FREQ_SEL_Pos 1UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_OSC4M_FREQ_SEL_Msk 0x2UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_SR_FSW_DIV2_Pos 2UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_SR_FSW_DIV2_Msk 0x4UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_SR_MAINCOMP_HYST_Pos 3UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_SR_MAINCOMP_HYST_Msk 0x18UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_SR_LPCOMP_HYST_Pos 5UL
#define PMU_MAIN_PWR_SRFREQ_WL_B_SR_LPCOMP_HYST_Msk 0x60UL
/* PMU_MAIN.PWR_SRFREQ_BT_A */
#define PMU_MAIN_PWR_SRFREQ_BT_A_BG_CHOP_DISABLE_Pos 0UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_BG_CHOP_DISABLE_Msk 0x1UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_OSC4M_FREQ_SEL_Pos 1UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_OSC4M_FREQ_SEL_Msk 0x2UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_SR_FSW_DIV2_Pos 2UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_SR_FSW_DIV2_Msk 0x4UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_SR_MAINCOMP_HYST_Pos 3UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_SR_MAINCOMP_HYST_Msk 0x18UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_SR_LPCOMP_HYST_Pos 5UL
#define PMU_MAIN_PWR_SRFREQ_BT_A_SR_LPCOMP_HYST_Msk 0x60UL
/* PMU_MAIN.PWR_SRFREQ_BT_B */
#define PMU_MAIN_PWR_SRFREQ_BT_B_BG_CHOP_DISABLE_Pos 0UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_BG_CHOP_DISABLE_Msk 0x1UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_OSC4M_FREQ_SEL_Pos 1UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_OSC4M_FREQ_SEL_Msk 0x2UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_SR_FSW_DIV2_Pos 2UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_SR_FSW_DIV2_Msk 0x4UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_SR_MAINCOMP_HYST_Pos 3UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_SR_MAINCOMP_HYST_Msk 0x18UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_SR_LPCOMP_HYST_Pos 5UL
#define PMU_MAIN_PWR_SRFREQ_BT_B_SR_LPCOMP_HYST_Msk 0x60UL
/* PMU_MAIN.PWR_SRFREQ_DEFAULT */
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_BG_CHOP_DISABLE_Pos 0UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_BG_CHOP_DISABLE_Msk 0x1UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_OSC4M_FREQ_SEL_Pos 1UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_OSC4M_FREQ_SEL_Msk 0x2UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_SR_FSW_DIV2_Pos 2UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_SR_FSW_DIV2_Msk 0x4UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_SR_MAINCOMP_HYST_Pos 3UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_SR_MAINCOMP_HYST_Msk 0x18UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_SR_LPCOMP_HYST_Pos 5UL
#define PMU_MAIN_PWR_SRFREQ_DEFAULT_SR_LPCOMP_HYST_Msk 0x60UL
/* PMU_MAIN.PWR_SRFREQ_PRIORITY */
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_BG_CHOP_PRIORITY_Pos 0UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_BG_CHOP_PRIORITY_Msk 0x1UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_OSC4M_FREQ_PRIORITY_Pos 1UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_OSC4M_FREQ_PRIORITY_Msk 0x2UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_SR_FSW_DIV2_PRIORITY_Pos 2UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_SR_FSW_DIV2_PRIORITY_Msk 0x4UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_MAINCOMP_HYST_PRIORITY_Pos 3UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_MAINCOMP_HYST_PRIORITY_Msk 0x8UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_LPCOMP_HYST_PRIORITY_Pos 4UL
#define PMU_MAIN_PWR_SRFREQ_PRIORITY_LPCOMP_HYST_PRIORITY_Msk 0x10UL
/* PMU_MAIN.PWR_RETLDO_0 */
#define PMU_MAIN_PWR_RETLDO_0_RETLDO_EN_Pos     0UL
#define PMU_MAIN_PWR_RETLDO_0_RETLDO_EN_Msk     0x1UL
/* PMU_MAIN.PWR_RETLDO_1 */
#define PMU_MAIN_PWR_RETLDO_1_RETLDO_VOUT_Pos   0UL
#define PMU_MAIN_PWR_RETLDO_1_RETLDO_VOUT_Msk   0x1FUL
/* PMU_MAIN.PWR_RETLDO_2 */
#define PMU_MAIN_PWR_RETLDO_2_RETLDO_DTSTOVOLT_SLOPE_Pos 0UL
#define PMU_MAIN_PWR_RETLDO_2_RETLDO_DTSTOVOLT_SLOPE_Msk 0x1FUL
#define PMU_MAIN_PWR_RETLDO_2_RETLDO_DTSTOVOLT_OFFSET_Pos 8UL
#define PMU_MAIN_PWR_RETLDO_2_RETLDO_DTSTOVOLT_OFFSET_Msk 0x1FF00UL
/* PMU_MAIN.PWR_SRAMLDO */
#define PMU_MAIN_PWR_SRAMLDO_SRAMLDO_VOUT_Pos   0UL
#define PMU_MAIN_PWR_SRAMLDO_SRAMLDO_VOUT_Msk   0x1FUL
/* PMU_MAIN.PWR_MISCLDO1_0 */
#define PMU_MAIN_PWR_MISCLDO1_0_MISCLDO1_EN_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO1_0_MISCLDO1_EN_Msk 0x1UL
/* PMU_MAIN.PWR_MISCLDO1_1 */
#define PMU_MAIN_PWR_MISCLDO1_1_MISCLDO1_VOUT_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO1_1_MISCLDO1_VOUT_Msk 0x1FUL
/* PMU_MAIN.PWR_MISCLDO1_2 */
#define PMU_MAIN_PWR_MISCLDO1_2_MISCLDO1_DELAY_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO1_2_MISCLDO1_DELAY_Msk 0x3FUL
/* PMU_MAIN.PWR_MISCLDO2_0 */
#define PMU_MAIN_PWR_MISCLDO2_0_MISCLDO2_EN_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO2_0_MISCLDO2_EN_Msk 0x1UL
/* PMU_MAIN.PWR_MISCLDO2_1 */
#define PMU_MAIN_PWR_MISCLDO2_1_MISCLDO2_VOUT_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO2_1_MISCLDO2_VOUT_Msk 0x1FUL
/* PMU_MAIN.PWR_MISCLDO2_2 */
#define PMU_MAIN_PWR_MISCLDO2_2_MISCLDO2_DELAY_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO2_2_MISCLDO2_DELAY_Msk 0x3FUL
/* PMU_MAIN.PWR_MISCLDO3_0 */
#define PMU_MAIN_PWR_MISCLDO3_0_MISCLDO3_EN_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO3_0_MISCLDO3_EN_Msk 0x1UL
/* PMU_MAIN.PWR_MISCLDO3_1 */
#define PMU_MAIN_PWR_MISCLDO3_1_MISCLDO3_VOUT_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO3_1_MISCLDO3_VOUT_Msk 0x1FUL
/* PMU_MAIN.PWR_MISCLDO3_2 */
#define PMU_MAIN_PWR_MISCLDO3_2_MISCLDO3_DELAY_Pos 0UL
#define PMU_MAIN_PWR_MISCLDO3_2_MISCLDO3_DELAY_Msk 0x3FUL
/* PMU_MAIN.PWR_PALDO_WL_0 */
#define PMU_MAIN_PWR_PALDO_WL_0_PALDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_PALDO_WL_0_PALDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_PALDO_WL_1 */
#define PMU_MAIN_PWR_PALDO_WL_1_PALDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_PALDO_WL_1_PALDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_PALDO_WL_2 */
#define PMU_MAIN_PWR_PALDO_WL_2_PALDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_PALDO_WL_2_PALDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_PALDO_DEFAULT */
#define PMU_MAIN_PWR_PALDO_DEFAULT_PALDO_VOUT_Pos 0UL
#define PMU_MAIN_PWR_PALDO_DEFAULT_PALDO_VOUT_Msk 0x1FUL
#define PMU_MAIN_PWR_PALDO_DEFAULT_PALDO_EN_Pos 8UL
#define PMU_MAIN_PWR_PALDO_DEFAULT_PALDO_EN_Msk 0x100UL
/* PMU_MAIN.PWR_BTLDO_WL_0 */
#define PMU_MAIN_PWR_BTLDO_WL_0_BTLDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_BTLDO_WL_0_BTLDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_BTLDO_WL_1 */
#define PMU_MAIN_PWR_BTLDO_WL_1_BTLDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_BTLDO_WL_1_BTLDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_BTLDO_WL_2 */
#define PMU_MAIN_PWR_BTLDO_WL_2_BTLDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_BTLDO_WL_2_BTLDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_BTLDO_BT_0 */
#define PMU_MAIN_PWR_BTLDO_BT_0_BTLDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_BTLDO_BT_0_BTLDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_BTLDO_BT_1 */
#define PMU_MAIN_PWR_BTLDO_BT_1_BTLDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_BTLDO_BT_1_BTLDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_BTLDO_BT_2 */
#define PMU_MAIN_PWR_BTLDO_BT_2_BTLDO_VOUT_Pos  0UL
#define PMU_MAIN_PWR_BTLDO_BT_2_BTLDO_VOUT_Msk  0x1FUL
/* PMU_MAIN.PWR_BTLDO_DEFAULT */
#define PMU_MAIN_PWR_BTLDO_DEFAULT_BTLDO_VOUT_Pos 0UL
#define PMU_MAIN_PWR_BTLDO_DEFAULT_BTLDO_VOUT_Msk 0x1FUL
#define PMU_MAIN_PWR_BTLDO_DEFAULT_BTLDO_EN_Pos 8UL
#define PMU_MAIN_PWR_BTLDO_DEFAULT_BTLDO_EN_Msk 0x100UL


/* ECO_MAIN.CFG */
#define ECO_MAIN_CFG_FORCE_EN_Pos               0UL
#define ECO_MAIN_CFG_FORCE_EN_Msk               0x1UL
#define ECO_MAIN_CFG_ECO_EN_Pos                 31UL
#define ECO_MAIN_CFG_ECO_EN_Msk                 0x80000000UL
/* ECO_MAIN.CFG2 */
#define ECO_MAIN_CFG2_ECO_TRIM_CL_Pos           0UL
#define ECO_MAIN_CFG2_ECO_TRIM_CL_Msk           0x1FUL
#define ECO_MAIN_CFG2_ECO_TRIM_GAIN_Pos         8UL
#define ECO_MAIN_CFG2_ECO_TRIM_GAIN_Msk         0xF00UL
#define ECO_MAIN_CFG2_ECO_CTRL_AMPDETEN_Pos     16UL
#define ECO_MAIN_CFG2_ECO_CTRL_AMPDETEN_Msk     0x10000UL
/* ECO_MAIN.CFG3 */
#define ECO_MAIN_CFG3_ECO_CTRL_IBOOSTEN_Pos     0UL
#define ECO_MAIN_CFG3_ECO_CTRL_IBOOSTEN_Msk     0x1UL
#define ECO_MAIN_CFG3_ECO_CTRL_CPBOOST_Pos      4UL
#define ECO_MAIN_CFG3_ECO_CTRL_CPBOOST_Msk      0x10UL
#define ECO_MAIN_CFG3_ECO_CTRL_WDBOOST_Pos      8UL
#define ECO_MAIN_CFG3_ECO_CTRL_WDBOOST_Msk      0x100UL
/* ECO_MAIN.STATUS */
#define ECO_MAIN_STATUS_ECO_OK_Pos              0UL
#define ECO_MAIN_STATUS_ECO_OK_Msk              0x1UL
#define ECO_MAIN_STATUS_ECO_READY_Pos           1UL
#define ECO_MAIN_STATUS_ECO_READY_Msk           0x2UL


/* IMO_MAIN.CLK_IMO_CONFIG */
#define IMO_MAIN_CLK_IMO_CONFIG_DPSLP_ENABLE_Pos 30UL
#define IMO_MAIN_CLK_IMO_CONFIG_DPSLP_ENABLE_Msk 0x40000000UL
#define IMO_MAIN_CLK_IMO_CONFIG_ENABLE_Pos      31UL
#define IMO_MAIN_CLK_IMO_CONFIG_ENABLE_Msk      0x80000000UL


/* RSTCTL_MAIN_HV.RES_CAUSE_EXTEND */
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_WDT_Pos 0UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_WDT_Msk 0xFUL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_XRES_Pos 16UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_XRES_Msk 0x10000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_BODVDDD_Pos 17UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_BODVDDD_Msk 0x20000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_BODVCCD_Pos 19UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_BODVCCD_Msk 0x80000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_BODVBAT_Pos 20UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_BODVBAT_Msk 0x100000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_OVDVCCD_Pos 22UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_OVDVCCD_Msk 0x400000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_PXRES_Pos 28UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_PXRES_Msk 0x10000000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_STRUCT_XRES_Pos 29UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_STRUCT_XRES_Msk 0x20000000UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_PORVDDD_Pos 30UL
#define RSTCTL_MAIN_HV_RES_CAUSE_EXTEND_RESET_PORVDDD_Msk 0x40000000UL
/* RSTCTL_MAIN_HV.RTC_RESET */
#define RSTCTL_MAIN_HV_RTC_RESET_RESET_Pos      31UL
#define RSTCTL_MAIN_HV_RTC_RESET_RESET_Msk      0x80000000UL
/* RSTCTL_MAIN_HV.RES_PXRES_CTL */
#define RSTCTL_MAIN_HV_RES_PXRES_CTL_PXRES_TRIGGER_Pos 0UL
#define RSTCTL_MAIN_HV_RES_PXRES_CTL_PXRES_TRIGGER_Msk 0x1UL


/* ILO_MAIN.CLK_ILO_CONFIG */
#define ILO_MAIN_CLK_ILO_CONFIG_ENABLE_Pos      31UL
#define ILO_MAIN_CLK_ILO_CONFIG_ENABLE_Msk      0x80000000UL
/* ILO_MAIN.CLK_TRIM_ILO_CTL */
#define ILO_MAIN_CLK_TRIM_ILO_CTL_ILO_FTRIM_Pos 0UL
#define ILO_MAIN_CLK_TRIM_ILO_CTL_ILO_FTRIM_Msk 0x3FUL


/* PILO_MAIN.CLK_PILO_CONFIG */
#define PILO_MAIN_CLK_PILO_CONFIG_PILO_EN_Pos   31UL
#define PILO_MAIN_CLK_PILO_CONFIG_PILO_EN_Msk   0x80000000UL
/* PILO_MAIN.CLK_PILO_STATUS */
#define PILO_MAIN_CLK_PILO_STATUS_PILO_OK_Pos   0UL
#define PILO_MAIN_CLK_PILO_STATUS_PILO_OK_Msk   0x1UL


/* WCO_MAIN.CLK_WCO_CONFIG */
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_EN_Pos      3UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_EN_Msk      0x8UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_CTRL_ICLAMP_Pos 4UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_CTRL_ICLAMP_Msk 0x70UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_CTRL_FREQDET_Pos 7UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_CTRL_FREQDET_Msk 0x80UL
#define WCO_MAIN_CLK_WCO_CONFIG_PRESCALER_Pos   12UL
#define WCO_MAIN_CLK_WCO_CONFIG_PRESCALER_Msk   0x3000UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_BYPASS_Pos  16UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_BYPASS_Msk  0x10000UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_TRIM_GAIN_Pos 20UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_TRIM_GAIN_Msk 0xF00000UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_CTRL_PWRMOD_Pos 24UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_CTRL_PWRMOD_Msk 0x3000000UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_LPO_EN_Pos  28UL
#define WCO_MAIN_CLK_WCO_CONFIG_WCO_LPO_EN_Msk  0x10000000UL
/* WCO_MAIN.CLK_WCO_STATUS */
#define WCO_MAIN_CLK_WCO_STATUS_WCO_OK_Pos      0UL
#define WCO_MAIN_CLK_WCO_STATUS_WCO_OK_Msk      0x1UL
/* WCO_MAIN.WCO_INTR */
#define WCO_MAIN_WCO_INTR_WCO_OK_Pos            0UL
#define WCO_MAIN_WCO_INTR_WCO_OK_Msk            0x1UL
/* WCO_MAIN.WCO_INTR_SET */
#define WCO_MAIN_WCO_INTR_SET_WCO_OK_Pos        0UL
#define WCO_MAIN_WCO_INTR_SET_WCO_OK_Msk        0x1UL
/* WCO_MAIN.WCO_INTR_MASK */
#define WCO_MAIN_WCO_INTR_MASK_WCO_OK_Pos       0UL
#define WCO_MAIN_WCO_INTR_MASK_WCO_OK_Msk       0x1UL
/* WCO_MAIN.WCO_INTR_MASKED */
#define WCO_MAIN_WCO_INTR_MASKED_WCO_OK_Pos     0UL
#define WCO_MAIN_WCO_INTR_MASKED_WCO_OK_Msk     0x1UL


/* RTC_MAIN_RTC_ALARM.ALM_TIME */
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_Pos 0UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_Msk 0x3FUL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_EN_Pos 7UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_EN_Msk 0x80UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_Pos 8UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_Msk 0x3F00UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_EN_Pos 15UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_EN_Msk 0x8000UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_Pos 16UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_Msk 0x1F0000UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_EN_Pos 23UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_EN_Msk 0x800000UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_Pos 24UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_Msk 0x7000000UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_EN_Pos 31UL
#define RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_EN_Msk 0x80000000UL
/* RTC_MAIN_RTC_ALARM.ALM_DATE */
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_Pos 0UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_Msk 0x1FUL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_EN_Pos 7UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_EN_Msk 0x80UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_Pos 8UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_Msk 0xF00UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_EN_Pos 15UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_EN_Msk 0x8000UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_EN_Pos  31UL
#define RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_EN_Msk  0x80000000UL


/* RTC_MAIN_CSV_RTC.REF_CTL */
#define RTC_MAIN_CSV_RTC_REF_CTL_CSV_STARTUP_Pos 0UL
#define RTC_MAIN_CSV_RTC_REF_CTL_CSV_STARTUP_Msk 0xFFUL
#define RTC_MAIN_CSV_RTC_REF_CTL_CSV_EN_Pos     31UL
#define RTC_MAIN_CSV_RTC_REF_CTL_CSV_EN_Msk     0x80000000UL
/* RTC_MAIN_CSV_RTC.REF_LIMIT */
#define RTC_MAIN_CSV_RTC_REF_LIMIT_CSV_LOWER_Pos 0UL
#define RTC_MAIN_CSV_RTC_REF_LIMIT_CSV_LOWER_Msk 0xFFUL
#define RTC_MAIN_CSV_RTC_REF_LIMIT_CSV_UPPER_Pos 16UL
#define RTC_MAIN_CSV_RTC_REF_LIMIT_CSV_UPPER_Msk 0xFF0000UL
/* RTC_MAIN_CSV_RTC.MON_CTL */
#define RTC_MAIN_CSV_RTC_MON_CTL_CSV_PERIOD_Pos 0UL
#define RTC_MAIN_CSV_RTC_MON_CTL_CSV_PERIOD_Msk 0xFFUL
/* RTC_MAIN_CSV_RTC.REF_SEL */
#define RTC_MAIN_CSV_RTC_REF_SEL_RTC_REF_MUX_Pos 0UL
#define RTC_MAIN_CSV_RTC_REF_SEL_RTC_REF_MUX_Msk 0x3UL


/* RTC_MAIN.CLK_RTC_CONFIG */
#define RTC_MAIN_CLK_RTC_CONFIG_CLK_RTC_SEL_Pos 8UL
#define RTC_MAIN_CLK_RTC_CONFIG_CLK_RTC_SEL_Msk 0x300UL
#define RTC_MAIN_CLK_RTC_CONFIG_PRESCALER_Pos   12UL
#define RTC_MAIN_CLK_RTC_CONFIG_PRESCALER_Msk   0x3000UL
/* RTC_MAIN.RTC_RW */
#define RTC_MAIN_RTC_RW_READ_Pos                0UL
#define RTC_MAIN_RTC_RW_READ_Msk                0x1UL
#define RTC_MAIN_RTC_RW_WRITE_Pos               1UL
#define RTC_MAIN_RTC_RW_WRITE_Msk               0x2UL
/* RTC_MAIN.CAL_CTL */
#define RTC_MAIN_CAL_CTL_CALIB_VAL_Pos          0UL
#define RTC_MAIN_CAL_CTL_CALIB_VAL_Msk          0x3FUL
#define RTC_MAIN_CAL_CTL_CALIB_SIGN_Pos         6UL
#define RTC_MAIN_CAL_CTL_CALIB_SIGN_Msk         0x40UL
#define RTC_MAIN_CAL_CTL_CAL_COMP_PER_MIN_Pos   16UL
#define RTC_MAIN_CAL_CTL_CAL_COMP_PER_MIN_Msk   0x30000UL
#define RTC_MAIN_CAL_CTL_MAX_CALIBS_LAST_MIN_Pos 20UL
#define RTC_MAIN_CAL_CTL_MAX_CALIBS_LAST_MIN_Msk 0xF00000UL
#define RTC_MAIN_CAL_CTL_CAL_SEL_Pos            28UL
#define RTC_MAIN_CAL_CTL_CAL_SEL_Msk            0x30000000UL
#define RTC_MAIN_CAL_CTL_CAL_OUT_Pos            31UL
#define RTC_MAIN_CAL_CTL_CAL_OUT_Msk            0x80000000UL
/* RTC_MAIN.STATUS */
#define RTC_MAIN_STATUS_RTC_BUSY_Pos            0UL
#define RTC_MAIN_STATUS_RTC_BUSY_Msk            0x1UL
/* RTC_MAIN.RTC_TIME */
#define RTC_MAIN_RTC_TIME_RTC_SEC_Pos           0UL
#define RTC_MAIN_RTC_TIME_RTC_SEC_Msk           0x3FUL
#define RTC_MAIN_RTC_TIME_RTC_MIN_Pos           8UL
#define RTC_MAIN_RTC_TIME_RTC_MIN_Msk           0x3F00UL
#define RTC_MAIN_RTC_TIME_RTC_HOUR_Pos          16UL
#define RTC_MAIN_RTC_TIME_RTC_HOUR_Msk          0x1F0000UL
#define RTC_MAIN_RTC_TIME_CTRL_12HR_Pos         22UL
#define RTC_MAIN_RTC_TIME_CTRL_12HR_Msk         0x400000UL
#define RTC_MAIN_RTC_TIME_RTC_DAY_Pos           24UL
#define RTC_MAIN_RTC_TIME_RTC_DAY_Msk           0x7000000UL
/* RTC_MAIN.RTC_DATE */
#define RTC_MAIN_RTC_DATE_RTC_DATE_Pos          0UL
#define RTC_MAIN_RTC_DATE_RTC_DATE_Msk          0x1FUL
#define RTC_MAIN_RTC_DATE_RTC_MON_Pos           8UL
#define RTC_MAIN_RTC_DATE_RTC_MON_Msk           0xF00UL
#define RTC_MAIN_RTC_DATE_RTC_YEAR_Pos          16UL
#define RTC_MAIN_RTC_DATE_RTC_YEAR_Msk          0x7F0000UL
/* RTC_MAIN.INTR */
#define RTC_MAIN_INTR_ALARM_Pos                 0UL
#define RTC_MAIN_INTR_ALARM_Msk                 0xFFUL
#define RTC_MAIN_INTR_CENTURY_Pos               8UL
#define RTC_MAIN_INTR_CENTURY_Msk               0x100UL
#define RTC_MAIN_INTR_CSV_RTC_Pos               9UL
#define RTC_MAIN_INTR_CSV_RTC_Msk               0x200UL
/* RTC_MAIN.INTR_SET */
#define RTC_MAIN_INTR_SET_ALARM_Pos             0UL
#define RTC_MAIN_INTR_SET_ALARM_Msk             0xFFUL
#define RTC_MAIN_INTR_SET_CENTURY_Pos           8UL
#define RTC_MAIN_INTR_SET_CENTURY_Msk           0x100UL
#define RTC_MAIN_INTR_SET_CSV_RTC_Pos           9UL
#define RTC_MAIN_INTR_SET_CSV_RTC_Msk           0x200UL
/* RTC_MAIN.INTR_MASK */
#define RTC_MAIN_INTR_MASK_ALARM_Pos            0UL
#define RTC_MAIN_INTR_MASK_ALARM_Msk            0xFFUL
#define RTC_MAIN_INTR_MASK_CENTURY_Pos          8UL
#define RTC_MAIN_INTR_MASK_CENTURY_Msk          0x100UL
#define RTC_MAIN_INTR_MASK_CSV_RTC_Pos          9UL
#define RTC_MAIN_INTR_MASK_CSV_RTC_Msk          0x200UL
/* RTC_MAIN.INTR_MASKED */
#define RTC_MAIN_INTR_MASKED_ALARM_Pos          0UL
#define RTC_MAIN_INTR_MASKED_ALARM_Msk          0xFFUL
#define RTC_MAIN_INTR_MASKED_CENTURY_Pos        8UL
#define RTC_MAIN_INTR_MASKED_CENTURY_Msk        0x100UL
#define RTC_MAIN_INTR_MASKED_CSV_RTC_Pos        9UL
#define RTC_MAIN_INTR_MASKED_CSV_RTC_Msk        0x200UL
/* RTC_MAIN.TICKS_MS */
#define RTC_MAIN_TICKS_MS_CNT1024HZ_Pos         0UL
#define RTC_MAIN_TICKS_MS_CNT1024HZ_Msk         0x3FFUL
/* RTC_MAIN.CAL_STATUS */
#define RTC_MAIN_CAL_STATUS_NEGATIVE_CAL_SCHEDULED_Pos 0UL
#define RTC_MAIN_CAL_STATUS_NEGATIVE_CAL_SCHEDULED_Msk 0x1UL


/* WDT_MAIN.WDT_CTL */
#define WDT_MAIN_WDT_CTL_WDT_EN_Pos             0UL
#define WDT_MAIN_WDT_CTL_WDT_EN_Msk             0x1UL
#define WDT_MAIN_WDT_CTL_WDT_CLK_SEL_Pos        4UL
#define WDT_MAIN_WDT_CTL_WDT_CLK_SEL_Msk        0x30UL
#define WDT_MAIN_WDT_CTL_MASK_WDT_RESET_Pos     16UL
#define WDT_MAIN_WDT_CTL_MASK_WDT_RESET_Msk     0x10000UL
/* WDT_MAIN.WDT_CNT */
#define WDT_MAIN_WDT_CNT_COUNTER_Pos            0UL
#define WDT_MAIN_WDT_CNT_COUNTER_Msk            0xFFFFFFFFUL
/* WDT_MAIN.WDT_MATCH */
#define WDT_MAIN_WDT_MATCH_MATCH_Pos            0UL
#define WDT_MAIN_WDT_MATCH_MATCH_Msk            0xFFFFFFFFUL
/* WDT_MAIN.WDT_MATCH2 */
#define WDT_MAIN_WDT_MATCH2_IGNORE_BITS_ABOVE_Pos 0UL
#define WDT_MAIN_WDT_MATCH2_IGNORE_BITS_ABOVE_Msk 0x1FUL
/* WDT_MAIN.WDT_INTR */
#define WDT_MAIN_WDT_INTR_WDT_MATCH_Pos         0UL
#define WDT_MAIN_WDT_INTR_WDT_MATCH_Msk         0x1UL
/* WDT_MAIN.WDT_INTR_SET */
#define WDT_MAIN_WDT_INTR_SET_WDT_MATCH_Pos     0UL
#define WDT_MAIN_WDT_INTR_SET_WDT_MATCH_Msk     0x1UL
/* WDT_MAIN.WDT_INTR_MASK */
#define WDT_MAIN_WDT_INTR_MASK_WDT_MATCH_Pos    0UL
#define WDT_MAIN_WDT_INTR_MASK_WDT_MATCH_Msk    0x1UL
/* WDT_MAIN.WDT_INTR_MASKED */
#define WDT_MAIN_WDT_INTR_MASKED_WDT_MATCH_Pos  0UL
#define WDT_MAIN_WDT_INTR_MASKED_WDT_MATCH_Msk  0x1UL
/* WDT_MAIN.WDT_LOCK */
#define WDT_MAIN_WDT_LOCK_WDT_LOCK_Pos          0UL
#define WDT_MAIN_WDT_LOCK_WDT_LOCK_Msk          0x3UL
/* WDT_MAIN.WDT_STATUS */
#define WDT_MAIN_WDT_STATUS_BUSY_Pos            0UL
#define WDT_MAIN_WDT_STATUS_BUSY_Msk            0x1UL


/* SUPCTL_MAIN_HV.BREG_SET0 */
#define SUPCTL_MAIN_HV_BREG_SET0_BREG_Pos       0UL
#define SUPCTL_MAIN_HV_BREG_SET0_BREG_Msk       0xFFFFFFFFUL
/* SUPCTL_MAIN_HV.BREG_SET1 */
#define SUPCTL_MAIN_HV_BREG_SET1_BREG_Pos       0UL
#define SUPCTL_MAIN_HV_BREG_SET1_BREG_Msk       0xFFFFFFFFUL
/* SUPCTL_MAIN_HV.BREG_SET2 */
#define SUPCTL_MAIN_HV_BREG_SET2_BREG_Pos       0UL
#define SUPCTL_MAIN_HV_BREG_SET2_BREG_Msk       0xFFFFFFFFUL
/* SUPCTL_MAIN_HV.BREG_SET3 */
#define SUPCTL_MAIN_HV_BREG_SET3_BREG_Pos       0UL
#define SUPCTL_MAIN_HV_BREG_SET3_BREG_Msk       0xFFFFFFFFUL


/* PMU_AUX.PWR_CONFIG_PMU */
#define PMU_AUX_PWR_CONFIG_PMU_BG_CHOP_DELAY_Pos 0UL
#define PMU_AUX_PWR_CONFIG_PMU_BG_CHOP_DELAY_Msk 0x3UL
#define PMU_AUX_PWR_CONFIG_PMU_BG_LP_CLK_SEL_Pos 2UL
#define PMU_AUX_PWR_CONFIG_PMU_BG_LP_CLK_SEL_Msk 0x4UL
#define PMU_AUX_PWR_CONFIG_PMU_BG_FORCE_EN_Pos  3UL
#define PMU_AUX_PWR_CONFIG_PMU_BG_FORCE_EN_Msk  0x8UL
#define PMU_AUX_PWR_CONFIG_PMU_PMU_SPARE1_Pos   8UL
#define PMU_AUX_PWR_CONFIG_PMU_PMU_SPARE1_Msk   0xFF00UL
#define PMU_AUX_PWR_CONFIG_PMU_PMU_SPARE2_Pos   16UL
#define PMU_AUX_PWR_CONFIG_PMU_PMU_SPARE2_Msk   0xFF0000UL
/* PMU_AUX.PWR_TRIM_BG_0 */
#define PMU_AUX_PWR_TRIM_BG_0_HPBG_TRIM_Pos     0UL
#define PMU_AUX_PWR_TRIM_BG_0_HPBG_TRIM_Msk     0xFUL
/* PMU_AUX.PWR_TRIM_BG_1 */
#define PMU_AUX_PWR_TRIM_BG_1_HPBG_RCTAT_ADJ_Pos 0UL
#define PMU_AUX_PWR_TRIM_BG_1_HPBG_RCTAT_ADJ_Msk 0xFUL
/* PMU_AUX.PWR_TEST_BG */
#define PMU_AUX_PWR_TEST_BG_ADFT_EN_Pos         0UL
#define PMU_AUX_PWR_TEST_BG_ADFT_EN_Msk         0x1UL
#define PMU_AUX_PWR_TEST_BG_ADFT_SEL_Pos        1UL
#define PMU_AUX_PWR_TEST_BG_ADFT_SEL_Msk        0x2UL
/* PMU_AUX.PWR_TEST_AMUX */
#define PMU_AUX_PWR_TEST_AMUX_AMUX_EN_Pos       0UL
#define PMU_AUX_PWR_TEST_AMUX_AMUX_EN_Msk       0x1UL
#define PMU_AUX_PWR_TEST_AMUX_AMUX1_SEL_Pos     8UL
#define PMU_AUX_PWR_TEST_AMUX_AMUX1_SEL_Msk     0x1F00UL
/* PMU_AUX.PWR_TEST_DMUX */
#define PMU_AUX_PWR_TEST_DMUX_DMUX_EN_Pos       0UL
#define PMU_AUX_PWR_TEST_DMUX_DMUX_EN_Msk       0x1UL
#define PMU_AUX_PWR_TEST_DMUX_DMUX1_SEL_Pos     8UL
#define PMU_AUX_PWR_TEST_DMUX_DMUX1_SEL_Msk     0x3F00UL
#define PMU_AUX_PWR_TEST_DMUX_DMUX2_SEL_Pos     16UL
#define PMU_AUX_PWR_TEST_DMUX_DMUX2_SEL_Msk     0x1F0000UL
/* PMU_AUX.PWR_READ_TARGET */
#define PMU_AUX_PWR_READ_TARGET_TARGET_CORE_INDEX_Pos 0UL
#define PMU_AUX_PWR_READ_TARGET_TARGET_CORE_INDEX_Msk 0x3UL
#define PMU_AUX_PWR_READ_TARGET_TARGET_SR_INDEX_Pos 2UL
#define PMU_AUX_PWR_READ_TARGET_TARGET_SR_INDEX_Msk 0x1CUL
#define PMU_AUX_PWR_READ_TARGET_TARGET_SR_LOAD_Pos 5UL
#define PMU_AUX_PWR_READ_TARGET_TARGET_SR_LOAD_Msk 0xFE0UL
#define PMU_AUX_PWR_READ_TARGET_TARGET_SR_MODE_Pos 12UL
#define PMU_AUX_PWR_READ_TARGET_TARGET_SR_MODE_Msk 0x7000UL
#define PMU_AUX_PWR_READ_TARGET_PMU_NEW_TARGET_Pos 15UL
#define PMU_AUX_PWR_READ_TARGET_PMU_NEW_TARGET_Msk 0x8000UL
/* PMU_AUX.PWR_READ_PMU */
#define PMU_AUX_PWR_READ_PMU_PMU_INIT_DONE_Pos  0UL
#define PMU_AUX_PWR_READ_PMU_PMU_INIT_DONE_Msk  0x1UL
#define PMU_AUX_PWR_READ_PMU_PMU_DONE_Pos       1UL
#define PMU_AUX_PWR_READ_PMU_PMU_DONE_Msk       0x2UL
#define PMU_AUX_PWR_READ_PMU_PMU_SM_STATE_Pos   8UL
#define PMU_AUX_PWR_READ_PMU_PMU_SM_STATE_Msk   0xF00UL
/* PMU_AUX.PWR_TRIM_OSC_0 */
#define PMU_AUX_PWR_TRIM_OSC_0_OSC_CAL_MANUAL_8M_Pos 0UL
#define PMU_AUX_PWR_TRIM_OSC_0_OSC_CAL_MANUAL_8M_Msk 0x1UL
#define PMU_AUX_PWR_TRIM_OSC_0_OSC_CAL_MANUAL_4M_Pos 1UL
#define PMU_AUX_PWR_TRIM_OSC_0_OSC_CAL_MANUAL_4M_Msk 0x2UL
/* PMU_AUX.PWR_TRIM_OSC_1 */
#define PMU_AUX_PWR_TRIM_OSC_1_OSC_CAL_MANUAL_CODE_8M_Pos 0UL
#define PMU_AUX_PWR_TRIM_OSC_1_OSC_CAL_MANUAL_CODE_8M_Msk 0x1FUL
/* PMU_AUX.PWR_TRIM_OSC_2 */
#define PMU_AUX_PWR_TRIM_OSC_2_OSC_CAL_MANUAL_CODE_4M_Pos 0UL
#define PMU_AUX_PWR_TRIM_OSC_2_OSC_CAL_MANUAL_CODE_4M_Msk 0x1FUL
/* PMU_AUX.PWR_TEST_OSC_0 */
#define PMU_AUX_PWR_TEST_OSC_0_OSC8M_FORCE_EN_Pos 0UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC8M_FORCE_EN_Msk 0x1UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC4M_FORCE_EN_Pos 1UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC4M_FORCE_EN_Msk 0x2UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC_CAL_FREQ_SEL_Pos 2UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC_CAL_FREQ_SEL_Msk 0x4UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC_CAL_RESET_Pos 3UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC_CAL_RESET_Msk 0x8UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC_CAL_START_Pos 4UL
#define PMU_AUX_PWR_TEST_OSC_0_OSC_CAL_START_Msk 0x10UL
/* PMU_AUX.PWR_TEST_OSC_1 */
#define PMU_AUX_PWR_TEST_OSC_1_OSC8M_PERIODS_Pos 0UL
#define PMU_AUX_PWR_TEST_OSC_1_OSC8M_PERIODS_Msk 0x3FUL
#define PMU_AUX_PWR_TEST_OSC_1_OSC8M_COUNT_Pos  8UL
#define PMU_AUX_PWR_TEST_OSC_1_OSC8M_COUNT_Msk  0x7F00UL
#define PMU_AUX_PWR_TEST_OSC_1_OSC4M_PERIODS_Pos 16UL
#define PMU_AUX_PWR_TEST_OSC_1_OSC4M_PERIODS_Msk 0x3F0000UL
#define PMU_AUX_PWR_TEST_OSC_1_OSC4M_COUNT_Pos  24UL
#define PMU_AUX_PWR_TEST_OSC_1_OSC4M_COUNT_Msk  0x7F000000UL
/* PMU_AUX.PWR_READ_OSC_0 */
#define PMU_AUX_PWR_READ_OSC_0_OSC_CAL_DONE_Pos 0UL
#define PMU_AUX_PWR_READ_OSC_0_OSC_CAL_DONE_Msk 0x1UL
/* PMU_AUX.PWR_READ_OSC_1 */
#define PMU_AUX_PWR_READ_OSC_1_OSC_CAL_CODE_8M_Pos 0UL
#define PMU_AUX_PWR_READ_OSC_1_OSC_CAL_CODE_8M_Msk 0x1FUL
/* PMU_AUX.PWR_READ_OSC_2 */
#define PMU_AUX_PWR_READ_OSC_2_OSC_CAL_CODE_4M_Pos 0UL
#define PMU_AUX_PWR_READ_OSC_2_OSC_CAL_CODE_4M_Msk 0x1FUL
/* PMU_AUX.PWR_TEST_DTS */
#define PMU_AUX_PWR_TEST_DTS_DTS_OVERRIDE_EN_Pos 0UL
#define PMU_AUX_PWR_TEST_DTS_DTS_OVERRIDE_EN_Msk 0x1UL
#define PMU_AUX_PWR_TEST_DTS_DTS_OVERRIDE_CODE_Pos 8UL
#define PMU_AUX_PWR_TEST_DTS_DTS_OVERRIDE_CODE_Msk 0x3FF00UL
/* PMU_AUX.PWR_READ_DTS */
#define PMU_AUX_PWR_READ_DTS_DTS_CODE_LAT_Pos   0UL
#define PMU_AUX_PWR_READ_DTS_DTS_CODE_LAT_Msk   0x3FFUL
/* PMU_AUX.PWR_TRIM_VBAT_BOD */
#define PMU_AUX_PWR_TRIM_VBAT_BOD_VDDBAT_BOD_TRIM_Pos 0UL
#define PMU_AUX_PWR_TRIM_VBAT_BOD_VDDBAT_BOD_TRIM_Msk 0x1FUL
/* PMU_AUX.PWR_READ_VBAT_BOD */
#define PMU_AUX_PWR_READ_VBAT_BOD_PMU_VBAT_BOK_Pos 0UL
#define PMU_AUX_PWR_READ_VBAT_BOD_PMU_VBAT_BOK_Msk 0x1UL
/* PMU_AUX.PWR_CONFIG_SR_0 */
#define PMU_AUX_PWR_CONFIG_SR_0_SR_EN_Pos       0UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_EN_Msk       0x1UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_SS_ADJ_Pos   1UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_SS_ADJ_Msk   0x6UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_LP_IPEAK_Pos 3UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_LP_IPEAK_Msk 0x18UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_RAMP_ADJ_Pos 5UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_RAMP_ADJ_Msk 0xE0UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_DIS_COMP_LATCH_Pos 8UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_DIS_COMP_LATCH_Msk 0x100UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_MAINCOMP_RATIO_Pos 9UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_MAINCOMP_RATIO_Msk 0x200UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_MAINCOMP_LP_DIS_Pos 10UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_MAINCOMP_LP_DIS_Msk 0x400UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_R1_ADJ_Pos   11UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_R1_ADJ_Msk   0x3800UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_C2_ADJ_Pos   14UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_C2_ADJ_Msk   0x1C000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_ZCD_TRIM_Pos 17UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_ZCD_TRIM_Msk 0x60000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_SPARE_Pos    19UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_SPARE_Msk    0x80000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_DIS_OCD_Pos  20UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_DIS_OCD_Msk  0x100000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_LIMIT_Pos 21UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_LIMIT_Msk 0x600000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_COUNT_Pos 23UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_COUNT_Msk 0x800000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_BLANK_Pos 24UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_BLANK_Msk 0x3000000UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_DIS_DLY_Pos 26UL
#define PMU_AUX_PWR_CONFIG_SR_0_SR_OCD_DIS_DLY_Msk 0x4000000UL
/* PMU_AUX.PWR_CONFIG_SR_1 */
#define PMU_AUX_PWR_CONFIG_SR_1_SR_LP_VREF_HIGH_ADJ_Pos 0UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_LP_VREF_HIGH_ADJ_Msk 0x7UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_LP_CNT_LIMIT_Pos 3UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_LP_CNT_LIMIT_Msk 0xF8UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_STGON_DLY_Pos 8UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_STGON_DLY_Msk 0x300UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_STGOFF_DLY_Pos 10UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_STGOFF_DLY_Msk 0xC00UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRNP_Pos 12UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRNP_Msk 0x3000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRNN_Pos 14UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRNN_Msk 0xC000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRPP_Pos 16UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRPP_Msk 0x30000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRPN_Pos 18UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_DRV_STRPN_Msk 0xC0000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_NOFF_DLY_Pos 20UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_NOFF_DLY_Msk 0x700000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_POFF_DLY_Pos 23UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_POFF_DLY_Msk 0x3800000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_VLX_FORCE_EN_Pos 26UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_VLX_FORCE_EN_Msk 0x4000000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_VLX_FORCE_SEL_Pos 27UL
#define PMU_AUX_PWR_CONFIG_SR_1_SR_VLX_FORCE_SEL_Msk 0x8000000UL
#define PMU_AUX_PWR_CONFIG_SR_1_SRFREQ_OVERRIDE_Pos 28UL
#define PMU_AUX_PWR_CONFIG_SR_1_SRFREQ_OVERRIDE_Msk 0x10000000UL
/* PMU_AUX.PWR_TRIM_SR_0 */
#define PMU_AUX_PWR_TRIM_SR_0_SR_PWM_PFM_TRIM_Pos 0UL
#define PMU_AUX_PWR_TRIM_SR_0_SR_PWM_PFM_TRIM_Msk 0xFUL
/* PMU_AUX.PWR_TRIM_SR_1 */
#define PMU_AUX_PWR_TRIM_SR_1_SR_LPPFM_TRIM_Pos 0UL
#define PMU_AUX_PWR_TRIM_SR_1_SR_LPPFM_TRIM_Msk 0xFUL
/* PMU_AUX.PWR_TRIM_SR_2 */
#define PMU_AUX_PWR_TRIM_SR_2_SR_LP_TRIM_Pos    0UL
#define PMU_AUX_PWR_TRIM_SR_2_SR_LP_TRIM_Msk    0x1FUL
/* PMU_AUX.PWR_READ_SR */
#define PMU_AUX_PWR_READ_SR_SR_SM_STATE_Pos     0UL
#define PMU_AUX_PWR_READ_SR_SR_SM_STATE_Msk     0x7FUL
#define PMU_AUX_PWR_READ_SR_PMU_SR_POK_Pos      7UL
#define PMU_AUX_PWR_READ_SR_PMU_SR_POK_Msk      0x80UL
#define PMU_AUX_PWR_READ_SR_SR_VOUT_Pos         8UL
#define PMU_AUX_PWR_READ_SR_SR_VOUT_Msk         0x3F00UL
#define PMU_AUX_PWR_READ_SR_SR_SLICE_Pos        14UL
#define PMU_AUX_PWR_READ_SR_SR_SLICE_Msk        0x1C000UL
#define PMU_AUX_PWR_READ_SR_SR_MODE_Pos         17UL
#define PMU_AUX_PWR_READ_SR_SR_MODE_Msk         0xE0000UL
#define PMU_AUX_PWR_READ_SR_SR_HP_VOUT_DTS_Pos  20UL
#define PMU_AUX_PWR_READ_SR_SR_HP_VOUT_DTS_Msk  0x3F00000UL
#define PMU_AUX_PWR_READ_SR_SR_LP_VOUT_DTS_Pos  26UL
#define PMU_AUX_PWR_READ_SR_SR_LP_VOUT_DTS_Msk  0xFC000000UL
/* PMU_AUX.PWR_READ_SRFREQ */
#define PMU_AUX_PWR_READ_SRFREQ_BG_CHOP_DISABLE_Pos 0UL
#define PMU_AUX_PWR_READ_SRFREQ_BG_CHOP_DISABLE_Msk 0x1UL
#define PMU_AUX_PWR_READ_SRFREQ_OSC4M_FREQ_SEL_Pos 1UL
#define PMU_AUX_PWR_READ_SRFREQ_OSC4M_FREQ_SEL_Msk 0x2UL
#define PMU_AUX_PWR_READ_SRFREQ_SR_FSW_DIV2_Pos 2UL
#define PMU_AUX_PWR_READ_SRFREQ_SR_FSW_DIV2_Msk 0x4UL
#define PMU_AUX_PWR_READ_SRFREQ_SR_MAINCOMP_HYST_Pos 3UL
#define PMU_AUX_PWR_READ_SRFREQ_SR_MAINCOMP_HYST_Msk 0x18UL
#define PMU_AUX_PWR_READ_SRFREQ_SR_LPCOMP_HYST_Pos 5UL
#define PMU_AUX_PWR_READ_SRFREQ_SR_LPCOMP_HYST_Msk 0x60UL
/* PMU_AUX.PWR_CONFIG_CLDO */
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_EN_Pos     0UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_EN_Msk     0x1UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_LEAKSENSE_EN_Pos 1UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_LEAKSENSE_EN_Msk 0x2UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_BYP_THRESHOLD_Pos 2UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_BYP_THRESHOLD_Msk 0x3CUL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_BYP_OFFSET_Pos 6UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_BYP_OFFSET_Msk 0x3C0UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_FALL_BYP_VTH_Pos 10UL
#define PMU_AUX_PWR_CONFIG_CLDO_CLDO_FALL_BYP_VTH_Msk 0xFC00UL
/* PMU_AUX.PWR_READ_CLDO */
#define PMU_AUX_PWR_READ_CLDO_CLDO_EN_Pos       0UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_EN_Msk       0x1UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_BYPASS_Pos   1UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_BYPASS_Msk   0x2UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_BYPASS_NMOS_Pos 2UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_BYPASS_NMOS_Msk 0x4UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_VOUT_Pos     8UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_VOUT_Msk     0x1F00UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_VOUT_DTS_Pos 16UL
#define PMU_AUX_PWR_READ_CLDO_CLDO_VOUT_DTS_Msk 0x1F0000UL
/* PMU_AUX.PWR_CONFIG_RETLDO_0 */
#define PMU_AUX_PWR_CONFIG_RETLDO_0_RETLDO_TRIM_Pos 0UL
#define PMU_AUX_PWR_CONFIG_RETLDO_0_RETLDO_TRIM_Msk 0x7UL
/* PMU_AUX.PWR_CONFIG_RETLDO_1 */
#define PMU_AUX_PWR_CONFIG_RETLDO_1_RETLDO_MAXBIAS_THR_Pos 0UL
#define PMU_AUX_PWR_CONFIG_RETLDO_1_RETLDO_MAXBIAS_THR_Msk 0x3FUL
#define PMU_AUX_PWR_CONFIG_RETLDO_1_RETLDO_EN_LEAK_Pos 6UL
#define PMU_AUX_PWR_CONFIG_RETLDO_1_RETLDO_EN_LEAK_Msk 0x40UL
#define PMU_AUX_PWR_CONFIG_RETLDO_1_RETLDO_BYPASS_Pos 7UL
#define PMU_AUX_PWR_CONFIG_RETLDO_1_RETLDO_BYPASS_Msk 0x80UL
/* PMU_AUX.PWR_READ_RETLDO */
#define PMU_AUX_PWR_READ_RETLDO_RETLDO_VOUT_Pos 0UL
#define PMU_AUX_PWR_READ_RETLDO_RETLDO_VOUT_Msk 0x1FUL
#define PMU_AUX_PWR_READ_RETLDO_RETLDO_VOUT_DTS_Pos 8UL
#define PMU_AUX_PWR_READ_RETLDO_RETLDO_VOUT_DTS_Msk 0x1F00UL
/* PMU_AUX.PWR_READ_SRAMLDO */
#define PMU_AUX_PWR_READ_SRAMLDO_SRAMLDO_EN_Pos 0UL
#define PMU_AUX_PWR_READ_SRAMLDO_SRAMLDO_EN_Msk 0x1UL
/* PMU_AUX.PWR_CONFIG_MISCLDO1 */
#define PMU_AUX_PWR_CONFIG_MISCLDO1_MISCLDO1_EN_LEAK_Pos 0UL
#define PMU_AUX_PWR_CONFIG_MISCLDO1_MISCLDO1_EN_LEAK_Msk 0x1UL
/* PMU_AUX.PWR_READ_MISCLDO1 */
#define PMU_AUX_PWR_READ_MISCLDO1_MISCLDO1_DONE_Pos 1UL
#define PMU_AUX_PWR_READ_MISCLDO1_MISCLDO1_DONE_Msk 0x2UL
/* PMU_AUX.PWR_CONFIG_MISCLDO2 */
#define PMU_AUX_PWR_CONFIG_MISCLDO2_MISCLDO2_EN_LEAK_Pos 0UL
#define PMU_AUX_PWR_CONFIG_MISCLDO2_MISCLDO2_EN_LEAK_Msk 0x1UL
/* PMU_AUX.PWR_READ_MISCLDO2 */
#define PMU_AUX_PWR_READ_MISCLDO2_MISCLDO2_DONE_Pos 1UL
#define PMU_AUX_PWR_READ_MISCLDO2_MISCLDO2_DONE_Msk 0x2UL
/* PMU_AUX.PWR_CONFIG_MISCLDO3 */
#define PMU_AUX_PWR_CONFIG_MISCLDO3_MISCLDO3_EN_LEAK_Pos 0UL
#define PMU_AUX_PWR_CONFIG_MISCLDO3_MISCLDO3_EN_LEAK_Msk 0x1UL
/* PMU_AUX.PWR_READ_MISCLDO3 */
#define PMU_AUX_PWR_READ_MISCLDO3_MISCLDO3_DONE_Pos 1UL
#define PMU_AUX_PWR_READ_MISCLDO3_MISCLDO3_DONE_Msk 0x2UL
/* PMU_AUX.PWR_CONFIG_LDO1P8 */
#define PMU_AUX_PWR_CONFIG_LDO1P8_LDO1P8_FORCE_HP_Pos 0UL
#define PMU_AUX_PWR_CONFIG_LDO1P8_LDO1P8_FORCE_HP_Msk 0x1UL
/* PMU_AUX.PWR_CONFIG_PALDO_0 */
#define PMU_AUX_PWR_CONFIG_PALDO_0_PALDO_INRUSH_ADJUST_Pos 0UL
#define PMU_AUX_PWR_CONFIG_PALDO_0_PALDO_INRUSH_ADJUST_Msk 0x3UL
/* PMU_AUX.PWR_CONFIG_PALDO_1 */
#define PMU_AUX_PWR_CONFIG_PALDO_1_PALDO_INRUSH_DELAY_Pos 0UL
#define PMU_AUX_PWR_CONFIG_PALDO_1_PALDO_INRUSH_DELAY_Msk 0xFFUL
/* PMU_AUX.PWR_READ_PALDO */
#define PMU_AUX_PWR_READ_PALDO_PALDO_EN_Pos     0UL
#define PMU_AUX_PWR_READ_PALDO_PALDO_EN_Msk     0x1UL
#define PMU_AUX_PWR_READ_PALDO_PALDO_DONE_Pos   1UL
#define PMU_AUX_PWR_READ_PALDO_PALDO_DONE_Msk   0x2UL
#define PMU_AUX_PWR_READ_PALDO_PALDO_VOUT_Pos   2UL
#define PMU_AUX_PWR_READ_PALDO_PALDO_VOUT_Msk   0x7CUL
/* PMU_AUX.PWR_CONFIG_BTLDO_0 */
#define PMU_AUX_PWR_CONFIG_BTLDO_0_BTLDO_INRUSH_ADJUST_Pos 0UL
#define PMU_AUX_PWR_CONFIG_BTLDO_0_BTLDO_INRUSH_ADJUST_Msk 0x3UL
/* PMU_AUX.PWR_CONFIG_BTLDO_1 */
#define PMU_AUX_PWR_CONFIG_BTLDO_1_BTLDO_INRUSH_DELAY_Pos 0UL
#define PMU_AUX_PWR_CONFIG_BTLDO_1_BTLDO_INRUSH_DELAY_Msk 0xFFUL
/* PMU_AUX.PWR_READ_BTLDO */
#define PMU_AUX_PWR_READ_BTLDO_BTLDO_EN_Pos     0UL
#define PMU_AUX_PWR_READ_BTLDO_BTLDO_EN_Msk     0x1UL
#define PMU_AUX_PWR_READ_BTLDO_BTLDO_DONE_Pos   1UL
#define PMU_AUX_PWR_READ_BTLDO_BTLDO_DONE_Msk   0x2UL
#define PMU_AUX_PWR_READ_BTLDO_BTLDO_VOUT_Pos   2UL
#define PMU_AUX_PWR_READ_BTLDO_BTLDO_VOUT_Msk   0x7CUL


/* ECO_AUX.CLK_TRIM_ECO_CTL */
#define ECO_AUX_CLK_TRIM_ECO_CTL_ECO_TRIM_FBK_Pos 16UL
#define ECO_AUX_CLK_TRIM_ECO_CTL_ECO_TRIM_FBK_Msk 0x30000UL
#define ECO_AUX_CLK_TRIM_ECO_CTL_ECO_TRIM_WDHYST_Pos 18UL
#define ECO_AUX_CLK_TRIM_ECO_CTL_ECO_TRIM_WDHYST_Msk 0xC0000UL
#define ECO_AUX_CLK_TRIM_ECO_CTL_ECO_TRIM_IREF_Pos 20UL
#define ECO_AUX_CLK_TRIM_ECO_CTL_ECO_TRIM_IREF_Msk 0x1F00000UL


/* SUPCTL_AUX_HV.TST_XRES_SECURE */
#define SUPCTL_AUX_HV_TST_XRES_SECURE_DATA8_Pos 0UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_DATA8_Msk 0xFFUL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_FW_WR_Pos 8UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_FW_WR_Msk 0xF00UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_SECURE_WR_Pos 16UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_SECURE_WR_Msk 0xF0000UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_FW_KEY_OK_Pos 29UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_FW_KEY_OK_Msk 0x20000000UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_SECURE_KEY_OK_Pos 30UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_SECURE_KEY_OK_Msk 0x40000000UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_SECURE_DISABLE_Pos 31UL
#define SUPCTL_AUX_HV_TST_XRES_SECURE_SECURE_DISABLE_Msk 0x80000000UL


/* OPMAC_MAIN_DEVICE_DECODE.PROFILE */
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_CORE_INDEX_Pos 0UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_CORE_INDEX_Msk 0x3UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_INDEX_Pos 8UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_INDEX_Msk 0x700UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_LOAD_Pos 16UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_LOAD_Msk 0x3F0000UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_MODE_Pos 24UL
#define OPMAC_MAIN_DEVICE_DECODE_PROFILE_MODE_Msk 0x7000000UL


/* OPMAC_MAIN.DS_PROFILE */
#define OPMAC_MAIN_DS_PROFILE_CORE_INDEX_Pos    0UL
#define OPMAC_MAIN_DS_PROFILE_CORE_INDEX_Msk    0x3UL
#define OPMAC_MAIN_DS_PROFILE_INDEX_Pos         8UL
#define OPMAC_MAIN_DS_PROFILE_INDEX_Msk         0x700UL
#define OPMAC_MAIN_DS_PROFILE_LOAD_Pos          16UL
#define OPMAC_MAIN_DS_PROFILE_LOAD_Msk          0x3F0000UL
#define OPMAC_MAIN_DS_PROFILE_MODE_Pos          24UL
#define OPMAC_MAIN_DS_PROFILE_MODE_Msk          0x7000000UL
/* OPMAC_MAIN.MODE_LOAD_THRESHOLD */
#define OPMAC_MAIN_MODE_LOAD_THRESHOLD_LPPFM_Pos 0UL
#define OPMAC_MAIN_MODE_LOAD_THRESHOLD_LPPFM_Msk 0x7FUL
#define OPMAC_MAIN_MODE_LOAD_THRESHOLD_PFM_Pos  8UL
#define OPMAC_MAIN_MODE_LOAD_THRESHOLD_PFM_Msk  0x7F00UL
#define OPMAC_MAIN_MODE_LOAD_THRESHOLD_PWM_Pos  16UL
#define OPMAC_MAIN_MODE_LOAD_THRESHOLD_PWM_Msk  0x7F0000UL
/* OPMAC_MAIN.TRIM_INIT */
#define OPMAC_MAIN_TRIM_INIT_TRIM_VAL_Pos       0UL
#define OPMAC_MAIN_TRIM_INIT_TRIM_VAL_Msk       0xFFFFFFFFUL
/* OPMAC_MAIN.TRIM_ACTUAL */
#define OPMAC_MAIN_TRIM_ACTUAL_ACTUAL_VAL_Pos   0UL
#define OPMAC_MAIN_TRIM_ACTUAL_ACTUAL_VAL_Msk   0xFFFFFFFFUL
/* OPMAC_MAIN.DS_TRIM_INIT */
#define OPMAC_MAIN_DS_TRIM_INIT_TRIM_VAL_Pos    0UL
#define OPMAC_MAIN_DS_TRIM_INIT_TRIM_VAL_Msk    0xFFFFFFFFUL
/* OPMAC_MAIN.DS_TRIM_ACTUAL */
#define OPMAC_MAIN_DS_TRIM_ACTUAL_ACTUAL_VAL_Pos 0UL
#define OPMAC_MAIN_DS_TRIM_ACTUAL_ACTUAL_VAL_Msk 0xFFFFFFFFUL


/* CLKCTL_MAIN_CSV_LF_CSV.REF_CTL */
#define CLKCTL_MAIN_CSV_LF_CSV_REF_CTL_CSV_STARTUP_Pos 0UL
#define CLKCTL_MAIN_CSV_LF_CSV_REF_CTL_CSV_STARTUP_Msk 0xFFUL
#define CLKCTL_MAIN_CSV_LF_CSV_REF_CTL_CSV_EN_Pos 31UL
#define CLKCTL_MAIN_CSV_LF_CSV_REF_CTL_CSV_EN_Msk 0x80000000UL
/* CLKCTL_MAIN_CSV_LF_CSV.REF_LIMIT */
#define CLKCTL_MAIN_CSV_LF_CSV_REF_LIMIT_CSV_LOWER_Pos 0UL
#define CLKCTL_MAIN_CSV_LF_CSV_REF_LIMIT_CSV_LOWER_Msk 0xFFUL
#define CLKCTL_MAIN_CSV_LF_CSV_REF_LIMIT_CSV_UPPER_Pos 16UL
#define CLKCTL_MAIN_CSV_LF_CSV_REF_LIMIT_CSV_UPPER_Msk 0xFF0000UL
/* CLKCTL_MAIN_CSV_LF_CSV.MON_CTL */
#define CLKCTL_MAIN_CSV_LF_CSV_MON_CTL_CSV_PERIOD_Pos 0UL
#define CLKCTL_MAIN_CSV_LF_CSV_MON_CTL_CSV_PERIOD_Msk 0xFFUL


/* CLKCTL_MAIN_CSV_PILO_CSV.REF_CTL */
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_CTL_CSV_STARTUP_Pos 0UL
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_CTL_CSV_STARTUP_Msk 0xFFUL
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_CTL_CSV_EN_Pos 31UL
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_CTL_CSV_EN_Msk 0x80000000UL
/* CLKCTL_MAIN_CSV_PILO_CSV.REF_LIMIT */
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_LIMIT_CSV_LOWER_Pos 0UL
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_LIMIT_CSV_LOWER_Msk 0xFFUL
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_LIMIT_CSV_UPPER_Pos 16UL
#define CLKCTL_MAIN_CSV_PILO_CSV_REF_LIMIT_CSV_UPPER_Msk 0xFF0000UL
/* CLKCTL_MAIN_CSV_PILO_CSV.MON_CTL */
#define CLKCTL_MAIN_CSV_PILO_CSV_MON_CTL_CSV_PERIOD_Pos 0UL
#define CLKCTL_MAIN_CSV_PILO_CSV_MON_CTL_CSV_PERIOD_Msk 0xFFUL


/* CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV.REF_CTL */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_CTL_CSV_STARTUP_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_CTL_CSV_STARTUP_Msk 0xFFFFUL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_CTL_CSV_ACTION_Pos 30UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_CTL_CSV_ACTION_Msk 0x40000000UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_CTL_CSV_EN_Pos 31UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_CTL_CSV_EN_Msk 0x80000000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV.REF_LIMIT */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_LIMIT_CSV_LOWER_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_LIMIT_CSV_LOWER_Msk 0xFFFFUL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_LIMIT_CSV_UPPER_Pos 16UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_REF_LIMIT_CSV_UPPER_Msk 0xFFFF0000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV.MON_CTL */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_MON_CTL_CSV_PERIOD_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_CSV_MON_CTL_CSV_PERIOD_Msk 0xFFFFUL


/* CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV.REF_CTL */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_CTL_CSV_STARTUP_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_CTL_CSV_STARTUP_Msk 0xFFFFUL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_CTL_CSV_ACTION_Pos 30UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_CTL_CSV_ACTION_Msk 0x40000000UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_CTL_CSV_EN_Pos 31UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_CTL_CSV_EN_Msk 0x80000000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV.REF_LIMIT */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_LIMIT_CSV_LOWER_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_LIMIT_CSV_LOWER_Msk 0xFFFFUL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_LIMIT_CSV_UPPER_Pos 16UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_REF_LIMIT_CSV_UPPER_Msk 0xFFFF0000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV.MON_CTL */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_MON_CTL_CSV_PERIOD_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_HF_CSV_MON_CTL_CSV_PERIOD_Msk 0xFFFFUL


/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CLK_ECO_DIV_CONFIG */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_DIV_CONFIG_ECO_DIV_DISABLE_Pos 27UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_DIV_CONFIG_ECO_DIV_DISABLE_Msk 0x8000000UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_DIV_CONFIG_ECO_DIV_ENABLE_Pos 28UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_DIV_CONFIG_ECO_DIV_ENABLE_Msk 0x10000000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CLK_ECO_PRESCALE */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_PRESCALE_ECO_DIV_ENABLED_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_PRESCALE_ECO_DIV_ENABLED_Msk 0x1UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_PRESCALE_ECO_FRAC_DIV_Pos 8UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_PRESCALE_ECO_FRAC_DIV_Msk 0xFF00UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_PRESCALE_ECO_INT_DIV_Pos 16UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ECO_PRESCALE_ECO_INT_DIV_Msk 0x3FF0000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CSV_REF_SEL */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_SEL_REF_MUX_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CSV_REF_SEL_REF_MUX_Msk 0x7UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CLK_ALTHF_CTL */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ALTHF_CTL_ALTHF_ENABLE_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ALTHF_CTL_ALTHF_ENABLE_Msk 0xFFUL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ALTHF_CTL_ALTHF_OK_Pos 8UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ALTHF_CTL_ALTHF_OK_Msk 0xFF00UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CLK_PATH_SELECT */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_PATH_SELECT_PATH_MUX_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_PATH_SELECT_PATH_MUX_Msk 0x7UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_PATH_SELECT_LF_SRC_MUX_Pos 8UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_PATH_SELECT_LF_SRC_MUX_Msk 0x300UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CLK_ROOT_SELECT */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ROOT_SELECT_ROOT_MUX_Pos 0UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ROOT_SELECT_ROOT_MUX_Msk 0xFUL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ROOT_SELECT_ROOT_DIV_Pos 8UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ROOT_SELECT_ROOT_DIV_Msk 0xF00UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ROOT_SELECT_ENABLE_Pos 31UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_ROOT_SELECT_ENABLE_Msk 0x80000000UL
/* CLKCTL_MAIN_CLKCTL_ACT_MAIN.CLK_DIRECT_SELECT */
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_DIRECT_SELECT_DIRECT_MUX_Pos 8UL
#define CLKCTL_MAIN_CLKCTL_ACT_MAIN_CLK_DIRECT_SELECT_DIRECT_MUX_Msk 0x100UL


/* CLKCTL_MAIN.CLK_OUTPUT_FAST */
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_FAST_SEL0_Pos 0UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_FAST_SEL0_Msk 0xFUL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_PATH_SEL0_Pos 4UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_PATH_SEL0_Msk 0xF0UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_HFCLK_SEL0_Pos 8UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_HFCLK_SEL0_Msk 0xF00UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_FAST_SEL1_Pos 16UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_FAST_SEL1_Msk 0xF0000UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_PATH_SEL1_Pos 20UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_PATH_SEL1_Msk 0xF00000UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_HFCLK_SEL1_Pos 24UL
#define CLKCTL_MAIN_CLK_OUTPUT_FAST_HFCLK_SEL1_Msk 0xF000000UL
/* CLKCTL_MAIN.CLK_OUTPUT_SLOW */
#define CLKCTL_MAIN_CLK_OUTPUT_SLOW_SLOW_SEL0_Pos 0UL
#define CLKCTL_MAIN_CLK_OUTPUT_SLOW_SLOW_SEL0_Msk 0xFUL
#define CLKCTL_MAIN_CLK_OUTPUT_SLOW_SLOW_SEL1_Pos 4UL
#define CLKCTL_MAIN_CLK_OUTPUT_SLOW_SLOW_SEL1_Msk 0xF0UL
/* CLKCTL_MAIN.CLK_CAL_CNT1 */
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_COUNTER1_Pos 0UL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_COUNTER1_Msk 0xFFFFFFUL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_RESET_Pos  29UL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_RESET_Msk  0x20000000UL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_CLK1_PRESENT_Pos 30UL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_CLK1_PRESENT_Msk 0x40000000UL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_COUNTER_DONE_Pos 31UL
#define CLKCTL_MAIN_CLK_CAL_CNT1_CAL_COUNTER_DONE_Msk 0x80000000UL
/* CLKCTL_MAIN.CLK_CAL_CNT2 */
#define CLKCTL_MAIN_CLK_CAL_CNT2_CAL_COUNTER2_Pos 0UL
#define CLKCTL_MAIN_CLK_CAL_CNT2_CAL_COUNTER2_Msk 0xFFFFFFUL
/* CLKCTL_MAIN.CLK_SELECT */
#define CLKCTL_MAIN_CLK_SELECT_LFCLK_SEL_Pos    0UL
#define CLKCTL_MAIN_CLK_SELECT_LFCLK_SEL_Msk    0x7UL
/* CLKCTL_MAIN.CLK_MF_SELECT */
#define CLKCTL_MAIN_CLK_MF_SELECT_MFCLK_SEL_Pos 0UL
#define CLKCTL_MAIN_CLK_MF_SELECT_MFCLK_SEL_Msk 0x7UL
#define CLKCTL_MAIN_CLK_MF_SELECT_MFCLK_DIV_Pos 8UL
#define CLKCTL_MAIN_CLK_MF_SELECT_MFCLK_DIV_Msk 0xFF00UL
#define CLKCTL_MAIN_CLK_MF_SELECT_ENABLE_Pos    31UL
#define CLKCTL_MAIN_CLK_MF_SELECT_ENABLE_Msk    0x80000000UL
/* CLKCTL_MAIN.CLK_INTR */
#define CLKCTL_MAIN_CLK_INTR_CLK_CAL_Pos        5UL
#define CLKCTL_MAIN_CLK_INTR_CLK_CAL_Msk        0x20UL
#define CLKCTL_MAIN_CLK_INTR_CSV_LF_Pos         8UL
#define CLKCTL_MAIN_CLK_INTR_CSV_LF_Msk         0x100UL
#define CLKCTL_MAIN_CLK_INTR_CSV_PILO_Pos       9UL
#define CLKCTL_MAIN_CLK_INTR_CSV_PILO_Msk       0x200UL
/* CLKCTL_MAIN.CLK_INTR_SET */
#define CLKCTL_MAIN_CLK_INTR_SET_CLK_CAL_Pos    5UL
#define CLKCTL_MAIN_CLK_INTR_SET_CLK_CAL_Msk    0x20UL
#define CLKCTL_MAIN_CLK_INTR_SET_CSV_LF_Pos     8UL
#define CLKCTL_MAIN_CLK_INTR_SET_CSV_LF_Msk     0x100UL
#define CLKCTL_MAIN_CLK_INTR_SET_CSV_PILO_Pos   9UL
#define CLKCTL_MAIN_CLK_INTR_SET_CSV_PILO_Msk   0x200UL
/* CLKCTL_MAIN.CLK_INTR_MASK */
#define CLKCTL_MAIN_CLK_INTR_MASK_CLK_CAL_Pos   5UL
#define CLKCTL_MAIN_CLK_INTR_MASK_CLK_CAL_Msk   0x20UL
#define CLKCTL_MAIN_CLK_INTR_MASK_CSV_LF_Pos    8UL
#define CLKCTL_MAIN_CLK_INTR_MASK_CSV_LF_Msk    0x100UL
#define CLKCTL_MAIN_CLK_INTR_MASK_CSV_PILO_Pos  9UL
#define CLKCTL_MAIN_CLK_INTR_MASK_CSV_PILO_Msk  0x200UL
/* CLKCTL_MAIN.CLK_INTR_MASKED */
#define CLKCTL_MAIN_CLK_INTR_MASKED_CLK_CAL_Pos 5UL
#define CLKCTL_MAIN_CLK_INTR_MASKED_CLK_CAL_Msk 0x20UL
#define CLKCTL_MAIN_CLK_INTR_MASKED_CSV_LF_Pos  8UL
#define CLKCTL_MAIN_CLK_INTR_MASKED_CSV_LF_Msk  0x100UL
#define CLKCTL_MAIN_CLK_INTR_MASKED_CSV_PILO_Pos 9UL
#define CLKCTL_MAIN_CLK_INTR_MASKED_CSV_PILO_Msk 0x200UL
/* CLKCTL_MAIN.CSV_LF_REF_SEL */
#define CLKCTL_MAIN_CSV_LF_REF_SEL_LF_REF_MUX_Pos 0UL
#define CLKCTL_MAIN_CSV_LF_REF_SEL_LF_REF_MUX_Msk 0x3UL
/* CLKCTL_MAIN.CSV_PILO_REF_SEL */
#define CLKCTL_MAIN_CSV_PILO_REF_SEL_PILO_REF_MUX_Pos 0UL
#define CLKCTL_MAIN_CSV_PILO_REF_SEL_PILO_REF_MUX_Msk 0x3UL


/* DTS_MAIN_DVS_MAIN.DVS_CONFIG */
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_RESOLUTION_Pos 0UL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_RESOLUTION_Msk 0xFUL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_CLK_DIV_Pos 8UL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_CLK_DIV_Msk 0x300UL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_CONVERSION_MODE_Pos 16UL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_CONVERSION_MODE_Msk 0x70000UL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_DVS_CTRL_O_Pos 24UL
#define DTS_MAIN_DVS_MAIN_DVS_CONFIG_DVS_CTRL_O_Msk 0xFF000000UL
/* DTS_MAIN_DVS_MAIN.DVS_CONTROL */
#define DTS_MAIN_DVS_MAIN_DVS_CONTROL_START_CONVERSION_Pos 0UL
#define DTS_MAIN_DVS_MAIN_DVS_CONTROL_START_CONVERSION_Msk 0x1UL
/* DTS_MAIN_DVS_MAIN.DVS_STATUS */
#define DTS_MAIN_DVS_MAIN_DVS_STATUS_BUSY_Pos   0UL
#define DTS_MAIN_DVS_MAIN_DVS_STATUS_BUSY_Msk   0x1UL
/* DTS_MAIN_DVS_MAIN.DVS_RESULT */
#define DTS_MAIN_DVS_MAIN_DVS_RESULT_RESULT_Pos 0UL
#define DTS_MAIN_DVS_MAIN_DVS_RESULT_RESULT_Msk 0xFFFUL
/* DTS_MAIN_DVS_MAIN.DVS_THRESHOLDS */
#define DTS_MAIN_DVS_MAIN_DVS_THRESHOLDS_UPPER_THRESHOLD_Pos 0UL
#define DTS_MAIN_DVS_MAIN_DVS_THRESHOLDS_UPPER_THRESHOLD_Msk 0xFFFUL
#define DTS_MAIN_DVS_MAIN_DVS_THRESHOLDS_LOWER_THRESHOLD_Pos 16UL
#define DTS_MAIN_DVS_MAIN_DVS_THRESHOLDS_LOWER_THRESHOLD_Msk 0xFFF0000UL
/* DTS_MAIN_DVS_MAIN.DVS_TIMER_CTL */
#define DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_PERIOD_Pos 0UL
#define DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_PERIOD_Msk 0x7FFFFFFFUL
#define DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_ENABLE_Pos 31UL
#define DTS_MAIN_DVS_MAIN_DVS_TIMER_CTL_ENABLE_Msk 0x80000000UL


/* DTS_MAIN.DTS_CONFIG */
#define DTS_MAIN_DTS_CONFIG_RESOLUTION_Pos      0UL
#define DTS_MAIN_DTS_CONFIG_RESOLUTION_Msk      0xFUL
#define DTS_MAIN_DTS_CONFIG_CONVERSION_MODE_Pos 16UL
#define DTS_MAIN_DTS_CONFIG_CONVERSION_MODE_Msk 0x70000UL
/* DTS_MAIN.DTS_CONTROL */
#define DTS_MAIN_DTS_CONTROL_START_CONVERSION_Pos 0UL
#define DTS_MAIN_DTS_CONTROL_START_CONVERSION_Msk 0x1UL
/* DTS_MAIN.DTS_STATUS */
#define DTS_MAIN_DTS_STATUS_BUSY_Pos            0UL
#define DTS_MAIN_DTS_STATUS_BUSY_Msk            0x1UL
/* DTS_MAIN.DTS_RESULT */
#define DTS_MAIN_DTS_RESULT_RESULT_Pos          0UL
#define DTS_MAIN_DTS_RESULT_RESULT_Msk          0xFFFUL
/* DTS_MAIN.DTS_THERMAL_THRESHOLDS */
#define DTS_MAIN_DTS_THERMAL_THRESHOLDS_UPPER_THRESHOLD_Pos 0UL
#define DTS_MAIN_DTS_THERMAL_THRESHOLDS_UPPER_THRESHOLD_Msk 0xFFFUL
#define DTS_MAIN_DTS_THERMAL_THRESHOLDS_LOWER_THRESHOLD_Pos 16UL
#define DTS_MAIN_DTS_THERMAL_THRESHOLDS_LOWER_THRESHOLD_Msk 0xFFF0000UL
/* DTS_MAIN.DTS_TIMER_CTL */
#define DTS_MAIN_DTS_TIMER_CTL_PERIOD_Pos       0UL
#define DTS_MAIN_DTS_TIMER_CTL_PERIOD_Msk       0x7FFFFFFFUL
#define DTS_MAIN_DTS_TIMER_CTL_ENABLE_Pos       31UL
#define DTS_MAIN_DTS_TIMER_CTL_ENABLE_Msk       0x80000000UL
/* DTS_MAIN.DTS_INTR */
#define DTS_MAIN_DTS_INTR_DTS_CONV_DONE_Pos     0UL
#define DTS_MAIN_DTS_INTR_DTS_CONV_DONE_Msk     0x1UL
#define DTS_MAIN_DTS_INTR_DTS_WARN_LOW_Pos      1UL
#define DTS_MAIN_DTS_INTR_DTS_WARN_LOW_Msk      0x2UL
#define DTS_MAIN_DTS_INTR_DTS_WARN_HIGH_Pos     2UL
#define DTS_MAIN_DTS_INTR_DTS_WARN_HIGH_Msk     0x4UL
#define DTS_MAIN_DTS_INTR_DVS_CONV_DONE_Pos     8UL
#define DTS_MAIN_DTS_INTR_DVS_CONV_DONE_Msk     0x3F00UL
#define DTS_MAIN_DTS_INTR_DVS_WARN_LOW_Pos      16UL
#define DTS_MAIN_DTS_INTR_DVS_WARN_LOW_Msk      0x3F0000UL
#define DTS_MAIN_DTS_INTR_DVS_WARN_HIGH_Pos     24UL
#define DTS_MAIN_DTS_INTR_DVS_WARN_HIGH_Msk     0x3F000000UL
/* DTS_MAIN.DTS_INTR_SET */
#define DTS_MAIN_DTS_INTR_SET_DTS_CONV_DONE_Pos 0UL
#define DTS_MAIN_DTS_INTR_SET_DTS_CONV_DONE_Msk 0x1UL
#define DTS_MAIN_DTS_INTR_SET_DTS_WARN_LOW_Pos  1UL
#define DTS_MAIN_DTS_INTR_SET_DTS_WARN_LOW_Msk  0x2UL
#define DTS_MAIN_DTS_INTR_SET_DTS_WARN_HIGH_Pos 2UL
#define DTS_MAIN_DTS_INTR_SET_DTS_WARN_HIGH_Msk 0x4UL
#define DTS_MAIN_DTS_INTR_SET_DVS_CONV_DONE_Pos 8UL
#define DTS_MAIN_DTS_INTR_SET_DVS_CONV_DONE_Msk 0x3F00UL
#define DTS_MAIN_DTS_INTR_SET_DVS_WARN_LOW_Pos  16UL
#define DTS_MAIN_DTS_INTR_SET_DVS_WARN_LOW_Msk  0x3F0000UL
#define DTS_MAIN_DTS_INTR_SET_DVS_WARN_HIGH_Pos 24UL
#define DTS_MAIN_DTS_INTR_SET_DVS_WARN_HIGH_Msk 0x3F000000UL
/* DTS_MAIN.DTS_INTR_MASK */
#define DTS_MAIN_DTS_INTR_MASK_DTS_CONV_DONE_Pos 0UL
#define DTS_MAIN_DTS_INTR_MASK_DTS_CONV_DONE_Msk 0x1UL
#define DTS_MAIN_DTS_INTR_MASK_DTS_WARN_LOW_Pos 1UL
#define DTS_MAIN_DTS_INTR_MASK_DTS_WARN_LOW_Msk 0x2UL
#define DTS_MAIN_DTS_INTR_MASK_DTS_WARN_HIGH_Pos 2UL
#define DTS_MAIN_DTS_INTR_MASK_DTS_WARN_HIGH_Msk 0x4UL
#define DTS_MAIN_DTS_INTR_MASK_DVS_CONV_DONE_Pos 8UL
#define DTS_MAIN_DTS_INTR_MASK_DVS_CONV_DONE_Msk 0x3F00UL
#define DTS_MAIN_DTS_INTR_MASK_DVS_WARN_LOW_Pos 16UL
#define DTS_MAIN_DTS_INTR_MASK_DVS_WARN_LOW_Msk 0x3F0000UL
#define DTS_MAIN_DTS_INTR_MASK_DVS_WARN_HIGH_Pos 24UL
#define DTS_MAIN_DTS_INTR_MASK_DVS_WARN_HIGH_Msk 0x3F000000UL
/* DTS_MAIN.DTS_INTR_MASKED */
#define DTS_MAIN_DTS_INTR_MASKED_DTS_CONV_DONE_Pos 0UL
#define DTS_MAIN_DTS_INTR_MASKED_DTS_CONV_DONE_Msk 0x1UL
#define DTS_MAIN_DTS_INTR_MASKED_DTS_WARN_LOW_Pos 1UL
#define DTS_MAIN_DTS_INTR_MASKED_DTS_WARN_LOW_Msk 0x2UL
#define DTS_MAIN_DTS_INTR_MASKED_DTS_WARN_HIGH_Pos 2UL
#define DTS_MAIN_DTS_INTR_MASKED_DTS_WARN_HIGH_Msk 0x4UL
#define DTS_MAIN_DTS_INTR_MASKED_DVS_CONV_DONE_Pos 8UL
#define DTS_MAIN_DTS_INTR_MASKED_DVS_CONV_DONE_Msk 0x3F00UL
#define DTS_MAIN_DTS_INTR_MASKED_DVS_WARN_LOW_Pos 16UL
#define DTS_MAIN_DTS_INTR_MASKED_DVS_WARN_LOW_Msk 0x3F0000UL
#define DTS_MAIN_DTS_INTR_MASKED_DVS_WARN_HIGH_Pos 24UL
#define DTS_MAIN_DTS_INTR_MASKED_DVS_WARN_HIGH_Msk 0x3F000000UL


/* RSTCTL_MAIN_LV.RES_CAUSE */
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_ACT_FAULT_Pos 1UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_ACT_FAULT_Msk 0x2UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_TC_DBGRESET_Pos 3UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_TC_DBGRESET_Msk 0x8UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT_Pos 4UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT_Msk 0x10UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT1_Pos 5UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT1_Msk 0x20UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT2_Pos 6UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT2_Msk 0x40UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT3_Pos 7UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_SOFT3_Msk 0x80UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT0_Pos 8UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT0_Msk 0x100UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT1_Pos 9UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT1_Msk 0x200UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT2_Pos 10UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT2_Msk 0x400UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT3_Pos 11UL
#define RSTCTL_MAIN_LV_RES_CAUSE_RESET_MCWDT3_Msk 0x800UL
/* RSTCTL_MAIN_LV.RES_CAUSE2 */
#define RSTCTL_MAIN_LV_RES_CAUSE2_RESET_CSV_HF_Pos 0UL
#define RSTCTL_MAIN_LV_RES_CAUSE2_RESET_CSV_HF_Msk 0xFFFFUL
#define RSTCTL_MAIN_LV_RES_CAUSE2_RESET_CSV_REF_Pos 16UL
#define RSTCTL_MAIN_LV_RES_CAUSE2_RESET_CSV_REF_Msk 0x10000UL
/* RSTCTL_MAIN_LV.RES_SOFT_CTL */
#define RSTCTL_MAIN_LV_RES_SOFT_CTL_TRIGGER_SOFT_Pos 0UL
#define RSTCTL_MAIN_LV_RES_SOFT_CTL_TRIGGER_SOFT_Msk 0x1UL


/* COREANA_MAIN_LV.CLK_IHO_CONFIG */
#define COREANA_MAIN_LV_CLK_IHO_CONFIG_IHO_TRIM_FREQ_Pos 0UL
#define COREANA_MAIN_LV_CLK_IHO_CONFIG_IHO_TRIM_FREQ_Msk 0x7FFUL


/* SUPCTL_MAIN_LV.BOOT_DLM_CTL */
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_REQUEST_Pos 0UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_REQUEST_Msk 0xFUL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_TEST_MODE_Pos 16UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_TEST_MODE_Msk 0x10000UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_INPUT_AVAIL_Pos 29UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_INPUT_AVAIL_Msk 0x20000000UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_RESET_Pos   30UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_RESET_Msk   0x40000000UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_WFA_Pos     31UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL_WFA_Msk     0x80000000UL
/* SUPCTL_MAIN_LV.BOOT_DLM_CTL2 */
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL2_APP_CTL_Pos 0UL
#define SUPCTL_MAIN_LV_BOOT_DLM_CTL2_APP_CTL_Msk 0xFFFFFFFFUL
/* SUPCTL_MAIN_LV.BOOT_DLM_STATUS */
#define SUPCTL_MAIN_LV_BOOT_DLM_STATUS_DEBUG_STATUS_Pos 0UL
#define SUPCTL_MAIN_LV_BOOT_DLM_STATUS_DEBUG_STATUS_Msk 0xFFFFFFFFUL
/* SUPCTL_MAIN_LV.BOOT_STATUS */
#define SUPCTL_MAIN_LV_BOOT_STATUS_DEBUG_STATUS_Pos 0UL
#define SUPCTL_MAIN_LV_BOOT_STATUS_DEBUG_STATUS_Msk 0xFFFFFFFFUL
/* SUPCTL_MAIN_LV.BOOT_ENTRY */
#define SUPCTL_MAIN_LV_BOOT_ENTRY_WARM_BOOT_ENTRY_Pos 0UL
#define SUPCTL_MAIN_LV_BOOT_ENTRY_WARM_BOOT_ENTRY_Msk 0xFFFFFFFFUL
/* SUPCTL_MAIN_LV.DECODED_LCS_DATA */
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_K_CODE_Pos 0UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_K_CODE_Msk 0x3UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_P_CODE_Pos 2UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_P_CODE_Msk 0xCUL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_S_CODE_Pos 4UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_S_CODE_Msk 0x30UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_N_CODE_Pos 6UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_N_CODE_Msk 0xC0UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_R_CODE_Pos 8UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_R_CODE_Msk 0x300UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_B_CODE_Pos 10UL
#define SUPCTL_MAIN_LV_DECODED_LCS_DATA_B_CODE_Msk 0xC00UL


/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_FEEDBACK_DIV_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_FEEDBACK_DIV_Msk 0xFFUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_REFERENCE_DIV_Pos 8UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_REFERENCE_DIV_Msk 0x1F00UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_OUTPUT_DIV_Pos 16UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_OUTPUT_DIV_Msk 0x1F0000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_PLL_DCO_MODE_Pos 27UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_PLL_DCO_MODE_Msk 0x8000000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_BYPASS_SEL_Pos 28UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_BYPASS_SEL_Msk 0x30000000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_ENABLE_Pos 31UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG_ENABLE_Msk 0x80000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG2 */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG2_FRAC_DIV_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG2_FRAC_DIV_Msk 0xFFFFFFUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG2_FRAC_DITHER_EN_Pos 28UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG2_FRAC_DITHER_EN_Msk 0x70000000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG2_FRAC_EN_Pos 31UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG2_FRAC_EN_Msk 0x80000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG3 */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_DEPTH_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_DEPTH_Msk 0x3FFUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_RATE_Pos 16UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_RATE_Msk 0x70000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_DITHER_EN_Pos 24UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_DITHER_EN_Msk 0x1000000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_MODE_Pos 28UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_MODE_Msk 0x10000000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_EN_Pos 31UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG3_SSCG_EN_Msk 0x80000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG4 */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_DCO_CODE_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_DCO_CODE_Msk 0x7FFUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_PLL_CS_PB2_DIS_Pos 13UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_PLL_CS_PB2_DIS_Msk 0x2000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_PLL_TG_Pos 20UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_PLL_TG_Msk 0x300000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_PLL_SP_Pos 24UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG4_PLL_SP_Msk 0x1000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG5 */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KI_INT_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KI_INT_Msk 0x3FUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KP_INT_Pos 7UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KP_INT_Msk 0x1F80UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KI_ACC_INT_Pos 14UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KI_ACC_INT_Msk 0xFC000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KP_ACC_INT_Pos 21UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_KP_ACC_INT_Msk 0x7E00000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_PWRUP_ACC_INT_Pos 28UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG5_PWRUP_ACC_INT_Msk 0x70000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG6 */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KI_FRACT_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KI_FRACT_Msk 0x3FUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KP_FRACT_Pos 7UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KP_FRACT_Msk 0x1F80UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KI_ACC_FRACT_Pos 14UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KI_ACC_FRACT_Msk 0xFC000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KP_ACC_FRACT_Pos 21UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_KP_ACC_FRACT_Msk 0x7E00000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_PWRUP_ACC_FRACT_Pos 28UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG6_PWRUP_ACC_FRACT_Msk 0x70000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_CONFIG7 */
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KI_SSCG_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KI_SSCG_Msk 0x3FUL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KP_SSCG_Pos 7UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KP_SSCG_Msk 0x1F80UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KI_ACC_SSCG_Pos 14UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KI_ACC_SSCG_Msk 0xFC000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KP_ACC_SSCG_Pos 21UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_KP_ACC_SSCG_Msk 0x7E00000UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_PWRUP_ACC_SSCG_Pos 28UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_CONFIG7_PWRUP_ACC_SSCG_Msk 0x70000000UL
/* DPLL_LP_MAIN.CLK_DPLL_LP_STATUS */
#define DPLL_LP_MAIN_CLK_DPLL_LP_STATUS_LOCKED_Pos 0UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_STATUS_LOCKED_Msk 0x1UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_STATUS_UNLOCK_OCCURRED_Pos 1UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_STATUS_UNLOCK_OCCURRED_Msk 0x2UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_STATUS_HW_ENABLED_Pos 8UL
#define DPLL_LP_MAIN_CLK_DPLL_LP_STATUS_HW_ENABLED_Msk 0x100UL


/* DPLL_HP_MAIN.CLK_DPLL_HP_CONFIG */
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_PLL_FREQ_NDIV_INT_SEL_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_PLL_FREQ_NDIV_INT_SEL_Msk 0xFFUL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_PLL_FREQ_PDIV_SEL_Pos 8UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_PLL_FREQ_PDIV_SEL_Msk 0x700UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_PLL_FREQ_KDIV_SEL_Pos 12UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_PLL_FREQ_KDIV_SEL_Msk 0x7000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_BYPASS_SEL_Pos 28UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_BYPASS_SEL_Msk 0x30000000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_ENABLE_Pos 31UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG_ENABLE_Msk 0x80000000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_CONFIG2 */
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG2_PLL_FREQ_NDIV_FRACT_SEL_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG2_PLL_FREQ_NDIV_FRACT_SEL_Msk 0x1FFFFFUL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG2_PLL_FREQ_MODE_SEL_Pos 21UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG2_PLL_FREQ_MODE_SEL_Msk 0xE00000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG2_PLL_IVR_TRIM_Pos 24UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG2_PLL_IVR_TRIM_Msk 0xF000000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_CONFIG3 */
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG3_PLL_CLKR_SEL_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG3_PLL_CLKR_SEL_Msk 0x1UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG3_PLL_FDSM_SEL_Pos 29UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG3_PLL_FDSM_SEL_Msk 0x20000000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_CONFIG4 */
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_LF_LC_ALPHA_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_LF_LC_ALPHA_Msk 0x1FUL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_LF_LC_BETA_Pos 5UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_LF_LC_BETA_Msk 0x3E0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_EN_THRESH_Pos 11UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_EN_THRESH_Msk 0x3800UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_WAITPER_Pos 16UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_WAITPER_Msk 0xF0000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_LK_THRESH_Pos 20UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_LK_THRESH_Msk 0x700000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_LK_WAITPER_Pos 23UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_LK_WAITPER_Msk 0x7800000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_OBSWIN_Pos 27UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG4_PLL_FLOCK_OBSWIN_Msk 0x78000000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_CONFIG5 */
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_LF_ALPHA_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_LF_ALPHA_Msk 0x1FUL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_LF_BETA_Pos 5UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_LF_BETA_Msk 0x3E0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_LF_SET_PARAMS_Pos 12UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_LF_SET_PARAMS_Msk 0x1000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_DT_CAL_DIG_Pos 16UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_CONFIG5_PLL_DT_CAL_DIG_Msk 0x1FFF0000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_TRIGMOD */
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD_PLL_TRIMOD_FREQ_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD_PLL_TRIMOD_FREQ_Msk 0xFFFFUL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD_PLL_TRIMOD_GRD_Pos 16UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD_PLL_TRIMOD_GRD_Msk 0xFFFF0000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_TRIGMOD2 */
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD2_PLL_TRIMOD_RATE_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD2_PLL_TRIMOD_RATE_Msk 0x7FFFFUL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD2_PLL_TRIMOD_EN_Pos 20UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD2_PLL_TRIMOD_EN_Msk 0x100000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD2_PLL_TRIMOD_STP_Pos 24UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_TRIGMOD2_PLL_TRIMOD_STP_Msk 0x1000000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_STATUS */
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_LOCKED_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_LOCKED_Msk 0x1UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_UNLOCK_OCCURRED_Pos 1UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_UNLOCK_OCCURRED_Msk 0x2UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_PLL_LOCKDET_RES_Pos 16UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_PLL_LOCKDET_RES_Msk 0x10000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_PLL_LOCKDET_RES_ACK_Pos 20UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_STATUS_PLL_LOCKDET_RES_ACK_Msk 0x100000UL
/* DPLL_HP_MAIN.CLK_DPLL_HP_DUTYCAL_CTRL */
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_DELTA_Pos 0UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_DELTA_Msk 0x7UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTY_CAL_RATIO_OK_Pos 3UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTY_CAL_RATIO_OK_Msk 0x8UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTY_CAL_OK_Pos 4UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTY_CAL_OK_Msk 0x10UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_TARGET_Pos 16UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_TARGET_Msk 0x1FFF0000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_CTRL_RG_EN_Pos 29UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_CTRL_RG_EN_Msk 0x20000000UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_EN_Pos 31UL
#define DPLL_HP_MAIN_CLK_DPLL_HP_DUTYCAL_CTRL_PLL_DUTYCAL_EN_Msk 0x80000000UL


/* MCWDT_MAIN.MCWDT_CNTLOW */
#define MCWDT_MAIN_MCWDT_CNTLOW_WDT_CTR0_Pos    0UL
#define MCWDT_MAIN_MCWDT_CNTLOW_WDT_CTR0_Msk    0xFFFFUL
#define MCWDT_MAIN_MCWDT_CNTLOW_WDT_CTR1_Pos    16UL
#define MCWDT_MAIN_MCWDT_CNTLOW_WDT_CTR1_Msk    0xFFFF0000UL
/* MCWDT_MAIN.MCWDT_CNTHIGH */
#define MCWDT_MAIN_MCWDT_CNTHIGH_WDT_CTR2_Pos   0UL
#define MCWDT_MAIN_MCWDT_CNTHIGH_WDT_CTR2_Msk   0xFFFFFFFFUL
/* MCWDT_MAIN.MCWDT_MATCH */
#define MCWDT_MAIN_MCWDT_MATCH_WDT_MATCH0_Pos   0UL
#define MCWDT_MAIN_MCWDT_MATCH_WDT_MATCH0_Msk   0xFFFFUL
#define MCWDT_MAIN_MCWDT_MATCH_WDT_MATCH1_Pos   16UL
#define MCWDT_MAIN_MCWDT_MATCH_WDT_MATCH1_Msk   0xFFFF0000UL
/* MCWDT_MAIN.MCWDT_CONFIG */
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MODE0_Pos   0UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MODE0_Msk   0x3UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CLEAR0_Pos  2UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CLEAR0_Msk  0x4UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CASCADE0_1_Pos 3UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CASCADE0_1_Msk 0x8UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_LOWER_MODE0_Pos 4UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_LOWER_MODE0_Msk 0x30UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CARRY0_1_Pos 6UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CARRY0_1_Msk 0x40UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MATCH0_1_Pos 7UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MATCH0_1_Msk 0x80UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MODE1_Pos   8UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MODE1_Msk   0x300UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CLEAR1_Pos  10UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CLEAR1_Msk  0x400UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CASCADE1_2_Pos 11UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CASCADE1_2_Msk 0x800UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_LOWER_MODE1_Pos 12UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_LOWER_MODE1_Msk 0x3000UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CARRY1_2_Pos 14UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_CARRY1_2_Msk 0x4000UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MATCH1_2_Pos 15UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MATCH1_2_Msk 0x8000UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MODE2_Pos   16UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_MODE2_Msk   0x10000UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_BITS2_Pos   24UL
#define MCWDT_MAIN_MCWDT_CONFIG_WDT_BITS2_Msk   0x1F000000UL
/* MCWDT_MAIN.MCWDT_CTL */
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLE0_Pos    0UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLE0_Msk    0x1UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLED0_Pos   1UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLED0_Msk   0x2UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_RESET0_Pos     3UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_RESET0_Msk     0x8UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLE1_Pos    8UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLE1_Msk    0x100UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLED1_Pos   9UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLED1_Msk   0x200UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_RESET1_Pos     11UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_RESET1_Msk     0x800UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLE2_Pos    16UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLE2_Msk    0x10000UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLED2_Pos   17UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_ENABLED2_Msk   0x20000UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_RESET2_Pos     19UL
#define MCWDT_MAIN_MCWDT_CTL_WDT_RESET2_Msk     0x80000UL
/* MCWDT_MAIN.MCWDT_INTR */
#define MCWDT_MAIN_MCWDT_INTR_MCWDT_INT0_Pos    0UL
#define MCWDT_MAIN_MCWDT_INTR_MCWDT_INT0_Msk    0x1UL
#define MCWDT_MAIN_MCWDT_INTR_MCWDT_INT1_Pos    1UL
#define MCWDT_MAIN_MCWDT_INTR_MCWDT_INT1_Msk    0x2UL
#define MCWDT_MAIN_MCWDT_INTR_MCWDT_INT2_Pos    2UL
#define MCWDT_MAIN_MCWDT_INTR_MCWDT_INT2_Msk    0x4UL
/* MCWDT_MAIN.MCWDT_INTR_SET */
#define MCWDT_MAIN_MCWDT_INTR_SET_MCWDT_INT0_Pos 0UL
#define MCWDT_MAIN_MCWDT_INTR_SET_MCWDT_INT0_Msk 0x1UL
#define MCWDT_MAIN_MCWDT_INTR_SET_MCWDT_INT1_Pos 1UL
#define MCWDT_MAIN_MCWDT_INTR_SET_MCWDT_INT1_Msk 0x2UL
#define MCWDT_MAIN_MCWDT_INTR_SET_MCWDT_INT2_Pos 2UL
#define MCWDT_MAIN_MCWDT_INTR_SET_MCWDT_INT2_Msk 0x4UL
/* MCWDT_MAIN.MCWDT_INTR_MASK */
#define MCWDT_MAIN_MCWDT_INTR_MASK_MCWDT_INT0_Pos 0UL
#define MCWDT_MAIN_MCWDT_INTR_MASK_MCWDT_INT0_Msk 0x1UL
#define MCWDT_MAIN_MCWDT_INTR_MASK_MCWDT_INT1_Pos 1UL
#define MCWDT_MAIN_MCWDT_INTR_MASK_MCWDT_INT1_Msk 0x2UL
#define MCWDT_MAIN_MCWDT_INTR_MASK_MCWDT_INT2_Pos 2UL
#define MCWDT_MAIN_MCWDT_INTR_MASK_MCWDT_INT2_Msk 0x4UL
/* MCWDT_MAIN.MCWDT_INTR_MASKED */
#define MCWDT_MAIN_MCWDT_INTR_MASKED_MCWDT_INT0_Pos 0UL
#define MCWDT_MAIN_MCWDT_INTR_MASKED_MCWDT_INT0_Msk 0x1UL
#define MCWDT_MAIN_MCWDT_INTR_MASKED_MCWDT_INT1_Pos 1UL
#define MCWDT_MAIN_MCWDT_INTR_MASKED_MCWDT_INT1_Msk 0x2UL
#define MCWDT_MAIN_MCWDT_INTR_MASKED_MCWDT_INT2_Pos 2UL
#define MCWDT_MAIN_MCWDT_INTR_MASKED_MCWDT_INT2_Msk 0x4UL
/* MCWDT_MAIN.MCWDT_LOCK */
#define MCWDT_MAIN_MCWDT_LOCK_MCWDT_LOCK_Pos    30UL
#define MCWDT_MAIN_MCWDT_LOCK_MCWDT_LOCK_Msk    0xC0000000UL
/* MCWDT_MAIN.MCWDT_LOWER_LIMIT */
#define MCWDT_MAIN_MCWDT_LOWER_LIMIT_WDT_LOWER_LIMIT0_Pos 0UL
#define MCWDT_MAIN_MCWDT_LOWER_LIMIT_WDT_LOWER_LIMIT0_Msk 0xFFFFUL
#define MCWDT_MAIN_MCWDT_LOWER_LIMIT_WDT_LOWER_LIMIT1_Pos 16UL
#define MCWDT_MAIN_MCWDT_LOWER_LIMIT_WDT_LOWER_LIMIT1_Msk 0xFFFF0000UL


/* DPLL_LP_AUX.CLK_TRIM_DPLL_LP_CTL */
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_CYCLE_STOP_COLD_Pos 0UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_CYCLE_STOP_COLD_Msk 0xFUL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_CYCLE_STOP_FAST_Pos 4UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_CYCLE_STOP_FAST_Msk 0xF0UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_DIS_COLD_Pos 8UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_DIS_COLD_Msk 0x100UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_DIS_FAST_Pos 9UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_SAR_DIS_FAST_Msk 0x200UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_PLL_SAR_FSM_EN_Pos 10UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_PLL_SAR_FSM_EN_Msk 0x400UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_LDO_DCO_TRIM_Pos 12UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_LDO_DCO_TRIM_Msk 0x7000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_PLL_DCO_SD_SEL_Pos 16UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_PLL_DCO_SD_SEL_Msk 0x30000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_LDO_PERI_TRIM_Pos 19UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_LDO_PERI_TRIM_Msk 0x380000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_PLL_FRAC_ORDER_Pos 22UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_PLL_FRAC_ORDER_Msk 0xC00000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_ISOLATE_N_Pos 24UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_ISOLATE_N_Msk 0x1000000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_ISOLATE_CNT_Pos 25UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_ISOLATE_CNT_Msk 0x7E000000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_ENABLE_CNT_Pos 31UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL_ENABLE_CNT_Msk 0x80000000UL
/* DPLL_LP_AUX.CLK_TRIM_DPLL_LP_CTL3 */
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL3_PHASE_ACC_CNT_Pos 0UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL3_PHASE_ACC_CNT_Msk 0x1FFUL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL3_PHASE_ACC_CNT_SSCG_Pos 16UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL3_PHASE_ACC_CNT_SSCG_Msk 0x1FF0000UL
/* DPLL_LP_AUX.CLK_TRIM_DPLL_LP_CTL4 */
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL4_LOCK_WAIT_FALL_Pos 0UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL4_LOCK_WAIT_FALL_Msk 0x3UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL4_LOCK_WAIT_RISE_COLD_Pos 4UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL4_LOCK_WAIT_RISE_COLD_Msk 0xFF0UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL4_LOCK_WAIT_RISE_FAST_Pos 20UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_CTL4_LOCK_WAIT_RISE_FAST_Msk 0xFF00000UL
/* DPLL_LP_AUX.CLK_TRIM_DPLL_LP_TEST4 */
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_USER_DCO_CODE_Pos 0UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_USER_DCO_CODE_Msk 0x7FFUL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_USER_DCO_CODE_VALID_Pos 11UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_USER_DCO_CODE_VALID_Msk 0x800UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_WRITE_EN_Pos 12UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_WRITE_EN_Msk 0x1000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_DIS_FAST_LOCK_Pos 14UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_DIS_FAST_LOCK_Msk 0x4000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_READ_EN_Pos 15UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PLL_READ_EN_Msk 0x8000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PHASE_ACC_USER_WRITE_INT_Pos 16UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PHASE_ACC_USER_WRITE_INT_Msk 0x3F0000UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PHASE_ACC_USER_WRITE_FRACT_Pos 23UL
#define DPLL_LP_AUX_CLK_TRIM_DPLL_LP_TEST4_PHASE_ACC_USER_WRITE_FRACT_Msk 0x1F800000UL


/* PWRCTL_MAIN_LV_REG_PPU.PWPR */
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_PWR_POLICY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_PWR_POLICY_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_PWR_DYN_EN_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_PWR_DYN_EN_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_LOCK_EN_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_LOCK_EN_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_OP_POLICY_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_OP_POLICY_Msk 0xF0000UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_OP_DYN_EN_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_PWPR_OP_DYN_EN_Msk 0x1000000UL
/* PWRCTL_MAIN_LV_REG_PPU.PMER */
#define PWRCTL_MAIN_LV_REG_PPU_PMER_EMU_EN_Pos  0UL
#define PWRCTL_MAIN_LV_REG_PPU_PMER_EMU_EN_Msk  0x1UL
/* PWRCTL_MAIN_LV_REG_PPU.PWSR */
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_PWR_STATUS_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_PWR_STATUS_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_PWR_DYN_STATUS_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_PWR_DYN_STATUS_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_LOCK_STATUS_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_LOCK_STATUS_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_OP_STATUS_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_OP_STATUS_Msk 0xF0000UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_OP_DYN_STATUS_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_PWSR_OP_DYN_STATUS_Msk 0x1000000UL
/* PWRCTL_MAIN_LV_REG_PPU.DISR */
#define PWRCTL_MAIN_LV_REG_PPU_DISR_PWR_DEVACTIVE_STATUS_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_DISR_PWR_DEVACTIVE_STATUS_Msk 0x7FFUL
#define PWRCTL_MAIN_LV_REG_PPU_DISR_OP_DEVACTIVE_STATUS_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_DISR_OP_DEVACTIVE_STATUS_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PPU.MISR */
#define PWRCTL_MAIN_LV_REG_PPU_MISR_PCSMPACCEPT_STATUS_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_MISR_PCSMPACCEPT_STATUS_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_MISR_DEVACCEPT_STATUS_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_MISR_DEVACCEPT_STATUS_Msk 0xFF00UL
#define PWRCTL_MAIN_LV_REG_PPU_MISR_DEVDENY_STATUS_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_MISR_DEVDENY_STATUS_Msk 0xFF0000UL
/* PWRCTL_MAIN_LV_REG_PPU.STSR */
#define PWRCTL_MAIN_LV_REG_PPU_STSR_STORED_DEVDENY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_STSR_STORED_DEVDENY_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.UNLK */
#define PWRCTL_MAIN_LV_REG_PPU_UNLK_UNLOCK_Pos  0UL
#define PWRCTL_MAIN_LV_REG_PPU_UNLK_UNLOCK_Msk  0x1UL
/* PWRCTL_MAIN_LV_REG_PPU.PWCR */
#define PWRCTL_MAIN_LV_REG_PPU_PWCR_DEVREQEN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PWCR_DEVREQEN_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PPU_PWCR_PWR_DEVACTIVEEN_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_PWCR_PWR_DEVACTIVEEN_Msk 0x7FF00UL
#define PWRCTL_MAIN_LV_REG_PPU_PWCR_OP_DEVACTIVEEN_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_PWCR_OP_DEVACTIVEEN_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PPU.PTCR */
#define PWRCTL_MAIN_LV_REG_PPU_PTCR_WARM_RST_DEVREQEN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PTCR_WARM_RST_DEVREQEN_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_PTCR_DBG_RECOV_PORST_EN_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PPU_PTCR_DBG_RECOV_PORST_EN_Msk 0x2UL
/* PWRCTL_MAIN_LV_REG_PPU.IMR */
#define PWRCTL_MAIN_LV_REG_PPU_IMR_STA_POLICY_TRN_IRQ_MASK_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_STA_POLICY_TRN_IRQ_MASK_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_STA_ACCEPT_IRQ_MASK_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_STA_ACCEPT_IRQ_MASK_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_STA_DENY_IRQ_MASK_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_STA_DENY_IRQ_MASK_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_EMU_ACCEPT_IRQ_MASK_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_EMU_ACCEPT_IRQ_MASK_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_EMU_DENY_IRQ_MASK_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_EMU_DENY_IRQ_MASK_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_LOCKED_IRQ_MASK_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PPU_IMR_LOCKED_IRQ_MASK_Msk 0x20UL
/* PWRCTL_MAIN_LV_REG_PPU.AIMR */
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_UNSPT_POLICY_IRQ_MASK_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_UNSPT_POLICY_IRQ_MASK_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_DYN_ACCEPT_IRQ_MASK_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_DYN_ACCEPT_IRQ_MASK_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_DYN_DENY_IRQ_MASK_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_DYN_DENY_IRQ_MASK_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_STA_POLICY_PWR_IRQ_MASK_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_STA_POLICY_PWR_IRQ_MASK_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_STA_POLICY_OP_IRQ_MASK_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_AIMR_STA_POLICY_OP_IRQ_MASK_Msk 0x10UL
/* PWRCTL_MAIN_LV_REG_PPU.ISR */
#define PWRCTL_MAIN_LV_REG_PPU_ISR_STA_POLICY_TRN_IRQ_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_STA_POLICY_TRN_IRQ_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_STA_ACCEPT_IRQ_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_STA_ACCEPT_IRQ_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_STA_DENY_IRQ_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_STA_DENY_IRQ_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_EMU_ACCEPT_IRQ_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_EMU_ACCEPT_IRQ_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_EMU_DENY_IRQ_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_EMU_DENY_IRQ_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_LOCKED_IRQ_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_LOCKED_IRQ_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_OTHER_IRQ_Pos 7UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_OTHER_IRQ_Msk 0x80UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_PWR_ACTIVE_EDGE_IRQ_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_PWR_ACTIVE_EDGE_IRQ_Msk 0x7FF00UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_OP_ACTIVE_EDGE_IRQ_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_ISR_OP_ACTIVE_EDGE_IRQ_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PPU.AISR */
#define PWRCTL_MAIN_LV_REG_PPU_AISR_UNSPT_POLICY_IRQ_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_UNSPT_POLICY_IRQ_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_DYN_ACCEPT_IRQ_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_DYN_ACCEPT_IRQ_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_DYN_DENY_IRQ_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_DYN_DENY_IRQ_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_STA_POLICY_PWR_IRQ_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_STA_POLICY_PWR_IRQ_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_STA_POLICY_OP_IRQ_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_AISR_STA_POLICY_OP_IRQ_Msk 0x10UL
/* PWRCTL_MAIN_LV_REG_PPU.IESR */
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE00_EDGE_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE00_EDGE_Msk 0x3UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE01_EDGE_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE01_EDGE_Msk 0xCUL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE02_EDGE_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE02_EDGE_Msk 0x30UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE03_EDGE_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE03_EDGE_Msk 0xC0UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE04_EDGE_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE04_EDGE_Msk 0x300UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE05_EDGE_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE05_EDGE_Msk 0xC00UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE06_EDGE_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE06_EDGE_Msk 0x3000UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE07_EDGE_Pos 14UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE07_EDGE_Msk 0xC000UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE08_EDGE_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE08_EDGE_Msk 0x30000UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE09_EDGE_Pos 18UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE09_EDGE_Msk 0xC0000UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE10_EDGE_Pos 20UL
#define PWRCTL_MAIN_LV_REG_PPU_IESR_DEVACTIVE10_EDGE_Msk 0x300000UL
/* PWRCTL_MAIN_LV_REG_PPU.OPSR */
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE16_EDGE_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE16_EDGE_Msk 0x3UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE17_EDGE_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE17_EDGE_Msk 0xCUL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE18_EDGE_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE18_EDGE_Msk 0x30UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE19_EDGE_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE19_EDGE_Msk 0xC0UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE20_EDGE_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE20_EDGE_Msk 0x300UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE21_EDGE_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE21_EDGE_Msk 0xC00UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE22_EDGE_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE22_EDGE_Msk 0x3000UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE23_EDGE_Pos 14UL
#define PWRCTL_MAIN_LV_REG_PPU_OPSR_DEVACTIVE23_EDGE_Msk 0xC000UL
/* PWRCTL_MAIN_LV_REG_PPU.FUNRR */
#define PWRCTL_MAIN_LV_REG_PPU_FUNRR_FUNC_RET_RAM_CFG_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_FUNRR_FUNC_RET_RAM_CFG_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.FULRR */
#define PWRCTL_MAIN_LV_REG_PPU_FULRR_FULL_RET_RAM_CFG_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_FULRR_FULL_RET_RAM_CFG_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.MEMRR */
#define PWRCTL_MAIN_LV_REG_PPU_MEMRR_MEM_RET_RAM_CFG_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_MEMRR_MEM_RET_RAM_CFG_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.EDTR0 */
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_OFF_DEL_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_OFF_DEL_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_MEM_RET_DEL_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_MEM_RET_DEL_Msk 0xFF00UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_LOGIC_RET_DEL_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_LOGIC_RET_DEL_Msk 0xFF0000UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_FULL_RET_DEL_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR0_FULL_RET_DEL_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PPU.EDTR1 */
#define PWRCTL_MAIN_LV_REG_PPU_EDTR1_MEM_OFF_DEL_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR1_MEM_OFF_DEL_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR1_FUNC_RET_DEL_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_EDTR1_FUNC_RET_DEL_Msk 0xFF00UL
/* PWRCTL_MAIN_LV_REG_PPU.DCDR0 */
#define PWRCTL_MAIN_LV_REG_PPU_DCDR0_CLKEN_RST_DLY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR0_CLKEN_RST_DLY_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR0_ISO_CLKEN_DLY_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR0_ISO_CLKEN_DLY_Msk 0xFF00UL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR0_RST_HWSTAT_DLY_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR0_RST_HWSTAT_DLY_Msk 0xFF0000UL
/* PWRCTL_MAIN_LV_REG_PPU.DCDR1 */
#define PWRCTL_MAIN_LV_REG_PPU_DCDR1_ISO_RST_DLY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR1_ISO_RST_DLY_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR1_CLKEN_ISO_DLY_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_DCDR1_CLKEN_ISO_DLY_Msk 0xFF00UL
/* PWRCTL_MAIN_LV_REG_PPU.IDR0 */
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DEVCHAN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DEVCHAN_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_NUM_OPMODE_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_NUM_OPMODE_Msk 0xF0UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_OFF_SPT_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_OFF_SPT_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_OFF_EMU_SPT_Pos 9UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_OFF_EMU_SPT_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_MEM_RET_SPT_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_MEM_RET_SPT_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_MEM_RET_EMU_SPT_Pos 11UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_MEM_RET_EMU_SPT_Msk 0x800UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_LGC_RET_SPT_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_LGC_RET_SPT_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_MEM_OFF_SPT_Pos 13UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_MEM_OFF_SPT_Msk 0x2000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_FULL_RET_SPT_Pos 14UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_FULL_RET_SPT_Msk 0x4000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_FUNC_RET_SPT_Pos 15UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_FUNC_RET_SPT_Msk 0x8000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_ON_SPT_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_ON_SPT_Msk 0x10000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_WRM_RST_SPT_Pos 17UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_WRM_RST_SPT_Msk 0x20000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_DBG_RECOV_SPT_Pos 18UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_STA_DBG_RECOV_SPT_Msk 0x40000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_OFF_SPT_Pos 20UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_OFF_SPT_Msk 0x100000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_OFF_EMU_SPT_Pos 21UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_OFF_EMU_SPT_Msk 0x200000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_MEM_RET_SPT_Pos 22UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_MEM_RET_SPT_Msk 0x400000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_MEM_RET_EMU_SPT_Pos 23UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_MEM_RET_EMU_SPT_Msk 0x800000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_LGC_RET_SPT_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_LGC_RET_SPT_Msk 0x1000000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_MEM_OFF_SPT_Pos 25UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_MEM_OFF_SPT_Msk 0x2000000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_FULL_RET_SPT_Pos 26UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_FULL_RET_SPT_Msk 0x4000000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_FUNC_RET_SPT_Pos 27UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_FUNC_RET_SPT_Msk 0x8000000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_ON_SPT_Pos 28UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_ON_SPT_Msk 0x10000000UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_WRM_RST_SPT_Pos 29UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR0_DYN_WRM_RST_SPT_Msk 0x20000000UL
/* PWRCTL_MAIN_LV_REG_PPU.IDR1 */
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_PWR_MODE_ENTRY_DEL_SPT_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_PWR_MODE_ENTRY_DEL_SPT_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_SW_DEV_DEL_SPT_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_SW_DEV_DEL_SPT_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_LOCK_SPT_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_LOCK_SPT_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_MEM_RET_RAM_REG_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_MEM_RET_RAM_REG_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_FULL_RET_RAM_REG_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_FULL_RET_RAM_REG_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_FUNC_RET_RAM_REG_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_FUNC_RET_RAM_REG_Msk 0x40UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_STA_POLICY_PWR_IRQ_SPT_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_STA_POLICY_PWR_IRQ_SPT_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_STA_POLICY_OP_IRQ_SPT_Pos 9UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_STA_POLICY_OP_IRQ_SPT_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_OP_ACTIVE_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_OP_ACTIVE_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_OFF_MEM_RET_TRANS_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_IDR1_OFF_MEM_RET_TRANS_Msk 0x1000UL
/* PWRCTL_MAIN_LV_REG_PPU.IIDR */
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_IMPLEMENTER_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_IMPLEMENTER_Msk 0xFFFUL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_REVISION_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_REVISION_Msk 0xF000UL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_VARIANT_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_VARIANT_Msk 0xF0000UL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_PRODUCT_ID_Pos 20UL
#define PWRCTL_MAIN_LV_REG_PPU_IIDR_PRODUCT_ID_Msk 0xFFF00000UL
/* PWRCTL_MAIN_LV_REG_PPU.AIDR */
#define PWRCTL_MAIN_LV_REG_PPU_AIDR_ARCH_REV_MINOR_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_AIDR_ARCH_REV_MINOR_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PPU_AIDR_ARCH_REV_MAJOR_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_AIDR_ARCH_REV_MAJOR_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PPU.PID4 */
#define PWRCTL_MAIN_LV_REG_PPU_PID4_IMPLEMENTER_11_8_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PID4_IMPLEMENTER_11_8_Msk 0xFUL
/* PWRCTL_MAIN_LV_REG_PPU.PID0 */
#define PWRCTL_MAIN_LV_REG_PPU_PID0_PRODUCT_ID_7_0_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PID0_PRODUCT_ID_7_0_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.PID1 */
#define PWRCTL_MAIN_LV_REG_PPU_PID1_PRODUCT_ID_11_8_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PID1_PRODUCT_ID_11_8_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PPU_PID1_IMPLEMENTER_3_0_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_PID1_IMPLEMENTER_3_0_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PPU.PID2 */
#define PWRCTL_MAIN_LV_REG_PPU_PID2_JEP106_ID_6_4_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PID2_JEP106_ID_6_4_Msk 0x7UL
#define PWRCTL_MAIN_LV_REG_PPU_PID2_JDEC_Pos    3UL
#define PWRCTL_MAIN_LV_REG_PPU_PID2_JDEC_Msk    0x8UL
#define PWRCTL_MAIN_LV_REG_PPU_PID2_REV_Pos     4UL
#define PWRCTL_MAIN_LV_REG_PPU_PID2_REV_Msk     0xF0UL
/* PWRCTL_MAIN_LV_REG_PPU.PID3 */
#define PWRCTL_MAIN_LV_REG_PPU_PID3_PID3_REV_CONST_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PPU_PID3_PID3_REV_CONST_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PPU_PID3_PID3_REVISION_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PPU_PID3_PID3_REVISION_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PPU.ID0 */
#define PWRCTL_MAIN_LV_REG_PPU_ID0_ID0_Pos      0UL
#define PWRCTL_MAIN_LV_REG_PPU_ID0_ID0_Msk      0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.ID1 */
#define PWRCTL_MAIN_LV_REG_PPU_ID1_ID1_Pos      0UL
#define PWRCTL_MAIN_LV_REG_PPU_ID1_ID1_Msk      0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.ID2 */
#define PWRCTL_MAIN_LV_REG_PPU_ID2_ID2_Pos      0UL
#define PWRCTL_MAIN_LV_REG_PPU_ID2_ID2_Msk      0xFFUL
/* PWRCTL_MAIN_LV_REG_PPU.ID3 */
#define PWRCTL_MAIN_LV_REG_PPU_ID3_ID3_Pos      0UL
#define PWRCTL_MAIN_LV_REG_PPU_ID3_ID3_Msk      0xFFUL


/* PWRCTL_MAIN_LV_REG_PDC_MAIN.CFG */
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_CFG_RETENTION_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_CFG_RETENTION_Msk 0x7UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_CFG_PWRMUX_MEM_RET_EN_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_CFG_PWRMUX_MEM_RET_EN_Msk 0x30UL
/* PWRCTL_MAIN_LV_REG_PDC_MAIN.PWR_UP_DELAY */
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_PWR_UP_DELAY_PHASE01_COUNT_LOAD_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_PWR_UP_DELAY_PHASE01_COUNT_LOAD_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_PWR_UP_DELAY_PHASE12_COUNT_LOAD_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_PWR_UP_DELAY_PHASE12_COUNT_LOAD_Msk 0xFF00UL
/* PWRCTL_MAIN_LV_REG_PDC_MAIN.PCFE */
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_PCFE_BOOST_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDC_MAIN_PCFE_BOOST_Msk 0x1UL


/* PWRCTL_MAIN_LV_REG_PDCM.PD_SENSE */
#define PWRCTL_MAIN_LV_REG_PDCM_PD_SENSE_PD_ON_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDCM_PD_SENSE_PD_ON_Msk 0xFFFFUL
/* PWRCTL_MAIN_LV_REG_PDCM.PD_SPT */
#define PWRCTL_MAIN_LV_REG_PDCM_PD_SPT_PD_FORCE_ON_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDCM_PD_SPT_PD_FORCE_ON_Msk 0xFFFFUL
#define PWRCTL_MAIN_LV_REG_PDCM_PD_SPT_PD_CONFIG_ON_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PDCM_PD_SPT_PD_CONFIG_ON_Msk 0xFFFF0000UL


/* PWRCTL_MAIN_LV_REG_RESOURCE_MAP.RESOURCE_SENSE */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_0_Pos 0UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_0_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_1_Pos 1UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_1_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_2_Pos 2UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_2_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_3_Pos 3UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_3_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_4_Pos 4UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_4_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_5_Pos 5UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_5_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_6_Pos 6UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_6_Msk 0x40UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_7_Pos 7UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_7_Msk 0x80UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_8_Pos 8UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_8_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_9_Pos 9UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_9_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_10_Pos 10UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_10_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_11_Pos 11UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_11_Msk 0x800UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_12_Pos 12UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_12_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_13_Pos 13UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_13_Msk 0x2000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_14_Pos 14UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_14_Msk 0x4000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_15_Pos 15UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_15_Msk 0x8000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_ECO_Pos 16UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_ECO_Msk 0x10000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_IMO_Pos 17UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_IMO_Msk 0x20000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_IHO_Pos 18UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_IHO_Msk 0x40000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_IREF_Pos 19UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_IREF_Msk 0x80000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_VREFBUF_Pos 20UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_VREFBUF_Msk 0x100000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_BOOTROW_Pos 21UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_BOOTROW_Msk 0x200000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_ECO_WAIT_FOR_LOCK_Pos 24UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_ECO_WAIT_FOR_LOCK_Msk 0x1000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_WAIT_FOR_LOCK_Pos 25UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_DPLL_WAIT_FOR_LOCK_Msk 0x2000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_CLK_ALTHF_REQUEST_Pos 26UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_CLK_ALTHF_REQUEST_Msk 0x4000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_CLK_ALTHF_REQUIRED_Pos 27UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_CLK_ALTHF_REQUIRED_Msk 0x8000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_POWER_MODE_Pos 28UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_SENSE_POWER_MODE_Msk 0x70000000UL
/* PWRCTL_MAIN_LV_REG_RESOURCE_MAP.RESOURCE_FORCE_ON */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_0_Pos 0UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_0_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_1_Pos 1UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_1_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_2_Pos 2UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_2_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_3_Pos 3UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_3_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_4_Pos 4UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_4_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_5_Pos 5UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_5_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_6_Pos 6UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_6_Msk 0x40UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_7_Pos 7UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_7_Msk 0x80UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_8_Pos 8UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_8_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_9_Pos 9UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_9_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_10_Pos 10UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_10_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_11_Pos 11UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_11_Msk 0x800UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_12_Pos 12UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_12_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_13_Pos 13UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_13_Msk 0x2000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_14_Pos 14UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_14_Msk 0x4000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_15_Pos 15UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_15_Msk 0x8000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_ECO_Pos 16UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_ECO_Msk 0x10000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_IMO_Pos 17UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_IMO_Msk 0x20000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_IHO_Pos 18UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_IHO_Msk 0x40000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_IREF_Pos 19UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_IREF_Msk 0x80000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_VREFBUF_Pos 20UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_VREFBUF_Msk 0x100000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_BOOTROW_Pos 21UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_BOOTROW_Msk 0x200000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_ECO_WAIT_FOR_LOCK_Pos 24UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_ECO_WAIT_FOR_LOCK_Msk 0x1000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_WAIT_FOR_LOCK_Pos 25UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_DPLL_WAIT_FOR_LOCK_Msk 0x2000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_CLK_ALTHF_REQUEST_Pos 26UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_CLK_ALTHF_REQUEST_Msk 0x4000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_CLK_ALTHF_REQUIRED_Pos 27UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_CLK_ALTHF_REQUIRED_Msk 0x8000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_POWER_MODE_Pos 28UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_FORCE_ON_POWER_MODE_Msk 0x70000000UL
/* PWRCTL_MAIN_LV_REG_RESOURCE_MAP.RESOURCE_CONFIG_ON */
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_0_Pos 0UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_0_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_1_Pos 1UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_1_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_2_Pos 2UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_2_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_3_Pos 3UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_3_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_4_Pos 4UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_4_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_5_Pos 5UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_5_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_6_Pos 6UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_6_Msk 0x40UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_7_Pos 7UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_7_Msk 0x80UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_8_Pos 8UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_8_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_9_Pos 9UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_9_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_10_Pos 10UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_10_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_11_Pos 11UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_11_Msk 0x800UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_12_Pos 12UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_12_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_13_Pos 13UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_13_Msk 0x2000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_14_Pos 14UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_14_Msk 0x4000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_15_Pos 15UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_15_Msk 0x8000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_ECO_Pos 16UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_ECO_Msk 0x10000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_IMO_Pos 17UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_IMO_Msk 0x20000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_IHO_Pos 18UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_IHO_Msk 0x40000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_IREF_Pos 19UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_IREF_Msk 0x80000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_VREFBUF_Pos 20UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_VREFBUF_Msk 0x100000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_BOOTROW_Pos 21UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_BOOTROW_Msk 0x200000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_ECO_WAIT_FOR_LOCK_Pos 24UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_ECO_WAIT_FOR_LOCK_Msk 0x1000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_WAIT_FOR_LOCK_Pos 25UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_DPLL_WAIT_FOR_LOCK_Msk 0x2000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_CLK_ALTHF_REQUEST_Pos 26UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_CLK_ALTHF_REQUEST_Msk 0x4000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_CLK_ALTHF_REQUIRED_Pos 27UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_CLK_ALTHF_REQUIRED_Msk 0x8000000UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_POWER_MODE_Pos 28UL
#define PWRCTL_MAIN_LV_REG_RESOURCE_MAP_RESOURCE_CONFIG_ON_POWER_MODE_Msk 0x70000000UL


/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PWPR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_PWR_POLICY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_PWR_POLICY_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_PWR_DYN_EN_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_PWR_DYN_EN_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_LOCK_EN_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_LOCK_EN_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_OP_POLICY_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_OP_POLICY_Msk 0xF0000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_OP_DYN_EN_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWPR_OP_DYN_EN_Msk 0x1000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PMER */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PMER_EMU_EN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PMER_EMU_EN_Msk 0x1UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PWSR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_PWR_STATUS_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_PWR_STATUS_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_PWR_DYN_STATUS_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_PWR_DYN_STATUS_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_LOCK_STATUS_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_LOCK_STATUS_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_OP_STATUS_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_OP_STATUS_Msk 0xF0000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_OP_DYN_STATUS_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWSR_OP_DYN_STATUS_Msk 0x1000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.DISR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DISR_PWR_DEVACTIVE_STATUS_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DISR_PWR_DEVACTIVE_STATUS_Msk 0x7FFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DISR_OP_DEVACTIVE_STATUS_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DISR_OP_DEVACTIVE_STATUS_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.MISR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MISR_PCSMPACCEPT_STATUS_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MISR_PCSMPACCEPT_STATUS_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MISR_DEVACCEPT_STATUS_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MISR_DEVACCEPT_STATUS_Msk 0xFF00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MISR_DEVDENY_STATUS_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MISR_DEVDENY_STATUS_Msk 0xFF0000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.STSR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_STSR_STORED_DEVDENY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_STSR_STORED_DEVDENY_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.UNLK */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_UNLK_UNLOCK_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_UNLK_UNLOCK_Msk 0x1UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PWCR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWCR_DEVREQEN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWCR_DEVREQEN_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWCR_PWR_DEVACTIVEEN_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWCR_PWR_DEVACTIVEEN_Msk 0x7FF00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWCR_OP_DEVACTIVEEN_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PWCR_OP_DEVACTIVEEN_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PTCR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PTCR_WARM_RST_DEVREQEN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PTCR_WARM_RST_DEVREQEN_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PTCR_DBG_RECOV_PORST_EN_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PTCR_DBG_RECOV_PORST_EN_Msk 0x2UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.IMR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_STA_POLICY_TRN_IRQ_MASK_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_STA_POLICY_TRN_IRQ_MASK_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_STA_ACCEPT_IRQ_MASK_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_STA_ACCEPT_IRQ_MASK_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_STA_DENY_IRQ_MASK_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_STA_DENY_IRQ_MASK_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_EMU_ACCEPT_IRQ_MASK_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_EMU_ACCEPT_IRQ_MASK_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_EMU_DENY_IRQ_MASK_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_EMU_DENY_IRQ_MASK_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_LOCKED_IRQ_MASK_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IMR_LOCKED_IRQ_MASK_Msk 0x20UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.AIMR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_UNSPT_POLICY_IRQ_MASK_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_UNSPT_POLICY_IRQ_MASK_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_DYN_ACCEPT_IRQ_MASK_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_DYN_ACCEPT_IRQ_MASK_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_DYN_DENY_IRQ_MASK_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_DYN_DENY_IRQ_MASK_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_STA_POLICY_PWR_IRQ_MASK_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_STA_POLICY_PWR_IRQ_MASK_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_STA_POLICY_OP_IRQ_MASK_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIMR_STA_POLICY_OP_IRQ_MASK_Msk 0x10UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.ISR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_STA_POLICY_TRN_IRQ_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_STA_POLICY_TRN_IRQ_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_STA_ACCEPT_IRQ_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_STA_ACCEPT_IRQ_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_STA_DENY_IRQ_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_STA_DENY_IRQ_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_EMU_ACCEPT_IRQ_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_EMU_ACCEPT_IRQ_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_EMU_DENY_IRQ_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_EMU_DENY_IRQ_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_LOCKED_IRQ_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_LOCKED_IRQ_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_OTHER_IRQ_Pos 7UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_OTHER_IRQ_Msk 0x80UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_PWR_ACTIVE_EDGE_IRQ_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_PWR_ACTIVE_EDGE_IRQ_Msk 0x7FF00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_OP_ACTIVE_EDGE_IRQ_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ISR_OP_ACTIVE_EDGE_IRQ_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.AISR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_UNSPT_POLICY_IRQ_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_UNSPT_POLICY_IRQ_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_DYN_ACCEPT_IRQ_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_DYN_ACCEPT_IRQ_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_DYN_DENY_IRQ_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_DYN_DENY_IRQ_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_STA_POLICY_PWR_IRQ_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_STA_POLICY_PWR_IRQ_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_STA_POLICY_OP_IRQ_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AISR_STA_POLICY_OP_IRQ_Msk 0x10UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.IESR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE00_EDGE_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE00_EDGE_Msk 0x3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE01_EDGE_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE01_EDGE_Msk 0xCUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE02_EDGE_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE02_EDGE_Msk 0x30UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE03_EDGE_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE03_EDGE_Msk 0xC0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE04_EDGE_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE04_EDGE_Msk 0x300UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE05_EDGE_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE05_EDGE_Msk 0xC00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE06_EDGE_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE06_EDGE_Msk 0x3000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE07_EDGE_Pos 14UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE07_EDGE_Msk 0xC000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE08_EDGE_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE08_EDGE_Msk 0x30000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE09_EDGE_Pos 18UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE09_EDGE_Msk 0xC0000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE10_EDGE_Pos 20UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IESR_DEVACTIVE10_EDGE_Msk 0x300000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.OPSR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE16_EDGE_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE16_EDGE_Msk 0x3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE17_EDGE_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE17_EDGE_Msk 0xCUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE18_EDGE_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE18_EDGE_Msk 0x30UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE19_EDGE_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE19_EDGE_Msk 0xC0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE20_EDGE_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE20_EDGE_Msk 0x300UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE21_EDGE_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE21_EDGE_Msk 0xC00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE22_EDGE_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE22_EDGE_Msk 0x3000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE23_EDGE_Pos 14UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_OPSR_DEVACTIVE23_EDGE_Msk 0xC000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.FUNRR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_FUNRR_FUNC_RET_RAM_CFG_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_FUNRR_FUNC_RET_RAM_CFG_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.FULRR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_FULRR_FULL_RET_RAM_CFG_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_FULRR_FULL_RET_RAM_CFG_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.MEMRR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MEMRR_MEM_RET_RAM_CFG_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_MEMRR_MEM_RET_RAM_CFG_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.EDTR0 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_OFF_DEL_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_OFF_DEL_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_MEM_RET_DEL_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_MEM_RET_DEL_Msk 0xFF00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_LOGIC_RET_DEL_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_LOGIC_RET_DEL_Msk 0xFF0000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_FULL_RET_DEL_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR0_FULL_RET_DEL_Msk 0xFF000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.EDTR1 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR1_MEM_OFF_DEL_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR1_MEM_OFF_DEL_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR1_FUNC_RET_DEL_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_EDTR1_FUNC_RET_DEL_Msk 0xFF00UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.DCDR0 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR0_CLKEN_RST_DLY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR0_CLKEN_RST_DLY_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR0_ISO_CLKEN_DLY_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR0_ISO_CLKEN_DLY_Msk 0xFF00UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR0_RST_HWSTAT_DLY_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR0_RST_HWSTAT_DLY_Msk 0xFF0000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.DCDR1 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR1_ISO_RST_DLY_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR1_ISO_RST_DLY_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR1_CLKEN_ISO_DLY_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_DCDR1_CLKEN_ISO_DLY_Msk 0xFF00UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.IDR0 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DEVCHAN_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DEVCHAN_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_NUM_OPMODE_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_NUM_OPMODE_Msk 0xF0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_OFF_SPT_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_OFF_SPT_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_OFF_EMU_SPT_Pos 9UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_OFF_EMU_SPT_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_MEM_RET_SPT_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_MEM_RET_SPT_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_MEM_RET_EMU_SPT_Pos 11UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_MEM_RET_EMU_SPT_Msk 0x800UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_LGC_RET_SPT_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_LGC_RET_SPT_Msk 0x1000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_MEM_OFF_SPT_Pos 13UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_MEM_OFF_SPT_Msk 0x2000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_FULL_RET_SPT_Pos 14UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_FULL_RET_SPT_Msk 0x4000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_FUNC_RET_SPT_Pos 15UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_FUNC_RET_SPT_Msk 0x8000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_ON_SPT_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_ON_SPT_Msk 0x10000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_WRM_RST_SPT_Pos 17UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_WRM_RST_SPT_Msk 0x20000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_DBG_RECOV_SPT_Pos 18UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_STA_DBG_RECOV_SPT_Msk 0x40000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_OFF_SPT_Pos 20UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_OFF_SPT_Msk 0x100000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_OFF_EMU_SPT_Pos 21UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_OFF_EMU_SPT_Msk 0x200000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_MEM_RET_SPT_Pos 22UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_MEM_RET_SPT_Msk 0x400000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_MEM_RET_EMU_SPT_Pos 23UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_MEM_RET_EMU_SPT_Msk 0x800000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_LGC_RET_SPT_Pos 24UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_LGC_RET_SPT_Msk 0x1000000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_MEM_OFF_SPT_Pos 25UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_MEM_OFF_SPT_Msk 0x2000000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_FULL_RET_SPT_Pos 26UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_FULL_RET_SPT_Msk 0x4000000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_FUNC_RET_SPT_Pos 27UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_FUNC_RET_SPT_Msk 0x8000000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_ON_SPT_Pos 28UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_ON_SPT_Msk 0x10000000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_WRM_RST_SPT_Pos 29UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR0_DYN_WRM_RST_SPT_Msk 0x20000000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.IDR1 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_PWR_MODE_ENTRY_DEL_SPT_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_PWR_MODE_ENTRY_DEL_SPT_Msk 0x1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_SW_DEV_DEL_SPT_Pos 1UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_SW_DEV_DEL_SPT_Msk 0x2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_LOCK_SPT_Pos 2UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_LOCK_SPT_Msk 0x4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_MEM_RET_RAM_REG_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_MEM_RET_RAM_REG_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_FULL_RET_RAM_REG_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_FULL_RET_RAM_REG_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_FUNC_RET_RAM_REG_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_FUNC_RET_RAM_REG_Msk 0x40UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_STA_POLICY_PWR_IRQ_SPT_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_STA_POLICY_PWR_IRQ_SPT_Msk 0x100UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_STA_POLICY_OP_IRQ_SPT_Pos 9UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_STA_POLICY_OP_IRQ_SPT_Msk 0x200UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_OP_ACTIVE_Pos 10UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_OP_ACTIVE_Msk 0x400UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_OFF_MEM_RET_TRANS_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IDR1_OFF_MEM_RET_TRANS_Msk 0x1000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.IIDR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_IMPLEMENTER_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_IMPLEMENTER_Msk 0xFFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_REVISION_Pos 12UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_REVISION_Msk 0xF000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_VARIANT_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_VARIANT_Msk 0xF0000UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_PRODUCT_ID_Pos 20UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_IIDR_PRODUCT_ID_Msk 0xFFF00000UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.AIDR */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIDR_ARCH_REV_MINOR_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIDR_ARCH_REV_MINOR_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIDR_ARCH_REV_MAJOR_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_AIDR_ARCH_REV_MAJOR_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PID4 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID4_IMPLEMENTER_11_8_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID4_IMPLEMENTER_11_8_Msk 0xFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PID0 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID0_PRODUCT_ID_7_0_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID0_PRODUCT_ID_7_0_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PID1 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID1_PRODUCT_ID_11_8_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID1_PRODUCT_ID_11_8_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID1_IMPLEMENTER_3_0_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID1_IMPLEMENTER_3_0_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PID2 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID2_JEP106_ID_6_4_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID2_JEP106_ID_6_4_Msk 0x7UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID2_JDEC_Pos 3UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID2_JDEC_Msk 0x8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID2_REV_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID2_REV_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.PID3 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID3_PID3_REV_CONST_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID3_PID3_REV_CONST_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID3_PID3_REVISION_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_PID3_PID3_REVISION_Msk 0xF0UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.ID0 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID0_ID0_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID0_ID0_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.ID1 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID1_ID1_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID1_ID1_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.ID2 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID2_ID2_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID2_ID2_Msk 0xFFUL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU.ID3 */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID3_ID3_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PPU_PIK_PPU_ID3_ID3_Msk 0xFFUL


/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN.CFG */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_CFG_RETENTION_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_CFG_RETENTION_Msk 0x7UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_CFG_PWRMUX_MEM_RET_EN_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_CFG_PWRMUX_MEM_RET_EN_Msk 0x30UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN.PWR_UP_DELAY */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_PWR_UP_DELAY_PHASE01_COUNT_LOAD_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_PWR_UP_DELAY_PHASE01_COUNT_LOAD_Msk 0xFFUL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_PWR_UP_DELAY_PHASE12_COUNT_LOAD_Pos 8UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_PWR_UP_DELAY_PHASE12_COUNT_LOAD_Msk 0xFF00UL
/* PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN.PCFE */
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_PCFE_BOOST_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PIK_MAIN_PD_CTRL_PIK_PDC_MAIN_PCFE_BOOST_Msk 0x1UL


/* PWRCTL_MAIN_LV_REG.PDCM_HWSTAT_IN */
#define PWRCTL_MAIN_LV_REG_PDCM_HWSTAT_IN_PPU_HWSTAT_ON_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDCM_HWSTAT_IN_PPU_HWSTAT_ON_Msk 0xFFFFUL
/* PWRCTL_MAIN_LV_REG.PDCM_PD_PRESENT */
#define PWRCTL_MAIN_LV_REG_PDCM_PD_PRESENT_PRESENT_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PDCM_PD_PRESENT_PRESENT_Msk 0xFFFFUL
/* PWRCTL_MAIN_LV_REG.PWR_LVD_CTL */
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_TRIPSEL_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_TRIPSEL_Msk 0xFUL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_DPSLP_EN_Pos 6UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_DPSLP_EN_Msk 0x40UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_EN_Pos 7UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_EN_Msk 0x80UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_EDGE_SEL_Pos 16UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_EDGE_SEL_Msk 0x30000UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_ACTION_Pos 18UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_CTL_HVLVD_ACTION_Msk 0x40000UL
/* PWRCTL_MAIN_LV_REG.PWR_LVD_STATUS */
#define PWRCTL_MAIN_LV_REG_PWR_LVD_STATUS_HVLVD_OK_Pos 0UL
#define PWRCTL_MAIN_LV_REG_PWR_LVD_STATUS_HVLVD_OK_Msk 0x1UL
/* PWRCTL_MAIN_LV_REG.PWR_CTL */
#define PWRCTL_MAIN_LV_REG_PWR_CTL_DEBUG_SESSION_Pos 4UL
#define PWRCTL_MAIN_LV_REG_PWR_CTL_DEBUG_SESSION_Msk 0x10UL
#define PWRCTL_MAIN_LV_REG_PWR_CTL_LPM_READY_Pos 5UL
#define PWRCTL_MAIN_LV_REG_PWR_CTL_LPM_READY_Msk 0x20UL
#define PWRCTL_MAIN_LV_REG_PWR_CTL_FREEZE_DPSLP_Pos 30UL
#define PWRCTL_MAIN_LV_REG_PWR_CTL_FREEZE_DPSLP_Msk 0x40000000UL


#endif /* _CYIP_SRSS_V2_1_H_ */


/* [] END OF FILE */
