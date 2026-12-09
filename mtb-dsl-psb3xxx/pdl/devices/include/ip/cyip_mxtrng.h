/***************************************************************************//**
* MXTRNG IP definitions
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

#ifndef _CYIP_MXTRNG_H_
#define _CYIP_MXTRNG_H_

#include "cyip_headers.h"

/*******************************************************************************
*                                    MXTRNG
*******************************************************************************/

#define MXTRNG_USERNORMAL_SECTION_SIZE          0x00000800UL
#define MXTRNG_USERSECURE_SECTION_SIZE          0x00000800UL
#define MXTRNG_SECTION_SIZE                     0x00002000UL

/**
  * \brief Status and data registers (MXTRNG_USERNORMAL)
  */
typedef struct {
  __IOM uint32_t CTL;                           /*!< 0x00000000 RNG Control Register */
   __IM uint32_t RESERVED[127];
  __IOM uint32_t INTR;                          /*!< 0x00000200 RNG Interrupt Register */
  __IOM uint32_t INTR_SET;                      /*!< 0x00000204 RNG Set Interrupt Register */
  __IOM uint32_t INTR_MASK;                     /*!< 0x00000208 RNG Mask Interrupt Register */
   __IM uint32_t INTR_MASKED;                   /*!< 0x0000020C RNG Masked Interrupt Register */
  __IOM uint32_t TRMASK;                        /*!< 0x00000210 RNG Transfer Mask Register */
  __IOM uint32_t QCHAN_CTL;                     /*!< 0x00000214 RNG q-channel Control Register */
   __IM uint32_t RESERVED1[258];
  __IOM uint32_t DBG;                           /*!< 0x00000620 RNG Debug Register */
   __IM uint32_t RESERVED2[119];
} MXTRNG_USERNORMAL_Type;                       /*!< Size = 2048 (0x800) */

/**
  * \brief Status and data registers, secure (MXTRNG_USERSECURE)
  */
typedef struct {
   __IM uint32_t RESERVED;
   __IM uint32_t RAND;                          /*!< 0x00000004 RNG Random Data Register */
   __IM uint32_t RAND_RR;                       /*!< 0x00000008 RNG Random Data Redundancy Register */
   __IM uint32_t RESERVED1[8];
   __IM uint32_t STAT;                          /*!< 0x0000002C RNG Status Register */
   __IM uint32_t RESERVED2[7];
  __IOM uint32_t OST;                           /*!< 0x0000004C RNG Online Self-test Register */
   __IM uint32_t RESERVED3[492];
} MXTRNG_USERSECURE_Type;                       /*!< Size = 2048 (0x800) */

/**
  * \brief MXTRNG
  */
typedef struct {
        MXTRNG_USERNORMAL_Type USERNORMAL;      /*!< 0x00000000 Status and data registers */
   __IM uint32_t RESERVED[512];
        MXTRNG_USERSECURE_Type USERSECURE;      /*!< 0x00001000 Status and data registers, secure */
} MXTRNG_Type;                                  /*!< Size = 6144 (0x1800) */


/* MXTRNG_USERNORMAL.CTL */
#define MXTRNG_USERNORMAL_CTL_CLEAR_ERR_Pos     0UL
#define MXTRNG_USERNORMAL_CTL_CLEAR_ERR_Msk     0x1UL
#define MXTRNG_USERNORMAL_CTL_ENABLED_Pos       31UL
#define MXTRNG_USERNORMAL_CTL_ENABLED_Msk       0x80000000UL
/* MXTRNG_USERNORMAL.INTR */
#define MXTRNG_USERNORMAL_INTR_RNG_INTR_Pos     0UL
#define MXTRNG_USERNORMAL_INTR_RNG_INTR_Msk     0x1UL
/* MXTRNG_USERNORMAL.INTR_SET */
#define MXTRNG_USERNORMAL_INTR_SET_RNG_INTR_Pos 0UL
#define MXTRNG_USERNORMAL_INTR_SET_RNG_INTR_Msk 0x1UL
/* MXTRNG_USERNORMAL.INTR_MASK */
#define MXTRNG_USERNORMAL_INTR_MASK_RNG_INTR_Pos 0UL
#define MXTRNG_USERNORMAL_INTR_MASK_RNG_INTR_Msk 0x1UL
/* MXTRNG_USERNORMAL.INTR_MASKED */
#define MXTRNG_USERNORMAL_INTR_MASKED_RNG_INTR_Pos 0UL
#define MXTRNG_USERNORMAL_INTR_MASKED_RNG_INTR_Msk 0x1UL
/* MXTRNG_USERNORMAL.TRMASK */
#define MXTRNG_USERNORMAL_TRMASK_VALUE_Pos      0UL
#define MXTRNG_USERNORMAL_TRMASK_VALUE_Msk      0xFFFFFFFFUL
/* MXTRNG_USERNORMAL.QCHAN_CTL */
#define MXTRNG_USERNORMAL_QCHAN_CTL_QDENY_RESP_Pos 0UL
#define MXTRNG_USERNORMAL_QCHAN_CTL_QDENY_RESP_Msk 0x1UL
#define MXTRNG_USERNORMAL_QCHAN_CTL_QDENY_STATUS_Pos 1UL
#define MXTRNG_USERNORMAL_QCHAN_CTL_QDENY_STATUS_Msk 0x2UL
/* MXTRNG_USERNORMAL.DBG */
#define MXTRNG_USERNORMAL_DBG_TRIG_ERR_ENTROPY_Pos 0UL
#define MXTRNG_USERNORMAL_DBG_TRIG_ERR_ENTROPY_Msk 0x1UL
#define MXTRNG_USERNORMAL_DBG_LOAD_SEED_Pos     1UL
#define MXTRNG_USERNORMAL_DBG_LOAD_SEED_Msk     0x2UL
#define MXTRNG_USERNORMAL_DBG_SEED_Pos          16UL
#define MXTRNG_USERNORMAL_DBG_SEED_Msk          0xFFFF0000UL


/* MXTRNG_USERSECURE.RAND */
#define MXTRNG_USERSECURE_RAND_DATA_Pos         0UL
#define MXTRNG_USERSECURE_RAND_DATA_Msk         0xFFFFFFFFUL
/* MXTRNG_USERSECURE.RAND_RR */
#define MXTRNG_USERSECURE_RAND_RR_DATA_Pos      0UL
#define MXTRNG_USERSECURE_RAND_RR_DATA_Msk      0xFFFFFFFFUL
/* MXTRNG_USERSECURE.STAT */
#define MXTRNG_USERSECURE_STAT_DTA_RDY_Pos      0UL
#define MXTRNG_USERSECURE_STAT_DTA_RDY_Msk      0x1UL
#define MXTRNG_USERSECURE_STAT_STATE_Pos        1UL
#define MXTRNG_USERSECURE_STAT_STATE_Msk        0x6UL
#define MXTRNG_USERSECURE_STAT_ERR_APT_Pos      4UL
#define MXTRNG_USERSECURE_STAT_ERR_APT_Msk      0x10UL
#define MXTRNG_USERSECURE_STAT_ERR_TOT_Pos      5UL
#define MXTRNG_USERSECURE_STAT_ERR_TOT_Msk      0x20UL
/* MXTRNG_USERSECURE.OST */
#define MXTRNG_USERSECURE_OST_SELECT_Pos        0UL
#define MXTRNG_USERSECURE_OST_SELECT_Msk        0x7UL


#endif /* _CYIP_MXTRNG_H_ */


/* [] END OF FILE */
