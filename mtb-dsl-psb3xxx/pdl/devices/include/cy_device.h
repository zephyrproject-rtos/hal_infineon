/***************************************************************************//**
* \file cy_device.h
* \version 1.0
*
* This file specifies the structure for core and peripheral block HW base
* addresses, versions, and parameters.
*
********************************************************************************
* \copyright
* (c) 2026, Infineon Technologies AG or an affiliate of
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
#ifndef CY_DEVICE_H_
#define CY_DEVICE_H_

#include <stdint.h>
#include <stddef.h>

#include "cy_utils.h"
#include "startup_cat1e.h"
#include "cy_device_headers.h"

/* DIE_ID and REV_ID registers located in the NS_SFLASH sub-region
   of the RRAM PROTECTED NVM region */
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE               (0x03C2B000UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_SI_REV            (0x03C2B010UL)

/* DIE_ID_0 register masks */
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_LOT0_Pos      (0UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_LOT0_Msk      (0xFFUL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_LOT1_Pos      (8UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_LOT1_Msk      (0xFF00UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_LOT2_Pos      (16UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_LOT2_Msk      (0xFF0000UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_WAFER_Pos     (24UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_WAFER_Msk     (0xFF000000UL)
/* DIE_ID_1 register masks */
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_X_Pos         (0UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_X_Msk         (0xFFUL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_Y_Pos         (8UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_Y_Msk         (0xFF00UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_SORT_Pos      (16UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_SORT_Msk      (0xFF0000UL)
/* DIE_ID_2 register masks */
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_YEAR_Pos      (8UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_DIE_YEAR_Msk      (0xFF00UL)
/* SI_REV register masks */
#define CY_RRAM_PROTECTED_NS_SFLASH_SI_REV_MINOR_Pos  (0UL)
#define CY_RRAM_PROTECTED_NS_SFLASH_SI_REV_MINOR_Msk  (0x1UL)
/** Device descriptor type */
typedef struct
{
    /* Base HW addresses */
    uint32_t hsiomBase;
    uint32_t gpioBase;

    /* IP block versions: [7:4] major, [3:0] minor */
    uint8_t  dwVersion;

    /* Parameters */
    uint8_t  cpussDw0ChNr;
    uint8_t  cpussDw1ChNr;
    uint8_t  epMonitorNr;

    /* Peripheral register offsets */

   /* DW registers */
    uint16_t dwChOffset;
    uint16_t dwChSize;
    uint8_t  dwChCtlPrioPos;
    uint8_t  dwChCtlPreemptablePos;
    uint8_t  dwStatusChIdxPos;
    uint32_t dwStatusChIdxMsk;

    uint8_t  tcpwmCC1Present;
    uint8_t  tcpwmAMCPresent;
    uint8_t  tcpwmSMCPrecent;

} cy_stc_device_t;

/* Pointer to device configuration structure */
#define CY_DEVICE_CFG                   (&cy_deviceIpBlockCfg)


/*******************************************************************************
*                   Global Variables
*******************************************************************************/

extern const cy_stc_device_t   cy_deviceIpBlockCfg;
extern const cy_stc_device_t* cy_device;

/*******************************************************************************
*               Macro Definitions
*******************************************************************************/
#define SECURE_ALIAS_OFFSET                 0x10000000UL
#ifdef CY_PDL_TZ_ENABLED
#define GET_ALIAS_ADDRESS(addr)             ((uint32_t)((uint32_t)(addr) | SECURE_ALIAS_OFFSET))
#else
#define GET_ALIAS_ADDRESS(addr)             ((uint32_t)((uint32_t)(addr) & ~(SECURE_ALIAS_OFFSET)))
#endif
#define GET_NSALIAS_ADDRESS(addr)           ((uint32_t)((uint32_t)(addr) & ~(SECURE_ALIAS_OFFSET)))

/*******************************************************************************
*                   Function Prototypes
*******************************************************************************/
#define NO_RPC_CALL

void Cy_PDL_Init(const cy_stc_device_t * device);

/*******************************************************************************
*         PERI-TR
*******************************************************************************/

#define PERI_TR_CMD                         (((PERI_Type*) (PERI0_BASE))->TR_CMD)
#define PERI1_TR_CMD                         (((PERI_Type*) (PERI1_BASE))->TR_CMD)
#define PERI_TR_GR_TR_CTL(group, trCtl)     (*(volatile uint32_t*) ((uint32_t)PERI0_BASE+ (uint32_t)offsetof(PERI_Type,TR_GR) + \
                                            ((group) * (uint32_t)sizeof(PERI_TR_GR_Type)) + \
                                            ((trCtl) * (uint32_t)sizeof(uint32_t))))
#define PERI1_TR_GR_TR_CTL(group, trCtl)     (*(volatile uint32_t*) ((uint32_t)PERI1_BASE+ (uint32_t)offsetof(PERI_Type,TR_GR) + \
                                            ((group) * (uint32_t)sizeof(PERI_TR_GR_Type)) + \
                                            ((trCtl) * (uint32_t)sizeof(uint32_t))))

#if defined (CY_IP_MXSPERI)
#define PERI_TR_GR_TR_OUT_CTL_TR_SEL_Msk PERI_TR_GR_TR_CTL_TR_SEL_Msk
#define PERI_TR_GR_TR_OUT_CTL_TR_SEL_Pos PERI_TR_GR_TR_CTL_TR_SEL_Pos
#define CY_PERI_TR_CTL_SEL_Msk PERI_TR_GR_TR_CTL_TR_SEL_Msk
#define CY_PERI_TR_CTL_SEL_Pos PERI_TR_GR_TR_CTL_TR_SEL_Pos
#define PERI_V2_TR_CMD_OUT_SEL_Msk PERI_TR_CMD_OUT_SEL_Msk
#define PERI_V2_TR_CMD_OUT_SEL_Pos PERI_TR_CMD_OUT_SEL_Pos
#define PERI_V2_TR_CMD_GROUP_SEL_Msk PERI_TR_CMD_GROUP_SEL_Msk
#define PERI_V2_TR_CMD_GROUP_SEL_Pos PERI_TR_CMD_GROUP_SEL_Pos
#define CY_PERI_TR_CMD_GROUP_SEL_Msk PERI_TR_CMD_GROUP_SEL_Msk
#define CY_PERI_TR_CMD_GROUP_SEL_Pos PERI_TR_CMD_GROUP_SEL_Pos
#define CY_PERI_TR_CTL_SEL PERI_TR_GR_TR_CTL_TR_SEL
#define PERI_TR_GR_TR_OUT_CTL_TR_INV_Msk PERI_TR_GR_TR_CTL_TR_INV_Msk
#define PERI_TR_GR_TR_OUT_CTL_TR_INV_Pos PERI_TR_GR_TR_CTL_TR_INV_Pos
#define PERI_TR_GR_TR_OUT_CTL_TR_EDGE_Msk PERI_TR_GR_TR_CTL_TR_EDGE_Msk
#define PERI_TR_GR_TR_OUT_CTL_TR_EDGE_Pos PERI_TR_GR_TR_CTL_TR_EDGE_Pos
#define PERI_V2_TR_CMD_TR_EDGE_Msk PERI_TR_CMD_TR_EDGE_Msk
#define PERI_V2_TR_CMD_TR_EDGE_Pos PERI_TR_CMD_TR_EDGE_Pos
#define PERI_TR_1TO1_GR_V2_TR_CTL_TR_INV_Msk PERI_TR_1TO1_GR_TR_CTL_TR_INV_Msk
#define PERI_TR_1TO1_GR_V2_TR_CTL_TR_INV_Pos PERI_TR_1TO1_GR_TR_CTL_TR_INV_Pos
#define PERI_TR_1TO1_GR_V2_TR_CTL_TR_EDGE_Msk PERI_TR_1TO1_GR_TR_CTL_TR_EDGE_Msk
#define PERI_TR_1TO1_GR_V2_TR_CTL_TR_EDGE_Pos PERI_TR_1TO1_GR_TR_CTL_TR_EDGE_Pos
#define PERI_TR_1TO1_GR_V2_TR_CTL_TR_SEL_Msk PERI_TR_1TO1_GR_TR_CTL_TR_SEL_Msk
#define PERI_TR_1TO1_GR_V2_TR_CTL_TR_SEL_Pos PERI_TR_1TO1_GR_TR_CTL_TR_SEL_Pos
#define PERI_TR_GR_V2_TR_CTL_DBG_FREEZE_EN_Msk PERI_TR_GR_TR_CTL_DBG_FREEZE_EN_Msk
#define PERI_TR_GR_V2_TR_CTL_DBG_FREEZE_EN_Pos PERI_TR_GR_TR_CTL_DBG_FREEZE_EN_Pos
#define CY_PERI_V1 0U
#define PERI_TR_CMD_COUNT_Pos 0UL
#define PERI_TR_CMD_COUNT_Msk 0UL

#if (CY_IP_MXSPERI_INSTANCES == 2U)
#define PERI_INSTANCE_1_IDENT_Pos 16UL
#define PERI_INSTANCE_1_IDENT_Msk 0x10000UL
#endif /* CY_IP_MXSPERI_INSTANCES == 2U */

#endif /* CY_IP_MXSPERI */

/*******************************************************************************
*                SMIF
*******************************************************************************/
/* For backward compatibility of API, use first crypto device as default device */
#define SMIF_Type SMIF_STRUCT_Type

/* Multi-SMIF-instance devices (e.g. ATOMIC2P) expose only per-instance
 * SMIFn_* symbols. Map the generic names used by the SMIF driver to the
 * instance-0 equivalents. Guarded so single-instance parts (which define
 * these generically in their device header) are unaffected. */
#if !defined(SMIF_CORE_Type)
#define SMIF_CORE_Type                      SMIF_STRUCT_Type
#endif
#if !defined(SMIF0_CORE) && defined(SMIF0)
#define SMIF0_CORE                          SMIF0
#endif
#if !defined(SMIF1_CORE) && defined(SMIF1)
#define SMIF1_CORE                          SMIF1
#endif
#if !defined(SMIF_DEVICE_NR) && defined(SMIF0_DEVICE_NR)
#define SMIF_DEVICE_NR                      SMIF0_DEVICE_NR
#endif

#if ((defined(CY_IP_MXSMIF_VERSION)) && (CY_IP_MXSMIF_VERSION>=3))
/* For backward compatibility of API, use first crypto device as default device */
#define SMIF_CRYPTO_CMD(base)            (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_CMD)
#define SMIF_CRYPTO_ADDR(base)           (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_ADDR)
#define SMIF_CRYPTO_MASK(base)           (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_MASK)
#define SMIF_CRYPTO_SUBREGION(base)      (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_SUBREGION)
#define SMIF_CRYPTO_INPUT0(base)         (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_INPUT0)
#define SMIF_CRYPTO_INPUT1(base)         (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_INPUT1)
#define SMIF_CRYPTO_INPUT2(base)         (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_INPUT2)
#define SMIF_CRYPTO_INPUT3(base)         (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_INPUT3)
#define SMIF_CRYPTO_KEY0(base)           (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_KEY0)
#define SMIF_CRYPTO_KEY1(base)           (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_KEY1)
#define SMIF_CRYPTO_KEY2(base)           (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_KEY2)
#define SMIF_CRYPTO_KEY3(base)           (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_KEY3)
#define SMIF_CRYPTO_OUTPUT0(base)        (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_OUTPUT0)
#define SMIF_CRYPTO_OUTPUT1(base)        (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_OUTPUT1)
#define SMIF_CRYPTO_OUTPUT2(base)        (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_OUTPUT2)
#define SMIF_CRYPTO_OUTPUT3(base)        (((SMIF_Type*) base)->SMIF_CRYPTO_BLOCK[0].CRYPTO_OUTPUT3)
#endif
#define SMIF_DEVICE_CTL(base)               (((SMIF_DEVICE_Type *)(base))->CTL)
#define SMIF_DEVICE_ADDR(base)              (((SMIF_DEVICE_Type *)(base))->ADDR)
#define SMIF_DEVICE_ADDR_CTL(base)          (((SMIF_DEVICE_Type *)(base))->ADDR_CTL)
#define SMIF_DEVICE_MASK(base)              (((SMIF_DEVICE_Type *)(base))->MASK)
#define SMIF_DEVICE_RD_CMD_CTL(base)        (((SMIF_DEVICE_Type *)(base))->RD_CMD_CTL)
#define SMIF_DEVICE_RD_ADDR_CTL(base)       (((SMIF_DEVICE_Type *)(base))->RD_ADDR_CTL)
#define SMIF_DEVICE_RD_MODE_CTL(base)       (((SMIF_DEVICE_Type *)(base))->RD_MODE_CTL)
#define SMIF_DEVICE_RD_DUMMY_CTL(base)      (((SMIF_DEVICE_Type *)(base))->RD_DUMMY_CTL)
#define SMIF_DEVICE_RD_DATA_CTL(base)       (((SMIF_DEVICE_Type *)(base))->RD_DATA_CTL)
#define SMIF_DEVICE_RD_BOUND_CTL(base)       (((SMIF_DEVICE_Type *)(base))->RD_BOUND_CTL)
#define SMIF_DEVICE_WR_CMD_CTL(base)        (((SMIF_DEVICE_Type *)(base))->WR_CMD_CTL)
#define SMIF_DEVICE_WR_ADDR_CTL(base)       (((SMIF_DEVICE_Type *)(base))->WR_ADDR_CTL)
#define SMIF_DEVICE_WR_MODE_CTL(base)       (((SMIF_DEVICE_Type *)(base))->WR_MODE_CTL)
#define SMIF_DEVICE_WR_DUMMY_CTL(base)      (((SMIF_DEVICE_Type *)(base))->WR_DUMMY_CTL)
#define SMIF_DEVICE_WR_DATA_CTL(base)       (((SMIF_DEVICE_Type *)(base))->WR_DATA_CTL)

#define SMIF_DEVICE_IDX(base, deviceIndex)                 (((SMIF_Type *)(base))->DEVICE[deviceIndex])

#define SMIF_DEVICE_IDX_CTL(base, deviceIndex)             (SMIF_DEVICE_IDX(base, deviceIndex).CTL)
#define SMIF_DEVICE_IDX_ADDR(base, deviceIndex)            (SMIF_DEVICE_IDX(base, deviceIndex).ADDR)
#define SMIF_DEVICE_IDX_ADDR_CTL(base, deviceIndex)        (SMIF_DEVICE_IDX(base, deviceIndex).ADDR_CTL)
#define SMIF_DEVICE_IDX_MASK(base, deviceIndex)            (SMIF_DEVICE_IDX(base, deviceIndex).MASK)
#define SMIF_DEVICE_IDX_RD_CMD_CTL(base, deviceIndex)      (SMIF_DEVICE_IDX(base, deviceIndex).RD_CMD_CTL)
#define SMIF_DEVICE_IDX_RD_ADDR_CTL(base, deviceIndex)     (SMIF_DEVICE_IDX(base, deviceIndex).RD_ADDR_CTL)
#define SMIF_DEVICE_IDX_RD_MODE_CTL(base, deviceIndex)     (SMIF_DEVICE_IDX(base, deviceIndex).RD_MODE_CTL)
#define SMIF_DEVICE_IDX_RD_DUMMY_CTL(base, deviceIndex)    (SMIF_DEVICE_IDX(base, deviceIndex).RD_DUMMY_CTL)
#define SMIF_DEVICE_IDX_RD_DATA_CTL(base, deviceIndex)     (SMIF_DEVICE_IDX(base, deviceIndex).RD_DATA_CTL)
#define SMIF_DEVICE_IDX_WR_CMD_CTL(base, deviceIndex)      (SMIF_DEVICE_IDX(base, deviceIndex).WR_CMD_CTL)
#define SMIF_DEVICE_IDX_WR_ADDR_CTL(base, deviceIndex)     (SMIF_DEVICE_IDX(base, deviceIndex).WR_ADDR_CTL)
#define SMIF_DEVICE_IDX_WR_MODE_CTL(base, deviceIndex)     (SMIF_DEVICE_IDX(base, deviceIndex).WR_MODE_CTL)
#define SMIF_DEVICE_IDX_WR_DUMMY_CTL(base, deviceIndex)    (SMIF_DEVICE_IDX(base, deviceIndex).WR_DUMMY_CTL)
#define SMIF_DEVICE_IDX_WR_DATA_CTL(base, deviceIndex)     (SMIF_DEVICE_IDX(base, deviceIndex).WR_DATA_CTL)

#define SMIF_CTL(base)                        (((SMIF_Type *)(base))->CTL)
#define SMIF_STATUS(base)                    (((SMIF_Type *)(base))->STATUS)
#define SMIF_INT_CLOCK_DELAY_TAP_SEL0(base)    (((SMIF_Type *)(base))->INT_CLOCK_DELAY_TAP_SEL0)
#define SMIF_INT_CLOCK_DELAY_TAP_SEL1(base)    (((SMIF_Type *)(base))->INT_CLOCK_DELAY_TAP_SEL1)
#define SMIF_DL_CTL(base)                    (((SMIF_Type *)(base))->DL_CTL)
#define SMIF_DL_STATUS0(base)                (((SMIF_Type *)(base))->DL_STATUS0)
#define SMIF_DL_STATUS1(base)                (((SMIF_Type *)(base))->DL_STATUS1)
#define SMIF_TX_CMD_FIFO_STATUS(base)        (((SMIF_Type *)(base))->TX_CMD_FIFO_STATUS)
#define SMIF_TX_CMD_MMIO_FIFO_STATUS(base)    (((SMIF_Type *)(base))->TX_CMD_MMIO_FIFO_STATUS)
#define SMIF_TX_CMD_MMIO_FIFO_WR(base)        (((SMIF_Type *)(base))->TX_CMD_MMIO_FIFO_WR)
#define SMIF_TX_DATA_MMIO_FIFO_CTL(base)    (((SMIF_Type *)(base))->TX_DATA_MMIO_FIFO_CTL)
#define SMIF_TX_DATA_FIFO_STATUS(base)        (((SMIF_Type *)(base))->TX_DATA_FIFO_STATUS)
#define SMIF_TX_DATA_MMIO_FIFO_STATUS(base)    (((SMIF_Type *)(base))->TX_DATA_MMIO_FIFO_STATUS)
#define SMIF_TX_DATA_MMIO_FIFO_WR1(base)    (((SMIF_Type *)(base))->TX_DATA_MMIO_FIFO_WR1)
#define SMIF_TX_DATA_MMIO_FIFO_WR2(base)    (((SMIF_Type *)(base))->TX_DATA_MMIO_FIFO_WR2)
#define SMIF_TX_DATA_MMIO_FIFO_WR4(base)    (((SMIF_Type *)(base))->TX_DATA_MMIO_FIFO_WR4)
#define SMIF_TX_DATA_MMIO_FIFO_WR1ODD(base)    (((SMIF_Type *)(base))->TX_DATA_MMIO_FIFO_WR1ODD)
#define SMIF_RX_DATA_MMIO_FIFO_CTL(base)    (((SMIF_Type *)(base))->RX_DATA_MMIO_FIFO_CTL)
#define SMIF_RX_DATA_MMIO_FIFO_STATUS(base)    (((SMIF_Type *)(base))->RX_DATA_MMIO_FIFO_STATUS)
#define SMIF_RX_DATA_FIFO_STATUS(base)        (((SMIF_Type *)(base))->RX_DATA_FIFO_STATUS)
#define SMIF_RX_DATA_MMIO_FIFO_RD1(base)    (((SMIF_Type *)(base))->RX_DATA_MMIO_FIFO_RD1)
#define SMIF_RX_DATA_MMIO_FIFO_RD2(base)    (((SMIF_Type *)(base))->RX_DATA_MMIO_FIFO_RD2)
#define SMIF_RX_DATA_MMIO_FIFO_RD4(base)    (((SMIF_Type *)(base))->RX_DATA_MMIO_FIFO_RD4)
#define SMIF_RX_DATA_MMIO_FIFO_RD1_SILENT(base)    (((SMIF_Type *)(base))->RX_DATA_MMIO_FIFO_RD1_SILENT)
#define SMIF_SLOW_CA_CTL(base)                   (((SMIF_Type *)(base))->SLOW_CA_CTL)
#define SMIF_SLOW_CA_CMD(base)                (((SMIF_Type *)(base))->SLOW_CA_CMD)
#define SMIF_FAST_CA_CTL(base)                (((SMIF_Type *)(base))->FAST_CA_CTL)
#define SMIF_FAST_CA_CMD(base)                (((SMIF_Type *)(base))->FAST_CA_CMD)
#define SMIF_CRC_CMD(base)                    (((SMIF_Type *)(base))->CRC_CMD)
#define SMIF_CRC_INPUT0(base)                (((SMIF_Type *)(base))->CRC_INPUT0)
#define SMIF_CRC_INPUT1(base)                (((SMIF_Type *)(base))->CRC_INPUT1)
#define SMIF_CRC_OUTPUT(base)                (((SMIF_Type *)(base))->CRC_OUTPUT)
#define SMIF_INTR(base)                        (((SMIF_Type *)(base))->INTR)
#define SMIF_INTR_SET(base)                    (((SMIF_Type *)(base))->INTR_SET)
#define SMIF_INTR_MASK(base)                (((SMIF_Type *)(base))->INTR_MASK)
#define SMIF_INTR_MASKED(base)                (((SMIF_Type *)(base))->INTR_MASKED)

/*******************************************************************************
*                DW
*******************************************************************************/
#define CY_DW                               (0UL)
#define CY_DW_CRC                           (1UL)
#define CY_DW0_BASE                         DW0
#define CY_DW1_BASE                         DW1
#define CY_DW0_CH_NR                        CPUSS_DW0_CH_NR
#define CY_DW1_CH_NR                        CPUSS_DW1_CH_NR

#define CY_DW_CH_CTL_PRIO_Pos               ((uint32_t)(DW_CH_STRUCT_CH_CTL_PRIO_Pos))
#define CY_DW_CH_CTL_PRIO_Msk               ((uint32_t)(0x3UL << CY_DW_CH_CTL_PRIO_Pos))
#define CY_DW_CH_CTL_PREEMPTABLE_Pos        ((uint32_t)(DW_CH_STRUCT_CH_CTL_PREEMPTABLE_Pos))
#define CY_DW_CH_CTL_PREEMPTABLE_Msk        ((uint32_t)(0x1UL << CY_DW_CH_CTL_PREEMPTABLE_Pos))
#define CY_DW_STATUS_CH_IDX_Pos             ((uint32_t)(DW_STATUS_CH_IDX_Pos))
#define CY_DW_STATUS_CH_IDX_Msk             (DW_STATUS_CH_IDX_Msk)

#define DW_CTL(base)                        (((DW_Type*)(base))->CTL)
#define DW_STATUS(base)                     (((DW_Type const*)(base))->STATUS)
#define DW_DESCR_SRC(base)                  (((DW_Type*)(base))->ACT_DESCR_SRC)
#define DW_DESCR_DST(base)                  (((DW_Type*)(base))->ACT_DESCR_DST)

#define DW_CRC_CTL(base)                    (((DW_Type*)(base))->CRC_CTL)
#define DW_CRC_DATA_CTL(base)               (((DW_Type*)(base))->CRC_DATA_CTL)
#define DW_CRC_REM_CTL(base)                (((DW_Type*)(base))->CRC_REM_CTL)
#define DW_CRC_POL_CTL(base)                (((DW_Type*)(base))->CRC_POL_CTL)
#define DW_CRC_LFSR_CTL(base)               (((DW_Type*)(base))->CRC_LFSR_CTL)

#define DW_CH_OFFSET                        (uint32_t)(offsetof(DW_Type, CH_STRUCT))
#define DW_CH_SIZE                            (uint32_t)(sizeof(DW_CH_STRUCT_Type))

#define DW_CH(base, chan)                    ((DW_CH_STRUCT_Type*)((uint32_t)(base) + DW_CH_OFFSET + (chan * DW_CH_SIZE)))
#define DW_CH_CTL(base, chan)               (DW_CH((base), (chan))->CH_CTL)
#define DW_CH_STATUS(base, chan)            (DW_CH((base), (chan))->CH_STATUS)
#define DW_CH_IDX(base, chan)               (DW_CH((base), (chan))->CH_IDX)
#define DW_CH_CURR_PTR(base, chan)          (DW_CH((base), (chan))->CH_CURR_PTR)

#define DW_CH_INTR(base, chan)              (DW_CH((base), (chan))->INTR)
#define DW_CH_INTR_SET(base, chan)          (DW_CH((base), (chan))->INTR_SET)
#define DW_CH_INTR_MASK(base, chan)         (DW_CH((base), (chan))->INTR_MASK)
#define DW_CH_INTR_MASKED(base, chan)       (DW_CH((base), (chan))->INTR_MASKED)
#define DW_CH_TR_CMD(base, chan)            (DW_CH((base), (chan))->TR_CMD)

#if defined (CY_IP_MXDW)
#define DW_V2_CRC_CTL_DATA_REVERSE_Msk DW_CRC_CTL_DATA_REVERSE_Msk
#define DW_V2_CRC_CTL_REM_REVERSE_Msk DW_CRC_CTL_REM_REVERSE_Msk
#define DW_V2_CRC_DATA_CTL_DATA_XOR_Msk DW_CRC_DATA_CTL_DATA_XOR_Msk
#define DW_V2_CRC_REM_CTL_REM_XOR_Msk DW_CRC_REM_CTL_REM_XOR_Msk
#define DW_V2_CRC_POL_CTL_POLYNOMIAL_Msk DW_CRC_POL_CTL_POLYNOMIAL_Msk
#define DW_V2_CRC_LFSR_CTL_LFSR32_Msk DW_CRC_LFSR_CTL_LFSR32_Msk
#define DW_V2_CRC_CTL_DATA_REVERSE_Pos DW_CRC_CTL_DATA_REVERSE_Pos
#define DW_V2_CRC_CTL_REM_REVERSE_Pos DW_CRC_CTL_REM_REVERSE_Pos
#define DW_V2_CRC_DATA_CTL_DATA_XOR_Pos DW_CRC_DATA_CTL_DATA_XOR_Pos
#define DW_V2_CRC_REM_CTL_REM_XOR_Pos DW_CRC_REM_CTL_REM_XOR_Pos
#define DW_V2_CRC_POL_CTL_POLYNOMIAL_Pos DW_CRC_POL_CTL_POLYNOMIAL_Pos
#define DW_V2_CRC_LFSR_CTL_LFSR32_Pos DW_CRC_LFSR_CTL_LFSR32_Pos
#endif /* CY_IP_MXDW */

/* Redefine M33 DMA macros */
#define cpuss_interrupts_dw0_0_IRQn  m33syscpuss_interrupts_dw0_0_IRQn
#define cpuss_interrupts_dw0_1_IRQn  m33syscpuss_interrupts_dw0_1_IRQn
#define cpuss_interrupts_dw0_2_IRQn  m33syscpuss_interrupts_dw0_2_IRQn
#define cpuss_interrupts_dw0_3_IRQn  m33syscpuss_interrupts_dw0_3_IRQn
#define cpuss_interrupts_dw0_4_IRQn  m33syscpuss_interrupts_dw0_4_IRQn
#define cpuss_interrupts_dw0_5_IRQn  m33syscpuss_interrupts_dw0_5_IRQn
#define cpuss_interrupts_dw0_6_IRQn  m33syscpuss_interrupts_dw0_6_IRQn
#define cpuss_interrupts_dw0_7_IRQn  m33syscpuss_interrupts_dw0_7_IRQn
#define cpuss_interrupts_dw0_8_IRQn  m33syscpuss_interrupts_dw0_8_IRQn
#define cpuss_interrupts_dw0_9_IRQn  m33syscpuss_interrupts_dw0_9_IRQn
#define cpuss_interrupts_dw0_10_IRQn m33syscpuss_interrupts_dw0_10_IRQn
#define cpuss_interrupts_dw0_11_IRQn m33syscpuss_interrupts_dw0_11_IRQn
#define cpuss_interrupts_dw0_12_IRQn m33syscpuss_interrupts_dw0_12_IRQn
#define cpuss_interrupts_dw0_13_IRQn m33syscpuss_interrupts_dw0_13_IRQn
#define cpuss_interrupts_dw0_14_IRQn m33syscpuss_interrupts_dw0_14_IRQn
#define cpuss_interrupts_dw0_15_IRQn m33syscpuss_interrupts_dw0_15_IRQn

/*******************************************************************************
*                RRAM
*******************************************************************************/
/* Using the NS Alias address by default. RRAM boot configures the SFR registers access to
  be non secure in normal provisioned/secure LCS */
#define RRAM_AHB_HRESP_S(base)                 (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAMC->AHB_HRESP)
#define RRAM_AHB_HRESP(base)                   (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAMC->AHB_HRESP)
#define RRAM_PC_MASK_S(base)                   (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAMC->PC_MASK)
#define RRAM_PC_MASK(base)                     (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAMC->PC_MASK)
#define RRAM_PROTECTED_LOCKABLE_LOCK(base)     (((RRAMC_Type*)(base))->RRAMC->PROTECTED_LOCKABLE_LOCK)
#define RRAM_UDS_CTL(base)                     (((RRAMC_Type*)(base))->RRAMC->UDS_CTL)
#define RRAM_NVM_PROG_S(base,idx)              (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_PROG)
#define RRAM_NVM_PROG(base,idx)                (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_PROG)
#define RRAM_NVM_CONF1_S(base,idx)             (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_CONF1)
#define RRAM_NVM_CONF1(base,idx)               (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_CONF1)
#define RRAM_NVM_HARDEN1_S(base,idx)           (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_HARDEN1)
#define RRAM_NVM_HARDEN1(base,idx)             (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_HARDEN1)
#define RRAM_NVM_ADDR_S(base,idx)              (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_ADDR)
#define RRAM_NVM_ADDR(base,idx)                (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_ADDR)
#define RRAM_NVM_HARDADDR_S(base,idx)          (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_HARDADDR)
#define RRAM_NVM_HARDADDR(base,idx)            (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_HARDADDR)
#define RRAM_NVM_STATUS_S(base,idx)            (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_STATUS)
#define RRAM_NVM_STATUS(base,idx)              (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_STATUS)
#define RRAM_NVM_VMODE_S(base,idx)             (((RRAMC_Type*)(GET_ALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_VMODE)
#define RRAM_NVM_VMODE(base,idx)               (((RRAMC_Type*)(GET_NSALIAS_ADDRESS(base)))->RRAM_SFR[idx].NVM_VMODE)
#define RRAM_NVM_ACC(base,idx)                 (((RRAMC_Type*)(base))->RRAM_SFR[idx].NVM_ACC)
#define CY_RRAMC_NUM_MACROS                     RRAMC_NUM_MACROS

/*******************************************************************************
*                IOCL
*******************************************************************************/

typedef HSIOM_SEC_PRT_Type HSIOM_SECURE_PRT_Type; // IOCL Quick fix: Renamed type to save backward compatible.

#define CY_GPIO_BASE                       ((uint32_t)GPIO_BASE)

#define GPIO_SEC_INTR_CAUSE0               ((GPIO_SUPPLY_INTERRUPT)->SEC_INTR_CAUSE0)
#define GPIO_SEC_INTR_CAUSE1               ((GPIO_SUPPLY_INTERRUPT)->SEC_INTR_CAUSE1)
#define GPIO_SEC_INTR_CAUSE2               ((GPIO_SUPPLY_INTERRUPT)->SEC_INTR_CAUSE2)
#define GPIO_SEC_INTR_CAUSE3               ((GPIO_SUPPLY_INTERRUPT)->SEC_INTR_CAUSE3)
#define GPIO_INTR_CAUSE0                   ((GPIO_SUPPLY_INTERRUPT)->INTR_CAUSE0)
#define GPIO_INTR_CAUSE1                   ((GPIO_SUPPLY_INTERRUPT)->INTR_CAUSE1)
#define GPIO_INTR_CAUSE2                   ((GPIO_SUPPLY_INTERRUPT)->INTR_CAUSE2)
#define GPIO_INTR_CAUSE3                   ((GPIO_SUPPLY_INTERRUPT)->INTR_CAUSE3)

#define GPIO_PRT_OUT(base)                 (((GPIO_PRT_Type*)(base))->OUT)
#define GPIO_PRT_OUT_CLR(base)             (((GPIO_PRT_Type*)(base))->OUT_CLR)
#define GPIO_PRT_OUT_SET(base)             (((GPIO_PRT_Type*)(base))->OUT_SET)
#define GPIO_PRT_OUT_INV(base)             (((GPIO_PRT_Type*)(base))->OUT_INV)
#define GPIO_PRT_IN(base)                  (((GPIO_PRT_Type*)(base))->IN)
#define GPIO_PRT_INTR(base)                (((GPIO_PRT_Type*)(base))->INTR)
#define GPIO_PRT_INTR_MASK(base)           (((GPIO_PRT_Type*)(base))->INTR_MASK)
#define GPIO_PRT_INTR_MASKED(base)         (((GPIO_PRT_Type*)(base))->INTR_MASKED)
#define GPIO_PRT_INTR_SET(base)            (((GPIO_PRT_Type*)(base))->INTR_SET)
#define GPIO_PRT_INTR_CFG(base)            (((GPIO_PRT_Type*)(base))->INTR_CFG)
#define GPIO_PRT_CFG(base)                 (((GPIO_PRT_Type*)(base))->CFG)
#define GPIO_PRT_CFG_IN(base)              (((GPIO_PRT_Type*)(base))->CFG_IN)
#define GPIO_PRT_CFG_OUT(base)             (((GPIO_PRT_Type*)(base))->CFG_OUT)
#define GPIO_PRT_CFG_SIO(base)             (((GPIO_PRT_Type*)(base))->CFG_SIO)
#define GPIO_PRT_CFG_IN_AUTOLVL(base)      (((GPIO_PRT_Type*)(base))->CFG_IN_AUTOLVL)
#define GPIO_PRT_SLEW_EXT(base)            (((GPIO_PRT_Type*)(base))->CFG_SLEW_EXT)
#define GPIO_PRT_DRIVE_EXT0(base)          (((GPIO_PRT_Type*)(base))->CFG_DRIVE_EXT0)
#define GPIO_PRT_DRIVE_EXT1(base)          (((GPIO_PRT_Type*)(base))->CFG_DRIVE_EXT1)
#define GPIO_PRT_CFG_RES(base)             (((GPIO_PRT_Type*)(base))->CFG_RES)
#define GPIO_PRT_CFG_OUT3(base)            (((GPIO_PRT_Type*)(base))->CFG_OUT3)

#define HSIOM_SECURE_PRT_SECTION_SIZE      HSIOM_SEC_PRT_SECTION_SIZE // IOCL Quick fix: Redefine to save backward compatible.

#define CY_HSIOM_BASE                      ((uint32_t)HSIOM_BASE)

#define HSIOM_PRT_PORT_SEL0(base)          (((HSIOM_PRT_Type *)(base))->PORT_SEL0)
#define HSIOM_PRT_PORT_SEL1(base)          (((HSIOM_PRT_Type *)(base))->PORT_SEL1)

#define CY_HSIOM_SECURE_BASE               ((uint32_t)&HSIOM->SEC_PRT[0])

#define HSIOM_SEC_PRT_NONSEC_MASK(base)    (((HSIOM_SECURE_PRT_Type *)(base))->NONSECURE_MASK)


#define HSIOM_AMUX_SPLIT_CTL(switchCtrl)    (((HSIOM_CFG_Type *)HSIOM_CFG)->AMUX_SPLIT_CTL[switchCtrl])

#define GPIO_GET_DRIVEMODE_EXT(base)       ((GPIO_PRT_Type*)(base) == GPIO_PRT0 ? IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_EXT : \
                                            (GPIO_PRT_Type*)(base) == GPIO_PRT1 ? IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_EXT : \
                                            (GPIO_PRT_Type*)(base) == GPIO_PRT2 ? IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_EXT : \
                                            (GPIO_PRT_Type*)(base) == GPIO_PRT3 ? IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_EXT : \
                                            (GPIO_PRT_Type*)(base) == GPIO_PRT4 ? IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_EXT : \
                                            (GPIO_PRT_Type*)(base) == GPIO_PRT5 ? IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_EXT : 0UL)

/*******************************************************************************
*                SCB
*******************************************************************************/
#define SCB_CTRL(base)                      (((CySCB_Type*) (base))->CTRL)
#define SCB_SPI_CTRL(base)                  (((CySCB_Type*) (base))->SPI_CTRL)
#define SCB_SPI_STATUS(base)                (((CySCB_Type*) (base))->SPI_STATUS)
#define SCB_SPI_TX_CTRL(base)              (((CySCB_Type*) (base))->SPI_TX_CTRL)
#define SCB_SPI_RX_CTRL(base)              (((CySCB_Type*) (base))->SPI_RX_CTRL)
#define SCB_UART_CTRL(base)                 (((CySCB_Type*) (base))->UART_CTRL)
#define SCB_UART_TX_CTRL(base)              (((CySCB_Type*) (base))->UART_TX_CTRL)
#define SCB_UART_RX_CTRL(base)              (((CySCB_Type*) (base))->UART_RX_CTRL)
#define SCB_UART_FLOW_CTRL(base)            (((CySCB_Type*) (base))->UART_FLOW_CTRL)
#define SCB_UART_RX_STATUS(base)            (((CySCB_Type*) (base))->UART_RX_STATUS)
#define SCB_I2C_CTRL(base)                  (((CySCB_Type*) (base))->I2C_CTRL)
#define SCB_I2C_STATUS(base)                (((CySCB_Type*) (base))->I2C_STATUS)
#define SCB_I2C_M_CMD(base)                 (((CySCB_Type*) (base))->I2C_M_CMD)
#define SCB_I2C_S_CMD(base)                 (((CySCB_Type*) (base))->I2C_S_CMD)
#define SCB_I2C_CFG(base)                   (((CySCB_Type*) (base))->I2C_CFG)
#define SCB_I2C_STRETCH_CTRL(base)          (((CySCB_Type*) (base))->I2C_STRETCH_CTRL)
#define SCB_I2C_STRETCH_STATUS(base)        (((CySCB_Type*) (base))->I2C_STRETCH_STATUS)
#define SCB_TX_CTRL(base)                   (((CySCB_Type*) (base))->TX_CTRL)
#define SCB_TX_FIFO_CTRL(base)              (((CySCB_Type*) (base))->TX_FIFO_CTRL)
#define SCB_TX_FIFO_STATUS(base)            (((CySCB_Type*) (base))->TX_FIFO_STATUS)
#define SCB_TX_FIFO_WR(base)                (((CySCB_Type*) (base))->TX_FIFO_WR)
#define SCB_RX_CTRL(base)                   (((CySCB_Type*) (base))->RX_CTRL)
#define SCB_RX_FIFO_CTRL(base)              (((CySCB_Type*) (base))->RX_FIFO_CTRL)
#define SCB_RX_FIFO_STATUS(base)            (((CySCB_Type*) (base))->RX_FIFO_STATUS)
#define SCB_RX_MATCH(base)                  (((CySCB_Type*) (base))->RX_MATCH)
#define SCB_RX_FIFO_RD(base)                (((CySCB_Type*) (base))->RX_FIFO_RD)
#define SCB_INTR_CAUSE(base)                (((CySCB_Type*) (base))->INTR_CAUSE)
#define SCB_INTR_I2C_EC(base)               (((CySCB_Type*) (base))->INTR_I2C_EC)
#define SCB_INTR_I2C_EC_MASK(base)          (((CySCB_Type*) (base))->INTR_I2C_EC_MASK)
#define SCB_INTR_I2C_EC_MASKED(base)        (((CySCB_Type*) (base))->INTR_I2C_EC_MASKED)
#define SCB_INTR_SPI_EC(base)               (((CySCB_Type*) (base))->INTR_SPI_EC)
#define SCB_INTR_SPI_EC_MASK(base)          (((CySCB_Type*) (base))->INTR_SPI_EC_MASK)
#define SCB_INTR_SPI_EC_MASKED(base)        (((CySCB_Type*) (base))->INTR_SPI_EC_MASKED)
#define SCB_INTR_M(base)                    (((CySCB_Type*) (base))->INTR_M)
#define SCB_INTR_M_SET(base)                (((CySCB_Type*) (base))->INTR_M_SET)
#define SCB_INTR_M_MASK(base)               (((CySCB_Type*) (base))->INTR_M_MASK)
#define SCB_INTR_M_MASKED(base)             (((CySCB_Type*) (base))->INTR_M_MASKED)
#define SCB_INTR_S(base)                    (((CySCB_Type*) (base))->INTR_S)
#define SCB_INTR_S_SET(base)                (((CySCB_Type*) (base))->INTR_S_SET)
#define SCB_INTR_S_MASK(base)               (((CySCB_Type*) (base))->INTR_S_MASK)
#define SCB_INTR_S_MASKED(base)             (((CySCB_Type*) (base))->INTR_S_MASKED)
#define SCB_INTR_TX(base)                   (((CySCB_Type*) (base))->INTR_TX)
#define SCB_INTR_TX_SET(base)               (((CySCB_Type*) (base))->INTR_TX_SET)
#define SCB_INTR_TX_MASK(base)              (((CySCB_Type*) (base))->INTR_TX_MASK)
#define SCB_INTR_TX_MASKED(base)            (((CySCB_Type*) (base))->INTR_TX_MASKED)
#define SCB_INTR_RX(base)                   (((CySCB_Type*) (base))->INTR_RX)
#define SCB_INTR_RX_SET(base)               (((CySCB_Type*) (base))->INTR_RX_SET)
#define SCB_INTR_RX_MASK(base)              (((CySCB_Type*) (base))->INTR_RX_MASK)
#define SCB_INTR_RX_MASKED(base)            (((CySCB_Type*) (base))->INTR_RX_MASKED)

#define SCB_SPI_CTRL_LATE_MISO_SAMPLE_Pos   SCB_SPI_CTRL_LATE_SAMPLE_Pos
#define SCB_SPI_CTRL_LATE_MISO_SAMPLE_Msk   SCB_SPI_CTRL_LATE_SAMPLE_Msk

/*******************************************************************************
*                ASAR
*******************************************************************************/

#define ASAR_CFG_ENABLE(base)                    (((ASAR_Type*)(base))->CFG.ENABLE)
#define ASAR_CFG_STATUS(base)                    (((ASAR_Type*)(base))->CFG.STATUS)
#define ASAR_CFG_CTRL(base)                      (((ASAR_Type*)(base))->CFG.CTRL)
#define ASAR_CFG_SAMP_CFG(base)                  (((ASAR_Type*)(base))->CFG.SAMP_CFG)
#define ASAR_CFG_SAMPLE_TIME(base, idx)          (((ASAR_Type*)(base))->CFG.SAMPLE_TIME[idx])
#define ASAR_CFG_INIT_START_TIME(base)           (((ASAR_Type*)(base))->CFG.INIT_START_TIME)
#define ASAR_CFG_CONV_CTRL(base)                 (((ASAR_Type*)(base))->CFG.CONV_CTRL)
#define ASAR_CFG_CHAN_RESULT_MASK(base)          (((ASAR_Type*)(base))->CFG.CHAN_RESULT_MASK)
#define ASAR_CFG_FILT_RESULT_MASK(base)          (((ASAR_Type*)(base))->CFG.FILT_RESULT_MASK)
#define ASAR_CFG_BRIDGE_CTRL(base)               (((ASAR_Type*)(base))->CFG.BRIDGE_CTRL)
#define ASAR_CFG_AROUTE_INIT(base)               (((ASAR_Type*)(base))->CFG.AROUTE_INIT)
#define ASAR_CFG_FW_TR(base)                     (((ASAR_Type*)(base))->CFG.FW_TR)
#define ASAR_CFG_MUX_CHAN_CFG(base, idx)         (((ASAR_Type*)(base))->CFG.MUX_CHAN_CFG[idx])
#define ASAR_CFG_MUX_CHAN_RESULT(base, idx)      (((ASAR_Type*)(base))->CFG.MUX_CHAN_RESULT[idx])
#define ASAR_CFG_CHAN_RESULT_UPDATED(base)       (((ASAR_Type*)(base))->CFG.CHAN_RESULT_UPDATED)
#define ASAR_CFG_CHAN_COEFF(base, idx)           (((ASAR_Type*)(base))->CFG.CHAN_COEFF[idx])
#define ASAR_SEQ_DATA(base, idx)                 (((ASAR_Type*)(base))->SEQ_DATA[idx])
#define ASAR_CFG_TR_CFG(base)                    (((ASAR_Type*)(base))->CFG.TR_CFG)
#define ASAR_CFG_TR_DELAY(base)                  (((ASAR_Type*)(base))->CFG.TR_DELAY)
#define ASAR_CFG_TR_OUT_PULSE(base, idx)         (((ASAR_Type*)(base))->CFG.TR_OUT_PULSE[idx])
#define ASAR_CFG_TR_OUT_LEVEL(base, idx)         (((ASAR_Type*)(base))->CFG.TR_OUT_LEVEL[idx])
#define ASAR_CFG_RANGE_CFG(base, idx)            (((ASAR_Type*)(base))->CFG.RANGE_CFG[idx])
#define ASAR_CFG_RANGE_LOW(base, idx)            (((ASAR_Type*)(base))->CFG.RANGE_LOW[idx])
#define ASAR_CFG_RANGE_HIGH(base, idx)           (((ASAR_Type*)(base))->CFG.RANGE_HIGH[idx])
#define ASAR_CFG_RANGE_STATUS(base)              (((ASAR_Type*)(base))->CFG.RANGE_STATUS)
#define ASAR_CFG_FILT_CFG(base, idx)             (((ASAR_Type*)(base))->CFG.FILT_CFG[idx])
#define ASAR_CFG_FILT_RESULT(base, idx)          (((ASAR_Type*)(base))->CFG.FILT_RESULT[idx])
#define ASAR_CFG_FILT_RESULT_UPDATED(base)       (((ASAR_Type*)(base))->CFG.FILT_RESULT_UPDATED)
#define ASAR_FILT0_COEF(base, idx)               (((ASAR_Type*)(base))->FILT0[idx].COEF)
#define ASAR_FILT1_COEF(base, idx)               (((ASAR_Type*)(base))->FILT1[idx].COEF)
#define ASAR_FILT0_TAP(base, idx)                (((ASAR_Type*)(base))->FILT0[idx].TAP)
#define ASAR_FILT1_TAP(base, idx)                (((ASAR_Type*)(base))->FILT1[idx].TAP)
#define ASAR_CFG_DIV_CTRL(base, idx)             (((ASAR_Type*)(base))->CFG.DIV_CTRL[idx])
#define ASAR_CFG_SYS_MODE(base)                  (((ASAR_Type*)(base))->CFG.SYS_MODE)
#define ASAR_CFG_SYS_MODE_STATUS(base)           (((ASAR_Type*)(base))->CFG.SYS_MODE_STATUS)
#define ASAR_CFG_RESULT_INTR(base)               (((ASAR_Type*)(base))->CFG.ASAR_RESULT_INTR)
#define ASAR_CFG_RESULT_INTR_MASK(base)          (((ASAR_Type*)(base))->CFG.ASAR_RESULT_INTR_MASK)
#define ASAR_CFG_RESULT_INTR_MASKED(base)        (((ASAR_Type*)(base))->CFG.ASAR_RESULT_INTR_MASKED)
#define ASAR_CFG_RESULT_INTR_SET(base)           (((ASAR_Type*)(base))->CFG.ASAR_RESULT_INTR_SET)
#define ASAR_CFG_RANGE_INTR(base)                (((ASAR_Type*)(base))->CFG.ASAR_RANGE_INTR)
#define ASAR_CFG_RANGE_INTR_MASK(base)           (((ASAR_Type*)(base))->CFG.ASAR_RANGE_INTR_MASK)
#define ASAR_CFG_RANGE_INTR_MASKED(base)         (((ASAR_Type*)(base))->CFG.ASAR_RANGE_INTR_MASKED)
#define ASAR_CFG_RANGE_INTR_SET(base)            (((ASAR_Type*)(base))->CFG.ASAR_RANGE_INTR_SET)
#define ASAR_CFG_ERROR_INTR(base)                (((ASAR_Type*)(base))->CFG.ASAR_ERROR_INTR)
#define ASAR_CFG_ERROR_INTR_MASK(base)           (((ASAR_Type*)(base))->CFG.ASAR_ERROR_INTR_MASK)
#define ASAR_CFG_ERROR_INTR_MASKED(base)         (((ASAR_Type*)(base))->CFG.ASAR_ERROR_INTR_MASKED)
#define ASAR_CFG_ERROR_INTR_SET(base)            (((ASAR_Type*)(base))->CFG.ASAR_ERROR_INTR_SET)
#define ASAR_TR_TIMER_CTRL(base)                 (((ASAR_Type*)(base))->TR_TIMER.CTRL)
#define ASAR_TR_TIMER_PERIOD(base)               (((ASAR_Type*)(base))->TR_TIMER.PERIOD)
#define ASAR_WAKE_TIMER_CTRL(base)               (((ASAR_Type*)(base))->WAKE_TIMER.CTRL)
#define ASAR_WAKE_TIMER_CFG(base)                (((ASAR_Type*)(base))->WAKE_TIMER.CFG)
#define ASAR_WAKE_TIMER_PERIOD(base)             (((ASAR_Type*)(base))->WAKE_TIMER.PERIOD)
#define ASAR_WAKE_TIMER_PWR_CTRL(base)           (((ASAR_Type*)(base))->WAKE_TIMER.PWR_CTRL)
#define ASAR_FIFO_CFG(base)                      (((ASAR_Type*)(base))->FIFO.CFG)
#define ASAR_FIFO_CLR(base)                      (((ASAR_Type*)(base))->FIFO.CLR)
#define ASAR_FIFO_RD_DATA(base, idx)             (((ASAR_Type*)(base))->FIFO.RD_DATA[idx])
#define ASAR_FIFO_USED(base, idx)                (((ASAR_Type*)(base))->FIFO.USED[idx])
#define ASAR_FIFO_STATUS(base, idx)              (((ASAR_Type*)(base))->FIFO.STATUS[idx])
#define ASAR_FIFO_LEVEL(base, idx)               (((ASAR_Type*)(base))->FIFO.LEVEL[idx])
#define ASAR_FIFO_TR_OUT_CFG(base)               (((ASAR_Type*)(base))->FIFO.TR_OUT_CFG)
#define ASAR_FIFO_FIFO_INTR(base)                (((ASAR_Type*)(base))->FIFO.FIFO_INTR)
#define ASAR_FIFO_FIFO_INTR_MASK(base)           (((ASAR_Type*)(base))->FIFO.FIFO_INTR_MASK)
#define ASAR_FIFO_FIFO_INTR_MASKED(base)         (((ASAR_Type*)(base))->FIFO.FIFO_INTR_MASKED)
#define ASAR_FIFO_FIFO_INTR_SET(base)            (((ASAR_Type*)(base))->FIFO.FIFO_INTR_SET)

/* SARADC */
#define SARADC_CALCTRL(base)                     (((SARADC_Type*)(base))->CALCTRL)
#define SARADC_CONVCTRL(base)                    (((SARADC_Type*)(base))->CONVCTRL)
#define SARADC_COMP_TRIM(base)                   (((SARADC_Type*)(base))->COMP_TRIM)
#define SARADC_SAMP_TRIM(base)                   (((SARADC_Type*)(base))->SAMP_TRIM)
#define SARADC_LOOP_TRIM(base)                   (((SARADC_Type*)(base))->LOOP_TRIM)
#define SARADC_SE_OFFSET(base)                   (((SARADC_Type*)(base))->SE_OFFSET)
#define SARADC_DIFF_OFFSET(base)                 (((SARADC_Type*)(base))->DIFF_OFFSET)
#define SARADC_SE_DAC_WEIGHT12(base, idx)        (((SARADC_Type*)(base))->SE_DAC_WEIGHT12[idx])
#define SARADC_SE_DAC_WEIGHT11(base, idx)        (((SARADC_Type*)(base))->SE_DAC_WEIGHT11[idx])
#define SARADC_SE_DAC_WEIGHT10(base, idx)        (((SARADC_Type*)(base))->SE_DAC_WEIGHT10[idx])
#define SARADC_SE_DAC_WEIGHT9(base, idx)         (((SARADC_Type*)(base))->SE_DAC_WEIGHT9[idx])
#define SARADC_SE_DAC_WEIGHT8(base, idx)         (((SARADC_Type*)(base))->SE_DAC_WEIGHT8[idx])
#define SARADC_SE_DAC_WEIGHT7(base, idx)         (((SARADC_Type*)(base))->SE_DAC_WEIGHT7[idx])
#define SARADC_SE_DAC_WEIGHT6(base, idx)         (((SARADC_Type*)(base))->SE_DAC_WEIGHT6[idx])
#define SARADC_SE_DAC_WEIGHT5(base, idx)         (((SARADC_Type*)(base))->SE_DAC_WEIGHT5[idx])
#define SARADC_SE_DAC_WEIGHT4(base, idx)         (((SARADC_Type*)(base))->SE_DAC_WEIGHT4[idx])
#define SARADC_DIFF_DAC_WEIGHT12(base, idx)      (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT12[idx])
#define SARADC_DIFF_DAC_WEIGHT11(base, idx)      (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT11[idx])
#define SARADC_DIFF_DAC_WEIGHT10(base, idx)      (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT10[idx])
#define SARADC_DIFF_DAC_WEIGHT9(base, idx)       (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT9[idx])
#define SARADC_DIFF_DAC_WEIGHT8(base, idx)       (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT8[idx])
#define SARADC_DIFF_DAC_WEIGHT7(base, idx)       (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT7[idx])
#define SARADC_DIFF_DAC_WEIGHT6(base, idx)       (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT6[idx])
#define SARADC_DIFF_DAC_WEIGHT5(base, idx)       (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT5[idx])
#define SARADC_DIFF_DAC_WEIGHT4(base, idx)       (((SARADC_Type*)(base))->DIFF_DAC_WEIGHT4[idx])

/*******************************************************************************
*                SRSS
*******************************************************************************/

#define CY_SRSS_NUM_CLKPATH                 SRSS_NUM_CLKPATH
#define CY_SRSS_NUM_PLL                     SRSS_NUM_TOTAL_DPLL
#define CY_SRSS_NUM_HFROOT                  SRSS_NUM_HFROOT
#define CY_SRSS_ECO_PRESENT                 SRSS_ECO_PRESENT
#if defined(SRSS_FLL_PRESENT)
#define CY_SRSS_FLL_PRESENT                 SRSS_FLL_PRESENT
#endif /* defined (SRSS_FLL_PRESENT) */
#define CY_SRSS_PLL_PRESENT                 SRSS_NUM_TOTAL_DPLL
#if defined(SRSS_NUM_ALTHF) && (SRSS_NUM_ALTHF > 0)
#define CY_SRSS_ALTHF_PRESENT               1
#endif /* defined(SRSS_NUM_ALTHF) && (SRSS_NUM_ALTHF > 0) */
#define CY_SRSS_PILO_PRESENT                SRSS_PILO_PRESENT
#define CY_SRSS_PLL400M_PRESENT             0
#define CY_SRSS_PLL200M_PRESENT             0
#define CY_SRSS_NUM_PLL400M                 0
#define CY_SRSS_DPLL_LP_PRESENT             SRSS_NUM_DPLL_LP
#define CY_SRSS_DPLL_HP_PRESENT             SRSS_NUM_DPLL_HP
 
#define CY_SRSS_IHO_PRESENT                 1
#define CY_DEVICE_IHO_FREQ                  (48000000UL) /* IHO clock frequency in Hz */
#define CY_SRSS_IMO_PRESENT                 SRSS_IMO_PRESENT
#define CY_SRSS_ILO_PRESENT                 SRSS_ILO_PRESENT

#define CY_SRSS_MFO_PRESENT                 0

#define SRSS_DPLL_LP_0_PATH_NUM  (0UL)
#define SRSS_DPLL_LP_1_PATH_NUM  (1UL)
#define SRSS_DPLL_HP_0_PATH_NUM  (2UL)

#define SRSS_DPLL_LP_FRAC_BIT_COUNT (24ULL)
#define SRSS_DPLL_HP_FRAC_BIT_COUNT (21ULL)

#define SRSS_DPLL_LP_INIT_DELAY_USEC (20U)
/** HF PATH # used for PERI PCLK */
#define CY_SYSCLK_CLK_PERI_HF_PATH_NUM     0U

/** HF PATH # used for Core */
#define CY_SYSCLK_CLK_CORE_HF_PATH_NUM     0U

/* HF PATH # Max Allowed Frequencies */
#define CY_SYSCLK_HF_MAX_FREQ(hfNum)       (400000000U)
#define SRSS_CLK_ECO_CONFIG_ECO_EN_Msk               ECO_MAIN_CFG_ECO_EN_Msk
/* CLK_ECO.CONFIG2 */
#define SRSS_CLK_ECO_CONFIG2_ECO_TRIM_CL_Msk          ECO_MAIN_CFG2_ECO_TRIM_CL_Msk
#define SRSS_CLK_ECO_CONFIG2_ECO_TRIM_CL_Pos          ECO_MAIN_CFG2_ECO_TRIM_CL_Pos
#define SRSS_CLK_ECO_CONFIG2_ECO_TRIM_GAIN_Pos        ECO_MAIN_CFG2_ECO_TRIM_GAIN_Pos
#define SRSS_CLK_ECO_CONFIG2_ECO_TRIM_GAIN_Msk        ECO_MAIN_CFG2_ECO_TRIM_GAIN_Msk

/* Technology Independant Register set */
//#define SRSS_CLK_DSI_SELECT                 (((SRSS_Type *) SRSS)->CLK_DSI_SELECT) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_CLK_OUTPUT_FAST                (CLKCTL_MAIN->CLK_OUTPUT_FAST)
#define SRSS_CLK_OUTPUT_SLOW                (CLKCTL_MAIN->CLK_OUTPUT_SLOW)
#define SRSS_CLK_CAL_CNT1                   (CLKCTL_MAIN->CLK_CAL_CNT1)
#define SRSS_CLK_CAL_CNT2                   (CLKCTL_MAIN->CLK_CAL_CNT2)
#define SRSS_SRSS_INTR                      (CLKCTL_MAIN->CLK_INTR)
#define SRSS_SRSS_INTR_SET                  (CLKCTL_MAIN->CLK_INTR_SET)
#define SRSS_SRSS_INTR_MASK                 (CLKCTL_MAIN->CLK_INTR_MASK)
#define SRSS_SRSS_INTR_MASKED               (CLKCTL_MAIN->CLK_INTR_MASKED)
#define SRSS_PWR_CTL                        (PWRCTL_MAIN_LV_REG->PWR_CTL)
#define SRSS_PWR_CTL2                       (PWRCTL_MAIN_HV->PWR_CTL2)
#define SRSS_PWR_HIBERNATE                  (PWRCTL_MAIN_HV_HIBERNATE->PWR_HIBERNATE)
#define SRSS_PWR_FREEZE                     (PWRCTL_MAIN_HV_HIBERNATE->PWR_FREEZE)
#define SRSS_PWR_HIB_DATA                   (PWRCTL_MAIN_HV_HIBERNATE->PWR_HIB_DATA)
#define SRSS_CLK_PATH_SELECT                (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CLK_PATH_SELECT)
#define SRSS_CLK_ROOT_SELECT                (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CLK_ROOT_SELECT)
#define SRSS_CLK_DIRECT_SELECT              (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CLK_DIRECT_SELECT)
#define SRSS_CLK_PILO_CONFIG                (PILO_MAIN->CLK_PILO_CONFIG)
#define SRSS_CLK_PILO_STATUS                (PILO_MAIN->CLK_PILO_STATUS)
#define SRSS_CLK_ECO_CONFIG                 SRSS_SRSS_INTR //(((SRSS_Type *) SRSS)->CLK_ECO_STRUCT.CONFIG) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_CLK_ECO_CONFIG2                SRSS_SRSS_INTR //(((SRSS_Type *) SRSS)->CLK_ECO_STRUCT.CONFIG2) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_CLK_TRIM_ECO_CTL               SRSS_SRSS_INTR //(((SRSS_Type *) SRSS)->CLK_TRIM_ECO_CTL) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_CLK_MFO_CONFIG                 SRSS_SRSS_INTR //(((SRSS_Type *) SRSS)->CLK_MFO_CONFIG) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_CLK_ALTHF_CTL                  (((CLKCTL_MAIN_Type *) CLKCTL_MAIN)->CLKCTL_ACT_MAIN.CLK_ALTHF_CTL)
#define SRSS_CLK_IHO_CONFIG                 (COREANA_MAIN_LV->CLK_IHO_CONFIG)
#define SRSS_CLK_SELECT                     (CLKCTL_MAIN->CLK_SELECT)
#define SRSS_CLK_TIMER_CTL                  (((SRSS_Type *) SRSS)->CLK_TIMER_CTL)
#define SRSS_CLK_ECO_PRESCALE               (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CLK_ECO_PRESCALE)
#define SRSS_CLK_MF_SELECT                  (CLKCTL_MAIN->CLK_MF_SELECT)
#define SRSS_CSV_REF_SEL                    (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CSV_REF_SEL)
#define SRSS_CSV_REF                        (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CSV_REF)
#define SRSS_RES_CAUSE                      (RSTCTL_MAIN_LV->RES_CAUSE)
#define SRSS_RES_CAUSE2                     (RSTCTL_MAIN_LV->RES_CAUSE2)
#define SRSS_RES_CAUSE_EXTEND               (RSTCTL_MAIN_HV->RES_CAUSE_EXTEND)
#define SRSS_PWR_CBUCK_CTL                  0 //(((SRSS_Type *) SRSS)->PWR_CBUCK_CTL)  // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_PWR_CBUCK_CTL2                 0 //(((SRSS_Type *) SRSS)->PWR_CBUCK_CTL2) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
#define SRSS_PWR_CBUCK_DPSLP_CTL            (((SRSS_Type *) SRSS)->PWR_CBUCK_DPSLP_CTL)
#define SRSS_PWR_CBUCK_STATUS               0 //(((SRSS_Type *) SRSS)->PWR_CBUCK_STATUS) // INTEGRATION_SRSS20_CASE2 An alternative could not be found to define SRSS
// #define SRSS_PWR_SDR0_CTL                   (((SRSS_Type *) SRSS)->PWR_SDR0_CTL) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_PWR_SDR1_CTL                   (((SRSS_Type *) SRSS)->PWR_SDR1_CTL) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_PWR_HVLDO0_CTL                 (((SRSS_Type *) SRSS)->PWR_HVLDO0_CTL) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_CLK_DPLL_LP                    (((SRSS_Type *) SRSS)->CLK_DPLL_LP) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_CLK_DPLL_HP                    (((SRSS_Type *) SRSS)->CLK_DPLL_HP) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_PWR_RETLDO_CTL                 (((SRSS_Type *) SRSS)->PWR_RETLDO_CTL) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_PWR_SRAMLDO_CTL                (((SRSS_Type *) SRSS)->PWR_SRAMLDO_CTL) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
// #define SRSS_PWR_MISCLDO_CTL                (((SRSS_Type *) SRSS)->PWR_MISCLDO_CTL) // INTEGRATION_SRSS20_CASE5 Defined in the #if section. Need to check if it can be removed
 
#define SRSS_DECODED_LCS_DATA               (SUPCTL_MAIN_LV->DECODED_LCS_DATA) // INTEGRATION_SRSS20_CASE1 Found an alternative for SRSS define. Need verify
#define SRSS_LCS_DATA_BASE                  (SUPCTL_MAIN_LV)

#define SRSS_RES_PXRES_CTL                  (RSTCTL_MAIN_HV->RES_PXRES_CTL)

#define WDT_STRUCT0                         WDT_MAIN0
#define WDT_STRUCT1                         WDT_MAIN1
#define WDT_STRUCT_Type                     WDT_MAIN_Type
#define SRSS_WDT_CTL(base)                  (((WDT_MAIN_Type *) base)->WDT_CTL)
#define SRSS_WDT_CNT(base)                  (((WDT_MAIN_Type *) base)->WDT_CNT)
#define SRSS_WDT_MATCH(base)                (((WDT_MAIN_Type *) base)->WDT_MATCH)
#define SRSS_WDT_MATCH2(base)               (((WDT_MAIN_Type *) base)->WDT_MATCH2)
#define SRSS_WDT_INTR(base)                 (((WDT_MAIN_Type *) base)->WDT_INTR)
#define SRSS_WDT_INTR_SET(base)             (((WDT_MAIN_Type *) base)->WDT_INTR_SET)
#define SRSS_WDT_INTR_MASK(base)            (((WDT_MAIN_Type *) base)->WDT_INTR_MASK)
#define SRSS_WDT_INTR_MASKED(base)          (((WDT_MAIN_Type *) base)->WDT_INTR_MASKED)
#define SRSS_WDT_LOCK(base)                 (((WDT_MAIN_Type *) base)->WDT_LOCK)
#define SRSS_WDT_STATUS(base)               (((WDT_MAIN_Type *) base)->WDT_STATUS)

#define SRSS_PWR_LVD_CTL                    (((PWRCTL_MAIN_LV_Type *) PWRCTL_MAIN_LV)->PWR_LVD_CTL)
#define SRSS_PWR_LVD_STATUS                 (((PWRCTL_MAIN_LV_Type *) PWRCTL_MAIN_LV)->PWR_LVD_STATUS)

#define SRSS_PWR_HIB_WAKE_CTL               (PWRCTL_MAIN_HV_HIBERNATE->PWR_HIB_WAKE_CTL)
#define SRSS_PWR_HIB_WAKE_CTL2              (PWRCTL_MAIN_HV_HIBERNATE->PWR_HIB_WAKE_CTL2)
#define SRSS_PWR_HIB_WAKE_CAUSE             (PWRCTL_MAIN_HV_HIBERNATE->PWR_HIB_WAKE_CAUSE)
#define SRSS_RES_SOFT_CTL                   (RSTCTL_MAIN_LV->RES_SOFT_CTL)

#define SRSS_CLK_DPLL_LP_CONFIG(pllNum)     (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG)
#define SRSS_CLK_DPLL_LP_CONFIG2(pllNum)    (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG2)
#define SRSS_CLK_DPLL_LP_CONFIG3(pllNum)    (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG3)
#define SRSS_CLK_DPLL_LP_CONFIG4(pllNum)    (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG4)
#define SRSS_CLK_DPLL_LP_CONFIG5(pllNum)    (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG5)
#define SRSS_CLK_DPLL_LP_CONFIG6(pllNum)    (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG6)
#define SRSS_CLK_DPLL_LP_CONFIG7(pllNum)    (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_CONFIG7)
#define SRSS_CLK_DPLL_LP_STATUS(pllNum)     (((DPLL_LP_MAIN_Type*) &SRSS->DPLL_LP_MAIN[pllNum])->CLK_DPLL_LP_STATUS)

#define SRSS_CSV_HF_CSV_REF_CTL(hf)             (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CSV_HF.CSV[hf].REF_CTL)
#define SRSS_CSV_HF_CSV_REF_LIMIT(hf)           (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CSV_HF.CSV[hf].REF_LIMIT)
#define SRSS_CSV_HF_CSV_MON_CTL(hf)             (CLKCTL_MAIN->CLKCTL_ACT_MAIN.CSV_HF.CSV[hf].MON_CTL)

#define SRSS_CSV_LF_CSV_REF_CTL                 (CLKCTL_MAIN->CSV_LF.CSV.REF_CTL)
#define SRSS_CSV_LF_CSV_REF_LIMIT               (CLKCTL_MAIN->CSV_LF.CSV.REF_LIMIT)
#define SRSS_CSV_LF_CSV_MON_CTL                 (CLKCTL_MAIN->CSV_LF.CSV.MON_CTL)

/* WCO */
#define WCO_CONFIG                              ((WCO_MAIN)->CLK_WCO_CONFIG)
#define WCO_STATUS                              ((WCO_MAIN)->CLK_WCO_STATUS)

/* PMU */
#define SRSS_PWR_VOLTAGE_TABLE_0                (PMU_MAIN->PWR_VOLTAGE_TABLE_0)
#define SRSS_PWR_VOLTAGE_TABLE_1                (PMU_MAIN->PWR_VOLTAGE_TABLE_1)
#define SRSS_PWR_VOLTAGE_TABLE_2                (PMU_MAIN->PWR_VOLTAGE_TABLE_2)
#define SRSS_PWR_VOLTAGE_TABLE_3                (PMU_MAIN->PWR_VOLTAGE_TABLE_3)
#define SRSS_PWR_VOLTAGE_TABLE_4                (PMU_MAIN->PWR_VOLTAGE_TABLE_4)
#define SRSS_PWR_PALDO_WL_0                     (PMU_MAIN->PWR_PALDO_WL_0)
#define SRSS_PWR_PALDO_WL_1                     (PMU_MAIN->PWR_PALDO_WL_1)
#define SRSS_PWR_PALDO_WL_2                     (PMU_MAIN->PWR_PALDO_WL_2)
#define SRSS_PWR_PALDO_DEFAULT                  (PMU_MAIN->PWR_PALDO_DEFAULT)
#define SRSS_PWR_BTLDO_WL_0                     (PMU_MAIN->PWR_BTLDO_WL_0)
#define SRSS_PWR_BTLDO_WL_1                     (PMU_MAIN->PWR_BTLDO_WL_1)
#define SRSS_PWR_BTLDO_WL_2                     (PMU_MAIN->PWR_BTLDO_WL_2)
#define SRSS_PWR_BTLDO_BT_0                     (PMU_MAIN->PWR_BTLDO_BT_0)
#define SRSS_PWR_BTLDO_BT_1                     (PMU_MAIN->PWR_BTLDO_BT_1)
#define SRSS_PWR_BTLDO_BT_2                     (PMU_MAIN->PWR_BTLDO_BT_2)
#define SRSS_PWR_BTLDO_DEFAULT                  (PMU_MAIN->PWR_BTLDO_DEFAULT)
#define SRSS_PWR_SRFREQ_WL_A                    (PMU_MAIN->PWR_SRFREQ_WL_A)
#define SRSS_PWR_SRFREQ_WL_B                    (PMU_MAIN->PWR_SRFREQ_WL_B)
#define SRSS_PWR_SRFREQ_BT_A                    (PMU_MAIN->PWR_SRFREQ_BT_A)
#define SRSS_PWR_SRFREQ_BT_B                    (PMU_MAIN->PWR_SRFREQ_BT_B)
#define SRSS_PWR_SRFREQ_DEFAULT                 (PMU_MAIN->PWR_SRFREQ_DEFAULT)
#define SRSS_PWR_SRFREQ_PRIORITY                (PMU_MAIN->PWR_SRFREQ_PRIORITY)
#define SRSS_PWR_SR_THRESHOLD                   (PMU_MAIN->PWR_SR_THRESHOLD)
#define SRSS_PWR_SENSE_CONTROL                  (PMU_MAIN->PWR_SENSE_CONTROL)
#define SRSS_PWR_SLEEP_TARGET                   (PMU_MAIN->PWR_SLEEP_TARGET)

#define SRSS_PWR_CONFIG_PMU                     (PMU_AUX->PWR_CONFIG_PMU)
#define SRSS_PWR_CONFIG_CLDO                    (PMU_AUX->PWR_CONFIG_CLDO)
#define SRSS_PWR_CONFIG_PALDO_0                 (PMU_AUX->PWR_CONFIG_PALDO_0)
#define SRSS_PWR_CONFIG_PALDO_1                 (PMU_AUX->PWR_CONFIG_PALDO_1)
#define SRSS_PWR_CONFIG_BTLDO_0                 (PMU_AUX->PWR_CONFIG_BTLDO_0)
#define SRSS_PWR_CONFIG_BTLDO_1                 (PMU_AUX->PWR_CONFIG_BTLDO_1)
#define SRSS_PWR_CONFIG_SR_0                    (PMU_AUX->PWR_CONFIG_SR_0)
#define SRSS_PWR_CONFIG_SR_1                    (PMU_AUX->PWR_CONFIG_SR_1)
#define SRSS_PWR_READ_SR                        (PMU_AUX->PWR_READ_SR)
#define SRSS_PWR_READ_CLDO                      (PMU_AUX->PWR_READ_CLDO)
#define SRSS_PWR_READ_PALDO                     (PMU_AUX->PWR_READ_PALDO)
#define SRSS_PWR_READ_BTLDO                     (PMU_AUX->PWR_READ_BTLDO)
#define SRSS_PWR_READ_TARGET                    (PMU_AUX->PWR_READ_TARGET)
#define SRSS_PWR_TRIM_SR_0                      (PMU_AUX->PWR_TRIM_SR_0)
#define SRSS_PWR_TRIM_SR_1                      (PMU_AUX->PWR_TRIM_SR_1)
#define SRSS_PWR_TRIM_SR_2                      (PMU_AUX->PWR_TRIM_SR_2)


/*******************************************************************************
*                PDCM
*******************************************************************************/

#define CY_PDCM_PD_SENSE(pd_id)                 (PWRCTL_MAIN_LV_REG->PDCM[pd_id].PD_SENSE)
#define CY_PDCM_PD_SPT(pd_id)                   (PWRCTL_MAIN_LV_REG->PDCM[pd_id].PD_SPT)

/*******************************************************************************
*                RESOURCE MAP
*******************************************************************************/

#define CY_PD_RESOURCE_MAP_SENSE(pd_id)                  (PWRCTL_MAIN_LV_REG->RESOURCE_MAP[pd_id].RESOURCE_SENSE)
#define CY_PD_RESOURCE_MAP_CONFIG_ON(pd_id)              (PWRCTL_MAIN_LV_REG->RESOURCE_MAP[pd_id].RESOURCE_CONFIG_ON)

/*******************************************************************************
*                MXSRAMC
*******************************************************************************/
#define CY_MXSRAMC_BASE(sramNum)                        ((uint32_t)((uint32_t)RAMC0_BASE | (((uint32_t)(sramNum)) * 0x10000U )))
#define MXSRAMC_STATUS(sramNum)                         (((RAMC_Type *) CY_MXSRAMC_BASE(sramNum))->STATUS)
#define MXSRAMC_PWR_MACRO_CTL(sramNum)                  (((RAMC_Type *) CY_MXSRAMC_BASE(sramNum))->PWR_MACRO_CTL)
#define MXSRAMC_PWR_MACRO_CTL_LOCK(sramNum)             (((RAMC_Type *) CY_MXSRAMC_BASE(sramNum))->PWR_MACRO_CTL_LOCK)


#define MXSRAMC_PWR_MACRO_CTL_LOCK_CLR0                 0X00000001U
#define MXSRAMC_PWR_MACRO_CTL_LOCK_CLR1                 0X00000002U
#define MXSRAMC_PWR_MACRO_CTL_LOCK_SET01                0X00000003U
#define CY_CPUSS_RAMC_MACRO_NR(sramNum)                 ((((uint32_t)(sramNum)) == 0U)? CPUSS_RAMC0_MACRO_NR : CPUSS_RAMC1_MACRO_NR)

#define MPC_Type                                 RAMC_MPC_Type
#define MPC_PC_NR                                RAMC_MPC_PC_NR

/*******************************************************************************
*                PPC
*******************************************************************************/

#define PPC_IS_VALID(ipInst, regionID) ((((ipInst) == PPC0) && ((uint32_t)(regionID) <= (uint32_t)PROT_END))? true : false)

#define PPC_REGION_GET_ACTUAL(ipInst, regionID)         (((ipInst) == PPC0) ? (uint32_t)(regionID) : (0U))

/*******************************************************************************
*                PPU
*******************************************************************************/
#define CY_PPU_SRSS_BASE                            ((uint32_t)PWRCTL_MAIN_LV_REG_PPU)
#define CY_PPU_SYSCPUSS_BASE                        ((uint32_t)PWRCTL_MAIN_LV_REG_PIK_MAIN0_PPU_PIK_PPU)
#define CY_PPU_RRAM_BASE                            ((uint32_t)PWRCTL_MAIN_LV_REG_PIK_MAIN1_PPU_PIK_PPU)
#define CY_PPU_SYSCPU_BASE                          ((uint32_t)CPUSS_PPU_BASE)

#define CY_PPU_MAIN_BASE                            CY_PPU_SRSS_BASE

/* PPU configurations for DEEPSLEEP */
#define CY_SYSTEM_MAIN_PPU_DEEPSLEEP_MODE           PPU_V1_MODE_FULL_RET
#define CY_SYSTEM_SYSCPUSS_PPU_DEEPSLEEP_MODE       PPU_V1_MODE_FULL_RET
#define CY_SYSTEM_RRAM_PPU_DEEPSLEEP_MODE           PPU_V1_MODE_FULL_RET
#define CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_MODE         PPU_V1_MODE_FULL_RET


/* PPU configurations for DEEPSLEEP-RAM */
#define CY_SYSTEM_MAIN_PPU_DEEPSLEEP_RAM_MODE        PPU_V1_MODE_MEM_RET
#define CY_SYSTEM_SYSCPUSS_PPU_DEEPSLEEP_RAM_MODE    PPU_V1_MODE_MEM_RET
#define CY_SYSTEM_RRAM_PPU_DEEPSLEEP_RAM_MODE        PPU_V1_MODE_OFF
#define CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_RAM_MODE      PPU_V1_MODE_OFF


/* PPU configurations for DEEPSLEEP-OFF */
#define CY_SYSTEM_MAIN_PPU_DEEPSLEEP_OFF_MODE        PPU_V1_MODE_OFF
#define CY_SYSTEM_SYSCPUSS_PPU_DEEPSLEEP_OFF_MODE    PPU_V1_MODE_OFF
#define CY_SYSTEM_RRAM_PPU_DEEPSLEEP_OFF_MODE        PPU_V1_MODE_OFF
#define CY_SYSTEM_SYSCPU_PPU_DEEPSLEEP_OFF_MODE      PPU_V1_MODE_OFF

#define CY_SYSTEM_DEEPSLEEP_PPU_MODES                ((uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_MODE)
#define CY_SYSTEM_DEEPSLEEP_RAM_PPU_MODES            ((uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_RAM_MODE)
#define CY_SYSTEM_DEEPSLEEP_OFF_PPU_MODES            ((uint32_t)CY_SYSTEM_MAIN_PPU_DEEPSLEEP_OFF_MODE)

/*******************************************************************************
*                MCWDT
*******************************************************************************/

#define MCWDT_CNTLOW(base)      (((MCWDT_STRUCT_Type *)(base))->MCWDT_CNTLOW)
#define MCWDT_CNTHIGH(base)     (((MCWDT_STRUCT_Type *)(base))->MCWDT_CNTHIGH)
#define MCWDT_MATCH(base)       (((MCWDT_STRUCT_Type *)(base))->MCWDT_MATCH)
#define MCWDT_CONFIG(base)      (((MCWDT_STRUCT_Type *)(base))->MCWDT_CONFIG)
#define MCWDT_CTL(base)         (((MCWDT_STRUCT_Type *)(base))->MCWDT_CTL)
#define MCWDT_INTR(base)        (((MCWDT_STRUCT_Type *)(base))->MCWDT_INTR)
#define MCWDT_INTR_SET(base)    (((MCWDT_STRUCT_Type *)(base))->MCWDT_INTR_SET)
#define MCWDT_INTR_MASK(base)   (((MCWDT_STRUCT_Type *)(base))->MCWDT_INTR_MASK)
#define MCWDT_INTR_MASKED(base) (((MCWDT_STRUCT_Type *)(base))->MCWDT_INTR_MASKED)
#define MCWDT_LOCK(base)        (((MCWDT_STRUCT_Type *)(base))->MCWDT_LOCK)
#define MCWDT_LOWER_LIMIT(base) (((MCWDT_STRUCT_Type *)(base))->MCWDT_LOWER_LIMIT)

/*******************************************************************************
*                CPUSS
*******************************************************************************/
#define CPUSS_SYSTICK_NS_CTL                (((CPUSS_Type*) CPUSS_BASE)->SYSTICK_NS_CTL)
#define CPUSS_SYSTICK_S_CTL                 (((CPUSS_Type*) CPUSS_BASE)->SYSTICK_S_CTL)
#define CPUSS_TRIM_ROM_CTL                  (((CPUSS_Type*) CPUSS_BASE)->TRIM_ROM_CTL)
#define CPUSS_PRODUCT_ID                    (((CPUSS_Type*) CPUSS_BASE)->PRODUCT_ID)

/* ARM core registers */
#define SYSTICK_CTRL                        (((SysTick_Type *)SysTick)->CTRL)
#define SYSTICK_LOAD                        (((SysTick_Type *)SysTick)->LOAD)
#define SYSTICK_VAL                         (((SysTick_Type *)SysTick)->VAL)
#define SYSTICK_NS_CTRL                     (((SysTick_Type *)SysTick_NS)->CTRL)
#define SYSTICK_NS_LOAD                     (((SysTick_Type *)SysTick_NS)->LOAD)
#define SYSTICK_NS_VAL                      (((SysTick_Type *)SysTick_NS)->VAL)
#define SCB_SCR                             (((SCB_Type *)SCB)->SCR)
#define SCB_CPACR                           (((SCB_Type *)SCB)->CPACR)

// #if defined (CORE_NAME_CM33_0)  || defined (CORE_NAME_CM55_0)
#define SCS_CPPWR                           (((SCnSCB_Type *)SCnSCB)->CPPWR)
#define SCS_CPPWR_SU10_Msk                  (0x100000U)
#define SCS_ENABLE_CPPWR_SU10_SU11          (0xFUL << 20u)

#define SCB_NS_CPACR_CP10_CP11_ENABLE      (0xFUL << 20u)
// #endif


#define __CM55_CMSIS_VERSION_5_9 0x00050009U

#if defined (CORE_NAME_CM55_0)
#if (__CM55_CMSIS_VERSION >= __CM55_CMSIS_VERSION_5_9)
#define MEM_CTL_MSCR                        (((MemSysCtl_Type *)MEMSYSCTL)->MSCR)
#define EWIC_EWCI_ASCR                      (((EWIC_Type *)EWIC)->EWIC_ASCR)
#else
/* Remove below when CMSIS versiongrater than 5.9 */
#define MEMSYSCTL_MSCR_ICACTIVE_Pos        13U                                         /*!< MEMSYSCTL MSCR: ICACTIVE Position */
#define MEMSYSCTL_MSCR_ICACTIVE_Msk        (0x1UL << MEMSYSCTL_MSCR_ICACTIVE_Pos)      /*!< MEMSYSCTL MSCR: ICACTIVE Mask */

#define MEMSYSCTL_MSCR_DCACTIVE_Pos        12U                                         /*!< MEMSYSCTL MSCR: DCACTIVE Position */
#define MEMSYSCTL_MSCR_DCACTIVE_Msk        (0x1UL << MEMSYSCTL_MSCR_DCACTIVE_Pos)      /*!< MEMSYSCTL MSCR: DCACTIVE Mask */

/* EWIC Automatic Sequence Control (EWIC_ASCR) Register Definitions */
#define EWIC_EWIC_ASCR_ASPU_Pos             1U                                         /*!< EWIC EWIC_ASCR: ASPU Position */
#define EWIC_EWIC_ASCR_ASPU_Msk            (0x1UL << EWIC_EWIC_ASCR_ASPU_Pos)          /*!< EWIC EWIC_ASCR: ASPU Mask */

#define MEM_CTL_MSCR                        (*(volatile uint32_t *)(0xE001E000U))
#define EWIC_EWCI_ASCR                      (*(volatile uint32_t *)(0xE0047004U))
#endif
#endif

/*******************************************************************************
*                IPC
*******************************************************************************/

#define REG_IPC_STRUCT_ACQUIRE(base)           (((IPC_STRUCT_Type*)(base))->ACQUIRE)
#define REG_IPC_STRUCT_RELEASE(base)           (((IPC_STRUCT_Type*)(base))->RELEASE)
#define REG_IPC_STRUCT_NOTIFY(base)            (((IPC_STRUCT_Type*)(base))->NOTIFY)
#define REG_IPC_STRUCT_DATA(base)              (((IPC_STRUCT_Type*)(base))->DATA0)
#define REG_IPC_STRUCT_DATA1(base)             (((IPC_STRUCT_Type*)(base))->DATA1)
#define REG_IPC_STRUCT_LOCK_STATUS(base)       (*(volatile uint32_t*)((uint32_t)(base) + offsetof(IPC_STRUCT_Type, LOCK_STATUS)))

#define REG_IPC_INTR_STRUCT_INTR(base)         (((IPC_INTR_STRUCT_Type*)(base))->INTR)
#define REG_IPC_INTR_STRUCT_INTR_SET(base)     (((IPC_INTR_STRUCT_Type*)(base))->INTR_SET)
#define REG_IPC_INTR_STRUCT_INTR_MASK(base)    (((IPC_INTR_STRUCT_Type*)(base))->INTR_MASK)
#define REG_IPC_INTR_STRUCT_INTR_MASKED(base)  (((IPC_INTR_STRUCT_Type*)(base))->INTR_MASKED)

#define CY_IPC_STRUCT_PTR_FOR_IP(ipcIndex, base)            ((IPC_STRUCT_Type*)((uint32_t)(base) + (sizeof(IPC_STRUCT_Type) * (ipcIndex))))
#define CY_IPC_INTR_STRUCT_PTR_FOR_IP(ipcIntrIndex, base)   (&(((IPC_Type *)base)->INTR_STRUCT[ipcIntrIndex]))

#define CY_IPC_INSTANCES                       CY_IP_MXIPC_INSTANCES
#define CY_IPC_CHANNELS                        (CPUSS_IPC_NR)
#define CY_IPC_CHANNELS_PER_INSTANCE           CPUSS_IPC_NR
#define CY_IPC_INTERRUPTS                      (CPUSS_IPC_IRQ_NR)
#define CY_IPC_INTERRUPTS_PER_INSTANCE         CPUSS_IPC_IRQ_NR
#define CY_IPC_IP0_CH                          CPUSS_IPC_NR
#define CY_IPC_IP0_INT                         CPUSS_IPC_IRQ_NR
#define cpuss_interrupts_ipc_0_IRQn            m33syscpuss_interrupts_ipc_dpslp_0_IRQn

extern const uint32_t IPC_CHANNELS_NR[CY_IPC_INSTANCES];
extern const uint32_t IPC_IRQ_NR[CY_IPC_INSTANCES];
extern const uint32_t IPC_BASE_PTR[CY_IPC_INSTANCES];

#define CY_IPC_PIPE_IS_CHANNEL_INTR_COMBINATION_VALID(ipcChannel, ipcIntrIndex)  (((ipcChannel < CY_IPC_CHANNELS_PER_INSTANCE) && (ipcIntrIndex < CY_IPC_INTERRUPTS_PER_INSTANCE)) || \
                                                                                  ((ipcChannel >= CY_IPC_CHANNELS_PER_INSTANCE) && (ipcIntrIndex >= CY_IPC_INTERRUPTS_PER_INSTANCE)))
#define CY_IPC_STRUCT_PTR(ipcIndex)                                              CY_IPC_STRUCT_PTR_FOR_IP(((ipcIndex)%CY_IPC_CHANNELS_PER_INSTANCE), IPC_BASE_PTR[(ipcIndex-((ipcIndex)%CY_IPC_CHANNELS_PER_INSTANCE))/CY_IPC_CHANNELS_PER_INSTANCE])
#define CY_IPC_INTR_STRUCT_PTR(ipcIntrIndex)                                     CY_IPC_INTR_STRUCT_PTR_FOR_IP(((ipcIntrIndex)%CY_IPC_INTERRUPTS_PER_INSTANCE), IPC_BASE_PTR[(ipcIntrIndex-((ipcIntrIndex)%CY_IPC_INTERRUPTS_PER_INSTANCE))/CY_IPC_INTERRUPTS_PER_INSTANCE])
/* ipcChannel comprises of total number of channels present in all IPC IP instances */
#define CY_IPC_PIPE_COMPUTE_INTR_MASK(ipcChannel, ipcIntrmask)                   (((ipcChannel)<CY_IPC_CHANNELS_PER_INSTANCE)?(ipcIntrmask):((ipcIntrmask)>>CY_IPC_CHANNELS_PER_INSTANCE))
/* ipcChannel comprises of total number of channels present in all IPC IP instances */
#define CY_IPC_PIPE_CHANNEL_NUMBER_WITHIN_INSTANCE(ipcChannel)                  (((ipcChannel)%CY_IPC_CHANNELS_PER_INSTANCE))
#define CY_IPC_PIPE_INTR_NUMBER_WITHIN_INSTANCE(ipcIntr)                        (((ipcIntr)%CY_IPC_INTERRUPTS_PER_INSTANCE))

#define CY_IPC_CH_MASK(chIndex)         (0x1u << (chIndex % CY_IPC_CHANNELS_PER_INSTANCE))
#define CY_IPC_INTR_MASK(intrIndex)     (0x1u << (intrIndex % CY_IPC_INTERRUPTS_PER_INSTANCE))
#define CY_IPC_INTR_MUX(intrIndex)      (cpuss_interrupts_ipc_0_IRQn + (intrIndex % CY_IPC_INTERRUPTS_PER_INSTANCE))


#define IPC_SEMA_CH_NUM                 (4UL)
#define IPC0_SEMA_CH_NUM                (IPC_SEMA_CH_NUM)
#define IPC_SEMA_CH_MASK                (CY_IPC_CH_MASK(IPC_SEMA_CH_NUM))
#define IPC0_SEMA_CH_MASK               (IPC_SEMA_CH_MASK)

/* Syspm IP Semaphore Macros */
#define CY_SYSPM_SEMA_NUM_MULTI_CORE         10UL
#define CY_SYSPM_SEMA_POST_TRIM_STATUS       11UL

/** IPC Semaphores allocation */
#define CY_IPC_SEMA_COUNT               (IPC_SEMA_CH_NUM * 32)  /* <<< This will allow 128 (4*32) semaphores */

/** Following IPC resources are for user:
* IPC0 CH  - 3 to 7
* IPC0 INT - 2 to 5
*/
/* user IPC channel */
#define CY_IPC_CHAN_USER                (4u)   /** User ipc channel index of IPC0 instance */
/* user IPC interrupt */
#define CY_IPC_INTR_USER                (2u)   /** First ipc interrupt index of IPC0 instance */

#define CY_SYSPM_BOOTROM_ENTRYPOINT_ADDR        ((uint32_t)(&SUPCTL_MAIN_LV->BOOT_ENTRY)) /* Boot ROM will check this address for locating the entry point after Warm Boot */
#define CY_SYSPM_BOOTROM_DSRAM_DBG_ENABLE_MASK  0x00000001U

/*******************************************************************************
*                MS_CTL
*******************************************************************************/

#define MS_CTL_PC_CTL_VX(index)             (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->MS[(index)].CTL)
#define MS_CTL_PC_VAL_VX(index)             (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->MS_PC[(index)].PC)
#define MS_CTL_PC_READ_MIRROR_VX_S(index)   (((MS_CTL_2_1_Type*) GET_ALIAS_ADDRESS(MS_CTL_2_1_BASE))->MS_PC[(index)].PC_READ_MIR)
/* Using the NS Alias address by default. RRAM boot configures the PC_READ_MIR register access to
  be non secure in normal provisioned/secure LCS */
#define MS_CTL_PC_READ_MIRROR_VX(index)     (((MS_CTL_2_1_Type*) GET_NSALIAS_ADDRESS(MS_CTL_2_1_BASE))->MS_PC[(index)].PC_READ_MIR)
#define MS_CTL_CODE_MS0_MSC_ACG_CTL_VX      (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->CODE_MS0_MSC_ACG_CTL)
#define MS_CTL_SYS_MS0_MSC_ACG_CTL_VX       (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->SYS_MS0_MSC_ACG_CTL)
#define MS_CTL_SYS_MS1_MSC_ACG_CTL_VX       (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->SYS_MS1_MSC_ACG_CTL)
#define MS_CTL_EXP_MS_MSC_ACG_CTL_VX        (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->EXP_MS_MSC_ACG_CTL)
#define MS_CTL_DMAC0_MSC_ACG_CTL_VX         (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->DMAC0_MSC_ACG_CTL)
#define MS_CTL_DMAC1_MSC_ACG_CTL_VX         (((MS_CTL_2_1_Type*) MS_CTL_2_1_BASE)->DMAC1_MSC_ACG_CTL)

/* MS_CTL.CODE_MS0_MSC_ACG_CTL */
#define MS_CTL_CODE_MS0_MSC_ACG_CTL_CFG_GATE_RESP_VX_Pos   MS_CTL_2_1_CODE_MS0_MSC_ACG_CTL_CFG_GATE_RESP_Pos
#define MS_CTL_CODE_MS0_MSC_ACG_CTL_CFG_GATE_RESP_VX_Msk   MS_CTL_2_1_CODE_MS0_MSC_ACG_CTL_CFG_GATE_RESP_Msk
#define MS_CTL_CODE_MS0_MSC_ACG_CTL_SEC_RESP_VX_Pos        MS_CTL_2_1_CODE_MS0_MSC_ACG_CTL_SEC_RESP_Pos
#define MS_CTL_CODE_MS0_MSC_ACG_CTL_SEC_RESP_VX_Msk        MS_CTL_2_1_CODE_MS0_MSC_ACG_CTL_SEC_RESP_Msk
/* MS_CTL.SYS_MS0_MSC_ACG_CTL */
#define MS_CTL_SYS_MS0_MSC_ACG_CTL_CFG_GATE_RESP_VX_Pos    MS_CTL_2_1_SYS_MS0_MSC_ACG_CTL_CFG_GATE_RESP_Pos
#define MS_CTL_SYS_MS0_MSC_ACG_CTL_CFG_GATE_RESP_VX_Msk    MS_CTL_2_1_SYS_MS0_MSC_ACG_CTL_CFG_GATE_RESP_Msk
#define MS_CTL_SYS_MS0_MSC_ACG_CTL_SEC_RESP_VX_Pos         MS_CTL_2_1_SYS_MS0_MSC_ACG_CTL_SEC_RESP_Pos
#define MS_CTL_SYS_MS0_MSC_ACG_CTL_SEC_RESP_VX_Msk         MS_CTL_2_1_SYS_MS0_MSC_ACG_CTL_SEC_RESP_Msk
/* MS_CTL.SYS_MS1_MSC_ACG_CTL */
#define MS_CTL_SYS_MS1_MSC_ACG_CTL_CFG_GATE_RESP_VX_Pos    MS_CTL_2_1_SYS_MS1_MSC_ACG_CTL_CFG_GATE_RESP_Pos
#define MS_CTL_SYS_MS1_MSC_ACG_CTL_CFG_GATE_RESP_VX_Msk    MS_CTL_2_1_SYS_MS1_MSC_ACG_CTL_CFG_GATE_RESP_Msk
#define MS_CTL_SYS_MS1_MSC_ACG_CTL_SEC_RESP_VX_Pos         MS_CTL_2_1_SYS_MS1_MSC_ACG_CTL_SEC_RESP_Pos
#define MS_CTL_SYS_MS1_MSC_ACG_CTL_SEC_RESP_VX_Msk         MS_CTL_2_1_SYS_MS1_MSC_ACG_CTL_SEC_RESP_Msk
/* MS_CTL.EXP_MS_MSC_ACG_CTL */
#define MS_CTL_EXP_MS_MSC_ACG_CTL_CFG_GATE_RESP_VX_Pos     MS_CTL_2_1_EXP_MS_MSC_ACG_CTL_CFG_GATE_RESP_Pos
#define MS_CTL_EXP_MS_MSC_ACG_CTL_CFG_GATE_RESP_VX_Msk     MS_CTL_2_1_EXP_MS_MSC_ACG_CTL_CFG_GATE_RESP_Msk
#define MS_CTL_EXP_MS_MSC_ACG_CTL_SEC_RESP_VX_Pos          MS_CTL_2_1_EXP_MS_MSC_ACG_CTL_SEC_RESP_Pos
#define MS_CTL_EXP_MS_MSC_ACG_CTL_SEC_RESP_VX_Msk          MS_CTL_2_1_EXP_MS_MSC_ACG_CTL_SEC_RESP_Msk
/* MS_CTL.DMAC0_MSC_ACG_CTL */
#define MS_CTL_DMAC0_MSC_ACG_CTL_CFG_GATE_RESP_VX_Pos      MS_CTL_2_1_DMAC0_MSC_ACG_CTL_CFG_GATE_RESP_Pos
#define MS_CTL_DMAC0_MSC_ACG_CTL_CFG_GATE_RESP_VX_Msk      MS_CTL_2_1_DMAC0_MSC_ACG_CTL_CFG_GATE_RESP_Msk
#define MS_CTL_DMAC0_MSC_ACG_CTL_SEC_RESP_VX_Pos           MS_CTL_2_1_DMAC0_MSC_ACG_CTL_SEC_RESP_Pos
#define MS_CTL_DMAC0_MSC_ACG_CTL_SEC_RESP_VX_Msk           MS_CTL_2_1_DMAC0_MSC_ACG_CTL_SEC_RESP_Msk
/* MS_CTL.DMAC1_MSC_ACG_CTL */
#define MS_CTL_DMAC1_MSC_ACG_CTL_CFG_GATE_RESP_VX_Pos      MS_CTL_2_1_DMAC1_MSC_ACG_CTL_CFG_GATE_RESP_Pos
#define MS_CTL_DMAC1_MSC_ACG_CTL_CFG_GATE_RESP_VX_Msk      MS_CTL_2_1_DMAC1_MSC_ACG_CTL_CFG_GATE_RESP_Msk
#define MS_CTL_DMAC1_MSC_ACG_CTL_SEC_RESP_VX_Pos           MS_CTL_2_1_DMAC1_MSC_ACG_CTL_SEC_RESP_Pos
#define MS_CTL_DMAC1_MSC_ACG_CTL_SEC_RESP_VX_Msk           MS_CTL_2_1_DMAC1_MSC_ACG_CTL_SEC_RESP_Msk

/*******************************************************************************
*                FAULT
*******************************************************************************/
#define FAULT_CTL(base)                         (((FAULT_STRUCT_Type *)(base))->CTL)
#define FAULT_STATUS(base)                      (((FAULT_STRUCT_Type *)(base))->STATUS)
#define FAULT_DATA(base)                        (((FAULT_STRUCT_Type *)(base))->DATA)
#define FAULT_PENDING0(base)                    (((FAULT_STRUCT_Type *)(base))->PENDING0)
#define FAULT_PENDING1(base)                    (((FAULT_STRUCT_Type *)(base))->PENDING1)
#define FAULT_PENDING2(base)                    (((FAULT_STRUCT_Type *)(base))->PENDING2)
#define FAULT_MASK0(base)                       (((FAULT_STRUCT_Type *)(base))->MASK0)
#define FAULT_MASK1(base)                       (((FAULT_STRUCT_Type *)(base))->MASK1)
#define FAULT_MASK2(base)                       (((FAULT_STRUCT_Type *)(base))->MASK2)
#define FAULT_INTR(base)                        (((FAULT_STRUCT_Type *)(base))->INTR)
#define FAULT_INTR_SET(base)                    (((FAULT_STRUCT_Type *)(base))->INTR_SET)
#define FAULT_INTR_MASK(base)                   (((FAULT_STRUCT_Type *)(base))->INTR_MASK)
#define FAULT_INTR_MASKED(base)                 (((FAULT_STRUCT_Type *)(base))->INTR_MASKED)

/*******************************************************************************
*                PERI
*******************************************************************************/
/*******************************************************************************
*                PERI PCLK
*******************************************************************************/

#define PERI_INSTANCE_COUNT                    (2U)

#ifndef PERI_PCLK0_BASE
#define PERI_PCLK0_BASE     PERI_PCLK_BASE
#endif

#ifndef PERI_PCLK1_BASE
#define PERI_PCLK1_BASE     0U
#endif

#define PERI_PCLK_PERI_NUM_Msk                 (0x000000FFU)
#define PERI_PCLK_GR_NUM_Msk                   (0x0000FF00U)
#define PERI_PCLK_GR_NUM_Pos                   (8U)
#define PERI_PCLK_PERIPHERAL_GROUP_NUM         (1UL << PERI_PCLK_GR_NUM_Pos)
#define PERI_PCLK_INST_NUM_Msk                 (0x00FF0000U)
#define PERI_PCLK_INST_NUM_Pos                 (16U)

#ifndef PERI0_PCLK_GROUP_NR
#define PERI0_PCLK_GROUP_NR     PERI_PCLK_GROUP_NR
#endif

#ifndef PERI1_PCLK_GROUP_NR
#define PERI1_PCLK_GROUP_NR     (0U)
#endif

#define PERI_PCLK_GR_NUM(instNum)              (((instNum) == 0U)? PERI0_PCLK_GROUP_NR : PERI1_PCLK_GROUP_NR)

#define PERI_PCLK1_OFFSET                      (PERI_PCLK1_BASE - PERI_PCLK0_BASE)
#define PERI_PCLK_REG_BASE(instNum)            ((PERI_PCLK_Type*)(PERI_PCLK0_BASE + ((instNum) * PERI_PCLK1_OFFSET)))

#define PERI_DIV_8_CTL(instNum, grNum, divNum)                   ((PERI_PCLK_GR_Type*) &PERI_PCLK_REG_BASE(instNum)->GR[grNum])->DIV_8_CTL[divNum]
#define PERI_DIV_16_CTL(instNum, grNum, divNum)                  ((PERI_PCLK_GR_Type*) &PERI_PCLK_REG_BASE(instNum)->GR[grNum])->DIV_16_CTL[divNum]
#define PERI_DIV_16_5_CTL(instNum, grNum, divNum)                ((PERI_PCLK_GR_Type*) &PERI_PCLK_REG_BASE(instNum)->GR[grNum])->DIV_16_5_CTL[divNum]
#define PERI_DIV_24_5_CTL(instNum, grNum, divNum)                ((PERI_PCLK_GR_Type*) &PERI_PCLK_REG_BASE(instNum)->GR[grNum])->DIV_24_5_CTL[divNum]
#define PERI_CLOCK_CTL(instNum, grNum, periNum)                  ((PERI_PCLK_GR_Type*) &PERI_PCLK_REG_BASE(instNum)->GR[grNum])->CLOCK_CTL[periNum]
#define PERI_DIV_CMD(instNum, grNum)                             ((PERI_PCLK_GR_Type*) &PERI_PCLK_REG_BASE(instNum)->GR[grNum])->DIV_CMD

#define PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_8_VECT PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_8_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_8_VECT PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_8_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_8_VECT PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_8_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_8_VECT PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_8_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_8_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_8_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_8_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_8_VECT 0U


#define PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_VECT PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_VECT PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_VECT PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_VECT PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_16_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_16_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_16_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_16_VECT 0U


#define PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_16_5_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_16_5_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_16_5_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_16_5_VECT 0U

#define PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_24_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_24_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_24_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_24_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_24_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_24_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_24_5_VECT PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_24_5_VECT
#define PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_24_5_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_24_5_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_24_5_VECT 0U
#define PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_24_5_VECT 0U

/**
 *****************************************************************************
 ** macro to remap address for masters (internal use)
 *****************************************************************************/
#if defined(CORE_NAME_CM33_0)
#define CY_REMAP_ADDRESS_CBUS_TO_SAHB(addr)    ((void *)cy_AhbRemapAddr(addr))
#define CY_REMAP_CRYPTO_ADDRESS_CBUS_TO_SAHB(addr)    ((void *)cy_crypto_AhbRemapAddr(addr))
#define CY_REMAP_ADDRESS_SAHB_TO_CBUS(addr)    ((void *)cy_CbusRemapAddr(addr))
#define CY_REMAP_CRYPTO_ADDRESS_SAHB_TO_CBUS(addr)    ((void *)cy_crypto_CbusRemapAddr(addr))
#endif

__STATIC_INLINE uint32_t PERI_PCLK_GR_DIV_8_NR(uint32_t instNum, uint32_t grNum)
{
    uint32_t divider_num = 0U;
    switch (instNum)
    {
        case 0:
        {
            switch(grNum)
            {
                case 0: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_8_VECT; break;
                case 1: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_8_VECT; break;
                case 2: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_8_VECT; break;
                case 3: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_8_VECT; break;
                case 4: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_8_VECT; break;
                case 5: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_8_VECT; break;
                case 6: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_8_VECT; break;
                case 7: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_8_VECT; break;
                default: /* Unsupported grp number */ break;
            }
        }break;

        default: /* Unsupported instance number */ break;
    }
    return     divider_num;
}

__STATIC_INLINE uint32_t PERI_PCLK_GR_DIV_16_NR(uint32_t instNum, uint32_t grNum)
{
    uint32_t divider_num = 0U;
    switch (instNum)
    {
        case 0:
        {
            switch(grNum)
            {
                case 0: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_VECT; break;
                case 1: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_VECT; break;
                case 2: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_VECT; break;
                case 3: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_VECT; break;
                case 4: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_16_VECT; break;
                case 5: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_16_VECT; break;
                case 6: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_16_VECT; break;
                case 7: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_16_VECT; break;
                default: /* Unsupported grp number */ break;
            }
        }break;

        default: /* Unsupported instance number */ break;
    }
    return divider_num;
}

__STATIC_INLINE uint32_t PERI_PCLK_GR_DIV_16_5_NR(uint32_t instNum, uint32_t grNum)
{
    uint32_t divider_num = 0U;
    switch (instNum)
    {
        case 0:
        {
            switch(grNum)
            {
                case 0: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_5_VECT; break;
                case 1: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_5_VECT; break;
                case 2: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_5_VECT; break;
                case 3: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_5_VECT; break;
                case 4: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_16_5_VECT; break;
                case 5: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_16_5_VECT; break;
                case 6: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_16_5_VECT; break;
                case 7: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_16_5_VECT; break;
                default: /* Unsupported grp number */ break;
            }
        }break;

        default: /* Unsupported instance number */ break;
    }
    return     divider_num;
}

__STATIC_INLINE uint32_t PERI_PCLK_GR_DIV_24_5_NR(uint32_t instNum, uint32_t grNum)
{
    uint32_t divider_num = 0U;
    switch (instNum)
    {
        case 0:
        {
            switch(grNum)
            {
                case 0: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_24_5_VECT; break;
                case 1: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_24_5_VECT; break;
                case 2: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_24_5_VECT; break;
                case 3: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_24_5_VECT; break;
                case 4: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR4_GR_DIV_24_5_VECT; break;
                case 5: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR5_GR_DIV_24_5_VECT; break;
                case 6: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR6_GR_DIV_24_5_VECT; break;
                case 7: divider_num = PERI0_PERI_PCLK_PCLK_GROUP_NR7_GR_DIV_24_5_VECT; break;
                default: /* Unsupported grp number */ break;
            }
        }break;

        default: /* Unsupported      instance number */ break;
    }
    return     divider_num;
}

/**
 * \addtogroup group_startup_config_system_functions
 * \{
 */

/* Normalize the legacy single-port XIP macros (CY_XIP_*) to the CY_XIP_PORTn_*
 * naming used by multi-port devices such as ATOMIC2P, so the address-remap
 * helpers below use a single, consistent nomenclature. Port 1, when present, is
 * handled via the CY_XIP_PORT1_* macros guarded by
 * '#if defined(CY_XIP_PORT1_BASE)'. */
#if !defined(CY_XIP_PORT0_BASE) && defined(CY_XIP_BASE)
    #define CY_XIP_PORT0_BASE       CY_XIP_BASE
    #define CY_XIP_PORT0_CBUS_BASE  CY_XIP_CBUS_BASE
    #define CY_XIP_PORT0_SIZE       CY_XIP_SIZE
#endif

/**
 *****************************************************************************
 ** \brief  CBUS address remap
 **  remap address for masters on CBUS
 **
 ** \param [in]  addr  AHB addr pointer to be remapped
 **
 ** \retval remap address
 **
 *****************************************************************************/
static inline uint32_t cy_CbusRemapAddr(const void *addr)
{
    uint32_t remapAddr, offset;

    /* SRAM Address */
    if (((uint32_t)addr >= CY_SRAM_BASE) &&
        ((uint32_t)addr < (CY_SRAM_BASE + CY_SRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_SRAM_BASE;
        remapAddr = CY_SRAM_CBUS_BASE + offset;
    }
#if defined(CY_XIP_PORT0_BASE)
    /* XIP Port 0 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT0_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT0_BASE + CY_XIP_PORT0_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT0_BASE;
        remapAddr =  CY_XIP_PORT0_CBUS_BASE + offset;
    }
#endif
#if defined(CY_XIP_PORT1_BASE)
    /* XIP Port 1 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT1_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT1_BASE + CY_XIP_PORT1_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT1_BASE;
        remapAddr =  CY_XIP_PORT1_CBUS_BASE + offset;
    }
#endif
    /* RRAM Address */
    else if (((uint32_t)addr >= CY_RRAM_BASE) &&
        ((uint32_t)addr < (CY_RRAM_BASE + CY_RRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_RRAM_BASE;
        remapAddr = CY_RRAM_CBUS_BASE + offset;
    }/* no remapping, addr not in range */
    else
    {
        remapAddr = (uint32_t)addr;
    }
    return remapAddr;
}

/**
 *****************************************************************************
 ** \brief  CBUS crypto address remap
 **  remap address for masters on CBUS
 **
 ** \param [in]  addr  pointer to be remap
 **
 ** \retval remap address
 **
 *****************************************************************************/
static inline uint32_t cy_crypto_CbusRemapAddr(const void *addr)
{
    uint32_t remapAddr, offset;

    /* SRAM Address */
    if (((uint32_t)addr >= CY_SRAM_BASE) &&
        ((uint32_t)addr < (CY_SRAM_BASE + CY_SRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_SRAM_BASE;
        remapAddr = CY_SRAM_CBUS_BASE + offset;
    }
#if defined(CY_XIP_PORT0_BASE)
    /* XIP Port 0 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT0_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT0_BASE + CY_XIP_PORT0_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT0_BASE;
        remapAddr =  CY_XIP_PORT0_CBUS_BASE + offset;
    }
#endif
#if defined(CY_XIP_PORT1_BASE)
    /* XIP Port 1 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT1_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT1_BASE + CY_XIP_PORT1_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT1_BASE;
        remapAddr =  CY_XIP_PORT1_CBUS_BASE + offset;
    }
#endif
    /* RRAM Address. RRAM is an exception by design
       and the access needs to be SAHB mapped   */
    else if (((uint32_t)addr >= CY_RRAM_CBUS_BASE) &&
        ((uint32_t)addr < (CY_RRAM_CBUS_BASE + CY_RRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_RRAM_CBUS_BASE;
        remapAddr = CY_RRAM_BASE + offset;
    }/* no remapping, addr not in range */
    else
    {
        remapAddr = (uint32_t)addr;
    }
    return remapAddr;
}

/**
 *****************************************************************************
 ** \brief  AHB address remap
 **  remap address for masters on AHB
 **
 ** \param [in]  addr  CBUS addr pointer to be remapped
 **
 ** \retval remap address
 **
 *****************************************************************************/
static inline uint32_t cy_AhbRemapAddr(const void *addr)
{
    uint32_t remapAddr, offset;

    /* SRAM Address */
    if (((uint32_t)addr >= CY_SRAM_CBUS_BASE) &&
        ((uint32_t)addr < (CY_SRAM_CBUS_BASE + CY_SRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_SRAM_CBUS_BASE;
        remapAddr = CY_SRAM_BASE + offset;
    }
#if defined(CY_XIP_PORT0_BASE)
    /* XIP Port 0 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT0_CBUS_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT0_CBUS_BASE + CY_XIP_PORT0_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT0_CBUS_BASE;
        remapAddr =  CY_XIP_PORT0_BASE + offset;
    }
#endif
#if defined(CY_XIP_PORT1_BASE)
    /* XIP Port 1 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT1_CBUS_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT1_CBUS_BASE + CY_XIP_PORT1_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT1_CBUS_BASE;
        remapAddr =  CY_XIP_PORT1_BASE + offset;
    }
#endif
    /* RRAM */
    else if (((uint32_t)addr >= CY_RRAM_CBUS_BASE) &&
        ((uint32_t)addr < (CY_RRAM_CBUS_BASE + CY_RRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_RRAM_CBUS_BASE;
        remapAddr =  CY_RRAM_BASE + offset;
    }/* no remapping, addr not in range */
    else
    {
        remapAddr = (uint32_t)addr;
    }
    return remapAddr;
}

/**
 *****************************************************************************
 ** \brief  AHB address remap for crypto
 **  remap address for masters
 **
 ** \param [in]  addr  pointer to be remap
 **
 ** \retval remap address
 **
 *****************************************************************************/
static inline uint32_t cy_crypto_AhbRemapAddr(const void *addr)
{
    uint32_t remapAddr, offset;

    /* SRAM Address */
    if (((uint32_t)addr >= CY_SRAM_CBUS_BASE) &&
        ((uint32_t)addr < (CY_SRAM_CBUS_BASE + CY_SRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_SRAM_CBUS_BASE;
        remapAddr = CY_SRAM_BASE + offset;
    }
#if defined(CY_XIP_PORT0_BASE)
    /* XIP Port 0 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT0_CBUS_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT0_CBUS_BASE + CY_XIP_PORT0_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT0_CBUS_BASE;
        remapAddr =  CY_XIP_PORT0_BASE + offset;
    }
#endif
#if defined(CY_XIP_PORT1_BASE)
    /* XIP Port 1 is mapped with offset */
    else if (((uint32_t)addr >= CY_XIP_PORT1_CBUS_BASE) &&
        ((uint32_t)addr < (CY_XIP_PORT1_CBUS_BASE + CY_XIP_PORT1_SIZE)))
    {
        offset = (uint32_t)addr - CY_XIP_PORT1_CBUS_BASE;
        remapAddr =  CY_XIP_PORT1_BASE + offset;
    }
#endif
    /* RRAM is mapped with offset. RRAM is an exception by design
       and the access needs to be CBUS mapped */
    else if (((uint32_t)addr >= CY_RRAM_BASE) &&
        ((uint32_t)addr < (CY_RRAM_BASE + CY_RRAM_SIZE)))
    {
        offset = (uint32_t)addr - CY_RRAM_BASE;
        remapAddr =  CY_RRAM_CBUS_BASE + offset;
    }/* no remapping, addr not in range */
    else
    {
        remapAddr = (uint32_t)addr;
    }
    return remapAddr;
}

/**
 *****************************************************************************
 ** \brief  CBUS to SAHB address remap
 **  remap address for masters
 **
 ** \param [in]  addr  CBUS address pointer to be remapped
 **
 ** \retval remap address
 **
 *****************************************************************************/
static inline void * cy_PlatformRemapAddr(const void *addr)
{
#if defined(CORE_NAME_CM33_0)
  return (void *)cy_AhbRemapAddr(addr);
#else
  return (void *)addr;
#endif
}

/**
 *****************************************************************************
 ** \brief  SAHB to CBUS address remap
 **  remap address for masters
 **
 ** \param [in]  addr  SAHB address pointer to be remapped
 **
 ** \retval remap address
 **
 *****************************************************************************/
static inline void * cy_PlatformInternalRemapAddr(const void *addr)
{
#if defined(CORE_NAME_CM33_0)
  return (void *)cy_CbusRemapAddr(addr);
#else
  return (void *)addr;
#endif
}

/** \} */
/* End of group_startup_config_system_functions */


/* PERI_PCLK_GR.DIV_CMD */
#define CY_PERI_DIV_CMD_DIV_SEL_Pos             PERI_PCLK_GR_DIV_CMD_DIV_SEL_Pos
#define CY_PERI_DIV_CMD_DIV_SEL_Msk             PERI_PCLK_GR_DIV_CMD_DIV_SEL_Msk
#define CY_PERI_DIV_CMD_TYPE_SEL_Pos            PERI_PCLK_GR_DIV_CMD_TYPE_SEL_Pos
#define CY_PERI_DIV_CMD_TYPE_SEL_Msk            PERI_PCLK_GR_DIV_CMD_TYPE_SEL_Msk
#define CY_PERI_DIV_CMD_PA_DIV_SEL_Pos          PERI_PCLK_GR_DIV_CMD_PA_DIV_SEL_Pos
#define CY_PERI_DIV_CMD_PA_DIV_SEL_Msk          PERI_PCLK_GR_DIV_CMD_PA_DIV_SEL_Msk
#define CY_PERI_DIV_CMD_PA_TYPE_SEL_Pos         PERI_PCLK_GR_DIV_CMD_PA_TYPE_SEL_Pos
#define CY_PERI_DIV_CMD_PA_TYPE_SEL_Msk         PERI_PCLK_GR_DIV_CMD_PA_TYPE_SEL_Msk
#define CY_PERI_DIV_CMD_DISABLE_Pos             PERI_PCLK_GR_DIV_CMD_DISABLE_Pos
#define CY_PERI_DIV_CMD_DISABLE_Msk             PERI_PCLK_GR_DIV_CMD_DISABLE_Msk
#define CY_PERI_DIV_CMD_ENABLE_Pos              PERI_PCLK_GR_DIV_CMD_ENABLE_Pos
#define CY_PERI_DIV_CMD_ENABLE_Msk              PERI_PCLK_GR_DIV_CMD_ENABLE_Msk


#define PERI_DIV_CMD_DIV_SEL_Pos                PERI_PCLK_GR_DIV_CMD_DIV_SEL_Pos
#define PERI_DIV_CMD_DIV_SEL_Msk                PERI_PCLK_GR_DIV_CMD_DIV_SEL_Msk
#define PERI_DIV_CMD_TYPE_SEL_Pos               PERI_PCLK_GR_DIV_CMD_TYPE_SEL_Pos
#define PERI_DIV_CMD_TYPE_SEL_Msk               PERI_PCLK_GR_DIV_CMD_TYPE_SEL_Msk
#define PERI_DIV_CMD_PA_DIV_SEL_Pos             PERI_PCLK_GR_DIV_CMD_PA_DIV_SEL_Pos
#define PERI_DIV_CMD_PA_DIV_SEL_Msk             PERI_PCLK_GR_DIV_CMD_PA_DIV_SEL_Msk
#define PERI_DIV_CMD_PA_TYPE_SEL_Pos            PERI_PCLK_GR_DIV_CMD_PA_TYPE_SEL_Pos
#define PERI_DIV_CMD_PA_TYPE_SEL_Msk            PERI_PCLK_GR_DIV_CMD_PA_TYPE_SEL_Msk
#define PERI_DIV_CMD_DISABLE_Pos                PERI_PCLK_GR_DIV_CMD_DISABLE_Pos
#define PERI_DIV_CMD_DISABLE_Msk                PERI_PCLK_GR_DIV_CMD_DISABLE_Msk
#define PERI_DIV_CMD_ENABLE_Pos                 PERI_PCLK_GR_DIV_CMD_ENABLE_Pos
#define PERI_DIV_CMD_ENABLE_Msk                 PERI_PCLK_GR_DIV_CMD_ENABLE_Msk

/* PERI_PCLK_GR.CLOCK_CTL */
#define CY_PERI_CLOCK_CTL_DIV_SEL_Pos           PERI_PCLK_GR_CLOCK_CTL_DIV_SEL_Pos
#define CY_PERI_CLOCK_CTL_DIV_SEL_Msk           PERI_PCLK_GR_CLOCK_CTL_DIV_SEL_Msk
#define CY_PERI_CLOCK_CTL_TYPE_SEL_Pos          PERI_PCLK_GR_CLOCK_CTL_TYPE_SEL_Pos
#define CY_PERI_CLOCK_CTL_TYPE_SEL_Msk          PERI_PCLK_GR_CLOCK_CTL_TYPE_SEL_Msk
/* PERI.DIV_8_CTL */
#define PERI_DIV_8_CTL_EN_Pos                   PERI_PCLK_GR_DIV_8_CTL_EN_Pos
#define PERI_DIV_8_CTL_EN_Msk                   PERI_PCLK_GR_DIV_8_CTL_EN_Msk
#define PERI_DIV_8_CTL_INT8_DIV_Pos             PERI_PCLK_GR_DIV_8_CTL_INT8_DIV_Pos
#define PERI_DIV_8_CTL_INT8_DIV_Msk             PERI_PCLK_GR_DIV_8_CTL_INT8_DIV_Msk
/* PERI.DIV_16_CTL */
#define PERI_DIV_16_CTL_EN_Pos                  PERI_PCLK_GR_DIV_16_CTL_EN_Pos
#define PERI_DIV_16_CTL_EN_Msk                  PERI_PCLK_GR_DIV_16_CTL_EN_Msk
#define PERI_DIV_16_CTL_INT16_DIV_Pos           PERI_PCLK_GR_DIV_16_CTL_INT16_DIV_Pos
#define PERI_DIV_16_CTL_INT16_DIV_Msk           PERI_PCLK_GR_DIV_16_CTL_INT16_DIV_Msk
/* PERI.DIV_16_5_CTL */
#define PERI_DIV_16_5_CTL_EN_Pos                PERI_PCLK_GR_DIV_16_5_CTL_EN_Pos
#define PERI_DIV_16_5_CTL_EN_Msk                PERI_PCLK_GR_DIV_16_5_CTL_EN_Msk
#define PERI_DIV_16_5_CTL_FRAC5_DIV_Pos         PERI_PCLK_GR_DIV_16_5_CTL_FRAC5_DIV_Pos
#define PERI_DIV_16_5_CTL_FRAC5_DIV_Msk         PERI_PCLK_GR_DIV_16_5_CTL_FRAC5_DIV_Msk
#define PERI_DIV_16_5_CTL_INT16_DIV_Pos         PERI_PCLK_GR_DIV_16_5_CTL_INT16_DIV_Pos
#define PERI_DIV_16_5_CTL_INT16_DIV_Msk         PERI_PCLK_GR_DIV_16_5_CTL_INT16_DIV_Msk
/* PERI.DIV_24_5_CTL */
#define PERI_DIV_24_5_CTL_EN_Pos                PERI_PCLK_GR_DIV_24_5_CTL_EN_Pos
#define PERI_DIV_24_5_CTL_EN_Msk                PERI_PCLK_GR_DIV_24_5_CTL_EN_Msk
#define PERI_DIV_24_5_CTL_FRAC5_DIV_Pos         PERI_PCLK_GR_DIV_24_5_CTL_FRAC5_DIV_Pos
#define PERI_DIV_24_5_CTL_FRAC5_DIV_Msk         PERI_PCLK_GR_DIV_24_5_CTL_FRAC5_DIV_Msk
#define PERI_DIV_24_5_CTL_INT24_DIV_Pos         PERI_PCLK_GR_DIV_24_5_CTL_INT24_DIV_Pos
#define PERI_DIV_24_5_CTL_INT24_DIV_Msk         PERI_PCLK_GR_DIV_24_5_CTL_INT24_DIV_Msk

/*******************************************************************************
*                PERI-GROUP
*******************************************************************************/
#define CY_PERI_GROUP_NR                        6U

#define CY_PERI_BLESS_GROUP_NR                  CY_MMIO_BTSS_GROUP_NR

#ifndef PERI0_BASE
#define PERI0_BASE PERI_BASE
#endif

#ifndef PERI1_BASE
#define PERI1_BASE 0U
#endif


#define PERI_GR_OFFSET                      (PERI1_BASE - PERI0_BASE)
#define PERI_GR_REG_BASE(instNum)           ((PERI_Type*)(PERI0_BASE + ((instNum) * PERI_GR_OFFSET)))

#define PERI_GR_INST_NUM_Msk                 (0x0000FF00U)
#define PERI_GR_INST_NUM_Pos                 (8U)


#define PERI_GR_CLOCK_CTL(instNum, grNum)   ((PERI_GR_Type*) &PERI_GR_REG_BASE(instNum)->GR[grNum])->CLOCK_CTL
#define PERI_GR_SL_CTL(instNum, grNum)      ((PERI_GR_Type*) &PERI_GR_REG_BASE(instNum)->GR[grNum])->SL_CTL
#define PERI_GR_SL_CTL2(instNum, grNum)     ((PERI_GR_Type*) &PERI_GR_REG_BASE(instNum)->GR[grNum])->SL_CTL2
#define PERI_GR_SL_CTL3(instNum, grNum)     ((PERI_GR_Type*) &PERI_GR_REG_BASE(instNum)->GR[grNum])->SL_CTL3

/* CLK_HF* to PERI PCLK Group Mapping */
#define PERI0_PCLK_GR_NUM_0_CLK_HF_NUM              0U
#define PERI0_PCLK_GR_NUM_1_CLK_HF_NUM              1//10U
#define PERI0_PCLK_GR_NUM_2_CLK_HF_NUM              2//9U
#define PERI0_PCLK_GR_NUM_3_CLK_HF_NUM              4//5U
#define PERI0_PCLK_GR_NUM_4_CLK_HF_NUM              6U
#define PERI0_PCLK_GR_NUM_5_CLK_HF_NUM              10U
#define PERI0_PCLK_GR_NUM_6_CLK_HF_NUM              13U
#define PERI0_PCLK_GR_NUM_7_CLK_HF_NUM              1U
#define PERI0_PCLK_GR_NUM_8_CLK_HF_NUM              11U
#define PERI0_PCLK_GR_NUM_9_CLK_HF_NUM              13U


#define PERI1_PCLK_GR_NUM_0_CLK_HF_NUM              1U
#define PERI1_PCLK_GR_NUM_1_CLK_HF_NUM              7U
#define PERI1_PCLK_GR_NUM_2_CLK_HF_NUM              5U
#define PERI1_PCLK_GR_NUM_3_CLK_HF_NUM              6U
#define PERI1_PCLK_GR_NUM_4_CLK_HF_NUM              0U
#define PERI1_PCLK_GR_NUM_5_CLK_HF_NUM              2U

/*******************************************************************************
*                MXCM33
*******************************************************************************/
#define MXCM33_CM33_NMI_CTL(nmi)              (((volatile uint32_t *) (MXCM33->CM33_NMI_CTL))[(nmi)])
#define MXCM33_CM33_STATUS                     (((MXCM33_Type*) MXCM33_BASE)->CM33_STATUS)

/*******************************************************************************
*                CANFD
*******************************************************************************/

#define CANFD_CTL(base)                           (((CANFD_Type *)(base))->CTL)
#define CANFD_STATUS(base)                        (((CANFD_Type *)(base))->STATUS)
#define CANFD_NBTP(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.NBTP)
#define CANFD_IR(base, chan)                      (((CANFD_Type *)(base))->CH[chan].M_TTCAN.IR)
#define CANFD_IE(base, chan)                      (((CANFD_Type *)(base))->CH[chan].M_TTCAN.IE)
#define CANFD_ILS(base, chan)                     (((CANFD_Type *)(base))->CH[chan].M_TTCAN.ILS)
#define CANFD_ILE(base, chan)                     (((CANFD_Type *)(base))->CH[chan].M_TTCAN.ILE)
#define CANFD_CCCR(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.CCCR)
#define CANFD_SIDFC(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.SIDFC)
#define CANFD_XIDFC(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.XIDFC)
#define CANFD_XIDAM(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.XIDAM)
#define CANFD_RXESC(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXESC)
#define CANFD_RXF0C(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXF0C)
#define CANFD_RXF1C(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXF1C)
#define CANFD_RXFTOP_CTL(base, chan)              (((CANFD_Type *)(base))->CH[chan].RXFTOP_CTL)
#define CANFD_RXBC(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXBC)
#define CANFD_TXESC(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXESC)
#define CANFD_TXEFC(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXEFC)
#define CANFD_TXBC(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBC)
#define CANFD_DBTP(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.DBTP)
#define CANFD_TDCR(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TDCR)
#define CANFD_GFC(base, chan)                     (((CANFD_Type *)(base))->CH[chan].M_TTCAN.GFC)
#define CANFD_TXBRP(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBRP)
#define CANFD_TXBAR(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBAR)
#define CANFD_TXBCR(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBCR)
#define CANFD_TXBTO(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBTO)
#define CANFD_TXBCF(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBCF)
#define CANFD_TXBTIE(base, chan)                  (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBTIE)
#define CANFD_TXBCIE(base, chan)                  (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TXBCIE)
#define CANFD_NDAT1(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.NDAT1)
#define CANFD_NDAT2(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.NDAT2)
#define CANFD_RXF0S(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXF0S)
#define CANFD_RXFTOP0_DATA(base, chan)            (((CANFD_Type *)(base))->CH[chan].RXFTOP0_DATA)
#define CANFD_RXFTOP1_DATA(base, chan)            (((CANFD_Type *)(base))->CH[chan].RXFTOP1_DATA)
#define CANFD_RXF0A(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXF0A)
#define CANFD_RXF1S(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXF1S)
#define CANFD_RXF1A(base, chan)                   (((CANFD_Type *)(base))->CH[chan].M_TTCAN.RXF1A)
#define CANFD_PSR(base, chan)                     (((CANFD_Type *)(base))->CH[chan].M_TTCAN.PSR)
#define CANFD_TEST(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.TEST)
#define CANFD_CREL(base, chan)                    (((CANFD_Type *)(base))->CH[chan].M_TTCAN.CREL)

#define CY_CANFD_CHANNELS_NUM                     (0x1UL)

/*******************************************************************************
*                TCPWM
*******************************************************************************/

/* TCPWM glitch filter presence derived from config.h - check all groups */
#if (defined(TCPWM_GRP_NR0_CNT_TR_ONE_GF_NR) && (TCPWM_GRP_NR0_CNT_TR_ONE_GF_NR > 0U)) || \
    (defined(TCPWM_GRP_NR1_CNT_TR_ONE_GF_NR) && (TCPWM_GRP_NR1_CNT_TR_ONE_GF_NR > 0U)) || \
    (defined(TCPWM_GRP_NR2_CNT_TR_ONE_GF_NR) && (TCPWM_GRP_NR2_CNT_TR_ONE_GF_NR > 0U))
#define CY_TCPWM_GF_PRESENT             1U
#else
#define CY_TCPWM_GF_PRESENT             0U
#endif

#define TCPWM_CTRL_SET(base)                (((TCPWM_Type *)(base))->CTRL_SET)
#define TCPWM_CTRL_CLR(base)                (((TCPWM_Type *)(base))->CTRL_CLR)
#define TCPWM_CMD_START(base)               (((TCPWM_Type *)(base))->CMD_START)
#define TCPWM_CMD_RELOAD(base)              (((TCPWM_Type *)(base))->CMD_RELOAD)
#define TCPWM_CMD_STOP(base)                (((TCPWM_Type *)(base))->CMD_STOP)
#define TCPWM_CMD_CAPTURE(base)             (((TCPWM_Type *)(base))->CMD_CAPTURE)

#define TCPWM_CNT_CTRL(base, cntNum)         (((TCPWM_Type *)(base))->CNT[cntNum].CTRL)
#define TCPWM_CNT_CC(base, cntNum)           (((TCPWM_Type *)(base))->CNT[cntNum].CC)
#define TCPWM_CNT_CC_BUFF(base, cntNum)      (((TCPWM_Type *)(base))->CNT[cntNum].CC_BUFF)
#define TCPWM_CNT_COUNTER(base, cntNum)      (((TCPWM_Type *)(base))->CNT[cntNum].COUNTER)
#define TCPWM_CNT_PERIOD(base, cntNum)       (((TCPWM_Type *)(base))->CNT[cntNum].PERIOD)
#define TCPWM_CNT_PERIOD_BUFF(base, cntNum)  (((TCPWM_Type *)(base))->CNT[cntNum].PERIOD_BUFF)
#define TCPWM_CNT_STATUS(base, cntNum)       (((TCPWM_Type *)(base))->CNT[cntNum].STATUS)
#define TCPWM_CNT_INTR(base, cntNum)         (((TCPWM_Type *)(base))->CNT[cntNum].INTR)
#define TCPWM_CNT_INTR_SET(base, cntNum)     (((TCPWM_Type *)(base))->CNT[cntNum].INTR_SET)
#define TCPWM_CNT_INTR_MASK(base, cntNum)    (((TCPWM_Type *)(base))->CNT[cntNum].INTR_MASK)
#define TCPWM_CNT_INTR_MASKED(base, cntNum)  (((TCPWM_Type *)(base))->CNT[cntNum].INTR_MASKED)
#define TCPWM_CNT_TR_CTRL0(base, cntNum)     (((TCPWM_Type *)(base))->CNT[cntNum].TR_CTRL0)
#define TCPWM_CNT_TR_CTRL1(base, cntNum)     (((TCPWM_Type *)(base))->CNT[cntNum].TR_CTRL1)
#define TCPWM_CNT_TR_CTRL2(base, cntNum)     (((TCPWM_Type *)(base))->CNT[cntNum].TR_CTRL2)

#define TCPWM_GRP_CC1_PRESENT_STATUS (TCPWM_GRP_NR0_CNT_GRP_CC1_PRESENT | TCPWM_GRP_NR1_CNT_GRP_CC1_PRESENT << 1)
#define TCPWM_GRP_AMC_PRESENT_STATUS (TCPWM_GRP_NR0_CNT_GRP_AMC_PRESENT | TCPWM_GRP_NR1_CNT_GRP_AMC_PRESENT << 1)
#define TCPWM_GRP_SMC_PRESENT_STATUS (TCPWM_GRP_NR0_CNT_GRP_SMC_PRESENT | TCPWM_GRP_NR1_CNT_GRP_SMC_PRESENT << 1)

#define TCPWM_GRP_CC1(base, grp) ((bool)((TCPWM_GRP_CC1_PRESENT_STATUS >> (grp)) & 0x01U))
#define TCPWM_GRP_AMC(base, grp) ((bool)((TCPWM_GRP_AMC_PRESENT_STATUS >> (grp)) & 0x01U))
#define TCPWM_GRP_SMC(base, grp) ((bool)((TCPWM_GRP_SMC_PRESENT_STATUS >> (grp)) & 0x01U))

#define TCPWM_GRP_CNT_GET_GRP(cntNum)        ((cntNum )/ 256U)

#define TCPWM_GRP_CNT_CTRL(base, grp, cntNum)           (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].CTRL)
#define TCPWM_GRP_CNT_STATUS(base, grp, cntNum)         (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].STATUS)
#define TCPWM_GRP_CNT_COUNTER(base, grp, cntNum)        (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].COUNTER)
#define TCPWM_GRP_CNT_CC0(base, grp, cntNum)            (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].CC0)
#define TCPWM_GRP_CNT_CC0_BUFF(base, grp, cntNum)       (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].CC0_BUFF)
#define TCPWM_GRP_CNT_CC1(base, grp, cntNum)            (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].CC1)
#define TCPWM_GRP_CNT_CC1_BUFF(base, grp, cntNum)       (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].CC1_BUFF)
#define TCPWM_GRP_CNT_PERIOD(base, grp, cntNum)         (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].PERIOD)
#define TCPWM_GRP_CNT_PERIOD_BUFF(base, grp, cntNum)    (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].PERIOD_BUFF)
#define TCPWM_GRP_CNT_LINE_SEL(base, grp, cntNum)       (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].LINE_SEL)
#define TCPWM_GRP_CNT_LINE_SEL_BUFF(base, grp, cntNum)  (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].LINE_SEL_BUFF)
#define TCPWM_GRP_CNT_DT(base, grp, cntNum)             (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].DT)
#define TCPWM_GRP_CNT_TR_CMD(base, grp, cntNum)         (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].TR_CMD)
#define TCPWM_GRP_CNT_TR_IN_SEL0(base, grp, cntNum)     (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].TR_IN_SEL0)
#define TCPWM_GRP_CNT_TR_IN_SEL1(base, grp, cntNum)     (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].TR_IN_SEL1)
#define TCPWM_GRP_CNT_TR_IN_EDGE_SEL(base, grp, cntNum) (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].TR_IN_EDGE_SEL)
#define TCPWM_GRP_CNT_TR_PWM_CTRL(base, grp, cntNum)    (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].TR_PWM_CTRL)
#define TCPWM_GRP_CNT_TR_OUT_SEL(base, grp, cntNum)     (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].TR_OUT_SEL)
#define TCPWM_GRP_CNT_INTR(base, grp, cntNum)           (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].INTR)
#define TCPWM_GRP_CNT_INTR_SET(base, grp, cntNum)       (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].INTR_SET)
#define TCPWM_GRP_CNT_INTR_MASK(base, grp, cntNum)      (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].INTR_MASK)
#define TCPWM_GRP_CNT_INTR_MASKED(base, grp, cntNum)    (((TCPWM_Type *)(base))->GRP[grp].CNT[((cntNum) % 256U)].INTR_MASKED)

#if (CY_IP_MXTCPWM_VERSION >= 2U)
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_CC0_Pos TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_CC0_Pos
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_CC0_Msk TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_CC0_Msk
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_CC1_Pos TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_CC1_Pos
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_CC1_Msk TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_CC1_Msk
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_PERIOD_Pos TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_PERIOD_Pos
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_PERIOD_Msk TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_PERIOD_Msk
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_LINE_SEL_Pos TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_LINE_SEL_Pos
#define TCPWM_GRP_CNT_V2_CTRL_AUTO_RELOAD_LINE_SEL_Msk TCPWM_GRP_CNT_CTRL_AUTO_RELOAD_LINE_SEL_Msk
#define TCPWM_GRP_CNT_V2_CTRL_CC0_MATCH_UP_EN_Pos TCPWM_GRP_CNT_CTRL_CC0_MATCH_UP_EN_Pos
#define TCPWM_GRP_CNT_V2_CTRL_CC0_MATCH_UP_EN_Msk TCPWM_GRP_CNT_CTRL_CC0_MATCH_UP_EN_Msk
#define TCPWM_GRP_CNT_V2_CTRL_CC0_MATCH_DOWN_EN_Pos TCPWM_GRP_CNT_CTRL_CC0_MATCH_DOWN_EN_Pos
#define TCPWM_GRP_CNT_V2_CTRL_CC0_MATCH_DOWN_EN_Msk TCPWM_GRP_CNT_CTRL_CC0_MATCH_DOWN_EN_Msk
#define TCPWM_GRP_CNT_V2_CTRL_CC1_MATCH_UP_EN_Pos TCPWM_GRP_CNT_CTRL_CC1_MATCH_UP_EN_Pos
#define TCPWM_GRP_CNT_V2_CTRL_CC1_MATCH_UP_EN_Msk TCPWM_GRP_CNT_CTRL_CC1_MATCH_UP_EN_Msk
#define TCPWM_GRP_CNT_V2_CTRL_CC1_MATCH_DOWN_EN_Pos TCPWM_GRP_CNT_CTRL_CC1_MATCH_DOWN_EN_Pos
#define TCPWM_GRP_CNT_V2_CTRL_CC1_MATCH_DOWN_EN_Msk TCPWM_GRP_CNT_CTRL_CC1_MATCH_DOWN_EN_Msk
#define TCPWM_GRP_CNT_V2_CTRL_PWM_IMM_KILL_Pos  TCPWM_GRP_CNT_CTRL_PWM_IMM_KILL_Pos
#define TCPWM_GRP_CNT_V2_CTRL_PWM_IMM_KILL_Msk  TCPWM_GRP_CNT_CTRL_PWM_IMM_KILL_Msk
#define TCPWM_GRP_CNT_V2_CTRL_PWM_STOP_ON_KILL_Pos TCPWM_GRP_CNT_CTRL_PWM_STOP_ON_KILL_Pos
#define TCPWM_GRP_CNT_V2_CTRL_PWM_STOP_ON_KILL_Msk TCPWM_GRP_CNT_CTRL_PWM_STOP_ON_KILL_Msk
#define TCPWM_GRP_CNT_V2_CTRL_PWM_SYNC_KILL_Pos TCPWM_GRP_CNT_CTRL_PWM_SYNC_KILL_Pos
#define TCPWM_GRP_CNT_V2_CTRL_PWM_SYNC_KILL_Msk TCPWM_GRP_CNT_CTRL_PWM_SYNC_KILL_Msk
#define TCPWM_GRP_CNT_V2_CTRL_PWM_DISABLE_MODE_Pos TCPWM_GRP_CNT_CTRL_PWM_DISABLE_MODE_Pos
#define TCPWM_GRP_CNT_V2_CTRL_PWM_DISABLE_MODE_Msk TCPWM_GRP_CNT_CTRL_PWM_DISABLE_MODE_Msk
#define TCPWM_GRP_CNT_V2_CTRL_UP_DOWN_MODE_Pos  TCPWM_GRP_CNT_CTRL_UP_DOWN_MODE_Pos
#define TCPWM_GRP_CNT_V2_CTRL_UP_DOWN_MODE_Msk  TCPWM_GRP_CNT_CTRL_UP_DOWN_MODE_Msk
#define TCPWM_GRP_CNT_V2_CTRL_ONE_SHOT_Pos      TCPWM_GRP_CNT_CTRL_ONE_SHOT_Pos
#define TCPWM_GRP_CNT_V2_CTRL_ONE_SHOT_Msk      TCPWM_GRP_CNT_CTRL_ONE_SHOT_Msk
#define TCPWM_GRP_CNT_V2_CTRL_QUAD_ENCODING_MODE_Pos TCPWM_GRP_CNT_CTRL_QUAD_ENCODING_MODE_Pos
#define TCPWM_GRP_CNT_V2_CTRL_QUAD_ENCODING_MODE_Msk TCPWM_GRP_CNT_CTRL_QUAD_ENCODING_MODE_Msk
#define TCPWM_GRP_CNT_V2_CTRL_MODE_Pos          TCPWM_GRP_CNT_CTRL_MODE_Pos
#define TCPWM_GRP_CNT_V2_CTRL_MODE_Msk          TCPWM_GRP_CNT_CTRL_MODE_Msk
#define TCPWM_GRP_CNT_V2_CTRL_DBG_FREEZE_EN_Pos TCPWM_GRP_CNT_CTRL_DBG_FREEZE_EN_Pos
#define TCPWM_GRP_CNT_V2_CTRL_DBG_FREEZE_EN_Msk TCPWM_GRP_CNT_CTRL_DBG_FREEZE_EN_Msk
#define TCPWM_GRP_CNT_V2_CTRL_ENABLED_Pos       TCPWM_GRP_CNT_CTRL_ENABLED_Pos
#define TCPWM_GRP_CNT_V2_CTRL_ENABLED_Msk       TCPWM_GRP_CNT_CTRL_ENABLED_Msk
/* TCPWM_GRP_CNT.STATUS */
#define TCPWM_GRP_CNT_V2_STATUS_DOWN_Pos        TCPWM_GRP_CNT_STATUS_DOWN_Pos
#define TCPWM_GRP_CNT_V2_STATUS_DOWN_Msk        TCPWM_GRP_CNT_STATUS_DOWN_Msk
#define TCPWM_GRP_CNT_V2_STATUS_TR_CAPTURE0_Pos TCPWM_GRP_CNT_STATUS_TR_CAPTURE0_Pos
#define TCPWM_GRP_CNT_V2_STATUS_TR_CAPTURE0_Msk TCPWM_GRP_CNT_STATUS_TR_CAPTURE0_Msk
#define TCPWM_GRP_CNT_V2_STATUS_TR_COUNT_Pos    TCPWM_GRP_CNT_STATUS_TR_COUNT_Pos
#define TCPWM_GRP_CNT_V2_STATUS_TR_COUNT_Msk    TCPWM_GRP_CNT_STATUS_TR_COUNT_Msk
#define TCPWM_GRP_CNT_V2_STATUS_TR_RELOAD_Pos   TCPWM_GRP_CNT_STATUS_TR_RELOAD_Pos
#define TCPWM_GRP_CNT_V2_STATUS_TR_RELOAD_Msk   TCPWM_GRP_CNT_STATUS_TR_RELOAD_Msk
#define TCPWM_GRP_CNT_V2_STATUS_TR_STOP_Pos     TCPWM_GRP_CNT_STATUS_TR_STOP_Pos
#define TCPWM_GRP_CNT_V2_STATUS_TR_STOP_Msk     TCPWM_GRP_CNT_STATUS_TR_STOP_Msk
#define TCPWM_GRP_CNT_V2_STATUS_TR_START_Pos    TCPWM_GRP_CNT_STATUS_TR_START_Pos
#define TCPWM_GRP_CNT_V2_STATUS_TR_START_Msk    TCPWM_GRP_CNT_STATUS_TR_START_Msk
#define TCPWM_GRP_CNT_V2_STATUS_TR_CAPTURE1_Pos TCPWM_GRP_CNT_STATUS_TR_CAPTURE1_Pos
#define TCPWM_GRP_CNT_V2_STATUS_TR_CAPTURE1_Msk TCPWM_GRP_CNT_STATUS_TR_CAPTURE1_Msk
#define TCPWM_GRP_CNT_V2_STATUS_LINE_OUT_Pos    TCPWM_GRP_CNT_STATUS_LINE_OUT_Pos
#define TCPWM_GRP_CNT_V2_STATUS_LINE_OUT_Msk    TCPWM_GRP_CNT_STATUS_LINE_OUT_Msk
#define TCPWM_GRP_CNT_V2_STATUS_LINE_COMPL_OUT_Pos TCPWM_GRP_CNT_STATUS_LINE_COMPL_OUT_Pos
#define TCPWM_GRP_CNT_V2_STATUS_LINE_COMPL_OUT_Msk TCPWM_GRP_CNT_STATUS_LINE_COMPL_OUT_Msk
#define TCPWM_GRP_CNT_V2_STATUS_RUNNING_Pos     TCPWM_GRP_CNT_STATUS_RUNNING_Pos
#define TCPWM_GRP_CNT_V2_STATUS_RUNNING_Msk     TCPWM_GRP_CNT_STATUS_RUNNING_Msk
#define TCPWM_GRP_CNT_V2_STATUS_DT_CNT_L_Pos    TCPWM_GRP_CNT_STATUS_DT_CNT_L_Pos
#define TCPWM_GRP_CNT_V2_STATUS_DT_CNT_L_Msk    TCPWM_GRP_CNT_STATUS_DT_CNT_L_Msk
#define TCPWM_GRP_CNT_V2_STATUS_DT_CNT_H_Pos    TCPWM_GRP_CNT_STATUS_DT_CNT_H_Pos
#define TCPWM_GRP_CNT_V2_STATUS_DT_CNT_H_Msk    TCPWM_GRP_CNT_STATUS_DT_CNT_H_Msk
/* TCPWM_GRP_CNT.COUNTER */
#define TCPWM_GRP_CNT_V2_COUNTER_COUNTER_Pos    TCPWM_GRP_CNT_COUNTER_COUNTER_Pos
#define TCPWM_GRP_CNT_V2_COUNTER_COUNTER_Msk    TCPWM_GRP_CNT_COUNTER_COUNTER_Msk
/* TCPWM_GRP_CNT.CC0 */
#define TCPWM_GRP_CNT_V2_CC0_CC_Pos             TCPWM_GRP_CNT_CC0_CC_Pos
#define TCPWM_GRP_CNT_V2_CC0_CC_Msk             TCPWM_GRP_CNT_CC0_CC_Msk
/* TCPWM_GRP_CNT.CC0_BUFF */
#define TCPWM_GRP_CNT_V2_CC0_BUFF_CC_Pos        TCPWM_GRP_CNT_CC0_BUFF_CC_Pos
#define TCPWM_GRP_CNT_V2_CC0_BUFF_CC_Msk        TCPWM_GRP_CNT_CC0_BUFF_CC_Msk
/* TCPWM_GRP_CNT.CC1 */
#define TCPWM_GRP_CNT_V2_CC1_CC_Pos             TCPWM_GRP_CNT_CC1_CC_Pos
#define TCPWM_GRP_CNT_V2_CC1_CC_Msk             TCPWM_GRP_CNT_CC1_CC_Msk
/* TCPWM_GRP_CNT.CC1_BUFF */
#define TCPWM_GRP_CNT_V2_CC1_BUFF_CC_Pos        TCPWM_GRP_CNT_CC1_BUFF_CC_Pos
#define TCPWM_GRP_CNT_V2_CC1_BUFF_CC_Msk        TCPWM_GRP_CNT_CC1_BUFF_CC_Msk
/* TCPWM_GRP_CNT.PERIOD */
#define TCPWM_GRP_CNT_V2_PERIOD_PERIOD_Pos      TCPWM_GRP_CNT_PERIOD_PERIOD_Pos
#define TCPWM_GRP_CNT_V2_PERIOD_PERIOD_Msk      TCPWM_GRP_CNT_PERIOD_PERIOD_Msk
/* TCPWM_GRP_CNT.PERIOD_BUFF */
#define TCPWM_GRP_CNT_V2_PERIOD_BUFF_PERIOD_Pos TCPWM_GRP_CNT_PERIOD_BUFF_PERIOD_Pos
#define TCPWM_GRP_CNT_V2_PERIOD_BUFF_PERIOD_Msk TCPWM_GRP_CNT_PERIOD_BUFF_PERIOD_Msk
/* TCPWM_GRP_CNT.LINE_SEL */
#define TCPWM_GRP_CNT_V2_LINE_SEL_OUT_SEL_Pos   TCPWM_GRP_CNT_LINE_SEL_OUT_SEL_Pos
#define TCPWM_GRP_CNT_V2_LINE_SEL_OUT_SEL_Msk   TCPWM_GRP_CNT_LINE_SEL_OUT_SEL_Msk
#define TCPWM_GRP_CNT_V2_LINE_SEL_COMPL_OUT_SEL_Pos TCPWM_GRP_CNT_LINE_SEL_COMPL_OUT_SEL_Pos
#define TCPWM_GRP_CNT_V2_LINE_SEL_COMPL_OUT_SEL_Msk TCPWM_GRP_CNT_LINE_SEL_COMPL_OUT_SEL_Msk
/* TCPWM_GRP_CNT.LINE_SEL_BUFF */
#define TCPWM_GRP_CNT_V2_LINE_SEL_BUFF_OUT_SEL_Pos TCPWM_GRP_CNT_LINE_SEL_BUFF_OUT_SEL_Pos
#define TCPWM_GRP_CNT_V2_LINE_SEL_BUFF_OUT_SEL_Msk TCPWM_GRP_CNT_LINE_SEL_BUFF_OUT_SEL_Msk
#define TCPWM_GRP_CNT_V2_LINE_SEL_BUFF_COMPL_OUT_SEL_Pos TCPWM_GRP_CNT_LINE_SEL_BUFF_COMPL_OUT_SEL_Pos
#define TCPWM_GRP_CNT_V2_LINE_SEL_BUFF_COMPL_OUT_SEL_Msk TCPWM_GRP_CNT_LINE_SEL_BUFF_COMPL_OUT_SEL_Msk
/* TCPWM_GRP_CNT.DT */
#define TCPWM_GRP_CNT_V2_DT_DT_LINE_OUT_L_Pos   TCPWM_GRP_CNT_DT_DT_LINE_OUT_L_Pos
#define TCPWM_GRP_CNT_V2_DT_DT_LINE_OUT_L_Msk   TCPWM_GRP_CNT_DT_DT_LINE_OUT_L_Msk
#define TCPWM_GRP_CNT_V2_DT_DT_LINE_OUT_H_Pos   TCPWM_GRP_CNT_DT_DT_LINE_OUT_H_Pos
#define TCPWM_GRP_CNT_V2_DT_DT_LINE_OUT_H_Msk   TCPWM_GRP_CNT_DT_DT_LINE_OUT_H_Msk
#define TCPWM_GRP_CNT_V2_DT_DT_LINE_COMPL_OUT_Pos TCPWM_GRP_CNT_DT_DT_LINE_COMPL_OUT_Pos
#define TCPWM_GRP_CNT_V2_DT_DT_LINE_COMPL_OUT_Msk TCPWM_GRP_CNT_DT_DT_LINE_COMPL_OUT_Msk
/* TCPWM_GRP_CNT.TR_CMD */
#define TCPWM_GRP_CNT_V2_TR_CMD_CAPTURE0_Pos    TCPWM_GRP_CNT_TR_CMD_CAPTURE0_Pos
#define TCPWM_GRP_CNT_V2_TR_CMD_CAPTURE0_Msk    TCPWM_GRP_CNT_TR_CMD_CAPTURE0_Msk
#define TCPWM_GRP_CNT_V2_TR_CMD_RELOAD_Pos      TCPWM_GRP_CNT_TR_CMD_RELOAD_Pos
#define TCPWM_GRP_CNT_V2_TR_CMD_RELOAD_Msk      TCPWM_GRP_CNT_TR_CMD_RELOAD_Msk
#define TCPWM_GRP_CNT_V2_TR_CMD_STOP_Pos        TCPWM_GRP_CNT_TR_CMD_STOP_Pos
#define TCPWM_GRP_CNT_V2_TR_CMD_STOP_Msk        TCPWM_GRP_CNT_TR_CMD_STOP_Msk
#define TCPWM_GRP_CNT_V2_TR_CMD_START_Pos       TCPWM_GRP_CNT_TR_CMD_START_Pos
#define TCPWM_GRP_CNT_V2_TR_CMD_START_Msk       TCPWM_GRP_CNT_TR_CMD_START_Msk
#define TCPWM_GRP_CNT_V2_TR_CMD_CAPTURE1_Pos    TCPWM_GRP_CNT_TR_CMD_CAPTURE1_Pos
#define TCPWM_GRP_CNT_V2_TR_CMD_CAPTURE1_Msk    TCPWM_GRP_CNT_TR_CMD_CAPTURE1_Msk
/* TCPWM_GRP_CNT.TR_IN_SEL0 */
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_CAPTURE0_SEL_Pos TCPWM_GRP_CNT_TR_IN_SEL0_CAPTURE0_SEL_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_CAPTURE0_SEL_Msk TCPWM_GRP_CNT_TR_IN_SEL0_CAPTURE0_SEL_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_COUNT_SEL_Pos TCPWM_GRP_CNT_TR_IN_SEL0_COUNT_SEL_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_COUNT_SEL_Msk TCPWM_GRP_CNT_TR_IN_SEL0_COUNT_SEL_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_RELOAD_SEL_Pos TCPWM_GRP_CNT_TR_IN_SEL0_RELOAD_SEL_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_RELOAD_SEL_Msk TCPWM_GRP_CNT_TR_IN_SEL0_RELOAD_SEL_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_STOP_SEL_Pos TCPWM_GRP_CNT_TR_IN_SEL0_STOP_SEL_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_SEL0_STOP_SEL_Msk TCPWM_GRP_CNT_TR_IN_SEL0_STOP_SEL_Msk
/* TCPWM_GRP_CNT.TR_IN_SEL1 */
#define TCPWM_GRP_CNT_V2_TR_IN_SEL1_START_SEL_Pos TCPWM_GRP_CNT_TR_IN_SEL1_START_SEL_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_SEL1_START_SEL_Msk TCPWM_GRP_CNT_TR_IN_SEL1_START_SEL_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_SEL1_CAPTURE1_SEL_Pos TCPWM_GRP_CNT_TR_IN_SEL1_CAPTURE1_SEL_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_SEL1_CAPTURE1_SEL_Msk TCPWM_GRP_CNT_TR_IN_SEL1_CAPTURE1_SEL_Msk
/* TCPWM_GRP_CNT.TR_IN_EDGE_SEL */
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_CAPTURE0_EDGE_Pos TCPWM_GRP_CNT_TR_IN_EDGE_SEL_CAPTURE0_EDGE_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_CAPTURE0_EDGE_Msk TCPWM_GRP_CNT_TR_IN_EDGE_SEL_CAPTURE0_EDGE_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_COUNT_EDGE_Pos TCPWM_GRP_CNT_TR_IN_EDGE_SEL_COUNT_EDGE_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_COUNT_EDGE_Msk TCPWM_GRP_CNT_TR_IN_EDGE_SEL_COUNT_EDGE_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_RELOAD_EDGE_Pos TCPWM_GRP_CNT_TR_IN_EDGE_SEL_RELOAD_EDGE_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_RELOAD_EDGE_Msk TCPWM_GRP_CNT_TR_IN_EDGE_SEL_RELOAD_EDGE_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_STOP_EDGE_Pos TCPWM_GRP_CNT_TR_IN_EDGE_SEL_STOP_EDGE_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_STOP_EDGE_Msk TCPWM_GRP_CNT_TR_IN_EDGE_SEL_STOP_EDGE_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_START_EDGE_Pos TCPWM_GRP_CNT_TR_IN_EDGE_SEL_START_EDGE_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_START_EDGE_Msk TCPWM_GRP_CNT_TR_IN_EDGE_SEL_START_EDGE_Msk
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_CAPTURE1_EDGE_Pos TCPWM_GRP_CNT_TR_IN_EDGE_SEL_CAPTURE1_EDGE_Pos
#define TCPWM_GRP_CNT_V2_TR_IN_EDGE_SEL_CAPTURE1_EDGE_Msk TCPWM_GRP_CNT_TR_IN_EDGE_SEL_CAPTURE1_EDGE_Msk
/* TCPWM_GRP_CNT.TR_PWM_CTRL */
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_CC0_MATCH_MODE_Pos TCPWM_GRP_CNT_TR_PWM_CTRL_CC0_MATCH_MODE_Pos
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_CC0_MATCH_MODE_Msk TCPWM_GRP_CNT_TR_PWM_CTRL_CC0_MATCH_MODE_Msk
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_OVERFLOW_MODE_Pos TCPWM_GRP_CNT_TR_PWM_CTRL_OVERFLOW_MODE_Pos
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_OVERFLOW_MODE_Msk TCPWM_GRP_CNT_TR_PWM_CTRL_OVERFLOW_MODE_Msk
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_UNDERFLOW_MODE_Pos TCPWM_GRP_CNT_TR_PWM_CTRL_UNDERFLOW_MODE_Pos
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_UNDERFLOW_MODE_Msk TCPWM_GRP_CNT_TR_PWM_CTRL_UNDERFLOW_MODE_Msk
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_CC1_MATCH_MODE_Pos TCPWM_GRP_CNT_TR_PWM_CTRL_CC1_MATCH_MODE_Pos
#define TCPWM_GRP_CNT_V2_TR_PWM_CTRL_CC1_MATCH_MODE_Msk TCPWM_GRP_CNT_TR_PWM_CTRL_CC1_MATCH_MODE_Msk
/* TCPWM_GRP_CNT.TR_OUT_SEL */
#define TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT0_Pos    TCPWM_GRP_CNT_TR_OUT_SEL_OUT0_Pos
#define TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT0_Msk    TCPWM_GRP_CNT_TR_OUT_SEL_OUT0_Msk
#define TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT1_Pos    TCPWM_GRP_CNT_TR_OUT_SEL_OUT1_Pos
#define TCPWM_GRP_CNT_V2_TR_OUT_SEL_OUT1_Msk    TCPWM_GRP_CNT_TR_OUT_SEL_OUT1_Msk
/* TCPWM_GRP_CNT.INTR */
#define TCPWM_GRP_CNT_V2_INTR_TC_Pos            TCPWM_GRP_CNT_INTR_TC_Pos
#define TCPWM_GRP_CNT_V2_INTR_TC_Msk            TCPWM_GRP_CNT_INTR_TC_Msk
#define TCPWM_GRP_CNT_V2_INTR_CC0_MATCH_Pos     TCPWM_GRP_CNT_INTR_CC0_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_CC0_MATCH_Msk     TCPWM_GRP_CNT_INTR_CC0_MATCH_Msk
#define TCPWM_GRP_CNT_V2_INTR_CC1_MATCH_Pos     TCPWM_GRP_CNT_INTR_CC1_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_CC1_MATCH_Msk     TCPWM_GRP_CNT_INTR_CC1_MATCH_Msk
/* TCPWM_GRP_CNT.INTR_SET */
#define TCPWM_GRP_CNT_V2_INTR_SET_TC_Pos        TCPWM_GRP_CNT_INTR_SET_TC_Pos
#define TCPWM_GRP_CNT_V2_INTR_SET_TC_Msk        TCPWM_GRP_CNT_INTR_SET_TC_Msk
#define TCPWM_GRP_CNT_V2_INTR_SET_CC0_MATCH_Pos TCPWM_GRP_CNT_INTR_SET_CC0_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_SET_CC0_MATCH_Msk TCPWM_GRP_CNT_INTR_SET_CC0_MATCH_Msk
#define TCPWM_GRP_CNT_V2_INTR_SET_CC1_MATCH_Pos TCPWM_GRP_CNT_INTR_SET_CC1_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_SET_CC1_MATCH_Msk TCPWM_GRP_CNT_INTR_SET_CC1_MATCH_Msk
/* TCPWM_GRP_CNT.INTR_MASK */
#define TCPWM_GRP_CNT_V2_INTR_MASK_TC_Pos       TCPWM_GRP_CNT_INTR_MASK_TC_Pos
#define TCPWM_GRP_CNT_V2_INTR_MASK_TC_Msk       TCPWM_GRP_CNT_INTR_MASK_TC_Msk
#define TCPWM_GRP_CNT_V2_INTR_MASK_CC0_MATCH_Pos TCPWM_GRP_CNT_INTR_MASK_CC0_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_MASK_CC0_MATCH_Msk TCPWM_GRP_CNT_INTR_MASK_CC0_MATCH_Msk
#define TCPWM_GRP_CNT_V2_INTR_MASK_CC1_MATCH_Pos TCPWM_GRP_CNT_INTR_MASK_CC1_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_MASK_CC1_MATCH_Msk TCPWM_GRP_CNT_INTR_MASK_CC1_MATCH_Msk
/* TCPWM_GRP_CNT.INTR_MASKED */
#define TCPWM_GRP_CNT_V2_INTR_MASKED_TC_Pos     TCPWM_GRP_CNT_INTR_MASKED_TC_Pos
#define TCPWM_GRP_CNT_V2_INTR_MASKED_TC_Msk     TCPWM_GRP_CNT_INTR_MASKED_TC_Msk
#define TCPWM_GRP_CNT_V2_INTR_MASKED_CC0_MATCH_Pos TCPWM_GRP_CNT_INTR_MASKED_CC0_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_MASKED_CC0_MATCH_Msk TCPWM_GRP_CNT_INTR_MASKED_CC0_MATCH_Msk
#define TCPWM_GRP_CNT_V2_INTR_MASKED_CC1_MATCH_Pos TCPWM_GRP_CNT_INTR_MASKED_CC1_MATCH_Pos
#define TCPWM_GRP_CNT_V2_INTR_MASKED_CC1_MATCH_Msk TCPWM_GRP_CNT_INTR_MASKED_CC1_MATCH_Msk

/* For backward compatibility, we set TCPWM_CNT_STATUS_RUNNING_Pos with TCPWM_GRP_CNT_V2_STATUS_RUNNING
we need to define this for version 2 only. */
#define TCPWM_CNT_STATUS_RUNNING_Pos 31UL
#endif

/*******************************************************************************
*                BACKUP
*******************************************************************************/

#define RTC_MAIN_INTR_ALARM1_Pos               0UL
#define RTC_MAIN_INTR_ALARM1_Msk               0x1UL
#define RTC_MAIN_INTR_ALARM2_Pos               1UL
#define RTC_MAIN_INTR_ALARM2_Msk               0x2UL

#define BACKUP_RESET                           (((RSTCTL_MAIN_HV_Type *) RSTCTL_MAIN_HV)->RTC_RESET)
#define BACKUP_RESET_RESET_Msk                 RSTCTL_MAIN_HV_RTC_RESET_RESET_Msk

#define BACKUP_INTR_CENTURY_Msk                RTC_MAIN_INTR_CENTURY_Msk
#define BACKUP_INTR_ALARM1_Msk                 RTC_MAIN_INTR_ALARM1_Msk
#define BACKUP_INTR_ALARM2_Msk                 RTC_MAIN_INTR_ALARM2_Msk
/* RTC_MAIN RTC_RW */
#define BACKUP_RTC_RW_WRITE_Msk                RTC_MAIN_RTC_RW_WRITE_Msk
#define BACKUP_RTC_RW_WRITE_Pos                RTC_MAIN_RTC_RW_WRITE_Pos
#define BACKUP_RTC_RW_READ_Msk                 RTC_MAIN_RTC_RW_READ_Msk
#define BACKUP_RTC_RW_READ_Pos                 RTC_MAIN_RTC_RW_READ_Pos
/* RTC_MAIN CAL_CTL */
#define BACKUP_CAL_CTL_CALIB_VAL_Msk           RTC_MAIN_CAL_CTL_CALIB_VAL_Msk
#define BACKUP_CAL_CTL_CALIB_VAL_Pos           RTC_MAIN_CAL_CTL_CALIB_VAL_Pos
#define BACKUP_CAL_CTL_CALIB_SIGN_Msk          RTC_MAIN_CAL_CTL_CALIB_SIGN_Msk
#define BACKUP_CAL_CTL_CALIB_SIGN_Pos          RTC_MAIN_CAL_CTL_CALIB_SIGN_Pos
#define BACKUP_CAL_CTL_CAL_OUT_Msk             RTC_MAIN_CAL_CTL_CAL_OUT_Msk
#define BACKUP_CAL_CTL_CAL_OUT_Pos             RTC_MAIN_CAL_CTL_CAL_OUT_Pos
#define BACKUP_CAL_CTL_CAL_SEL_Msk             RTC_MAIN_CAL_CTL_CAL_SEL_Msk
#define BACKUP_CAL_CTL_CAL_SEL_Pos             RTC_MAIN_CAL_CTL_CAL_SEL_Pos
/* RTC_MAIN STATUS */
#define BACKUP_STATUS_RTC_BUSY_Msk             RTC_MAIN_STATUS_RTC_BUSY_Msk
#define BACKUP_STATUS_RTC_BUSY_Pos             RTC_MAIN_STATUS_RTC_BUSY_Pos
/* RTC_MAIN RTC_TIME */
#define BACKUP_RTC_TIME_RTC_SEC_Msk            RTC_MAIN_RTC_TIME_RTC_SEC_Msk
#define BACKUP_RTC_TIME_RTC_SEC_Pos            RTC_MAIN_RTC_TIME_RTC_SEC_Pos
#define BACKUP_RTC_TIME_RTC_MIN_Msk            RTC_MAIN_RTC_TIME_RTC_MIN_Msk
#define BACKUP_RTC_TIME_RTC_MIN_Pos            RTC_MAIN_RTC_TIME_RTC_MIN_Pos
#define BACKUP_RTC_TIME_RTC_HOUR_Msk           RTC_MAIN_RTC_TIME_RTC_HOUR_Msk
#define BACKUP_RTC_TIME_RTC_HOUR_Pos           RTC_MAIN_RTC_TIME_RTC_HOUR_Pos
#define BACKUP_RTC_TIME_RTC_DAY_Msk            RTC_MAIN_RTC_TIME_RTC_DAY_Msk
#define BACKUP_RTC_TIME_RTC_DAY_Pos            RTC_MAIN_RTC_TIME_RTC_DAY_Pos
#define BACKUP_RTC_TIME_CTRL_12HR_Msk          RTC_MAIN_RTC_TIME_CTRL_12HR_Msk
#define BACKUP_RTC_TIME_CTRL_12HR_Pos          RTC_MAIN_RTC_TIME_CTRL_12HR_Pos
/* RTC_MAIN RTC_DATE */
#define BACKUP_RTC_DATE_RTC_DATE_Msk           RTC_MAIN_RTC_DATE_RTC_DATE_Msk
#define BACKUP_RTC_DATE_RTC_DATE_Pos           RTC_MAIN_RTC_DATE_RTC_DATE_Pos
#define BACKUP_RTC_DATE_RTC_MON_Msk            RTC_MAIN_RTC_DATE_RTC_MON_Msk
#define BACKUP_RTC_DATE_RTC_MON_Pos            RTC_MAIN_RTC_DATE_RTC_MON_Pos
#define BACKUP_RTC_DATE_RTC_YEAR_Msk           RTC_MAIN_RTC_DATE_RTC_YEAR_Msk
#define BACKUP_RTC_DATE_RTC_YEAR_Pos           RTC_MAIN_RTC_DATE_RTC_YEAR_Pos
/* RTC_MAIN RTC_ALARM ALM_TIME */
#define BACKUP_ALM_TIME_ALM_SEC_Msk            RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_Msk
#define BACKUP_ALM_TIME_ALM_SEC_Pos            RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_Pos
#define BACKUP_ALM_TIME_ALM_SEC_EN_Msk         RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_EN_Msk
#define BACKUP_ALM_TIME_ALM_SEC_EN_Pos         RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_SEC_EN_Pos
#define BACKUP_ALM_TIME_ALM_MIN_Msk            RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_Msk
#define BACKUP_ALM_TIME_ALM_MIN_Pos            RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_Pos
#define BACKUP_ALM_TIME_ALM_MIN_EN_Msk         RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_EN_Msk
#define BACKUP_ALM_TIME_ALM_MIN_EN_Pos         RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_MIN_EN_Pos
#define BACKUP_ALM_TIME_ALM_HOUR_Msk           RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_Msk
#define BACKUP_ALM_TIME_ALM_HOUR_Pos           RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_Pos
#define BACKUP_ALM_TIME_ALM_HOUR_EN_Msk        RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_EN_Msk
#define BACKUP_ALM_TIME_ALM_HOUR_EN_Pos        RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_HOUR_EN_Pos
#define BACKUP_ALM_TIME_ALM_DAY_Msk            RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_Msk
#define BACKUP_ALM_TIME_ALM_DAY_Pos            RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_Pos
#define BACKUP_ALM_TIME_ALM_DAY_EN_Msk         RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_EN_Msk
#define BACKUP_ALM_TIME_ALM_DAY_EN_Pos         RTC_MAIN_RTC_ALARM_ALM_TIME_ALM_DAY_EN_Pos
/* RTC_MAIN RTC_ALARM ALM_DATE */
#define BACKUP_ALM_DATE_ALM_EN_Msk             RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_EN_Msk
#define BACKUP_ALM_DATE_ALM_EN_Pos             RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_EN_Pos
#define BACKUP_ALM_DATE_ALM_DATE_Msk           RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_Msk
#define BACKUP_ALM_DATE_ALM_DATE_Pos           RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_Pos
#define BACKUP_ALM_DATE_ALM_DATE_EN_Msk        RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_EN_Msk
#define BACKUP_ALM_DATE_ALM_DATE_EN_Pos        RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_DATE_EN_Pos
#define BACKUP_ALM_DATE_ALM_MON_Msk            RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_Msk
#define BACKUP_ALM_DATE_ALM_MON_Pos            RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_Pos
#define BACKUP_ALM_DATE_ALM_MON_EN_Msk         RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_EN_Msk
#define BACKUP_ALM_DATE_ALM_MON_EN_Pos         RTC_MAIN_RTC_ALARM_ALM_DATE_ALM_MON_EN_Pos

#define BACKUP_ALM1_TIME_ALM_SEC_Msk           BACKUP_ALM_TIME_ALM_SEC_Msk
#define BACKUP_ALM1_TIME_ALM_SEC_Pos           BACKUP_ALM_TIME_ALM_SEC_Pos
#define BACKUP_ALM1_TIME_ALM_SEC_EN_Msk        BACKUP_ALM_TIME_ALM_SEC_EN_Msk
#define BACKUP_ALM1_TIME_ALM_SEC_EN_Pos        BACKUP_ALM_TIME_ALM_SEC_EN_Pos
#define BACKUP_ALM1_TIME_ALM_MIN_Msk           BACKUP_ALM_TIME_ALM_MIN_Msk
#define BACKUP_ALM1_TIME_ALM_MIN_Pos           BACKUP_ALM_TIME_ALM_MIN_Pos
#define BACKUP_ALM1_TIME_ALM_MIN_EN_Msk        BACKUP_ALM_TIME_ALM_MIN_EN_Msk
#define BACKUP_ALM1_TIME_ALM_MIN_EN_Pos        BACKUP_ALM_TIME_ALM_MIN_EN_Pos
#define BACKUP_ALM1_TIME_ALM_HOUR_Msk          BACKUP_ALM_TIME_ALM_HOUR_Msk
#define BACKUP_ALM1_TIME_ALM_HOUR_Pos          BACKUP_ALM_TIME_ALM_HOUR_Pos
#define BACKUP_ALM1_TIME_ALM_HOUR_EN_Msk       BACKUP_ALM_TIME_ALM_HOUR_EN_Msk
#define BACKUP_ALM1_TIME_ALM_HOUR_EN_Pos       BACKUP_ALM_TIME_ALM_HOUR_EN_Pos
#define BACKUP_ALM1_TIME_ALM_DAY_Msk           BACKUP_ALM_TIME_ALM_DAY_Msk
#define BACKUP_ALM1_TIME_ALM_DAY_Pos           BACKUP_ALM_TIME_ALM_DAY_Pos
#define BACKUP_ALM1_TIME_ALM_DAY_EN_Msk        BACKUP_ALM_TIME_ALM_DAY_EN_Msk
#define BACKUP_ALM1_TIME_ALM_DAY_EN_Pos        BACKUP_ALM_TIME_ALM_DAY_EN_Pos

#define BACKUP_ALM1_DATE_ALM_EN_Msk            BACKUP_ALM_DATE_ALM_EN_Msk
#define BACKUP_ALM1_DATE_ALM_EN_Pos            BACKUP_ALM_DATE_ALM_EN_Pos
#define BACKUP_ALM1_DATE_ALM_DATE_Msk          BACKUP_ALM_DATE_ALM_DATE_Msk
#define BACKUP_ALM1_DATE_ALM_DATE_Pos          BACKUP_ALM_DATE_ALM_DATE_Pos
#define BACKUP_ALM1_DATE_ALM_DATE_EN_Msk       BACKUP_ALM_DATE_ALM_DATE_EN_Msk
#define BACKUP_ALM1_DATE_ALM_DATE_EN_Pos       BACKUP_ALM_DATE_ALM_DATE_EN_Pos
#define BACKUP_ALM1_DATE_ALM_MON_Msk           BACKUP_ALM_DATE_ALM_MON_Msk
#define BACKUP_ALM1_DATE_ALM_MON_Pos           BACKUP_ALM_DATE_ALM_MON_Pos
#define BACKUP_ALM1_DATE_ALM_MON_EN_Msk        BACKUP_ALM_DATE_ALM_MON_EN_Msk
#define BACKUP_ALM1_DATE_ALM_MON_EN_Pos        BACKUP_ALM_DATE_ALM_MON_EN_Pos

#define BACKUP_CLK_RTC                         (((RTC_MAIN_Type *) RTC_MAIN)->CLK_RTC_CONFIG)
#define BACKUP_RTC_RW                          (((RTC_MAIN_Type *) RTC_MAIN)->RTC_RW)
#define BACKUP_CAL_CTL                         (((RTC_MAIN_Type *) RTC_MAIN)->CAL_CTL)
#define BACKUP_STATUS                          (((RTC_MAIN_Type *) RTC_MAIN)->STATUS)
#define BACKUP_RTC_TIME                        (((RTC_MAIN_Type *) RTC_MAIN)->RTC_TIME)
#define BACKUP_RTC_DATE                        (((RTC_MAIN_Type *) RTC_MAIN)->RTC_DATE)
#define BACKUP_ALM1_TIME                       (((RTC_MAIN_RTC_ALARM_Type *) RTC_MAIN_RTC_ALARM0)->ALM_TIME)
#define BACKUP_ALM1_DATE                       (((RTC_MAIN_RTC_ALARM_Type *) RTC_MAIN_RTC_ALARM0)->ALM_DATE)
#define BACKUP_ALM2_TIME                       (((RTC_MAIN_RTC_ALARM_Type *) RTC_MAIN_RTC_ALARM1)->ALM_TIME)
#define BACKUP_ALM2_DATE                       (((RTC_MAIN_RTC_ALARM_Type *) RTC_MAIN_RTC_ALARM1)->ALM_DATE)
#define BACKUP_INTR                            (((RTC_MAIN_Type *) RTC_MAIN)->INTR)
#define BACKUP_INTR_SET                        (((RTC_MAIN_Type *) RTC_MAIN)->INTR_SET)
#define BACKUP_INTR_MASK                       (((RTC_MAIN_Type *) RTC_MAIN)->INTR_MASK)
#define BACKUP_INTR_MASKED                     (((RTC_MAIN_Type *) RTC_MAIN)->INTR_MASKED)

#define BACKUP_CTL                             (((WCO_MAIN_Type *) WCO_MAIN )-> CLK_WCO_CONFIG)
#define BACKUP_WCO_STATUS                      (((WCO_MAIN_Type *) WCO_MAIN )-> CLK_WCO_STATUS)

#define CY_SRSS_BACKUP_NUM_BREG                (SRSS_NUM_BREG0 + SRSS_NUM_BREG1 + SRSS_NUM_BREG2 + SRSS_NUM_BREG3)

/*******************************************************************************
*               TDM
*******************************************************************************/

#define TDM_STRUCT_Type                                 TDM_TDM_STRUCT_Type
#define TDM_TX_STRUCT_Type                              TDM_TDM_STRUCT_TDM_TX_STRUCT_Type
#define TDM_RX_STRUCT_Type                              TDM_TDM_STRUCT_TDM_RX_STRUCT_Type
#define TDM_STRUCT0                                     TDM0_TDM_STRUCT0
#define TDM_STRUCT1                                     TDM0_TDM_STRUCT1
#define TDM_STRUCT0_TX                                  TDM0_TDM_STRUCT0_TDM_TX_STRUCT
#define TDM_STRUCT1_TX                                  TDM0_TDM_STRUCT1_TDM_TX_STRUCT
#define TDM_STRUCT0_RX                                  TDM0_TDM_STRUCT0_TDM_RX_STRUCT
#define TDM_STRUCT1_RX                                  TDM0_TDM_STRUCT1_TDM_RX_STRUCT
#define TDM_STRUCT_TX_CTL(base)                         (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_CTL)
#define TDM_STRUCT_TX_IF_CTL(base)                      (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_IF_CTL)
#define TDM_STRUCT_TX_CH_CTL(base)                      (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_CH_CTL)
#define TDM_STRUCT_TX_TEST_CTL(base)                    (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_TEST_CTL)
#define TDM_STRUCT_TX_ROUTE_CTL(base)                   (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_ROUTE_CTL)
#define TDM_STRUCT_TX_FIFO_CTL(base)                    (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_FIFO_CTL)
#define TDM_STRUCT_TX_FIFO_STATUS(base)                 (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_FIFO_STATUS)
#define TDM_STRUCT_TX_FIFO_WR(base)                     (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->TX_FIFO_WR)
#define TDM_STRUCT_TX_INTR_TX(base)                     (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->INTR_TX)
#define TDM_STRUCT_TX_INTR_TX_SET(base)                 (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->INTR_TX_SET)
#define TDM_STRUCT_TX_INTR_TX_MASK(base)                (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->INTR_TX_MASK)
#define TDM_STRUCT_TX_INTR_TX_MASKED(base)              (((TDM_TDM_STRUCT_TDM_TX_STRUCT_Type *)(base))->INTR_TX_MASKED)

#define TDM_STRUCT_RX_CTL(base)                         (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_CTL)
#define TDM_STRUCT_RX_IF_CTL(base)                      (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_IF_CTL)
#define TDM_STRUCT_RX_CH_CTL(base)                      (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_CH_CTL)
#define TDM_STRUCT_RX_TEST_CTL(base)                    (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_TEST_CTL)
#define TDM_STRUCT_RX_ROUTE_CTL(base)                   (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_ROUTE_CTL)
#define TDM_STRUCT_RX_FIFO_CTL(base)                    (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_FIFO_CTL)
#define TDM_STRUCT_RX_FIFO_STATUS(base)                 (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_FIFO_STATUS)
#define TDM_STRUCT_RX_FIFO_RD(base)                     (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_FIFO_RD)
#define TDM_STRUCT_RX_FIFO_RD_SILENT(base)              (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->RX_FIFO_RD_SILENT)
#define TDM_STRUCT_RX_INTR_RX(base)                     (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->INTR_RX)
#define TDM_STRUCT_RX_INTR_RX_SET(base)                 (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->INTR_RX_SET)
#define TDM_STRUCT_RX_INTR_RX_MASK(base)                (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->INTR_RX_MASK)
#define TDM_STRUCT_RX_INTR_RX_MASKED(base)              (((TDM_TDM_STRUCT_TDM_RX_STRUCT_Type *)(base))->INTR_RX_MASKED)


/*******************************************************************************
*                PDM
*******************************************************************************/

#define PDM_PCM_CTL(base)                               (((PDM_Type*)(base))->CTL)
#define PDM_PCM_CTL_CLR(base)                           (((PDM_Type*)(base))->CTL_CLR)
#define PDM_PCM_CTL_SET(base)                           (((PDM_Type*)(base))->CTL_SET)
#define PDM_PCM_CLOCK_CTL(base)                         (((PDM_Type*)(base))->CLOCK_CTL)
#define PDM_PCM_ROUTE_CTL(base)                         (((PDM_Type*)(base))->ROUTE_CTL)
#define PDM_PCM_TEST_CTL(base)                          (((PDM_Type*)(base))->TEST_CTL)
#define PDM_PCM_FIR0_COEFF0(base)                       (((PDM_Type*)(base))->FIR0_COEFF0)
#define PDM_PCM_FIR0_COEFF1(base)                       (((PDM_Type*)(base))->FIR0_COEFF1)
#define PDM_PCM_FIR0_COEFF2(base)                       (((PDM_Type*)(base))->FIR0_COEFF2)
#define PDM_PCM_FIR0_COEFF3(base)                       (((PDM_Type*)(base))->FIR0_COEFF3)
#define PDM_PCM_FIR0_COEFF4(base)                       (((PDM_Type*)(base))->FIR0_COEFF4)
#define PDM_PCM_FIR0_COEFF5(base)                       (((PDM_Type*)(base))->FIR0_COEFF5)
#define PDM_PCM_FIR0_COEFF6(base)                       (((PDM_Type*)(base))->FIR0_COEFF6)
#define PDM_PCM_FIR0_COEFF7(base)                       (((PDM_Type*)(base))->FIR0_COEFF7)

#define PDM_PCM_FIR1_COEFF0(base)                       (((PDM_Type*)(base))->FIR1_COEFF0)
#define PDM_PCM_FIR1_COEFF1(base)                       (((PDM_Type*)(base))->FIR1_COEFF1)
#define PDM_PCM_FIR1_COEFF2(base)                       (((PDM_Type*)(base))->FIR1_COEFF2)
#define PDM_PCM_FIR1_COEFF3(base)                       (((PDM_Type*)(base))->FIR1_COEFF3)
#define PDM_PCM_FIR1_COEFF4(base)                       (((PDM_Type*)(base))->FIR1_COEFF4)
#define PDM_PCM_FIR1_COEFF5(base)                       (((PDM_Type*)(base))->FIR1_COEFF5)
#define PDM_PCM_FIR1_COEFF6(base)                       (((PDM_Type*)(base))->FIR1_COEFF6)
#define PDM_PCM_FIR1_COEFF7(base)                       (((PDM_Type*)(base))->FIR1_COEFF7)
#define PDM_PCM_FIR1_COEFF8(base)                       (((PDM_Type*)(base))->FIR1_COEFF8)
#define PDM_PCM_FIR1_COEFF9(base)                       (((PDM_Type*)(base))->FIR1_COEFF9)
#define PDM_PCM_FIR1_COEFF10(base)                      (((PDM_Type*)(base))->FIR1_COEFF10)
#define PDM_PCM_FIR1_COEFF11(base)                      (((PDM_Type*)(base))->FIR1_COEFF11)
#define PDM_PCM_FIR1_COEFF12(base)                      (((PDM_Type*)(base))->FIR1_COEFF12)
#define PDM_PCM_FIR1_COEFF13(base)                      (((PDM_Type*)(base))->FIR1_COEFF13)


#define PDM_PCM_CH_CTL(base, chnum)                     (((PDM_Type*)(base))->CH[chnum].CTL)
#define PDM_PCM_CH_IF_CTL(base, chnum)                  (((PDM_Type*)(base))->CH[chnum].IF_CTL)
#define PDM_PCM_CH_CIC_CTL(base, chnum)                 (((PDM_Type*)(base))->CH[chnum].CIC_CTL)
#define PDM_PCM_CH_FIR0_CTL(base, chnum)                (((PDM_Type*)(base))->CH[chnum].FIR0_CTL)
#define PDM_PCM_CH_FIR1_CTL(base, chnum)                (((PDM_Type*)(base))->CH[chnum].FIR1_CTL)
#define PDM_PCM_CH_DC_BLOCK_CTL(base, chnum)            (((PDM_Type*)(base))->CH[chnum].DC_BLOCK_CTL)
#define PDM_PCM_INTR_RX_MASK(base, chnum)               (((PDM_Type*)(base))->CH[chnum].INTR_RX_MASK)
#define PDM_PCM_INTR_RX_MASKED(base, chnum)             (((PDM_Type*)(base))->CH[chnum].INTR_RX_MASKED)
#define PDM_PCM_INTR_RX(base, chnum)                    (((PDM_Type*)(base))->CH[chnum].INTR_RX)
#define PDM_PCM_INTR_RX_SET(base, chnum)                (((PDM_Type*)(base))->CH[chnum].INTR_RX_SET)
#define PDM_PCM_RX_FIFO_STATUS(base, chnum)             (((PDM_Type*)(base))->CH[chnum].RX_FIFO_STATUS)
#define PDM_PCM_RX_FIFO_CTL(base, chnum)                (((PDM_Type*)(base))->CH[chnum].RX_FIFO_CTL)
#define PDM_PCM_RX_FIFO_RD(base, chnum)                 (((PDM_Type*)(base))->CH[chnum].RX_FIFO_RD)
#define PDM_PCM_RX_FIFO_RD_SILENT(base, chnum)          (((PDM_Type*)(base))->CH[chnum].RX_FIFO_RD_SILENT)

/*******************************************************************************
*               CRYPTO
*******************************************************************************/
#define CY_CRYPTO_V1                        (0U)
typedef CRYPTO_V2_Type                      CRYPTO_Type;

/* The CRYPTO internal-memory buffer-size in 32-bit words. */
#define CY_CRYPTO_MEM_BUFF_SIZE_U32         (1024U)

/* Redirect to Crypto IP macros. Crypto IP macros don't have CPUSS_ prefix */
#define CPUSS_CRYPTO_ECC_PRESENT CRYPTO_ECC_PRESENT
#define CPUSS_CRYPTO_ECC_ADDR_PRESENT CRYPTO_ECC_ADDR_PRESENT
#define CPUSS_CRYPTO_AES CRYPTO_AES
#define CPUSS_CRYPTO_DES CRYPTO_DES
#define CPUSS_CRYPTO_CHACHA CRYPTO_CHACHA
#define CPUSS_CRYPTO_PR CRYPTO_PR
#define CPUSS_CRYPTO_SHA1 CRYPTO_SHA1
#define CPUSS_CRYPTO_SHA2 CRYPTO_SHA2
#define CPUSS_CRYPTO_SHA3 CRYPTO_SHA3
#define CPUSS_CRYPTO_CRC CRYPTO_CRC
#define CPUSS_CRYPTO_TR CRYPTO_TR
#define CPUSS_CRYPTO_VU CRYPTO_VU
#define CPUSS_CRYPTO_GCM CRYPTO_GCM

/* Syscall handler is placed at fixed address in S RT Services code */
#ifndef IFX_SE_SYSCALL_HANDLER_ADDR
#define IFX_SE_SYSCALL_HANDLER_ADDR    0x1200a3a5u
#endif 

/*******************************************************************************
*                Low-Power Optimization Registers
*******************************************************************************/

/* WCO_AUX.CLK_WCO_TEST: WCO_TEST_SEL=8 disables ECO auxiliary switch */
#define SRSS_CLK_WCO_TEST                       (0x5C402A00UL)
#define SRSS_CLK_WCO_TEST_ECO_AUX_DIS          (0x00080000UL)

/* COREANA_AUX_HV.PWR_TRIM_BOD_CTL: duty-cycle BOD in deepsleep
 * BOD_DS_DC_OFF[26:24]=6 (DCOFF512: BOD off 512 clk_lf cycles),
 * all other fields at reset defaults */
#define SRSS_PWR_TRIM_BOD_CTL                   (0x5C402300UL)
#define SRSS_PWR_TRIM_BOD_CTL_LP_MODE           (0x16080408UL)

#define CY_GPIO_IS_IOSS_GPIO(baseAddress)       (false)

typedef GPIO_PRT_Type  CY_GPIO_IOCL_PRT_Type;

#endif /* CY_DEVICE_H_ */

/* [] END OF FILE */
