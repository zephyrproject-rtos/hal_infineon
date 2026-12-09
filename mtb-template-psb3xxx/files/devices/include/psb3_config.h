/***************************************************************************//**
* PSB3 device configuration header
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

#ifndef _PSB3_CONFIG_H_
#define _PSB3_CONFIG_H_

/* Clock Connections */
typedef enum
{
    PCLK_DEBUG600_CLOCK_TRACE_IN    = 0x0000u,  /* debug600.clock_trace_in */
    PCLK_SMIF_CLK_IF                = 0x0100u,  /* smif.clk_if */
    PCLK_SMIF_CLK_MEM               = 0x0101u,  /* smif.clk_mem */
    PCLK_SMIF_CLK_FAST              = 0x0102u,  /* smif.clk_fast */
    PCLK_SMIF_CLK_SLOW              = 0x0103u,  /* smif.clk_slow */
    PCLK_SCB0_CLOCK_SCB_EN          = 0x0200u,  /* scb[0].clock_scb_en */
    PCLK_SCB1_CLOCK_SCB_EN          = 0x0201u,  /* scb[1].clock_scb_en */
    PCLK_SCB2_CLOCK_SCB_EN          = 0x0202u,  /* scb[2].clock_scb_en */
    PCLK_SCB3_CLOCK_SCB_EN          = 0x0203u,  /* scb[3].clock_scb_en */
    PCLK_SCB4_CLOCK_SCB_EN          = 0x0204u,  /* scb[4].clock_scb_en */
    PCLK_TCPWM0_CLOCK_COUNTER_EN0   = 0x0205u,  /* tcpwm[0].clock_counter_en[0] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN1   = 0x0206u,  /* tcpwm[0].clock_counter_en[1] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN256 = 0x0207u,  /* tcpwm[0].clock_counter_en[256] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN257 = 0x0208u,  /* tcpwm[0].clock_counter_en[257] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN258 = 0x0209u,  /* tcpwm[0].clock_counter_en[258] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN259 = 0x020Au,  /* tcpwm[0].clock_counter_en[259] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN260 = 0x020Bu,  /* tcpwm[0].clock_counter_en[260] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN261 = 0x020Cu,  /* tcpwm[0].clock_counter_en[261] */
    PCLK_TCPWM0_CLOCK_COUNTER_EN262 = 0x020Du,  /* tcpwm[0].clock_counter_en[262] */
    PCLK_CANFD0_CLOCK_CAN_EN0       = 0x020Eu,  /* canfd[0].clock_can_en[0] */
    PCLK_CANFD0_CLOCK_CAN_EN1       = 0x020Fu,  /* canfd[0].clock_can_en[1] */
    PCLK_TDM0_CLK_IF_SRSS0          = 0x0300u,  /* tdm[0].clk_if_srss[0] */
    PCLK_PDM0_CLK_IF_SRSS           = 0x0301u   /* pdm[0].clk_if_srss */
} en_clk_dst_t;

/* Peripheral Group */
typedef enum
{
    PERI_0_GROUP_0                  = 0x0000u,  /* SYS_MMIO0 */
    PERI_0_GROUP_1                  = 0x0001u,  /* SYS_MMIO1 */
    PERI_0_GROUP_2                  = 0x0002u,  /* SYS_MMIO2 */
    PERI_0_GROUP_3                  = 0x0003u,  /* SYS_MMIO3 */
    PERI_0_GROUP_4                  = 0x0004u   /* SYS_MMIO4 */
} en_peri_grp_t;

/* Trigger Group */
/* This section contains the enums related to the Trigger multiplexer (TrigMux) driver.
* Refer to the Cypress Peripheral Driver Library Documentation, section Trigger multiplexer (TrigMux) -> Enumerated Types for details.
*/
/* Trigger Group Inputs */
/* Trigger Input Group 0 - P-DMA0 Request Assignments */
typedef enum
{
    TRIG_IN_MUX_0_PDMA0_TR_OUT0     = 0x00000001u, /* m33syscpuss.dw0_tr_out[0] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT1     = 0x00000002u, /* m33syscpuss.dw0_tr_out[1] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT2     = 0x00000003u, /* m33syscpuss.dw0_tr_out[2] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT3     = 0x00000004u, /* m33syscpuss.dw0_tr_out[3] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT4     = 0x00000005u, /* m33syscpuss.dw0_tr_out[4] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT5     = 0x00000006u, /* m33syscpuss.dw0_tr_out[5] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT6     = 0x00000007u, /* m33syscpuss.dw0_tr_out[6] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT7     = 0x00000008u, /* m33syscpuss.dw0_tr_out[7] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT8     = 0x00000009u, /* m33syscpuss.dw0_tr_out[8] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT9     = 0x0000000Au, /* m33syscpuss.dw0_tr_out[9] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT10    = 0x0000000Bu, /* m33syscpuss.dw0_tr_out[10] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT11    = 0x0000000Cu, /* m33syscpuss.dw0_tr_out[11] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT12    = 0x0000000Du, /* m33syscpuss.dw0_tr_out[12] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT13    = 0x0000000Eu, /* m33syscpuss.dw0_tr_out[13] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT14    = 0x0000000Fu, /* m33syscpuss.dw0_tr_out[14] */
    TRIG_IN_MUX_0_PDMA0_TR_OUT15    = 0x00000010u, /* m33syscpuss.dw0_tr_out[15] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT0     = 0x00000011u, /* iocl.tr_io_input[0] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT1     = 0x00000012u, /* iocl.tr_io_input[1] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT2     = 0x00000013u, /* iocl.tr_io_input[2] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT3     = 0x00000014u, /* iocl.tr_io_input[3] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT4     = 0x00000015u, /* iocl.tr_io_input[4] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT5     = 0x00000016u, /* iocl.tr_io_input[5] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT6     = 0x00000017u, /* iocl.tr_io_input[6] */
    TRIG_IN_MUX_0_HSIOM_TR_OUT7     = 0x00000018u, /* iocl.tr_io_input[7] */
    TRIG_IN_MUX_0_DEBUG600_CTI_TR_OUT0 = 0x00000019u, /* debug600.cti_tr_out[0] */
    TRIG_IN_MUX_0_DEBUG600_CTI_TR_OUT1 = 0x0000001Au, /* debug600.cti_tr_out[1] */
    TRIG_IN_MUX_0_CAN0_TT_TR_OUT0   = 0x0000001Bu, /* canfd[0].tr_tmp_rtp_out[0] */
    TRIG_IN_MUX_0_CAN0_TT_TR_OUT1   = 0x0000001Cu, /* canfd[0].tr_tmp_rtp_out[1] */
    TRIG_IN_MUX_0_M33SYSCPUSS_TR_FAULT0 = 0x0000001Du, /* m33syscpuss.tr_fault[0] */
    TRIG_IN_MUX_0_M33SYSCPUSS_TR_FAULT1 = 0x0000001Eu, /* m33syscpuss.tr_fault[1] */
    TRIG_IN_MUX_0_M33SYSCPUSS_TR_FAULT2 = 0x0000001Fu, /* m33syscpuss.tr_fault[2] */
    TRIG_IN_MUX_0_CAN0_FIFO0_TR_OUT0 = 0x00000020u, /* canfd[0].tr_fifo0[0] */
    TRIG_IN_MUX_0_CAN0_FIFO0_TR_OUT1 = 0x00000021u, /* canfd[0].tr_fifo0[1] */
    TRIG_IN_MUX_0_CAN0_FIFO1_TR_OUT0 = 0x00000022u, /* canfd[0].tr_fifo1[0] */
    TRIG_IN_MUX_0_CAN0_FIFO1_TR_OUT1 = 0x00000023u, /* canfd[0].tr_fifo1[1] */
    TRIG_IN_MUX_0_CAN0_DBG_TR_OUT0  = 0x00000024u, /* canfd[0].tr_dbg_dma_req[0] */
    TRIG_IN_MUX_0_CAN0_DBG_TR_OUT1  = 0x00000025u, /* canfd[0].tr_dbg_dma_req[1] */
    TRIG_IN_MUX_0_TCPWM0_TR_OUT00   = 0x00000026u, /* tcpwm[0].tr_out0[0] */
    TRIG_IN_MUX_0_TCPWM0_TR_OUT10   = 0x00000027u, /* tcpwm[0].tr_out1[0] */
    TRIG_IN_MUX_0_TCPWM0_TR_OUT01   = 0x00000028u, /* tcpwm[0].tr_out0[1] */
    TRIG_IN_MUX_0_TCPWM0_TR_OUT11   = 0x00000029u, /* tcpwm[0].tr_out1[1] */
    TRIG_IN_MUX_0_ASAR_PULSE_OUT0   = 0x0000002Au, /* asar.tr_asar_pulse_out[0] */
    TRIG_IN_MUX_0_ASAR_PULSE_OUT1   = 0x0000002Bu, /* asar.tr_asar_pulse_out[1] */
    TRIG_IN_MUX_0_ASAR_PULSE_OUT2   = 0x0000002Cu, /* asar.tr_asar_pulse_out[2] */
    TRIG_IN_MUX_0_ASAR_PULSE_OUT3   = 0x0000002Du, /* asar.tr_asar_pulse_out[3] */
    TRIG_IN_MUX_0_ASAR_LEVEL_OUT0   = 0x0000002Eu, /* asar.tr_asar_level_out[0] */
    TRIG_IN_MUX_0_ASAR_LEVEL_OUT1   = 0x0000002Fu, /* asar.tr_asar_level_out[1] */
    TRIG_IN_MUX_0_ASAR_LEVEL_OUT2   = 0x00000030u, /* asar.tr_asar_level_out[2] */
    TRIG_IN_MUX_0_ASAR_LEVEL_OUT3   = 0x00000031u, /* asar.tr_asar_level_out[3] */
    TRIG_IN_MUX_0_ASAR_FIFO_LEVEL_OUT0 = 0x00000032u, /* asar.tr_asar_fifo_level_out[0] */
    TRIG_IN_MUX_0_ASAR_FIFO_LEVEL_OUT1 = 0x00000033u, /* asar.tr_asar_fifo_level_out[1] */
    TRIG_IN_MUX_0_ASAR_FIFO_LEVEL_OUT2 = 0x00000034u, /* asar.tr_asar_fifo_level_out[2] */
    TRIG_IN_MUX_0_ASAR_FIFO_LEVEL_OUT3 = 0x00000035u, /* asar.tr_asar_fifo_level_out[3] */
    TRIG_IN_MUX_0_PDM_TX_RX_REQ0    = 0x00000036u, /* pdm.tr_rx_req[0] */
    TRIG_IN_MUX_0_PDM_TX_RX_REQ1    = 0x00000037u, /* pdm.tr_rx_req[1] */
    TRIG_IN_MUX_0_I2S_TDM_TX0       = 0x00000038u, /* tdm.tr_tx_req[0] */
    TRIG_IN_MUX_0_I2S_TDM_RX0       = 0x00000039u, /* tdm.tr_rx_req[0] */
    TRIG_IN_MUX_0_SMIF_TX           = 0x0000003Au, /* smif.tr_tx_req */
    TRIG_IN_MUX_0_SMIF_RX           = 0x0000003Bu /* smif.tr_rx_req */
} en_trig_input_pdma0_tr_t;

/* Trigger Input Group 1 - TCPWM0 trigger multiplexer */
typedef enum
{
    TRIG_IN_MUX_1_PDMA0_TR_OUT0     = 0x00000101u, /* m33syscpuss.dw0_tr_out[0] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT1     = 0x00000102u, /* m33syscpuss.dw0_tr_out[1] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT2     = 0x00000103u, /* m33syscpuss.dw0_tr_out[2] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT3     = 0x00000104u, /* m33syscpuss.dw0_tr_out[3] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT4     = 0x00000105u, /* m33syscpuss.dw0_tr_out[4] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT5     = 0x00000106u, /* m33syscpuss.dw0_tr_out[5] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT6     = 0x00000107u, /* m33syscpuss.dw0_tr_out[6] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT7     = 0x00000108u, /* m33syscpuss.dw0_tr_out[7] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT8     = 0x00000109u, /* m33syscpuss.dw0_tr_out[8] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT9     = 0x0000010Au, /* m33syscpuss.dw0_tr_out[9] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT10    = 0x0000010Bu, /* m33syscpuss.dw0_tr_out[10] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT11    = 0x0000010Cu, /* m33syscpuss.dw0_tr_out[11] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT12    = 0x0000010Du, /* m33syscpuss.dw0_tr_out[12] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT13    = 0x0000010Eu, /* m33syscpuss.dw0_tr_out[13] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT14    = 0x0000010Fu, /* m33syscpuss.dw0_tr_out[14] */
    TRIG_IN_MUX_1_PDMA0_TR_OUT15    = 0x00000110u, /* m33syscpuss.dw0_tr_out[15] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT00   = 0x00000111u, /* tcpwm[0].tr_out0[0] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT10   = 0x00000112u, /* tcpwm[0].tr_out1[0] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT01   = 0x00000113u, /* tcpwm[0].tr_out0[1] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT11   = 0x00000114u, /* tcpwm[0].tr_out1[1] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0256 = 0x00000115u, /* tcpwm[0].tr_out0[256] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1256 = 0x00000116u, /* tcpwm[0].tr_out1[256] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0257 = 0x00000117u, /* tcpwm[0].tr_out0[257] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1257 = 0x00000118u, /* tcpwm[0].tr_out1[257] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0258 = 0x00000119u, /* tcpwm[0].tr_out0[258] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1258 = 0x0000011Au, /* tcpwm[0].tr_out1[258] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0259 = 0x0000011Bu, /* tcpwm[0].tr_out0[259] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1259 = 0x0000011Cu, /* tcpwm[0].tr_out1[259] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0260 = 0x0000011Du, /* tcpwm[0].tr_out0[260] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1260 = 0x0000011Eu, /* tcpwm[0].tr_out1[260] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0261 = 0x0000011Fu, /* tcpwm[0].tr_out0[261] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1261 = 0x00000120u, /* tcpwm[0].tr_out1[261] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT0262 = 0x00000121u, /* tcpwm[0].tr_out0[262] */
    TRIG_IN_MUX_1_TCPWM0_TR_OUT1262 = 0x00000122u, /* tcpwm[0].tr_out1[262] */
    TRIG_IN_MUX_1_SCB_TX0           = 0x00000123u, /* scb[0].tr_tx_req */
    TRIG_IN_MUX_1_SCB_RX0           = 0x00000124u, /* scb[0].tr_rx_req */
    TRIG_IN_MUX_1_SCB_I2C_SCL0      = 0x00000125u, /* scb[0].tr_i2c_scl_filtered */
    TRIG_IN_MUX_1_SCB_TX1           = 0x00000126u, /* scb[1].tr_tx_req */
    TRIG_IN_MUX_1_SCB_RX1           = 0x00000127u, /* scb[1].tr_rx_req */
    TRIG_IN_MUX_1_SCB_I2C_SCL1      = 0x00000128u, /* scb[1].tr_i2c_scl_filtered */
    TRIG_IN_MUX_1_SCB_TX2           = 0x00000129u, /* scb[2].tr_tx_req */
    TRIG_IN_MUX_1_SCB_RX2           = 0x0000012Au, /* scb[2].tr_rx_req */
    TRIG_IN_MUX_1_SCB_I2C_SCL2      = 0x0000012Bu, /* scb[2].tr_i2c_scl_filtered */
    TRIG_IN_MUX_1_SCB_TX3           = 0x0000012Cu, /* scb[3].tr_tx_req */
    TRIG_IN_MUX_1_SCB_RX3           = 0x0000012Du, /* scb[3].tr_rx_req */
    TRIG_IN_MUX_1_SCB_I2C_SCL3      = 0x0000012Eu, /* scb[3].tr_i2c_scl_filtered */
    TRIG_IN_MUX_1_SCB_TX4           = 0x0000012Fu, /* scb[4].tr_tx_req */
    TRIG_IN_MUX_1_SCB_RX4           = 0x00000130u, /* scb[4].tr_rx_req */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT0 = 0x00000131u, /* iocl.tr_io_input[0] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT1 = 0x00000132u, /* iocl.tr_io_input[1] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT2 = 0x00000133u, /* iocl.tr_io_input[2] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT3 = 0x00000134u, /* iocl.tr_io_input[3] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT4 = 0x00000135u, /* iocl.tr_io_input[4] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT5 = 0x00000136u, /* iocl.tr_io_input[5] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT6 = 0x00000137u, /* iocl.tr_io_input[6] */
    TRIG_IN_MUX_1_PERI0_HSIOM_TR_OUT7 = 0x00000138u, /* iocl.tr_io_input[7] */
    TRIG_IN_MUX_1_CTI_TR_OUT0       = 0x00000139u, /* debug600.cti_tr_out[0] */
    TRIG_IN_MUX_1_CTI_TR_OUT1       = 0x0000013Au, /* debug600.cti_tr_out[1] */
    TRIG_IN_MUX_1_CANFD_TT_TR_OUT0  = 0x0000013Bu, /* canfd[0].tr_tmp_rtp_out[0] */
    TRIG_IN_MUX_1_CANFD_TT_TR_OUT1  = 0x0000013Cu, /* canfd[0].tr_tmp_rtp_out[1] */
    TRIG_IN_MUX_1_SMIF_TX           = 0x0000013Du, /* smif.tr_tx_req */
    TRIG_IN_MUX_1_SMIF_RX           = 0x0000013Eu, /* smif.tr_rx_req */
    TRIG_IN_MUX_1_ASAR_PULSE_OUT0   = 0x0000013Fu, /* asar.tr_asar_pulse_out[0] */
    TRIG_IN_MUX_1_ASAR_PULSE_OUT1   = 0x00000140u, /* asar.tr_asar_pulse_out[1] */
    TRIG_IN_MUX_1_ASAR_PULSE_OUT2   = 0x00000141u, /* asar.tr_asar_pulse_out[2] */
    TRIG_IN_MUX_1_ASAR_PULSE_OUT3   = 0x00000142u, /* asar.tr_asar_pulse_out[3] */
    TRIG_IN_MUX_1_ASAR_LEVEL_OUT0   = 0x00000143u, /* asar.tr_asar_level_out[0] */
    TRIG_IN_MUX_1_ASAR_LEVEL_OUT1   = 0x00000144u, /* asar.tr_asar_level_out[1] */
    TRIG_IN_MUX_1_ASAR_LEVEL_OUT2   = 0x00000145u, /* asar.tr_asar_level_out[2] */
    TRIG_IN_MUX_1_ASAR_LEVEL_OUT3   = 0x00000146u, /* asar.tr_asar_level_out[3] */
    TRIG_IN_MUX_1_ASAR_FIFO_LEVEL_OUT0 = 0x00000147u, /* asar.tr_asar_fifo_level_out[0] */
    TRIG_IN_MUX_1_ASAR_FIFO_LEVEL_OUT1 = 0x00000148u, /* asar.tr_asar_fifo_level_out[1] */
    TRIG_IN_MUX_1_ASAR_FIFO_LEVEL_OUT2 = 0x00000149u, /* asar.tr_asar_fifo_level_out[2] */
    TRIG_IN_MUX_1_ASAR_FIFO_LEVEL_OUT3 = 0x0000014Au, /* asar.tr_asar_fifo_level_out[3] */
    TRIG_IN_MUX_1_PDM_TX_RX_REQ0    = 0x0000014Bu, /* pdm.tr_rx_req[0] */
    TRIG_IN_MUX_1_PDM_TX_RX_REQ1    = 0x0000014Cu, /* pdm.tr_rx_req[1] */
    TRIG_IN_MUX_1_I2S_TDM_TX0       = 0x0000014Du, /* tdm.tr_tx_req[0] */
    TRIG_IN_MUX_1_I2S_TDM_RX0       = 0x0000014Eu, /* tdm.tr_rx_req[0] */
    TRIG_IN_MUX_1_PDM_RX_REQ_ALL    = 0x0000014Fu /* pdm.tr_rx_req_all */
} en_trig_input_tcpwm0_t;

/* Trigger Input Group 2 -  */
typedef enum
{
    TRIG_IN_MUX_2_CAN0_DBG_TR_OUT0  = 0x00000201u, /* canfd[0].tr_dbg_dma_req[0] */
    TRIG_IN_MUX_2_CAN0_DBG_TR_OUT1  = 0x00000202u, /* canfd[0].tr_dbg_dma_req[1] */
    TRIG_IN_MUX_2_CAN0_FIFO0_TR_OUT0 = 0x00000203u, /* canfd[0].tr_fifo0[0] */
    TRIG_IN_MUX_2_CAN0_FIFO0_TR_OUT1 = 0x00000204u, /* canfd[0].tr_fifo0[1] */
    TRIG_IN_MUX_2_CAN0_FIFO1_TR_OUT0 = 0x00000205u, /* canfd[0].tr_fifo1[0] */
    TRIG_IN_MUX_2_CAN0_FIFO1_TR_OUT1 = 0x00000206u, /* canfd[0].tr_fifo1[1] */
    TRIG_IN_MUX_2_CAN0_TT_TR_OUT0   = 0x00000207u, /* canfd[0].tr_tmp_rtp_out[0] */
    TRIG_IN_MUX_2_CAN0_TT_TR_OUT1   = 0x00000208u, /* canfd[0].tr_tmp_rtp_out[1] */
    TRIG_IN_MUX_2_M33SYSCPUSS_TR_FAULT0 = 0x00000209u, /* m33syscpuss.tr_fault[0] */
    TRIG_IN_MUX_2_M33SYSCPUSS_TR_FAULT1 = 0x0000020Au, /* m33syscpuss.tr_fault[1] */
    TRIG_IN_MUX_2_M33SYSCPUSS_TR_FAULT2 = 0x0000020Bu, /* m33syscpuss.tr_fault[2] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT0     = 0x0000020Cu, /* iocl.tr_io_input[0] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT1     = 0x0000020Du, /* iocl.tr_io_input[1] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT2     = 0x0000020Eu, /* iocl.tr_io_input[2] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT3     = 0x0000020Fu, /* iocl.tr_io_input[3] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT4     = 0x00000210u, /* iocl.tr_io_input[4] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT5     = 0x00000211u, /* iocl.tr_io_input[5] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT6     = 0x00000212u, /* iocl.tr_io_input[6] */
    TRIG_IN_MUX_2_HSIOM_TR_OUT7     = 0x00000213u, /* iocl.tr_io_input[7] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT0     = 0x00000214u, /* m33syscpuss.dw0_tr_out[0] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT1     = 0x00000215u, /* m33syscpuss.dw0_tr_out[1] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT2     = 0x00000216u, /* m33syscpuss.dw0_tr_out[2] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT3     = 0x00000217u, /* m33syscpuss.dw0_tr_out[3] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT4     = 0x00000218u, /* m33syscpuss.dw0_tr_out[4] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT5     = 0x00000219u, /* m33syscpuss.dw0_tr_out[5] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT6     = 0x0000021Au, /* m33syscpuss.dw0_tr_out[6] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT7     = 0x0000021Bu, /* m33syscpuss.dw0_tr_out[7] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT8     = 0x0000021Cu, /* m33syscpuss.dw0_tr_out[8] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT9     = 0x0000021Du, /* m33syscpuss.dw0_tr_out[9] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT10    = 0x0000021Eu, /* m33syscpuss.dw0_tr_out[10] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT11    = 0x0000021Fu, /* m33syscpuss.dw0_tr_out[11] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT12    = 0x00000220u, /* m33syscpuss.dw0_tr_out[12] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT13    = 0x00000221u, /* m33syscpuss.dw0_tr_out[13] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT14    = 0x00000222u, /* m33syscpuss.dw0_tr_out[14] */
    TRIG_IN_MUX_2_PDMA0_TR_OUT15    = 0x00000223u, /* m33syscpuss.dw0_tr_out[15] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT00   = 0x00000224u, /* tcpwm[0].tr_out0[0] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT10   = 0x00000225u, /* tcpwm[0].tr_out1[0] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT01   = 0x00000226u, /* tcpwm[0].tr_out0[1] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT11   = 0x00000227u, /* tcpwm[0].tr_out1[1] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0256 = 0x00000228u, /* tcpwm[0].tr_out0[256] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1256 = 0x00000229u, /* tcpwm[0].tr_out1[256] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0257 = 0x0000022Au, /* tcpwm[0].tr_out0[257] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1257 = 0x0000022Bu, /* tcpwm[0].tr_out1[257] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0258 = 0x0000022Cu, /* tcpwm[0].tr_out0[258] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1258 = 0x0000022Du, /* tcpwm[0].tr_out1[258] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0259 = 0x0000022Eu, /* tcpwm[0].tr_out0[259] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1259 = 0x0000022Fu, /* tcpwm[0].tr_out1[259] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0260 = 0x00000230u, /* tcpwm[0].tr_out0[260] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1260 = 0x00000231u, /* tcpwm[0].tr_out1[260] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0261 = 0x00000232u, /* tcpwm[0].tr_out0[261] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1261 = 0x00000233u, /* tcpwm[0].tr_out1[261] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT0262 = 0x00000234u, /* tcpwm[0].tr_out0[262] */
    TRIG_IN_MUX_2_TCPWM0_TR_OUT1262 = 0x00000235u, /* tcpwm[0].tr_out1[262] */
    TRIG_IN_MUX_2_SCB_TX0           = 0x00000236u, /* scb[0].tr_tx_req */
    TRIG_IN_MUX_2_SCB_RX0           = 0x00000237u, /* scb[0].tr_rx_req */
    TRIG_IN_MUX_2_SCB_I2C_SCL0      = 0x00000238u, /* scb[0].tr_i2c_scl_filtered */
    TRIG_IN_MUX_2_SCB_TX1           = 0x00000239u, /* scb[1].tr_tx_req */
    TRIG_IN_MUX_2_SCB_RX1           = 0x0000023Au, /* scb[1].tr_rx_req */
    TRIG_IN_MUX_2_SCB_I2C_SCL1      = 0x0000023Bu, /* scb[1].tr_i2c_scl_filtered */
    TRIG_IN_MUX_2_SCB_TX2           = 0x0000023Cu, /* scb[2].tr_tx_req */
    TRIG_IN_MUX_2_SCB_RX2           = 0x0000023Du, /* scb[2].tr_rx_req */
    TRIG_IN_MUX_2_SCB_I2C_SCL2      = 0x0000023Eu, /* scb[2].tr_i2c_scl_filtered */
    TRIG_IN_MUX_2_SCB_TX3           = 0x0000023Fu, /* scb[3].tr_tx_req */
    TRIG_IN_MUX_2_SCB_RX3           = 0x00000240u, /* scb[3].tr_rx_req */
    TRIG_IN_MUX_2_SCB_I2C_SCL3      = 0x00000241u, /* scb[3].tr_i2c_scl_filtered */
    TRIG_IN_MUX_2_SCB_TX4           = 0x00000242u, /* scb[4].tr_tx_req */
    TRIG_IN_MUX_2_SCB_RX4           = 0x00000243u, /* scb[4].tr_rx_req */
    TRIG_IN_MUX_2_SMIF_TX           = 0x00000244u, /* smif.tr_tx_req */
    TRIG_IN_MUX_2_SMIF_RX           = 0x00000245u, /* smif.tr_rx_req */
    TRIG_IN_MUX_2_I2S_TDM_TX0       = 0x00000246u, /* tdm.tr_tx_req[0] */
    TRIG_IN_MUX_2_I2S_TDM_RX0       = 0x00000247u, /* tdm.tr_rx_req[0] */
    TRIG_IN_MUX_2_PDM_RX0           = 0x00000248u, /* pdm.tr_rx_req[0] */
    TRIG_IN_MUX_2_PDM_RX1           = 0x00000249u, /* pdm.tr_rx_req[1] */
    TRIG_IN_MUX_2_PDM_RX_REQ_ALL    = 0x0000024Au, /* pdm.tr_rx_req_all */
    TRIG_IN_MUX_2_DEBUG600_CTI_TR_OUT0 = 0x0000024Bu, /* debug600.cti_tr_out[0] */
    TRIG_IN_MUX_2_DEBUG600_CTI_TR_OUT1 = 0x0000024Cu /* debug600.cti_tr_out[1] */
} en_trig_input_cpuss_cti_t;

/* Trigger Input Group 3 - Makes all possible triggers visible as I/O signals for debug purposes, or to build external circuitry */
typedef enum
{
    TRIG_IN_MUX_3_PDMA0_TR_OUT0     = 0x00000301u, /* m33syscpuss.dw0_tr_out[0] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT1     = 0x00000302u, /* m33syscpuss.dw0_tr_out[1] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT2     = 0x00000303u, /* m33syscpuss.dw0_tr_out[2] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT3     = 0x00000304u, /* m33syscpuss.dw0_tr_out[3] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT4     = 0x00000305u, /* m33syscpuss.dw0_tr_out[4] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT5     = 0x00000306u, /* m33syscpuss.dw0_tr_out[5] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT6     = 0x00000307u, /* m33syscpuss.dw0_tr_out[6] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT7     = 0x00000308u, /* m33syscpuss.dw0_tr_out[7] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT8     = 0x00000309u, /* m33syscpuss.dw0_tr_out[8] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT9     = 0x0000030Au, /* m33syscpuss.dw0_tr_out[9] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT10    = 0x0000030Bu, /* m33syscpuss.dw0_tr_out[10] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT11    = 0x0000030Cu, /* m33syscpuss.dw0_tr_out[11] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT12    = 0x0000030Du, /* m33syscpuss.dw0_tr_out[12] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT13    = 0x0000030Eu, /* m33syscpuss.dw0_tr_out[13] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT14    = 0x0000030Fu, /* m33syscpuss.dw0_tr_out[14] */
    TRIG_IN_MUX_3_PDMA0_TR_OUT15    = 0x00000310u, /* m33syscpuss.dw0_tr_out[15] */
    TRIG_IN_MUX_3_CAN0_DBG_TR_OUT0  = 0x00000311u, /* canfd[0].tr_dbg_dma_req[0] */
    TRIG_IN_MUX_3_CAN0_DBG_TR_OUT1  = 0x00000312u, /* canfd[0].tr_dbg_dma_req[1] */
    TRIG_IN_MUX_3_CAN0_FIFO0_TR_OUT0 = 0x00000313u, /* canfd[0].tr_fifo0[0] */
    TRIG_IN_MUX_3_CAN0_FIFO0_TR_OUT1 = 0x00000314u, /* canfd[0].tr_fifo0[1] */
    TRIG_IN_MUX_3_CAN0_FIFO1_TR_OUT0 = 0x00000315u, /* canfd[0].tr_fifo1[0] */
    TRIG_IN_MUX_3_CAN0_FIFO1_TR_OUT1 = 0x00000316u, /* canfd[0].tr_fifo1[1] */
    TRIG_IN_MUX_3_CAN0_TT_TR_OUT0   = 0x00000317u, /* canfd[0].tr_tmp_rtp_out[0] */
    TRIG_IN_MUX_3_CAN0_TT_TR_OUT1   = 0x00000318u, /* canfd[0].tr_tmp_rtp_out[1] */
    TRIG_IN_MUX_3_DEBUG600_CTI_TR_OUT0 = 0x00000319u, /* debug600.cti_tr_out[0] */
    TRIG_IN_MUX_3_DEBUG600_CTI_TR_OUT1 = 0x0000031Au, /* debug600.cti_tr_out[1] */
    TRIG_IN_MUX_3_M33SYSCPUSS_TR_FAULT0 = 0x0000031Bu, /* m33syscpuss.tr_fault[0] */
    TRIG_IN_MUX_3_M33SYSCPUSS_TR_FAULT1 = 0x0000031Cu, /* m33syscpuss.tr_fault[1] */
    TRIG_IN_MUX_3_M33SYSCPUSS_TR_FAULT2 = 0x0000031Du, /* m33syscpuss.tr_fault[2] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT00   = 0x0000031Eu, /* tcpwm[0].tr_out0[0] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT10   = 0x0000031Fu, /* tcpwm[0].tr_out1[0] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT01   = 0x00000320u, /* tcpwm[0].tr_out0[1] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT11   = 0x00000321u, /* tcpwm[0].tr_out1[1] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0256 = 0x00000322u, /* tcpwm[0].tr_out0[256] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1256 = 0x00000323u, /* tcpwm[0].tr_out1[256] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0257 = 0x00000324u, /* tcpwm[0].tr_out0[257] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1257 = 0x00000325u, /* tcpwm[0].tr_out1[257] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0258 = 0x00000326u, /* tcpwm[0].tr_out0[258] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1258 = 0x00000327u, /* tcpwm[0].tr_out1[258] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0259 = 0x00000328u, /* tcpwm[0].tr_out0[259] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1259 = 0x00000329u, /* tcpwm[0].tr_out1[259] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0260 = 0x0000032Au, /* tcpwm[0].tr_out0[260] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1260 = 0x0000032Bu, /* tcpwm[0].tr_out1[260] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0261 = 0x0000032Cu, /* tcpwm[0].tr_out0[261] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1261 = 0x0000032Du, /* tcpwm[0].tr_out1[261] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT0262 = 0x0000032Eu, /* tcpwm[0].tr_out0[262] */
    TRIG_IN_MUX_3_TCPWM0_TR_OUT1262 = 0x0000032Fu, /* tcpwm[0].tr_out1[262] */
    TRIG_IN_MUX_3_SCB_TX0           = 0x00000330u, /* scb[0].tr_tx_req */
    TRIG_IN_MUX_3_SCB_RX0           = 0x00000331u, /* scb[0].tr_rx_req */
    TRIG_IN_MUX_3_SCB_I2C_SCL0      = 0x00000332u, /* scb[0].tr_i2c_scl_filtered */
    TRIG_IN_MUX_3_SCB_TX1           = 0x00000333u, /* scb[1].tr_tx_req */
    TRIG_IN_MUX_3_SCB_RX1           = 0x00000334u, /* scb[1].tr_rx_req */
    TRIG_IN_MUX_3_SCB_I2C_SCL1      = 0x00000335u, /* scb[1].tr_i2c_scl_filtered */
    TRIG_IN_MUX_3_SCB_TX2           = 0x00000336u, /* scb[2].tr_tx_req */
    TRIG_IN_MUX_3_SCB_RX2           = 0x00000337u, /* scb[2].tr_rx_req */
    TRIG_IN_MUX_3_SCB_I2C_SCL2      = 0x00000338u, /* scb[2].tr_i2c_scl_filtered */
    TRIG_IN_MUX_3_SCB_TX3           = 0x00000339u, /* scb[3].tr_tx_req */
    TRIG_IN_MUX_3_SCB_RX3           = 0x0000033Au, /* scb[3].tr_rx_req */
    TRIG_IN_MUX_3_SCB_I2C_SCL3      = 0x0000033Bu, /* scb[3].tr_i2c_scl_filtered */
    TRIG_IN_MUX_3_SCB_TX4           = 0x0000033Cu, /* scb[4].tr_tx_req */
    TRIG_IN_MUX_3_SCB_RX4           = 0x0000033Du, /* scb[4].tr_rx_req */
    TRIG_IN_MUX_3_PDM_TX_RX_REQ0    = 0x0000033Eu, /* pdm.tr_rx_req[0] */
    TRIG_IN_MUX_3_PDM_TX_RX_REQ1    = 0x0000033Fu, /* pdm.tr_rx_req[1] */
    TRIG_IN_MUX_3_I2S_TDM_TX0       = 0x00000340u, /* tdm.tr_tx_req[0] */
    TRIG_IN_MUX_3_I2S_TDM_RX0       = 0x00000341u, /* tdm.tr_rx_req[0] */
    TRIG_IN_MUX_3_PDM_RX_REQ_ALL    = 0x00000342u, /* pdm.tr_rx_req_all */
    TRIG_IN_MUX_3_HSIOM_TR_OUT0     = 0x00000343u, /* iocl.tr_io_input[0] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT1     = 0x00000344u, /* iocl.tr_io_input[1] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT2     = 0x00000345u, /* iocl.tr_io_input[2] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT3     = 0x00000346u, /* iocl.tr_io_input[3] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT4     = 0x00000347u, /* iocl.tr_io_input[4] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT5     = 0x00000348u, /* iocl.tr_io_input[5] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT6     = 0x00000349u, /* iocl.tr_io_input[6] */
    TRIG_IN_MUX_3_HSIOM_TR_OUT7     = 0x0000034Au, /* iocl.tr_io_input[7] */
    TRIG_IN_MUX_3_SRSS_CLK_LF       = 0x0000034Bu /* srss.clk_lf */
} en_trig_input_debugreducation1_t;

/* Trigger Input Group 4 - Makes all possible triggers visible as I/O signals for debug purposes, or to build external circuitry */
typedef enum
{
    TRIG_IN_MUX_4_PDMA0_TR_OUT0     = 0x00000401u, /* m33syscpuss.dw0_tr_out[0] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT1     = 0x00000402u, /* m33syscpuss.dw0_tr_out[1] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT2     = 0x00000403u, /* m33syscpuss.dw0_tr_out[2] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT3     = 0x00000404u, /* m33syscpuss.dw0_tr_out[3] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT4     = 0x00000405u, /* m33syscpuss.dw0_tr_out[4] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT5     = 0x00000406u, /* m33syscpuss.dw0_tr_out[5] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT6     = 0x00000407u, /* m33syscpuss.dw0_tr_out[6] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT7     = 0x00000408u, /* m33syscpuss.dw0_tr_out[7] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT8     = 0x00000409u, /* m33syscpuss.dw0_tr_out[8] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT9     = 0x0000040Au, /* m33syscpuss.dw0_tr_out[9] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT10    = 0x0000040Bu, /* m33syscpuss.dw0_tr_out[10] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT11    = 0x0000040Cu, /* m33syscpuss.dw0_tr_out[11] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT12    = 0x0000040Du, /* m33syscpuss.dw0_tr_out[12] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT13    = 0x0000040Eu, /* m33syscpuss.dw0_tr_out[13] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT14    = 0x0000040Fu, /* m33syscpuss.dw0_tr_out[14] */
    TRIG_IN_MUX_4_PDMA0_TR_OUT15    = 0x00000410u, /* m33syscpuss.dw0_tr_out[15] */
    TRIG_IN_MUX_4_CAN0_DBG_TR_OUT0  = 0x00000411u, /* canfd[0].tr_dbg_dma_req[0] */
    TRIG_IN_MUX_4_CAN0_DBG_TR_OUT1  = 0x00000412u, /* canfd[0].tr_dbg_dma_req[1] */
    TRIG_IN_MUX_4_CAN0_FIFO0_TR_OUT0 = 0x00000413u, /* canfd[0].tr_fifo0[0] */
    TRIG_IN_MUX_4_CAN0_FIFO0_TR_OUT1 = 0x00000414u, /* canfd[0].tr_fifo0[1] */
    TRIG_IN_MUX_4_CAN0_FIFO1_TR_OUT0 = 0x00000415u, /* canfd[0].tr_fifo1[0] */
    TRIG_IN_MUX_4_CAN0_FIFO1_TR_OUT1 = 0x00000416u, /* canfd[0].tr_fifo1[1] */
    TRIG_IN_MUX_4_CAN0_TT_TR_OUT0   = 0x00000417u, /* canfd[0].tr_tmp_rtp_out[0] */
    TRIG_IN_MUX_4_CAN0_TT_TR_OUT1   = 0x00000418u, /* canfd[0].tr_tmp_rtp_out[1] */
    TRIG_IN_MUX_4_DEBUG600_CTI_TR_OUT0 = 0x00000419u, /* debug600.cti_tr_out[0] */
    TRIG_IN_MUX_4_DEBUG600_CTI_TR_OUT1 = 0x0000041Au, /* debug600.cti_tr_out[1] */
    TRIG_IN_MUX_4_M33SYSCPUSS_TR_FAULT0 = 0x0000041Bu, /* m33syscpuss.tr_fault[0] */
    TRIG_IN_MUX_4_M33SYSCPUSS_TR_FAULT1 = 0x0000041Cu, /* m33syscpuss.tr_fault[1] */
    TRIG_IN_MUX_4_M33SYSCPUSS_TR_FAULT2 = 0x0000041Du, /* m33syscpuss.tr_fault[2] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT00   = 0x0000041Eu, /* tcpwm[0].tr_out0[0] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT10   = 0x0000041Fu, /* tcpwm[0].tr_out1[0] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT01   = 0x00000420u, /* tcpwm[0].tr_out0[1] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT11   = 0x00000421u, /* tcpwm[0].tr_out1[1] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0256 = 0x00000422u, /* tcpwm[0].tr_out0[256] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1256 = 0x00000423u, /* tcpwm[0].tr_out1[256] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0257 = 0x00000424u, /* tcpwm[0].tr_out0[257] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1257 = 0x00000425u, /* tcpwm[0].tr_out1[257] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0258 = 0x00000426u, /* tcpwm[0].tr_out0[258] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1258 = 0x00000427u, /* tcpwm[0].tr_out1[258] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0259 = 0x00000428u, /* tcpwm[0].tr_out0[259] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1259 = 0x00000429u, /* tcpwm[0].tr_out1[259] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0260 = 0x0000042Au, /* tcpwm[0].tr_out0[260] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1260 = 0x0000042Bu, /* tcpwm[0].tr_out1[260] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0261 = 0x0000042Cu, /* tcpwm[0].tr_out0[261] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1261 = 0x0000042Du, /* tcpwm[0].tr_out1[261] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT0262 = 0x0000042Eu, /* tcpwm[0].tr_out0[262] */
    TRIG_IN_MUX_4_TCPWM0_TR_OUT1262 = 0x0000042Fu, /* tcpwm[0].tr_out1[262] */
    TRIG_IN_MUX_4_SCB_TX0           = 0x00000430u, /* scb[0].tr_tx_req */
    TRIG_IN_MUX_4_SCB_RX0           = 0x00000431u, /* scb[0].tr_rx_req */
    TRIG_IN_MUX_4_SCB_I2C_SCL0      = 0x00000432u, /* scb[0].tr_i2c_scl_filtered */
    TRIG_IN_MUX_4_SCB_TX1           = 0x00000433u, /* scb[1].tr_tx_req */
    TRIG_IN_MUX_4_SCB_RX1           = 0x00000434u, /* scb[1].tr_rx_req */
    TRIG_IN_MUX_4_SCB_I2C_SCL1      = 0x00000435u, /* scb[1].tr_i2c_scl_filtered */
    TRIG_IN_MUX_4_SCB_TX2           = 0x00000436u, /* scb[2].tr_tx_req */
    TRIG_IN_MUX_4_SCB_RX2           = 0x00000437u, /* scb[2].tr_rx_req */
    TRIG_IN_MUX_4_SCB_I2C_SCL2      = 0x00000438u, /* scb[2].tr_i2c_scl_filtered */
    TRIG_IN_MUX_4_SCB_TX3           = 0x00000439u, /* scb[3].tr_tx_req */
    TRIG_IN_MUX_4_SCB_RX3           = 0x0000043Au, /* scb[3].tr_rx_req */
    TRIG_IN_MUX_4_SCB_I2C_SCL3      = 0x0000043Bu, /* scb[3].tr_i2c_scl_filtered */
    TRIG_IN_MUX_4_SCB_TX4           = 0x0000043Cu, /* scb[4].tr_tx_req */
    TRIG_IN_MUX_4_SCB_RX4           = 0x0000043Du /* scb[4].tr_rx_req */
} en_trig_input_asartr_t;

/* Trigger Input Group 5 - PERI0 Freeze trigger multiplexer */
typedef enum
{
    TRIG_IN_MUX_5_DEBUG600_CTI_TR_OUT0 = 0x00000501u, /* debug600.cti_tr_out[0] */
    TRIG_IN_MUX_5_DEBUG600_CTI_TR_OUT1 = 0x00000502u, /* debug600.cti_tr_out[1] */
    TRIG_IN_MUX_5_M33SYSCPUSS_TR_FAULT0 = 0x00000503u, /* m33syscpuss.tr_fault[0] */
    TRIG_IN_MUX_5_M33SYSCPUSS_TR_FAULT1 = 0x00000504u, /* m33syscpuss.tr_fault[1] */
    TRIG_IN_MUX_5_M33SYSCPUSS_TR_FAULT2 = 0x00000505u /* m33syscpuss.tr_fault[2] */
} en_trig_input_peri0_freeze_t;

/* Trigger Input Group 6 - CAN TT Synchronization triggers */
typedef enum
{
    TRIG_IN_MUX_6_CAN_TT_TR_OUT0    = 0x00000601u, /* canfd[0].tr_tmp_rtp_out[0] */
    TRIG_IN_MUX_6_CAN_TT_TR_OUT1    = 0x00000602u /* canfd[0].tr_tmp_rtp_out[1] */
} en_trig_input_cantt_t;

/* Trigger Input Group 7 - TCPWM and PDM trigger multiplexer */
typedef enum
{
    TRIG_IN_MUX_7_TCPWM0_TR_OUT00   = 0x00000701u, /* tcpwm[0].tr_out0[0] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT10   = 0x00000702u, /* tcpwm[0].tr_out1[0] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT01   = 0x00000703u, /* tcpwm[0].tr_out0[1] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT11   = 0x00000704u, /* tcpwm[0].tr_out1[1] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0256 = 0x00000705u, /* tcpwm[0].tr_out0[256] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1256 = 0x00000706u, /* tcpwm[0].tr_out1[256] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0257 = 0x00000707u, /* tcpwm[0].tr_out0[257] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1257 = 0x00000708u, /* tcpwm[0].tr_out1[257] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0258 = 0x00000709u, /* tcpwm[0].tr_out0[258] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1258 = 0x0000070Au, /* tcpwm[0].tr_out1[258] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0259 = 0x0000070Bu, /* tcpwm[0].tr_out0[259] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1259 = 0x0000070Cu, /* tcpwm[0].tr_out1[259] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0260 = 0x0000070Du, /* tcpwm[0].tr_out0[260] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1260 = 0x0000070Eu, /* tcpwm[0].tr_out1[260] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0261 = 0x0000070Fu, /* tcpwm[0].tr_out0[261] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1261 = 0x00000710u, /* tcpwm[0].tr_out1[261] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT0262 = 0x00000711u, /* tcpwm[0].tr_out0[262] */
    TRIG_IN_MUX_7_TCPWM0_TR_OUT1262 = 0x00000712u /* tcpwm[0].tr_out1[262] */
} en_trig_input_tcpwm_pdm_t;

/* Trigger Group Outputs */
/* Trigger Output Group 0 - P-DMA0 Request Assignments */
typedef enum
{
    TRIG_OUT_MUX_0_PDMA0_TR_IN0     = 0x40000000u, /* m33syscpuss.dw0_tr_in[0] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN1     = 0x40000001u, /* m33syscpuss.dw0_tr_in[1] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN2     = 0x40000002u, /* m33syscpuss.dw0_tr_in[2] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN3     = 0x40000003u, /* m33syscpuss.dw0_tr_in[3] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN4     = 0x40000004u, /* m33syscpuss.dw0_tr_in[4] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN5     = 0x40000005u, /* m33syscpuss.dw0_tr_in[5] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN6     = 0x40000006u, /* m33syscpuss.dw0_tr_in[6] */
    TRIG_OUT_MUX_0_PDMA0_TR_IN7     = 0x40000007u /* m33syscpuss.dw0_tr_in[7] */
} en_trig_output_pdma0_tr_t;

/* Trigger Output Group 1 - TCPWM0 trigger multiplexer */
typedef enum
{
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN0 = 0x40000100u, /* tcpwm[0].tr_all_cnt_in[0] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN1 = 0x40000101u, /* tcpwm[0].tr_all_cnt_in[1] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN2 = 0x40000102u, /* tcpwm[0].tr_all_cnt_in[2] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN3 = 0x40000103u, /* tcpwm[0].tr_all_cnt_in[3] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN4 = 0x40000104u, /* tcpwm[0].tr_all_cnt_in[4] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN5 = 0x40000105u, /* tcpwm[0].tr_all_cnt_in[5] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN6 = 0x40000106u, /* tcpwm[0].tr_all_cnt_in[6] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN7 = 0x40000107u, /* tcpwm[0].tr_all_cnt_in[7] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN8 = 0x40000108u, /* tcpwm[0].tr_all_cnt_in[8] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN9 = 0x40000109u, /* tcpwm[0].tr_all_cnt_in[9] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN10 = 0x4000010Au, /* tcpwm[0].tr_all_cnt_in[10] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN11 = 0x4000010Bu, /* tcpwm[0].tr_all_cnt_in[11] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN12 = 0x4000010Cu, /* tcpwm[0].tr_all_cnt_in[12] */
    TRIG_OUT_MUX_1_TCPWM0_ALL_CNT_TR_IN13 = 0x4000010Du, /* tcpwm[0].tr_all_cnt_in[13] */
    TRIG_OUT_MUX_1_CAN0_DBG_TR_IN0  = 0x4000010Eu, /* canfd[0].tr_dbg_dma_ack[0] */
    TRIG_OUT_MUX_1_CAN0_DBG_TR_IN1  = 0x4000010Fu /* canfd[0].tr_dbg_dma_ack[1] */
} en_trig_output_tcpwm0_t;

/* Trigger Output Group 2 -  */
typedef enum
{
    TRIG_OUT_MUX_2_CPUSS_CTI_TR_IN0 = 0x40000200u, /* debug600.cti_tr_in[0] */
    TRIG_OUT_MUX_2_CPUSS_CTI_TR_IN1 = 0x40000201u /* debug600.cti_tr_in[1] */
} en_trig_output_cpuss_cti_t;

/* Trigger Output Group 3 - Makes all possible triggers visible as I/O signals for debug purposes, or to build external circuitry */
typedef enum
{
    TRIG_OUT_MUX_3_HSIOM_TR_IO_INPUT0 = 0x40000300u, /* iocl.tr_io_output[0] */
    TRIG_OUT_MUX_3_HSIOM_TR_IO_INPUT1 = 0x40000301u, /* iocl.tr_io_output[1] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN0 = 0x40000302u, /* tcpwm[0].tr_one_cnt_in[0] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN1 = 0x40000303u, /* tcpwm[0].tr_one_cnt_in[1] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN256 = 0x40000304u, /* tcpwm[0].tr_one_cnt_in[256] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN257 = 0x40000305u, /* tcpwm[0].tr_one_cnt_in[257] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN258 = 0x40000306u, /* tcpwm[0].tr_one_cnt_in[258] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN259 = 0x40000307u, /* tcpwm[0].tr_one_cnt_in[259] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN260 = 0x40000308u, /* tcpwm[0].tr_one_cnt_in[260] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN261 = 0x40000309u, /* tcpwm[0].tr_one_cnt_in[261] */
    TRIG_OUT_MUX_3_TCPWM0_ONE_CNT_TR_IN262 = 0x4000030Au /* tcpwm[0].tr_one_cnt_in[262] */
} en_trig_output_debugreducation1_t;

/* Trigger Output Group 4 - Makes all possible triggers visible as I/O signals for debug purposes, or to build external circuitry */
typedef enum
{
    TRIG_OUT_MUX_4_ASAR_TR_IN0      = 0x40000400u, /* asar.tr_asar_in[0] */
    TRIG_OUT_MUX_4_ASAR_TR_IN1      = 0x40000401u, /* asar.tr_asar_in[1] */
    TRIG_OUT_MUX_4_ASAR_TR_IN2      = 0x40000402u, /* asar.tr_asar_in[2] */
    TRIG_OUT_MUX_4_ASAR_TR_IN3      = 0x40000403u /* asar.tr_asar_in[3] */
} en_trig_output_asartr_t;

/* Trigger Output Group 5 - PERI0 Freeze trigger multiplexer */
typedef enum
{
    TRIG_OUT_MUX_5_PERI0_DEBUG_FREEZE_TR_IN = 0x40000500u, /* peri[0].tr_dbg_freeze */
    TRIG_OUT_MUX_5_TCPWM_DEBUG_FREEZE_TR_IN = 0x40000501u, /* tcpwm[0].tr_debug_freeze */
    TRIG_OUT_MUX_5_TDM_DEBUG_FREEZE_TR_IN = 0x40000502u, /* tdm.tr_dbg_freeze */
    TRIG_OUT_MUX_5_PDM_DEBUG_FREEZE_TR_IN = 0x40000503u /* pdm.tr_dbg_freeze */
} en_trig_output_peri0_freeze_t;

/* Trigger Output Group 6 - CAN TT Synchronization triggers */
typedef enum
{
    TRIG_OUT_MUX_6_CAN_TT_TR_IN0    = 0x40000600u, /* canfd[0].tr_evt_swt_in[0] */
    TRIG_OUT_MUX_6_CAN_TT_TR_IN1    = 0x40000601u /* canfd[0].tr_evt_swt_in[1] */
} en_trig_output_cantt_t;

/* Trigger Output Group 7 - TCPWM and PDM trigger multiplexer */
typedef enum
{
    TRIG_OUT_MUX_7_PDM_TR_ACTIVATE0 = 0x40000700u, /* pdm.tr_activate[0] */
    TRIG_OUT_MUX_7_PDM_TR_ACTIVATE1 = 0x40000701u /* pdm.tr_activate[1] */
} en_trig_output_tcpwm_pdm_t;

/* Trigger Output Group 0 - SCB PDMA0 Triggers (OneToOne) */
typedef enum
{
    TRIG_OUT_1TO1_0_SCB0_TX_TO_PDMA0_TR_IN8 = 0x40001000u, /* From scb[0].tr_tx_req to m33syscpuss.dw0_tr_in[8] */
    TRIG_OUT_1TO1_0_SCB0_RX_TO_PDMA0_TR_IN9 = 0x40001001u, /* From scb[0].tr_rx_req to m33syscpuss.dw0_tr_in[9] */
    TRIG_OUT_1TO1_0_SCB1_TX_TO_PDMA0_TR_IN10 = 0x40001002u, /* From scb[1].tr_tx_req to m33syscpuss.dw0_tr_in[10] */
    TRIG_OUT_1TO1_0_SCB1_RX_TO_PDMA0_TR_IN11 = 0x40001003u, /* From scb[1].tr_rx_req to m33syscpuss.dw0_tr_in[11] */
    TRIG_OUT_1TO1_0_SCB2_TX_TO_PDMA1_TR_IN12 = 0x40001004u, /* From scb[2].tr_tx_req to m33syscpuss.dw0_tr_in[12] */
    TRIG_OUT_1TO1_0_SCB2_RX_TO_PDMA1_TR_IN13 = 0x40001005u, /* From scb[2].tr_rx_req to m33syscpuss.dw0_tr_in[13] */
    TRIG_OUT_1TO1_0_SCB2_TX_TO_PDMA1_TR_IN14 = 0x40001006u, /* From scb[3].tr_tx_req to m33syscpuss.dw0_tr_in[14] */
    TRIG_OUT_1TO1_0_SCB2_RX_TO_PDMA1_TR_IN15 = 0x40001007u /* From scb[3].tr_rx_req to m33syscpuss.dw0_tr_in[15] */
} en_trig_output_1to1_scb_pdma0_tr_t;

/* Level or edge detection setting for a trigger mux */
typedef enum
{
    /* The trigger is a simple level output */
    TRIGGER_TYPE_LEVEL = 0u,
    /* The trigger is synchronized to the consumer blocks clock
       and a two cycle pulse is generated on this clock */
    TRIGGER_TYPE_EDGE = 1u
} en_trig_type_t;

/* Trigger Type Defines */
/* ASAR Trigger Types */
#define TRIGGER_TYPE_ASAR_TR_ASAR_FIFO_LEVEL_OUT TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_ASAR_TR_ASAR_IN__LEVEL     TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_ASAR_TR_ASAR_IN__EDGE      TRIGGER_TYPE_EDGE
#define TRIGGER_TYPE_ASAR_TR_ASAR_LEVEL_OUT     TRIGGER_TYPE_LEVEL
/* CANFD Trigger Types */
#define TRIGGER_TYPE_CANFD_TR_DBG_DMA_ACK       TRIGGER_TYPE_EDGE
#define TRIGGER_TYPE_CANFD_TR_DBG_DMA_REQ       TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_CANFD_TR_EVT_SWT_IN        TRIGGER_TYPE_EDGE
#define TRIGGER_TYPE_CANFD_TR_FIFO0             TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_CANFD_TR_FIFO1             TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_CANFD_TR_TMP_RTP_OUT       TRIGGER_TYPE_EDGE
/* M33SYSCPUSS Trigger Types */
#define TRIGGER_TYPE_M33SYSCPUSS_DW0_TR_IN__LEVEL TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_M33SYSCPUSS_DW0_TR_IN__EDGE TRIGGER_TYPE_EDGE
#define TRIGGER_TYPE_M33SYSCPUSS_DW0_TR_OUT     TRIGGER_TYPE_EDGE
/* PDM Trigger Types */
#define TRIGGER_TYPE_PDM_TR_ACTIVATE            TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_PDM_TR_DBG_FREEZE          TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_PDM_TR_RX_REQ              TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_PDM_TR_RX_REQ_ALL          TRIGGER_TYPE_LEVEL
/* SCB Trigger Types */
#define TRIGGER_TYPE_SCB_TR_I2C_SCL_FILTERED    TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_SCB_TR_RX_REQ              TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_SCB_TR_TX_REQ              TRIGGER_TYPE_LEVEL
/* SMIF Trigger Types */
#define TRIGGER_TYPE_SMIF_TR_RX_REQ             TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_SMIF_TR_TX_REQ             TRIGGER_TYPE_LEVEL
/* TCPWM Trigger Types */
#define TRIGGER_TYPE_TCPWM_TR_DEBUG_FREEZE      TRIGGER_TYPE_LEVEL
/* TDM Trigger Types */
#define TRIGGER_TYPE_TDM_TR_DBG_FREEZE          TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_TDM_TR_RX_REQ              TRIGGER_TYPE_LEVEL
#define TRIGGER_TYPE_TDM_TR_TX_REQ              TRIGGER_TYPE_LEVEL

/* Fault connections */
typedef enum
{
    PERI_0_PERI_MS0_PPC_VIO         = 0x0000u,
    PERI_0_PERI_MS1_PPC_VIO         = 0x0001u,
    PERI_0_PERI_PPC_PC_MASK_VIO     = 0x0002u,
    PERI_0_PERI_GP1_TIMEOUT_VIO     = 0x0003u,
    PERI_0_PERI_GP2_TIMEOUT_VIO     = 0x0004u,
    PERI_0_PERI_GP0_AHB_VIO         = 0x0005u,
    PERI_0_PERI_GP1_AHB_VIO         = 0x0006u,
    PERI_0_PERI_GP2_AHB_VIO         = 0x0007u,
    M33SYSCPUSS_PROMC_MPC_FAULT_MMIO = 0x0008u,
    M33SYSCPUSS_EXP_MS_AHB_ERROR_MMIO = 0x0009u,
    MXRRAMC_RRAMC_HOST_IF_MPC_FAULT = 0x000Au,
    MXRRAMC_RRAMC_HOST_IF_OTP_WR_TAG_ERROR_FAULT = 0x000Bu,
    MXRRAMC_RRAMC_POST_READ_TAG_MISMATCH_FAULT = 0x000Cu,
    MXRRAMC_RRAMC_POST_READ_ADDR_CHECKER_ALARM_FAULT = 0x000Du,
    MXRRAMC_RRAMC_INCOMPLETE_WRITE_FAULT = 0x000Eu,
    MXRRAMC_RRAMC_NVM_ADDRESS_MISMATCH_FAULT = 0x000Fu,
    MXRRAMC_RRAMC_MMIO_PROTECTED_LOCKABLE_FAULT = 0x0010u,
    MXRRAMC_RRAMC_MMIO_UDS_CTRL_FAULT = 0x0011u,
    MXRRAMC_RRAMC_NVM_TRAP_FAULT    = 0x0012u,
    MXRRAMC_RRAMC_NVM_IR_ECCLOG_FAULT = 0x0013u,
    MXRRAMC_RRAMC_INVALID_LCS_FAULT = 0x0014u,
    MXRRAMC_RRAMC_MMIO_RECLAIMED_REGION_SIZE_FAULT = 0x0015u,
    MXRRAMC_RRAMC_RRAM_SFR_NVM_HRESP_FAULT = 0x0016u,
    MXRRAMC_RRAMC_BANK_MAPPING_FAULT = 0x0017u,
    MXRRAMC_RRAMC_MMIO_TB_GATING_CTL_FAULT = 0x0018u,
    MXRRAMC_RRAMC_MMIO_PC_LOCK_FAULT = 0x0019u,
    MXRRAMC_RRAMC_REDUNDANT_MMIO_FAULT = 0x001Au,
    MXRRAMC_RRAMC_ILLEGAL_MMIO_FAULT = 0x001Bu,
    MXSRAMC_SRAMC_C_ECC_MMIO        = 0x001Cu,
    MXSRAMC_SRAMC_NC_ECC_MMIO       = 0x001Du,
    MXSRAMC_MPC_MMIO_VIO            = 0x001Eu,
    PERI_0_PERI_GP3_AHB_VIO         = 0x001Fu,
    PERI_0_PERI_GP3_TIMEOUT_VIO     = 0x0020u,
    DEBUG600_MMIO_DT_BLOCK_PROGRAMMING_FAULT = 0x0021u,
    DEBUG600_MMIO_DT_BLOCK_REGISTER_VALUE_FAULT = 0x0022u,
    MXAES_FAULT                     = 0x0023u,
    MXACE64_ACE_FAULT               = 0x0024u,
    MXTRNG_RNG_FAULT                = 0x0025u,
    SVGS_FAULT                      = 0x0026u,
    PERI_0_PERI_GP4_TIMEOUT_VIO     = 0x0027u,
    PERI_0_PERI_GP4_AHB_VIO         = 0x0028u,
    CY_SYSFAULT_NO_FAULT            = 0x0029u
} en_sysfault_source_t;

/* Include IP definitions */
#include "ip/cyip_peri_v2_2.h"
#include "ip/cyip_ppc_v2_2.h"
#include "ip/cyip_peri_pclk_v2_2.h"
#include "ip/cyip_icache_v4_1.h"
#include "ip/cyip_cpuss_ppu_v4_1.h"
#include "ip/cyip_ramc_v3.h"
#include "ip/cyip_promc_v2_1.h"
#include "ip/cyip_mxcm33_v2_1.h"
#include "ip/cyip_dw.h"
#include "ip/cyip_cpuss_v4_1.h"
#include "ip/cyip_ms_ctl_2_1_v4_1.h"
#include "ip/cyip_cpuss_sl_ctl_v4_1.h"
#include "ip/cyip_ipc.h"
#include "ip/cyip_fault.h"
#include "ip/cyip_srss_v2_1.h"
#include "ip/cyip_debug600_v1_3.h"
#include "ip/cyip_rramc_v2_1.h"
#include "ip/cyip_hsiom.h"
#include "ip/cyip_gpio.h"
#include "ip/cyip_canfd_v4.h"
#include "ip/cyip_tcpwm_v2.h"
#include "ip/cyip_scb.h"
#include "ip/cyip_smif_v3_1.h"
#include "ip/cyip_asar_v2.h"
#include "ip/cyip_saradc_v2.h"
#include "ip/cyip_pdm_v1_1.h"
#include "ip/cyip_tdm_v3.h"
#include "ip/cyip_svgs.h"
#include "ip/cyip_crypto_v2_1.h"
#include "ip/cyip_mxtrng.h"
#include "ip/cyip_mxaes_v2_2.h"
#include "ip/cyip_mxace64_v2.h"

/* Parameter Defines */
/* SRAM_TYPE for FIFO SRAM (To determine SRAM memory type) */
#define ASAR_SRAM_TYPE_FIFO             4u
/* SRAM_TYPE for TAP SRAM (To determine SRAM memory type) */
#define ASAR_SRAM_TYPE_TAP              4u
/* Number of ASAR table entries */
#define ASAR_ASAR_SEQ_ENTRY_NR          8u
/* Number of ASAR table entries width */
#define ASAR_SEQ_ENTRY_NR_WIDTH         3u
/* Number of ASAR MUX virtual channels */
#define ASAR_ASAR_MUX_CHAN_NR           16u
/* Number of ASAR MUX virtual channels width */
#define ASAR_MUX_CHAN_NUM_WIDTH         4u
/* Number of ASAR MUX virtual channels width plus1 */
#define ASAR_MUX_CHAN_NUM_WIDTH_PLUS1   5u
/* Number of Filter Taps */
#define ASAR_ASAR_FILT_MAX_TAP_NR       0u
/* Number of Filter Taps width */
#define ASAR_FILT_MAX_TAP_NR_WIDTH      0u
/* Number of Digital Filters */
#define ASAR_ASAR_FILT_NR               0u
/* Digital Filter0 present or not ('0': no, '1': yes) */
#define ASAR_FILT0_PRESENT              0u
/* Digital Filter1 present or not ('0': no, '1': yes) */
#define ASAR_FILT1_PRESENT              0u
/* Digital Filter0/1 present or not ('0': no, '1': yes) */
#define ASAR_FILT_PRESENT               0u
/* Number of FIFO divisions */
#define ASAR_ASAR_FIFO_DIV              4u
/* Number of FIFO divisions width */
#define ASAR_FIFO_DIV_WIDTH_PLUS1       3u
/* FIFO present or not ('0': no, '1': yes) */
#define ASAR_FIFO_PRESENT               1u
/* FIFO size in words(Each word is 32/21 bits based on RESULT_WIDTH) */
#define ASAR_ASAR_FIFO_SIZE             32u
/* FIFO size width */
#define ASAR_FIFO_SIZE_WIDTH            5u
/* FIFO size width plus 1 */
#define ASAR_FIFO_SIZE_WIDTH_PLUS1      6u
/* FIFO data width */
#define ASAR_FIFO_DATA_WIDTH            21u
/* Number of RANGE STATUS registers */
#define ASAR_ASAR_RANGE_NR              4u
/* RANGE detection feature present or not ('0': no, '1': yes) */
#define ASAR_RANGE_PRESENT              1u
/* Number of RANGE STATUS registers width */
#define ASAR_RANGE_NUM_WIDTH_PLUS1      3u
/* Number of Channel correction coefficients registers */
#define ASAR_ASAR_CHAN_COEFF_NR         4u
/* Number of Channel correction coefficients registers width */
#define ASAR_CHAN_COEFF_NR_WIDTH_PLUS1  3u
/* Number of AROUTE switch MUXes */
#define ASAR_ASAR_SW_MUX_NR             1u
/* ASAR result width */
#define ASAR_ASAR_RESULT_WIDTH          16u
/* Number of Integrator modules */
#define ASAR_ASAR_INTG_NR               0u
/* AFE present or not ('0': no, '1': yes) */
#define ASAR_AFE_PRESENT                0u
/* ASAR AHB BRIDGE present or not */
#define ASAR_ASAR_AHB_BRIDGE_PRESENT    1u
/* ASAR Deepsleep functional or not */
#define ASAR_ASAR_DPSLP_FUNC            0u
/* ASAR Q ASYNC present */
#define ASAR_ASAR_Q_ASYNC               0u
/* Autonomous controller present or not ('0': no, '1': yes) */
#define ASAR_AC_PRESENT                 0u
/* Not of Autonomous controller present */
#define ASAR_AC_NOT_PRESENT             1u
/* ASAR Deepsleep functional anded with Autonomous controller present */
#define ASAR_DPSLP_AND_AC_NOT_PRESENT   0u
/* Number of AROUTE Divider pairs */
#define ASAR_ASAR_DIV_PAIR_NR           5u
/* User width of BTSS in mmio bus */
#define BTSS_USER_WIDTH                 4u
/* Width of hprot bus in MMIO */
#define BTSS_HPROT_WIDTH                7u
/* Number of AIB Slaves */
#define BTSS_AIB_NUM_SLAVES             0u
/* AIB Address Width */
#define BTSS_AIB_ADDRW                  14u
/* AIB Data Width */
#define BTSS_AIB_DATAW                  32u
/* Number of GCI to BTSS Width */
#define BTSS_NUM_GCI2BT_BITS            10u
/* Number of BTSS to GCI Width */
#define BTSS_NUM_BT2GCI_BITS            20u
/* Number of AHB-Lite "hmaster[], bits([1,8]) */
#define BTSS_MASTER_WIDTH               6u
/* Number of AHB-Lite "hmaster[], bits([1,8]) */
#define BTSS_RRAM_MASTER_WIDTH          6u
/* User Width of BTSS */
#define BTSS_RRAM_USER_WIDTH            4u
/* TRIM Width of BTSS */
#define BTSS_NUM_RAM_TRIM_BITS          15u
/* Number of TTCAN instances */
#define CANFD_CAN_NR                    2u
/* ECC logic present or not */
#define CANFD_ECC_PRESENT               0u
/* address included in ECC logic or not */
#define CANFD_ECC_ADDR_PRESENT          0u
/* Time Stamp counter present or not (required for instance 0, otherwise not
   allowed) */
#define CANFD_TS_PRESENT                1u
/* Message RAM size in KB */
#define CANFD_MRAM_SIZE                 8u
/* Message RAM address width */
#define CANFD_MRAM_ADDR_WIDTH           11u
/* System RAM 0 MPC protection block size in Bytes: 1<< (RAMC0_BLOCK_SIZE+5).
   Example: 7 = 4KB protection block size. */
#define CPUSS_RAMC0_BLOCK_SIZE          6u
/* Number of macros used to implement System RAM 0. Example: 8 if 256 KB System
   SRAM0 is implemented with 8 32KB macros. */
#define CPUSS_RAMC0_MACRO_NR            16u
/* Number of power partitions in system RAM 0. Each power partition can be
   independently power controlled using a switch. Example: RAMC0_MACRO_NR = 16
   and RAMC0_PWR_GROUP_NR = 4 will create 4 power partitions with 4 macros in
   each power partition. */
#define CPUSS_RAMC0_PWR_GROUP_NR        16u
/* System RAM 1 present or not (0=No, 1=Yes) */
#define CPUSS_RAMC1_PRESENT             0u
/* System RAM 1 MPC protection block size in Bytes: 1<< (RAMC1_BLOCK_SIZE+5).
   Example: 7 = 4KB protection block size. */
#define CPUSS_RAMC1_BLOCK_SIZE          6u
/* Number of macros used to implement System RAM 1. Example: 8 if 256 KB System
   RAM 1 is implemented with 8 32KB macros. */
#define CPUSS_RAMC1_MACRO_NR            6u
/* Number of power partitions in system RAM 1. Each power partition can be
   independently power controlled using a switch. Example: RAMC1_MACRO_NR = 16
   and RAMC1_PWR_GROUP_NR = 4 will create 4 power partitions with 4 macros in
   each power partition. */
#define CPUSS_RAMC1_PWR_GROUP_NR        6u
/* System RAM 2 present or not (0=No, 1=Yes) */
#define CPUSS_RAMC2_PRESENT             0u
/* System RAM 2 MPC protection block size in Bytes: 1<< (RAMC2_BLOCK_SIZE+5).
   Example: 7 = 4KB protection block size. */
#define CPUSS_RAMC2_BLOCK_SIZE          7u
/* Number of macros used to implement System RAM 2. Example: 8 if 256 KB System
   RAM 2 is implemented with 8 32KB macros. */
#define CPUSS_RAMC2_MACRO_NR            1u
/* Number of power partitions in system RAM 2. Each power partition can be
   independently power controlled using a switch. Example: RAMC2_MACRO_NR = 16
   and RAMC2_PWR_GROUP_NR = 4 will create 4 power partitions with 4 macros in
   each power partition. */
#define CPUSS_RAMC2_PWR_GROUP_NR        1u
/* System SRAM(s) ECC present or not ('0': no, '1': yes) */
#define CPUSS_RAMC_ECC_PRESENT          1u
/* System SRAM(s) address ECC present or not ('0': no, '1': yes) */
#define CPUSS_RAMC_ECC_ADDR_PRESENT     0u
/* ROM Vendor (1=Synopsys, 2=ARM, 3=Broadcomm/IOTROM) */
#define CPUSS_ROM_VEND                  3u
/* System Patchable ROM Controller Present or not ('0' : no, '1': yes) */
#define CPUSS_PROMC_PRESENT             1u
/* Number of macros used to implement system patchable ROM. Example: 4 if 512 KB
   system patchable ROM is implemented with 4 128KB macros. */
#define CPUSS_PROMC_MACRO_NR            1u
/* PROMC memory block size for protection scheme : 1<< (PROMC_BLOCK_SIZE+5).
   Example: 7 = 4KB protection block size. */
#define CPUSS_PROMC_BLOCK_SIZE          6u
/* Presence of the patch functionality. 0: ROM cannot be patched. 1: ROM can be
   patched. */
#define CPUSS_PROMC_PATCH_PRESENT       0u
/* Number of patchable locations (patch entries). Possible range [32,512] in
   powers of 2. (BRCM: 512 is only supported) These are implemented using SRAM.
   (SNPS: 32x128, 64x128, 128x128, 256x128, 512x128 are supported; BRCM: 4
   instances of 512x32 only supported) */
#define CPUSS_PROMC_PATCH_NR            64u
/* Patch size selection of a single structure. 0: 8 Bytes. 1: 16 Bytes. **) 2: 32
   Bytes. 3: 64 Bytes. **) The patch size should fit to the word size of the
   ROM. Thus only PATCH_SIZE=1 is supported for this ROM controller. */
#define CPUSS_PROMC_PATCH_SIZE          1u
/* Width of compared address bits. The LSB is determined by the PATCH_SIZE, for 16
   bytes this equals to bit [4]. The MSB is chosen to address the full size of
   the ROM in bytes. */
#define CPUSS_PROMC_MATCH_ADDR_SIZE     12u
/* Initial value of the first patchable address in the ROM. This address and the
   following higher addresses are patchable if the function is enabled. */
#define CPUSS_PROMC_SROM_BOUNDARY       0x00001000u
/* RRAM Controller code slave port Present or not ('0' : no, '1': yes) */
#define CPUSS_RRAMC_SL_PRESENT          1u
/* RRAM Controller Present or not ('0' : no, '1': yes) */
#define CPUSS_RRAMC_PRESENT             0u
/* DataWire 0 present or not ('0': no, '1': yes) */
#define CPUSS_DW0_PRESENT               1u
/* Number of DataWire 0 channels (8, 16 or 32) */
#define CPUSS_DW0_CH_NR                 16u
/* DataWire 1 present or not ('0': no, '1': yes) */
#define CPUSS_DW1_PRESENT               0u
/* Number of DataWire 1 channels (8, 16 or 32) */
#define CPUSS_DW1_CH_NR                 1u
/* DataWire SRAMs ECC present or not ('0': no, '1': yes) */
#define CPUSS_DW_ECC_PRESENT            0u
/* DataWire SRAMs address ECC present or not ('0': no, '1': yes) */
#define CPUSS_DW_ECC_ADDR_PRESENT       0u
/* DMA controller-0 present or not ('0': no, '1': yes) */
#define CPUSS_DMAC0_PRESENT             0u
/* Number of DMA controller-0 channels ([1, 8]) */
#define CPUSS_DMAC0_CH_NR               1u
/* DMA controller-1 present or not ('0': no, '1': yes) */
#define CPUSS_DMAC1_PRESENT             0u
/* Number of DMA controller-1 channels ([1, 8]) */
#define CPUSS_DMAC1_CH_NR               1u
/* Number of IPC structures. Legal range [1, 16] */
#define CPUSS_IPC_NR                    4u
/* Number of IPC interrupt structures. Legal range [1, 16] */
#define CPUSS_IPC_IRQ_NR                2u
/* Number of protection contexts supported. Legal range [3, 4, 6, 8] (CDT-336698) */
#define CPUSS_PC_NR                     8u
/* CM33_0 PC monitor present or not */
#define CPUSS_CM33_0_PC_MON_PRESENT     1u
/* System interrupt functionality present or not ('0': no; '1': yes). Not used for
   CM0+ PCU, which always uses system interrupt functionality. */
#define CPUSS_SYSTEM_IRQ_PRESENT        0u
/* Number of total interrupt request inputs to CPUSS */
#define CPUSS_SYSTEM_INT_NR             109u
/* Number of DeepSleep wakeup interrupt inputs to CPUSS */
#define CPUSS_SYSTEM_DPSLP_INT_NR       27u
/* SYSCPUSS Security extension present or not ('0': no, '1': yes) */
#define CPUSS_SYS_SECEXT_PRESENT        1u
/* Number of CPU interrupts used when SYSTEM_IRQ_PRESENT is '1'. Legal values 8,
   16. */
#define CPUSS_CM33_INT_NR               8u
/* Individual CPU interrupts to be disabled when SYSTEM_IRQ_PRESENT is '0'. 0: To
   enable respective interrupt-bit functionality; 1: To disable respective
   interrupt-bit functionality; Default value {480{1'b0}} to enable all 480
   interrupts of CM33; Example: {479{1'b0},1'b1} disables the interrupt IRQ[0]
   of CM33 and enables all other interrupts. This parameter is NOT applicable
   when SYSTEM_IRQ_PRESENT is '1'. */
#define CPUSS_CM33_IRQ_DISABLE          0u
/* CM33_0 Floating point unit present or not ('0': no, '1': yes) */
#define CPUSS_CM33_0_FPU_PRESENT        1u
/* CM33_0 DSP extension present or not ('0': no, '1': yes) */
#define CPUSS_CM33_0_DSP_PRESENT        1u
/* CM33_0 Security extension present or not ('0': no, '1': yes) */
#define CPUSS_CM33_0_SECEXT_PRESENT     1u
/* CM33_0 non-secure MPU regions. Legal values [0, 4, 8, 12, 16] */
#define CPUSS_CM33_0_MPU_NS_REGION_NR   8u
/* CM33_0 secure MPU regions. Legal values [0, 4, 8, 12, 16] */
#define CPUSS_CM33_0_MPU_S_REGION_NR    8u
/* CM33_0 SAU regions. Legal values [0, 4, 8] */
#define CPUSS_CM33_0_SAU_REGION_NR      8u
/* CM33_0 default WAIT value; 0: CM33_0 will start code execution after reset
   release; 1: CM33_0 will wait until SE or FW to clear this bit to start code
   execution after reset release. */
#define CPUSS_CM33_0_WAIT_DEFAULT       0u
/* Default value for CM33 Secure Vector table base address */
#define CPUSS_CM33_S_VECTOR_TABLE_DEFAULT 0x00210000u
/* Default value for CM33 Non-secure Vector table base address */
#define CPUSS_CM33_NS_VECTOR_TABLE_DEFAULT 0x00010000u
/* CM33_1 present or not. */
#define CPUSS_CM33_1_PRESENT            0u
/* CM33_1 Floating point unit present or not ('0': no, '1': yes) */
#define CPUSS_CM33_1_FPU_PRESENT        0u
/* CM33_1 DSP extension present or not ('0': no, '1': yes) */
#define CPUSS_CM33_1_DSP_PRESENT        0u
/* CM33_1 Security extension present or not ('0': no, '1': yes) */
#define CPUSS_CM33_1_SECEXT_PRESENT     0u
/* CM33_1 non-secure MPU regions. Legal values [0, 4, 8, 12, 16] */
#define CPUSS_CM33_1_MPU_NS_REGION_NR   0u
/* CM33_1 secure MPU regions. Legal values [0, 4, 8, 12, 16] */
#define CPUSS_CM33_1_MPU_S_REGION_NR    0u
/* CM33_1 SAU regions. Legal values [0, 4, 8] */
#define CPUSS_CM33_1_SAU_REGION_NR      0u
/* Cache RAM size in Kilo Bytes; Supported values are [8, 16, 32]. */
#define CPUSS_CACHE_SIZE                32u
/* Cache RAM ECC present or not ('0': no, '1': yes) */
#define CPUSS_CACHE_RAM_ECC_PRESENT     0u
/* Debug level. Legal range [0,3] (0= No support, 1= Minimum: CM0/4 both 2
   breakpoints +1 watchpoint, 2= Full debug: CM0/4 have 4/6 breakpoints, 2/4
   watchpoints and 0/2 literal compare, 3= Full debug + data matching) */
#define CPUSS_DEBUG_LVL                 2u
/* Trace level. Legal range [0,2] (0= No tracing, 1= ITM + TPIU + SWO, 2= ITM +
   ETM + TPIU) */
#define CPUSS_TRACE_LVL                 2u
/* PTM interface present (0=No, 1=Yes) */
#define CPUSS_PTM_PRESENT               0u
/* CPUSS external CODE master interface 0 present or not on CODE infrastructure.
   ('0': no, '1': yes). */
#define CPUSS_CODE_MS_0_PRESENT         0u
/* CPUSS external SYS master interface 0 present or not on SYS infrastructure.
   ('0': no, '1': yes). */
#define CPUSS_SYS_MS_0_PRESENT          1u
/* CPUSS external SYS master interface 1 present or not on SYS infrastructure.
   ('0': no, '1': yes). */
#define CPUSS_SYS_MS_1_PRESENT          0u
/* CPUSS external SYS master NVM interface 0 present or not on SYS infrastructure.
   ('0': no, '1': yes). */
#define CPUSS_SYS_MS_0_NVM_PRESENT      0u
/* CPUSS external SYS master NVM interface 1 present or not on SYS infrastructure.
   ('0': no, '1': yes). */
#define CPUSS_SYS_MS_1_NVM_PRESENT      0u
/* Number of external AHB5 slave interfaces connected to SYSTEM infrastructure.
   Maximum number of slaves supported is 4. Width of this parameter is 4-bits.
   1-bit mask for each slave indicating present or not. Example: 4'b0001 - slave
   0 is present. */
#define CPUSS_SYS_SL_PRESENT            1u
/* Number of external EXPANSION masters driving the EXP AHB5 infrastructure.
   Maximum number of masters supported is 8. Width of this parameter is 8-bits.
   1-bit mask for each master indicating present or not. Example: 8'b0000_0101 -
   master 0 & master 2 are present. */
#define CPUSS_EXP_MS_PRESENT            1u
/* The timing de-coupled AHB brdige is present or not on the output of EXP
   infrastructure. ('0': no, '1':yes) */
#define CPUSS_EXP_BRIDGE_PRESENT        0u
/* Specifies the CODE interconnect arbitration type used for generating the RTL.
   0: ROUND; round insert an extra cycle each time the downstream port selects a
   new upstream port to service and must be used to avoid timing issues when
   target frequency is >=100MHz; 1: ROUND_NOLAT; round_nolat have no such
   latency and can be used when target frequency is <100MHz; Improves the
   performance by reducing latency; */
#define CPUSS_CODE_INFRA_ARB_TYPE       1u
/* Specifies the SYSTEM interconnect arbitration type used for generating the RTL.
   0: ROUND; round insert an extra cycle each time the downstream port selects a
   new upstream port to service and must be used to avoid timing issues when
   target frequency is >=100MHz; 1: ROUND_NOLAT; round_nolat have no such
   latency and can be used when target frequency is <100MHz; Improves the
   performance by reducing latency; */
#define CPUSS_SYSTEM_INFRA_ARB_TYPE     1u
/* Specifies the EXPANSION interconnect arbitration type used for generating the
   RTL. 0: ROUND; round insert an extra cycle each time the downstream port
   selects a new upstream port to service and must be used to avoid timing
   issues when target frequency is >=100MHz; 1: ROUND_NOLAT; round_nolat have no
   such latency and can be used when target frequency is <100MHz; Improves the
   performance by reducing latency; */
#define CPUSS_EXP_INFRA_ARB_TYPE        1u
/* CoreSight Part Identification Number */
#define CPUSS_JEPID                     65u
/* CoreSight Part Identification Number */
#define CPUSS_JEPCONTINUATION           0u
/* CoreSight Part Identification Number */
#define CPUSS_FAMILYID                  285u
/* Embedded Trace Buffer in mxdebug600 present or not ('0': no, '1': yes) */
#define CPUSS_ETB_PRESENT               1u
/* SRAM_TYPE for CM33-0 Cache SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_CM33_0_CACHE    0u
/* SRAM_TYPE for CM33-1 Cache SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_CM33_1_CACHE    0u
/* SRAM_TYPE for DW0 SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_DW0             4u
/* SRAM_TYPE for DW1 SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_DW1             4u
/* SRAM_TYPE for RAMC0 MPC SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RAMC0_MPC       4u
/* SRAM_TYPE for RAMC1 MPC SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RAMC1_MPC       4u
/* SRAM_TYPE for RAMC2 MPC SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RAMC2_MPC       4u
/* SRAM_TYPE for RRAMC MPC SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RRAMC_MPC       4u
/* SRAM_TYPE for PROMC MPC SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_PROMC_MPC       4u
/* SRAM_TYPE for RAMC0 System SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RAMC0           0u
/* SRAM_TYPE for RAMC1 System SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RAMC1           0u
/* SRAM_TYPE for RAMC2 System SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_RAMC2           0u
/* SRAM_TYPE for PROMC Patch SRAM (To determine SRAM memory type) */
#define CPUSS_SRAM_TYPE_PROMC_PATCH     5u
/* Specifies the CM33-0 CACHE SRAM POWER SWITCH is present or not; 0: Not present;
   1: Present; */
#define CPUSS_CM33_0_CACHE_SWITCH_PRESENT 0u
/* Specifies the CM33-1 CACHE SRAM POWER SWITCH is present or not; 0: Not present;
   1: Present; */
#define CPUSS_CM33_1_CACHE_SWITCH_PRESENT 0u
/* Specifies the DW-0 SRAM POWER SWITCH is present or not; 0: Not present; 1:
   Present; */
#define CPUSS_DW0_SWITCH_PRESENT        0u
/* Specifies the DW-1 SRAM POWER SWITCH is present or not; 0: Not present; 1:
   Present; */
#define CPUSS_DW1_SWITCH_PRESENT        0u
/* Specifies the MPC SRAM POWER SWITCH is present or not; 0: Not present; 1:
   Present; */
#define CPUSS_MPC_SWITCH_PRESENT        0u
/* Specifies the PROMC Patch-SRAM POWER SWITCH is present or not; 0: Not present;
   1: Present; */
#define CPUSS_PROMC_SWITCH_PRESENT      0u
/* Specifies the RAMC-0 SRAM POWER SWITCH is present or not; 0: Not present; 1:
   Present; */
#define CPUSS_RAMC0_SRAM_SWITCH_PRESENT 0u
/* Specifies the RAMC-1 SRAM POWER SWITCH is present or not; 0: Not present; 1:
   Present; */
#define CPUSS_RAMC1_SRAM_SWITCH_PRESENT 0u
/* Specifies the RAMC-2 SRAM POWER SWITCH is present or not; 0: Not present; 1:
   Present; */
#define CPUSS_RAMC2_SRAM_SWITCH_PRESENT 0u
/* External Crystal Oscillator is present (high frequency) */
#define CPUSS_ECO_PRESENT               0u
/* Number of Fault reporting structures; Legal range [1, 4] */
#define CPUSS_FAULT_NR                  3u
/* CPUSS MPC switch present or not */
#define CPUSS_CPUSS_MPC_SW_PRESENT      0u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR0_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR0_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR1_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR1_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR2_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR2_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR3_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR3_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR4_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR4_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR5_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR5_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR6_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR6_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR7_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR7_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR8_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR8_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR9_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR9_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR10_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR10_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR11_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR11_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR12_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR12_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR13_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR13_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR14_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR14_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR15_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR15_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR16_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR16_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR17_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR17_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR18_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR18_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR19_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR19_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR20_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR20_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR21_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR21_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR22_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR22_FAULT_DATA_MASK 7u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR23_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR23_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR24_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR24_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR25_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR25_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR26_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR26_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR27_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR27_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR28_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR28_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR29_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR29_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR30_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR30_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR31_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR31_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR32_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR32_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR33_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR33_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR34_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR34_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR35_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR35_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR36_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR36_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR37_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR37_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR38_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR38_FAULT_DATA_MASK 1u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR39_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR39_FAULT_DATA_MASK 3u
/* Mask of individual fault structure; 0: disabled; 1: enabled; example:
   {96{1'b1}} for enabling all 96 faults */
#define CPUSS_FAULT_MMIO_NR40_FAULT_MASK 1u
/* Mask of individual fault data structure; example: {96*4{1'b1}} for enabling all
   96 fault data structures */
#define CPUSS_FAULT_MMIO_NR40_FAULT_DATA_MASK 3u
/* Start address of SYSCPUSS MMIO region */
#define CPUSS_SYSCPUSS_MMIO_START_ADDRESS 0x4C200000u
/* VT type of instantiated tech cells through mxtk (0 = Hvt std cells, 1 = Rvt std
   cells, 2 = Lvt std cells) */
#define CPUSS_CELL_VT_TYPE              0u
/* PROMC Patch SRAM peripherial switch present or not */
#define CPUSS_PROMC_PATCH_PER_PWRSW_PRESENT 0u
/* To select the type of switch for PROMC Patch SRAM (0 = No switch, 1 = ireg
   switch, 2 = 0.5mA bulk switch, 3 : 1mA bulk switch) */
#define CPUSS_PROMC_PATCH_PWRSW_TYPE    3u
/* FlashC controller is present or not. 0: Not present 1: Present */
#define CPUSS_FLASHC_PRESENT            0u
/* ECC present or not ('0': no, '1': yes) */
#define CPUSS_FLASHC_ECC_PRESENT        1u
/* Start address of 33rd column */
#define CPUSS_FLASHC_COLUMN_33_START_ADDRESS 0x1FFFFFFCu
/* Main region start address */
#define CPUSS_FLASHC_MAIN_START_ADDRESS 0x1FFFFFFCu
/* Work region start address */
#define CPUSS_FLASHC_WORK_START_ADDRESS 0x1FFFFFFCu
/* SFLASH region start address */
#define CPUSS_FLASHC_SFLASH_START_ADDRESS 0x1FFFFFFCu
/* Refresh rows start address */
#define CPUSS_FLASHC_REFRESH_ROW_START_ADDRESS 0x1FFFFFFCu
/* FM MMIO start address */
#define CPUSS_FM_MMIO_START_ADDRESS     0x5FFFFFFCu
/* mxs40flashc MMIO start address */
#define CPUSS_FLASHC_MMIO_START_ADDRESS 0x5FFFFFFCu
/* mxs40flashc MPC MMIO start address */
#define CPUSS_FLASHC_MPC_START_ADDRESS  0x5FFFFFFCu
/* Number of sectors in FM */
#define CPUSS_FLASHC_SECTOR_M           4u
/* Size of MAIN NVM in 8 KB blocks for each pair of sectors. */
#define CPUSS_FLASHC_MAIN_N             64u
/* Size of WORK NVM in 8 KB blocks for each pair of sectors. */
#define CPUSS_FLASHC_WORK_Z             64u
/* Size of SFLASH NVM in 8 KB blocks in Sector 1. */
#define CPUSS_FLASHC_SFLASH_Y           32u
/* Size of refresh rows for each sector. */
#define CPUSS_FLASHC_REFRESH_ROW        64u
/* SFLASH sector number */
#define CPUSS_FLASHC_SFLASH_SECNUM      1u
/* Number of rows per sector */
#define CPUSS_FLASHC_ROWS_PER_SECTOR    512u
/* CM330 HMASTER ID */
#define CPUSS_CM33_0_HMASTER_ID         8u
/* CM331 HMASTER ID */
#define CPUSS_CM33_1_HMASTER_ID         0x0000FFFFu
/* ENABLED_DEBUG_TRACE 	 DT_BLOCK control Design-time value (i.e. 4'b1010) for PC
   enabled (non-blocked) for debug/trace, ~ENABLED_DEBUG_TRACE (4'b0101, the
   exactly inverted polarity of every bit) being official value for PC disabled
   (blocked) for debug/trace, however, all other (invalid) values also mean PC
   disabled for debug/trace, invalid values may indicate the MMIO is under
   attacks.) */
#define CPUSS_ENABLED_DEBUG_TRACE       10u
/* PC_AWARE_DEBUG 	 PC aware debug logic preset or not. */
#define CPUSS_PC_AWARE_DEBUG            1u
/* System RAM 0 size in KB */
#define CPUSS_CHIP_TOP_RAMC0_SIZE       256u
/* System RAM 1 size in kilobytes */
#define CPUSS_CHIP_TOP_RAMC1_SIZE       96u
/* System RAM 2 size in kilobytes */
#define CPUSS_CHIP_TOP_RAMC2_SIZE       1u
/* System Patchable ROM size in KB */
#define CPUSS_CHIP_TOP_PROMC_SIZE       64u
/* See MMIO2 instantiation or not */
#define CPUSS_CHIP_TOP_PROFILER_PRESENT 0u
/* ETAS Calibration support pin out present (automotive only) */
#define CPUSS_CHIP_TOP_CAL_SUP_NZ_PRESENT 0u
/* TRACE_LVL>0 */
#define CPUSS_CHIP_TOP_TRACE_PRESENT    1u
/* Platform Variant (0=ULL65, 1=MXS40-ULP, 2=MXS40E, 3=M0S8, 4=MXS40-HD, 5=F45,
   6=MXS40v2, 7=T28HPM, 8=T28HPL, 9=T28HPC, 10=S22) */
#define CPUSS_CHIP_TOP_PLATFORM_VARIANT 10u
/* RAM Vendor (0=Cypress, 1=Synopsys, 2=ARM, 3=Broadcom,4=TSMC) */
#define CPUSS_CHIP_TOP_RAM_VEND         2u
/* Width of HPROT */
#define CPUSS_CHIP_TOP_HPROT_WIDTH      7u
/* MS_CTL_P (Privileged) default value */
#define CPUSS_MS_CTL_STRUCT_MS_CTL_P_DEFAULT 1u
/* MS_CTL_NS (Non-secure) default value */
#define CPUSS_MS_CTL_STRUCT_MS_CTL_NS_DEFAULT 0u
/* MS_CTL_PC_MASK default value */
#define CPUSS_MS_CTL_STRUCT_MS_CTL_PC_MASK_DEFAULT 0u
/* Number of protection contexts supported. Legal range [3, 4, 6, 8] (CDT-336698) */
#define CPUSS_MS_CTL_STRUCT_PC_NR       8u
/* MS_CTL_PC (Protection Context) default value */
#define CPUSS_MS_PC_STRUCT_MS_CTL_PC_DEFAULT 0u
/* Cryptography SRAMs ECC present or not ('0': no, '1': yes) */
#define CRYPTO_ECC_PRESENT              0u
/* Cryptography SRAMs address ECC present or not ('0': no, '1': yes) */
#define CRYPTO_ECC_ADDR_PRESENT         0u
/* AES cipher support ('0': no, '1': yes) */
#define CRYPTO_AES                      0u
/* (Tripple) DES cipher support ('0': no, '1': yes) */
#define CRYPTO_DES                      0u
/* Chacha support ('0': no, '1': yes) */
#define CRYPTO_CHACHA                   0u
/* Pseudo random number generation support ('0': no, '1': yes) */
#define CRYPTO_PR                       0u
/* SHA1 hash support ('0': no, '1': yes) */
#define CRYPTO_SHA1                     0u
/* SHA2 hash support ('0': no, '1': yes) */
#define CRYPTO_SHA2                     1u
/* SHA3 hash support ('0': no, '1': yes) */
#define CRYPTO_SHA3                     1u
/* Cyclic Redundancy Check support ('0': no, '1': yes) */
#define CRYPTO_CRC                      1u
/* True random number generation support ('0': no, '1': yes) */
#define CRYPTO_TR                       0u
/* Vector unit support ('0': no, '1': yes) */
#define CRYPTO_VU                       0u
/* Galios/Counter Mode (GCM) support ('0': no, '1': yes) */
#define CRYPTO_GCM                      0u
/* Number of 32-bit words in the IP internal memory buffer (from the set [64, 128,
   256, 512, 1024, 2048, 4096], to allow for a 256 B, 512 B, 1 kB, 2 kB, 4 kB, 8
   kB and 16 kB memory buffer) */
#define CRYPTO_BUFF_SIZE                1024u
/* Decides Trim variant in MXS22 Platform - SRAM_TYPE = 0: S22:ULL:D114:HVT:SRAM -
   SRAM_TYPE = 1: S22:ULL:D114:RVT:SRAM - SRAM_TYPE = 2: S22:ULL:D140:HVT:SRAM -
   SRAM_TYPE = 3: S22:ULL:D140:RVT:SRAM - SRAM_TYPE = 4: S22:ULL:D140:HVT:RF -
   SRAM_TYPE = 5: S22:ULL:D140:RVT:RF - SRAM_TYPE = 6: S22:ULL:D217:HVT:RF -
   SRAM_TYPE = 7: S22:ULL:D217:RVT:RF */
#define CRYPTO_SRAM_TYPE                0u
/* Used to define signal width of "mmio_trim_ram_ctl_trim" to support separate RF
   and SRAM trims */
#define CRYPTO_TRIM_WIDTH               32u
/* 0=ULL65, 1=MXS40-ULP, 2=MXS40E, 3=M0S8, 4=MXS40-HD, 5=F45, 6=MXS40v2, 7=T28HPM,
   8=T28HPL, 9=T28HPC */
#define CRYPTO_PLATFORM_VARIANT         10u
/* RAM vendor (0=Cypress, 1=Synopsys, 2=ARM, 3=Broadcom,4=TSMC) */
#define CRYPTO_RAM_VEND                 2u
/* Trace level. Legal range [0,2] 0: No trace support 1: ITM trace (ITM, TPIU, and
   SWO) 2: ITM and ETM trace (ITM, ETM, TPIU, and SWO) Note: No support for CM33
   MTB. ETF present or not is determined by separate ETF_PRESENT parameter. */
#define DEBUG600_TRACE_LVL              2u
/* Embedded Trace FIFO present or not ('0': no, '1': yes) */
#define DEBUG600_ETF_PRESENT            1u
/* Width of the TPIU interface in bits ([1,4]) */
#define DEBUG600_TPIU_WIDTH             4u
/* Compiled cells vendor: 1:SNPS, 2:ARM, 3:BRCM */
#define DEBUG600_RAM_VEND               2u
/* PLATFORM VARIANT for ITCM SRAM (To determine ITCM SRAM memory type) */
#define DEBUG600_PLATFORM_VARIANT       10u
/* ECOREV Value to the Coresight components */
#define DEBUG600_REVAND                 0u
/* CM55_0 present or not. */
#define DEBUG600_CM55_0_PRESENT         0u
/* CM55_1 present or not. */
#define DEBUG600_CM55_1_PRESENT         0u
/* CM33_1 present or not. */
#define DEBUG600_CM33_1_PRESENT         0u
/* Length of JTAG instruction register. Supported Values [4,8] */
#define DEBUG600_JTAG_IR_LENGTH         8u
/* DT_BLOCK control Design-time value (i.e. 4'b1010) for PC enabled (non-blocked)
   for debug/trace, ~ENABLED_DEBUG_TRACE (4'b0101, the exactly inverted polarity
   of every bit) being official value for PC disabled (blocked) for debug/trace,
   however, all other (invalid) values also mean PC disabled for debug/trace,
   invalid values may indicate the MMIO is under attacks. */
#define DEBUG600_ENABLED_DEBUG_TRACE    10u
/* DT_BLOCK for AHB-AP of M33_0 Respective bits HIGH when PC in M33_0 present
   ((0xFFFF >> (16 - PC_NR)), all LOW when M33_0_DT_BLOCK not needed */
#define DEBUG600_DT_BLOCK_M33_0_PRESENT 255u
/* DT_BLOCK for AHB-AP of M33_1 Respective bits HIGH when PC in M33_1 present
   ((0xFFFF >> (16 - PC_NR)), all LOW when M33_1_DT_BLOCK not needed or M33_1
   not present */
#define DEBUG600_DT_BLOCK_M33_1_PRESENT 0u
/* DT_BLOCK for AHB-AP of M55_0 Respective bits HIGH when PC in M55_0 present
   ((0xFFFF >> (16 - PC_NR)), all LOW when M55_0_DT_BLOCK not needed or M55_0
   not present */
#define DEBUG600_DT_BLOCK_M55_0_PRESENT 0u
/* DT_BLOCK for AHB-AP of M55_1 Respective bits HIGH when PC in M55_1 present
   ((0xFFFF >> (16 - PC_NR)), all LOW when M55_1_DT_BLOCK not needed or M55_1
   not present */
#define DEBUG600_DT_BLOCK_M55_1_PRESENT 0u
/* CoreSight Part Identification Number */
#define DEBUG600_JEPID                  65u
/* CoreSight Part Identification Number */
#define DEBUG600_JEPCONTINUATION        0u
/* CoreSight Part Identification Number */
#define DEBUG600_FAMILYID               285u
/* VT type of instantiated tech cells through mxtk. */
#define DEBUG600_CELL_VT_TYPE           0u
/* Number of HFCLK roots present. Must be > 0. Must be same as set for SRSS */
#define DFT_NUM_HFROOT                  5u
/* Width of clk_occ_fast output bus (number of external OCCs) */
#define DFT_EXT_OCC                     0u
/* Number of PLLs usable as struct mode clock source (number of clk_occ_fast
   clocks). Not expected to be more than 4 */
#define DFT_NUM_FASTCLK                 4u
/* Number of select signals to control each FASTCLK multiplexer. Not expected to
   be more than 2 */
#define DFT_NUM_FASTCLK_SEL             1u
/* Number of MBIST controllers with corresponding mbist(pg)_done and mbist(pg)_go
   signals. Value defined by CIC during Pass 1. */
#define DFT_MBIST_C_NUM                 1u
/* Number of LBIST controllers. One LBIST controller on top level and one LBIST
   controller in each optional HDFT block */
#define DFT_LBIST_C_NUM                 1u
/* Number of MBISR chains. Separate chains are required for power domains that can
   be enabled independently */
#define DFT_MBISR_CH_NUM                1u
/* Defines if (Burn-In) Monitor function is present */
#define DFT_MONITOR_PRESENT             0u
/* Defines if Mentor BISR controller is present (controls generation of control
   and status register) */
#define DFT_MENTOR_BISR_PRESENT         1u
/* Defines if Direct MBIST Access function is present (controls generation of
   control and status registers) */
#define DFT_DIRECT_MBIST_ACCESS_PRESENT 0u
/* Defines if DIRECT_MBIST*SEL and DIRECT_MBIST*_RESULT registers are generated
   (only used for DIRECT_MBIST_ACCESS_PRESENT=1) */
#define DFT_DIRECT_MBIST_CTRL_ACCESS_PRESENT 0u
/* Controls generation of BIST_STEP_SEL_EN and BIST_STEP_SEL register fields
   within DIRECT_MBIST_CTL reg (only used for DIRECT_MBIST_ACCESS_PRESENT=1) */
#define DFT_DIRECT_MBIST_STEP_ACCESS_PRESENT 0u
/* Controls generation of BIST_MEM_SEL_EN and BIST_MEM_SEL register fields within
   DIRECT_MBIST_CTL reg (only used for DIRECT_MBIST_ACCESS_PRESENT=1) */
#define DFT_DIRECT_MBIST_MEM_ACCESS_PRESENT 0u
/* Number of HLBs with Direct MBIST Access function (only used for
   DIRECT_MBIST_ACCESS_PRESENT=1) */
#define DFT_DIRECT_MBIST_BAP_NUM        1u
/* Maximum value of MBIST controllers connected to single BAP (only used for
   DIRECT_MBIST_ACCESS_PRESENT=1) */
#define DFT_DIRECT_MBIST_CTRL_NUM       1u
/* local parameter: chooses to instantiate mxdft_rram_gasket or not - depends on
   whether Rram is used to store repair signature */
#define DFT_RRAM_REPAIR_STORAGE         1u
/* Must be set to 1 when using this mxdft version in MXS40Sv2 devices */
#define DFT_PLATFORM_MXS40SV2           1u
/* local parameter: Number of repair bytes allocated in the Rram for storing the
   repair signature */
#define DFT_NUM_REP_BYTE                64u
/* Ring Oscillator Instantiation Enablement parameter */
#define DFT_RING_OSC_INST               1u
/* CLK_HF_MUX_BYP_BUF - bypass OCC muxing logic */
#define DFT_CLK_HF_MUX_BYP_BUF          1u
/* RUN_TEST_IDLE - run test idle FSM code */
#define DFT_RUN_TEST_IDLE               0u
/* SHIFT_DR Code */
#define DFT_SHIFT_DR                    0u
/* EXIT1_DR - EXIT1_DR FSM Code */
#define DFT_EXIT1_DR                    0u
/* CACHE Repairs */
#define DFT_CACHE_ADDR_W                3u
/* Number of AHB5 "hmaster[]" bits ([1, 8]). */
#define DFT_MASTER_WIDTH                6u
/* Number of AHB5 "userwidth[]" bits ([1, 8]). */
#define DFT_USER_WIDTH                  4u
/* Number of edt IO channels */
#define DFT_NUM_EDT_CHAN                1u
/* Used for mxdft_tap: controls generation of logic for "TDR capture&update via
   MMIO" (default value is 1) */
#define DFT_CAP_UP_PRESENT              0u
/* Rram Controller SRAM Repair OTP Offset */
#define DFT_NVM_OFFSET                  0x4C640000u
/* Number of DataWire channels ([1, 512]) */
#define DW_CH_NR                        16u
/* DataWire SRAM ECC present or not ('0': no, '1': yes) */
#define DW_ECC_PRESENT                  0u
/* DataWire SRAM address ECC present or not ('0': no, '1': yes) */
#define DW_ECC_ADDR_PRESENT             0u
#define DW_CH_NR_WIDTH                  1u
#define DW_CH_STRUCT_ECC_PRESENT        0u
/* Cache SRAM ECC present or not ('0': no, '1': yes) */
#define ICACHE_ECC_PRESENT              0u
/* Number of Ports */
#define IOCL_PORT_NR                    6u
/* Number if Smartio Ports */
#define IOCL_SMARTIO_PORT_NR            0u
/* Smartio Present in Design */
#define IOCL_SMARTIO_PRESENT            0u
/* Number of IO input Triggers */
#define IOCL_TR_IO_IN                   8u
/* Number of IO Output Triggers */
#define IOCL_TR_IO_OUT                  2u
/* Number of Ports */
#define IOCL_GPIO_GPIO_PORT_NR          6u
#define IOCL_GPIO_PRT_DS_CTRL           0u
#define IOCL_GPIO_PRT_AUTOLVL           0u
/* Secure Extension Present */
#define IOCL_GPIO_PRT_SECEXT            1u
/* Number of Ports */
#define IOCL_HSIOM_HSIOM_PORT_NR        6u
/* IO0 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT0 1u
/* IO1 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT1 1u
/* IO2 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT2 1u
/* IO3 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT3 1u
/* IO4 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT4 1u
/* IO5 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT5 1u
/* IO6 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT6 1u
/* IO7 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_OUT7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_IO7 1u
/* IO0 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH0 1u
/* IO1 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH1 1u
/* IO2 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH2 1u
/* IO3 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH3 1u
/* IO4 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH4 1u
/* IO5 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH5 1u
/* IO6 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH6 1u
/* IO7 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_WIDTH7 1u
/* IO0 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH0 3u
/* IO1 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH1 3u
/* IO2 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH2 3u
/* IO3 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH3 3u
/* IO4 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH4 3u
/* IO5 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH5 3u
/* IO6 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH6 3u
/* IO7 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVESEL_WIDTH7 3u
/* IO0 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH0 3u
/* IO1 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH1 3u
/* IO2 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH2 3u
/* IO3 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH3 3u
/* IO4 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH4 3u
/* IO5 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH5 3u
/* IO6 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH6 3u
/* IO7 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_WIDTH7 3u
/* IO0 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH0 0u
/* IO1 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH1 0u
/* IO2 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH2 0u
/* IO3 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH3 0u
/* IO4 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH4 0u
/* IO5 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH5 0u
/* IO6 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH6 0u
/* IO7 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_PULLUP_WIDTH7 0u
/* IO0 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW0 1u
/* IO1 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW1 1u
/* IO2 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW2 1u
/* IO3 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW3 1u
/* IO4 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW4 1u
/* IO5 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW5 1u
/* IO6 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW6 1u
/* IO7 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW7 1u
/* Port is a HSIO ( 0 - HSIO, 1 - Regular IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLOW 1u
/* Slew Extension present in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_SLEW_EXT 1u
/* Resistor Config Bits for I3C IO */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_RES_CFG 0u
/* Drive Extension Config Register ( 4 bits drive mode ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_DRIVEMODE_EXT 0u
/* Capsence/Analog IO in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR0_GPIO_PRT_MSCV3 0u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_PRT_IO7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_HSIOM_SECURE_PRT_IO7 1u
/* Port Present ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR0_IOCL_Ports 1u
/* Port Has Smartio */
#define IOCL_HSIOM_HSIOM_PORT_NR0_IOCL_SMARTIO_PORT 0u
/* IO0 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT0 1u
/* IO1 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT1 1u
/* IO2 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT2 1u
/* IO3 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT3 1u
/* IO4 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT4 1u
/* IO5 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT5 1u
/* IO6 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT6 1u
/* IO7 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_OUT7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_IO7 1u
/* IO0 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH0 1u
/* IO1 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH1 1u
/* IO2 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH2 1u
/* IO3 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH3 1u
/* IO4 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH4 1u
/* IO5 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH5 1u
/* IO6 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH6 1u
/* IO7 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_WIDTH7 1u
/* IO0 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH0 3u
/* IO1 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH1 3u
/* IO2 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH2 3u
/* IO3 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH3 3u
/* IO4 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH4 3u
/* IO5 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH5 3u
/* IO6 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH6 3u
/* IO7 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVESEL_WIDTH7 3u
/* IO0 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH0 3u
/* IO1 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH1 3u
/* IO2 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH2 3u
/* IO3 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH3 3u
/* IO4 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH4 3u
/* IO5 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH5 3u
/* IO6 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH6 3u
/* IO7 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_WIDTH7 3u
/* IO0 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH0 0u
/* IO1 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH1 0u
/* IO2 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH2 0u
/* IO3 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH3 0u
/* IO4 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH4 0u
/* IO5 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH5 0u
/* IO6 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH6 0u
/* IO7 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_PULLUP_WIDTH7 0u
/* IO0 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW0 1u
/* IO1 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW1 1u
/* IO2 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW2 1u
/* IO3 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW3 1u
/* IO4 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW4 1u
/* IO5 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW5 1u
/* IO6 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW6 1u
/* IO7 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW7 1u
/* Port is a HSIO ( 0 - HSIO, 1 - Regular IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLOW 1u
/* Slew Extension present in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_SLEW_EXT 1u
/* Resistor Config Bits for I3C IO */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_RES_CFG 0u
/* Drive Extension Config Register ( 4 bits drive mode ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_DRIVEMODE_EXT 0u
/* Capsence/Analog IO in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR1_GPIO_PRT_MSCV3 0u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_PRT_IO7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_HSIOM_SECURE_PRT_IO7 1u
/* Port Present ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR1_IOCL_Ports 1u
/* Port Has Smartio */
#define IOCL_HSIOM_HSIOM_PORT_NR1_IOCL_SMARTIO_PORT 0u
/* IO0 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT0 1u
/* IO1 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT1 1u
/* IO2 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT2 1u
/* IO3 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT3 1u
/* IO4 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT4 1u
/* IO5 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT5 1u
/* IO6 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT6 1u
/* IO7 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_OUT7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_IO7 1u
/* IO0 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH0 1u
/* IO1 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH1 1u
/* IO2 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH2 1u
/* IO3 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH3 1u
/* IO4 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH4 1u
/* IO5 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH5 1u
/* IO6 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH6 1u
/* IO7 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_WIDTH7 1u
/* IO0 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH0 3u
/* IO1 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH1 3u
/* IO2 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH2 3u
/* IO3 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH3 3u
/* IO4 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH4 3u
/* IO5 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH5 3u
/* IO6 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH6 3u
/* IO7 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVESEL_WIDTH7 3u
/* IO0 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH0 3u
/* IO1 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH1 3u
/* IO2 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH2 3u
/* IO3 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH3 3u
/* IO4 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH4 3u
/* IO5 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH5 3u
/* IO6 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH6 3u
/* IO7 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_WIDTH7 3u
/* IO0 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH0 0u
/* IO1 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH1 0u
/* IO2 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH2 0u
/* IO3 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH3 0u
/* IO4 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH4 0u
/* IO5 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH5 0u
/* IO6 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH6 0u
/* IO7 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_PULLUP_WIDTH7 0u
/* IO0 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW0 1u
/* IO1 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW1 1u
/* IO2 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW2 1u
/* IO3 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW3 1u
/* IO4 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW4 1u
/* IO5 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW5 1u
/* IO6 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW6 1u
/* IO7 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW7 1u
/* Port is a HSIO ( 0 - HSIO, 1 - Regular IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLOW 1u
/* Slew Extension present in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_SLEW_EXT 1u
/* Resistor Config Bits for I3C IO */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_RES_CFG 0u
/* Drive Extension Config Register ( 4 bits drive mode ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_DRIVEMODE_EXT 0u
/* Capsence/Analog IO in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR2_GPIO_PRT_MSCV3 0u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_PRT_IO7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_HSIOM_SECURE_PRT_IO7 1u
/* Port Present ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR2_IOCL_Ports 1u
/* Port Has Smartio */
#define IOCL_HSIOM_HSIOM_PORT_NR2_IOCL_SMARTIO_PORT 0u
/* IO0 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT0 0u
/* IO1 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT1 0u
/* IO2 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT2 1u
/* IO3 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT3 1u
/* IO4 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT4 1u
/* IO5 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT5 1u
/* IO6 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT6 1u
/* IO7 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_OUT7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_IO7 1u
/* IO0 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH0 1u
/* IO1 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH1 1u
/* IO2 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH2 1u
/* IO3 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH3 1u
/* IO4 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH4 1u
/* IO5 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH5 1u
/* IO6 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH6 1u
/* IO7 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_WIDTH7 1u
/* IO0 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH0 3u
/* IO1 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH1 3u
/* IO2 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH2 3u
/* IO3 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH3 3u
/* IO4 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH4 3u
/* IO5 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH5 3u
/* IO6 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH6 3u
/* IO7 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVESEL_WIDTH7 3u
/* IO0 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH0 3u
/* IO1 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH1 3u
/* IO2 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH2 3u
/* IO3 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH3 3u
/* IO4 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH4 3u
/* IO5 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH5 3u
/* IO6 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH6 3u
/* IO7 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_WIDTH7 3u
/* IO0 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH0 0u
/* IO1 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH1 0u
/* IO2 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH2 0u
/* IO3 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH3 0u
/* IO4 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH4 0u
/* IO5 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH5 0u
/* IO6 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH6 0u
/* IO7 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_PULLUP_WIDTH7 0u
/* IO0 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW0 1u
/* IO1 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW1 1u
/* IO2 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW2 1u
/* IO3 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW3 1u
/* IO4 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW4 1u
/* IO5 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW5 1u
/* IO6 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW6 1u
/* IO7 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW7 1u
/* Port is a HSIO ( 0 - HSIO, 1 - Regular IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLOW 1u
/* Slew Extension present in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_SLEW_EXT 1u
/* Resistor Config Bits for I3C IO */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_RES_CFG 0u
/* Drive Extension Config Register ( 4 bits drive mode ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_DRIVEMODE_EXT 0u
/* Capsence/Analog IO in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR3_GPIO_PRT_MSCV3 0u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_PRT_IO7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_HSIOM_SECURE_PRT_IO7 1u
/* Port Present ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR3_IOCL_Ports 1u
/* Port Has Smartio */
#define IOCL_HSIOM_HSIOM_PORT_NR3_IOCL_SMARTIO_PORT 0u
/* IO0 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT0 1u
/* IO1 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT1 1u
/* IO2 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT2 1u
/* IO3 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT3 1u
/* IO4 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT4 1u
/* IO5 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT5 1u
/* IO6 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT6 1u
/* IO7 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_OUT7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_IO7 1u
/* IO0 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH0 1u
/* IO1 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH1 1u
/* IO2 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH2 1u
/* IO3 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH3 1u
/* IO4 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH4 1u
/* IO5 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH5 1u
/* IO6 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH6 1u
/* IO7 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_WIDTH7 1u
/* IO0 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH0 3u
/* IO1 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH1 3u
/* IO2 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH2 3u
/* IO3 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH3 3u
/* IO4 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH4 3u
/* IO5 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH5 3u
/* IO6 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH6 3u
/* IO7 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVESEL_WIDTH7 3u
/* IO0 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH0 3u
/* IO1 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH1 3u
/* IO2 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH2 3u
/* IO3 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH3 3u
/* IO4 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH4 3u
/* IO5 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH5 3u
/* IO6 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH6 3u
/* IO7 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_WIDTH7 3u
/* IO0 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH0 0u
/* IO1 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH1 0u
/* IO2 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH2 0u
/* IO3 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH3 0u
/* IO4 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH4 0u
/* IO5 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH5 0u
/* IO6 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH6 0u
/* IO7 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_PULLUP_WIDTH7 0u
/* IO0 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW0 1u
/* IO1 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW1 1u
/* IO2 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW2 1u
/* IO3 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW3 1u
/* IO4 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW4 1u
/* IO5 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW5 1u
/* IO6 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW6 1u
/* IO7 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW7 1u
/* Port is a HSIO ( 0 - HSIO, 1 - Regular IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLOW 1u
/* Slew Extension present in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_SLEW_EXT 1u
/* Resistor Config Bits for I3C IO */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_RES_CFG 0u
/* Drive Extension Config Register ( 4 bits drive mode ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_DRIVEMODE_EXT 0u
/* Capsence/Analog IO in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR4_GPIO_PRT_MSCV3 0u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_PRT_IO7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_HSIOM_SECURE_PRT_IO7 1u
/* Port Present ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR4_IOCL_Ports 1u
/* Port Has Smartio */
#define IOCL_HSIOM_HSIOM_PORT_NR4_IOCL_SMARTIO_PORT 0u
/* IO0 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT0 1u
/* IO1 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT1 1u
/* IO2 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT2 1u
/* IO3 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT3 1u
/* IO4 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT4 1u
/* IO5 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT5 1u
/* IO6 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT6 1u
/* IO7 Output buffer Presentin the given port ( 1 - Output buffer Present, 0 - not
   Output buffer Present) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_OUT7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_IO7 1u
/* IO0 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH0 1u
/* IO1 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH1 1u
/* IO2 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH2 1u
/* IO3 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH3 1u
/* IO4 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH4 1u
/* IO5 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH5 1u
/* IO6 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH6 1u
/* IO7 Slew Width bits (0 - no IO, 1 - Default) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_WIDTH7 1u
/* IO0 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH0 3u
/* IO1 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH1 3u
/* IO2 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH2 3u
/* IO3 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH3 3u
/* IO4 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH4 3u
/* IO5 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH5 3u
/* IO6 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH6 3u
/* IO7 Drive Selection bits (0 - no IO, 3 -Default ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVESEL_WIDTH7 3u
/* IO0 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH0 3u
/* IO1 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH1 3u
/* IO2 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH2 3u
/* IO3 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH3 3u
/* IO4 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH4 3u
/* IO5 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH5 3u
/* IO6 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH6 3u
/* IO7 Drive Mode bits (0 - no IO, 3 -Default, 4 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_WIDTH7 3u
/* IO0 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH0 0u
/* IO1 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH1 0u
/* IO2 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH2 0u
/* IO3 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH3 0u
/* IO4 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH4 0u
/* IO5 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH5 0u
/* IO6 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH6 0u
/* IO7 I3C IO Resistor Pull up width ( 0 - no I3C IO, 3 - I3C IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_PULLUP_WIDTH7 0u
/* IO0 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW0 1u
/* IO1 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW1 1u
/* IO2 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW2 1u
/* IO3 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW3 1u
/* IO4 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW4 1u
/* IO5 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW5 1u
/* IO6 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW6 1u
/* IO7 ( 0 -no IO/HSIO, 1 - normal IO) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW7 1u
/* Port is a HSIO ( 0 - HSIO, 1 - Regular IO ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLOW 1u
/* Slew Extension present in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_SLEW_EXT 0u
/* Resistor Config Bits for I3C IO */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_RES_CFG 0u
/* Drive Extension Config Register ( 4 bits drive mode ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_DRIVEMODE_EXT 0u
/* Capsence/Analog IO in Port */
#define IOCL_HSIOM_HSIOM_PORT_NR5_GPIO_PRT_MSCV3 0u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_PRT_IO7 1u
/* IO0 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO0 1u
/* IO1 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO1 1u
/* IO2 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO2 1u
/* IO3 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO3 1u
/* IO4 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO4 1u
/* IO5 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO5 1u
/* IO6 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO6 1u
/* IO7 Present in the given port ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_HSIOM_SECURE_PRT_IO7 1u
/* Port Present ( 1 - present , 0 - not present ) */
#define IOCL_HSIOM_HSIOM_PORT_NR5_IOCL_Ports 1u
/* Port Has Smartio */
#define IOCL_HSIOM_HSIOM_PORT_NR5_IOCL_SMARTIO_PORT 0u
/* Analog IO Present in Design */
#define IOCL_HSIOM_CFG_ANA_IO_PRESENT   0u
/* Number of AMUX Cells */
#define IOCL_HSIOM_CFG_AMUX_SPLIT_NR    6u
/* Number of Monitor Enable bits 0 -32 */
#define IOCL_HSIOM_CFG_MONITOR_EN0      0u
/* Number of Monitor Enable bits 0 -32 */
#define IOCL_HSIOM_CFG_MONITOR_EN1      0u
/* Number of Monitor Enable bits 0 -32 */
#define IOCL_HSIOM_CFG_MONITOR_EN2      0u
/* Number of Monitor Enable bits 0 -32 */
#define IOCL_HSIOM_CFG_MONITOR_EN3      0u
/* Secure Extension Present */
#define IOCL_HSIOM_SECURE_PRT_SECEXT    1u
/* Mask of SMARTIO instances presence */
#define IOCL_SMARTIO_SMARTIO_MASK       0u
/* Number of VDDIO domains */
#define IOCL_SUPPLY_INTERRUPT_VDDIO_CNT 2u
/* GPIO ports in 0 to 31 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_SEC_B_0_31 6u
/* GPIO ports in 63 to 32 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_SEC_B_32_63 0u
/* GPIO ports in 95 to 64 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_SEC_B_64_95 0u
/* GPIO ports in 127 to 96 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_SEC_B_96_127 0u
/* GPIO ports in 0 to 31 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_B_0_31 6u
/* GPIO ports in 63 to 32 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_B_32_63 0u
/* GPIO ports in 95 to 64 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_B_64_95 0u
/* GPIO ports in 127 to 96 */
#define IOCL_SUPPLY_INTERRUPT_GPIO_PORT_B_96_127 0u
/* Page size in # of 32-bit words (1: 4 bytes, 2: 8 bytes, ... */
#define IPC_PA_SIZE                     1u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define IPC_MASTER_WIDTH                6u
#define IPC_IPC_NR                      4u
#define IPC_IPC_IRQ_NR                  2u
/* Retention policy: 0: all IP is in non-retention domain, 1: all IP is in
   retention domain, 2: all architecturally visible registers are in retention.
   Pipeline registers are removed from retention (without UPF) */
#define MXACE64_RETENTION               0u
/* Adds the NRNGA hard-macro to continuously seed the PRNG: 0: NRNGA module is not
   instantiated 1: NRNGA module is instantiated */
#define MXACE64_NRNGA_INTEGRATION       1u
/* Enables the implementation of the error-correction code: 0: no ECC implemented
   1: ECC implemented */
#define MXACE64_SRAM_ECC                0u
/* The number of bits implemented in the MMIO register ACE_SRAM_ASSIST. */
#define MXACE64_SRAM_ASSIST_BITS        0u
/* The reset value of ACE_SRAM_ASSIST SFR. */
#define MXACE64_SRAM_ASSIST_RESET       0u
/* The RAM size in bytes (ignoring ECC). Valid values: 4kB, 8kB, multiples of 8kB,
   max 64kB. */
#define MXACE64_SRAM_BYTES              0x00002000u
/* Selects how QDENY feature is implemented: 0: the QDENY_RESPONSE config.
   register is implemented, but the hardware never denies a q-request, 1: QDENY
   is implemented according to the configuration register QDENY_RESPONSE */
#define MXACE64_QDENY_IMPLEMENTED       0u
/* MXSRAM: SRAM Type 0=S22:ULL:D114:HVT:SRAM, 1=S22:ULL:D114:RVT:SRAM,
   2=S22:ULL:D140:HVT:SRAM, 3=S22:ULL:D140:RVT:SRAM, 4=S22:ULL:D140:HVT:RF,
   5=S22:ULL:D140:RVT:RF, 6=S22:ULL:D217:HVT:RF, 7=S22:ULL:D217:RVT:RF */
#define MXACE64_SRAM_TYPE               2u
/* MXSRAM_SW: Retention Policy. Allowed Values: 0: no retention 1: retention 2:
   deep sleep RAM retention */
#define MXACE64_RETENTION_POLICY        0u
/* USE_POWER_ON_DOMAIN(0: no, 1: yes) 0: ALM_MON and SEED_* SFRs NonRetention 1:
   ALM_MON and SEED_* SFRs DeepSleep Note: This parameter is only verified for
   value 0. */
#define MXAES_USE_POWER_ON_DOMAIN       0u
/* IKS_KWORD_NB (Number of 32-bit key words in IKS. 0:MXAES does not support
   internal key storage. 1-96:Number of key words available in IKS. IKS_KWORD_NB
   has to be set to a multiple of 4.) */
#define MXAES_IKS_KWORD_NB              0u
/* IKS_RESET[2*IKS_KWORD_NB+2] (Reset value array IKS_RESET[2*IKS_KWORD_NB+2]
   range from 2*IKS_KWORD_NB+2{h0..0} to 2*IKS_KWORD_NB+2{hF..F} This array of
   parameters contains the reset value of IKS. It contains 24 times 32-bit
   random values which shall be chosen randomly. The IKS_RESET[2* k] (even)
   words are for share 0 and the (odd) IKS_RESET[2* k+1] words are for share 1.
   Example: IKS_RESET[0] gives the 32-bit reset value of share 0 of the key word
   0 of IKS and IKS_RESET[1] for the share 1 of the key word 0 of IKS. Example:
   IKS_RESET[2] gives the 32-bit reset value of share 0 of the key word 1 of IKS
   and IKS_RESET[3] for the share 1 of the key word 1 of IKS. */
#define MXAES_IKS_RESET                 0u
/* EXTERNAL_ACCESS_MANAGEMENT (0: HAUSER value is evaluated for access rights
   management of MXAES, 1: HAUSER[0] is forced to 0 by MXAES peripheral(i.e.
   MXAES is in BOS access mode)). Note that a MXAES design with
   EXTERNAL_ACCESS_MANAGEMENT=0 and where HAUSER[0]=1, NRNGA_INTEGRATION shall
   be set to 1 because PC0/BOS seeding is not possible. */
#define MXAES_EXTERNAL_ACCESS_MANAGEMENT 0u
/* NRNGA_INTEGRATION (0: no, 1: yes) 0: 4-times SW seeding required 1: NRNGA
   seeding source available */
#define MXAES_Unmasked_user_range_2_2_NRNGA_INTEGRATION 1u
/* CM33[0] should be 0, CM33[1] should have 1 */
#define MXCM33_CPU_WAIT_DEFAULT         0u
/* Number of CPU interrupts used when SYSTEM_IRQ_PRESENT is '1'. Legal values 8,
   16. */
#define MXCM33_CM33_INT_NR              8u
/* IRQ expander present ('0': no, '1': yes) */
#define MXCM33_SYSTEM_IRQ_PRESENT       0u
/* CM33[0] should be 1, CM33[1] should have 0 */
#define MXCM33_PC_MON_PRESENT           1u
/* Number of system interrupt inputs to CPUSS */
#define MXCM33_SYSTEM_INT_NR            109u
/* TrustZone security extention present or not */
#define MXCM33_SECEXT                   1u
/* FPU extention present or not */
#define MXCM33_FPU_PRESENT              1u
/* DSP extention present or not */
#define MXCM33_DSP_PRESENT              1u
/* Default value for CM33 Secure Vector table base address */
#define MXCM33_CM33_S_VECTOR_TABLE_DEFAULT 0x00210000u
/* Default value for CM33 Non-secure Vector table base address */
#define MXCM33_CM33_NS_VECTOR_TABLE_DEFAULT 0x00010000u
/* Number of FAULT infrastructure channels ([1, 4]) */
#define MXFAULT_FAULT_NR                3u
/* Instantiate the TRNG_DBG register (0: do not instantiate, 1: Instantiate) */
#define MXTRNG_DEBUG_FEATURES           1u
/* Number of PDM structures ({2, 4, 6, 8}]). */
#define PDM_NR                          2u
/* AHB5 h*user width. */
#define PERI_USER_WIDTH                 4u
/* AHB5 hprot width */
#define PERI_HPROT_WIDTH                7u
/* Master interface presence mask (4 bits) */
#define PERI_MS_PRESENT                 3u
/* Clock control functionality present ('0': no, '1': yes) */
#define PERI_GROUP_PRESENT0_PERI_GROUP_CLOCK_PRESENT 0u
/* Defines if peripheral group is PERI_TYPE5; 1- type5 peripheral group, 0- not
   type5 peripheral group */
#define PERI_GROUP_PRESENT0_PERI_GROUP_PERI_TYPE5_PRESENT 0u
/* Default value for SL_CTL register value on POR. RTL is hard coded Group-0 it is
   0xFFFF_FFFF Group-1 to Group-15 it is 0x000_0000 */
#define PERI_GROUP_PRESENT0_PERI_GROUP_SL_CTL_DEFAULT 0xFFFFFFFFu
/* Clock group divider default value (This is not used in RTL yet, for SW usage) */
#define PERI_GROUP_PRESENT0_PERI_GROUP_GROUP_CLOCK_CTL_DIV_DEFAULT 0u
/* Clock control functionality present ('0': no, '1': yes) */
#define PERI_GROUP_PRESENT1_PERI_GROUP_CLOCK_PRESENT 1u
/* Defines if peripheral group is PERI_TYPE5; 1- type5 peripheral group, 0- not
   type5 peripheral group */
#define PERI_GROUP_PRESENT1_PERI_GROUP_PERI_TYPE5_PRESENT 0u
/* Default value for SL_CTL register value on POR. RTL is hard coded Group-0 it is
   0xFFFF_FFFF Group-1 to Group-15 it is 0x000_0000 */
#define PERI_GROUP_PRESENT1_PERI_GROUP_SL_CTL_DEFAULT 0u
/* Clock group divider default value (This is not used in RTL yet, for SW usage) */
#define PERI_GROUP_PRESENT1_PERI_GROUP_GROUP_CLOCK_CTL_DIV_DEFAULT 0u
/* Clock control functionality present ('0': no, '1': yes) */
#define PERI_GROUP_PRESENT2_PERI_GROUP_CLOCK_PRESENT 0u
/* Defines if peripheral group is PERI_TYPE5; 1- type5 peripheral group, 0- not
   type5 peripheral group */
#define PERI_GROUP_PRESENT2_PERI_GROUP_PERI_TYPE5_PRESENT 0u
/* Default value for SL_CTL register value on POR. RTL is hard coded Group-0 it is
   0xFFFF_FFFF Group-1 to Group-15 it is 0x000_0000 */
#define PERI_GROUP_PRESENT2_PERI_GROUP_SL_CTL_DEFAULT 0u
/* Clock group divider default value (This is not used in RTL yet, for SW usage) */
#define PERI_GROUP_PRESENT2_PERI_GROUP_GROUP_CLOCK_CTL_DIV_DEFAULT 1u
/* Clock control functionality present ('0': no, '1': yes) */
#define PERI_GROUP_PRESENT3_PERI_GROUP_CLOCK_PRESENT 0u
/* Defines if peripheral group is PERI_TYPE5; 1- type5 peripheral group, 0- not
   type5 peripheral group */
#define PERI_GROUP_PRESENT3_PERI_GROUP_PERI_TYPE5_PRESENT 0u
/* Default value for SL_CTL register value on POR. RTL is hard coded Group-0 it is
   0xFFFF_FFFF Group-1 to Group-15 it is 0x000_0000 */
#define PERI_GROUP_PRESENT3_PERI_GROUP_SL_CTL_DEFAULT 0u
/* Clock group divider default value (This is not used in RTL yet, for SW usage) */
#define PERI_GROUP_PRESENT3_PERI_GROUP_GROUP_CLOCK_CTL_DIV_DEFAULT 0u
/* Clock control functionality present ('0': no, '1': yes) */
#define PERI_GROUP_PRESENT4_PERI_GROUP_CLOCK_PRESENT 0u
/* Defines if peripheral group is PERI_TYPE5; 1- type5 peripheral group, 0- not
   type5 peripheral group */
#define PERI_GROUP_PRESENT4_PERI_GROUP_PERI_TYPE5_PRESENT 0u
/* Default value for SL_CTL register value on POR. RTL is hard coded Group-0 it is
   0xFFFF_FFFF Group-1 to Group-15 it is 0x000_0000 */
#define PERI_GROUP_PRESENT4_PERI_GROUP_SL_CTL_DEFAULT 0u
/* Clock group divider default value (This is not used in RTL yet, for SW usage) */
#define PERI_GROUP_PRESENT4_PERI_GROUP_GROUP_CLOCK_CTL_DIV_DEFAULT 0u
/* Clock control functionality present ('0': no, '1': yes) */
#define PERI_GROUP_PRESENT5_PERI_GROUP_CLOCK_PRESENT 0u
/* Defines if peripheral group is PERI_TYPE5; 1- type5 peripheral group, 0- not
   type5 peripheral group */
#define PERI_GROUP_PRESENT5_PERI_GROUP_PERI_TYPE5_PRESENT 0u
/* Default value for SL_CTL register value on POR. RTL is hard coded Group-0 it is
   0xFFFF_FFFF Group-1 to Group-15 it is 0x000_0000 */
#define PERI_GROUP_PRESENT5_PERI_GROUP_SL_CTL_DEFAULT 0u
/* Clock group divider default value (This is not used in RTL yet, for SW usage) */
#define PERI_GROUP_PRESENT5_PERI_GROUP_GROUP_CLOCK_CTL_DIV_DEFAULT 0u
/* Number of asynchronous PCLK groups */
#define PERI_PCLK_GROUP_NR              4u
/* Timeout functionality present ('0': no, '1': yes) */
#define PERI_TIMEOUT_PRESENT            1u
/* AHB ERROR response reporting present ('0': no, '1':yes) */
#define PERI_AHB_ERROR_PRESENT          1u
/* Trigger module present ('0': no, '1': yes) */
#define PERI_TR                         1u
/* Number of trigger groups */
#define PERI_TR_GROUP_NR                8u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR0_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR1_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR2_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR3_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR4_TR_GROUP_TR_MANIPULATION_PRESENT 0u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR5_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR6_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* Trigger group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_GROUP_NR7_TR_GROUP_TR_MANIPULATION_PRESENT 1u
/* 1-to-1 group trigger manipulation logic present ('0': no, '1': yes) */
#define PERI_TR_1TO1_GROUP_NR_TR_1TO1_GROUP_TR_1TO1_MANIPULATION_PRESENT 1u
/* Divider number width: max(1,roundup(log2(max(DIV_*_NR))) */
#define PERI_GR_DIV_ADDR_WIDTH          3u
/* Number of asynchronous PCLK groups */
#define PERI_PERI_PCLK_PCLK_GROUP_NR    4u
/* Number of 8.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_8_VECT 0u
/* Number of 16.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_VECT 0u
/* Number of 16.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_16_5_VECT 0u
/* Number of 24.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_DIV_24_5_VECT 1u
/* Number of programmable clocks [1, 256] */
#define PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_CLOCK_VECT 1u
/* If Direct Clocks PCLK DIVIDER would be zero, other wise 1 */
#define PERI_PERI_PCLK_PCLK_GROUP_NR0_GR_PCLK_DIV_PRESENT 1u
/* Number of 8.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_8_VECT 0u
/* Number of 16.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_VECT 0u
/* Number of 16.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_16_5_VECT 0u
/* Number of 24.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_DIV_24_5_VECT 0u
/* Number of programmable clocks [1, 256] */
#define PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_CLOCK_VECT 0u
/* If Direct Clocks PCLK DIVIDER would be zero, other wise 1 */
#define PERI_PERI_PCLK_PCLK_GROUP_NR1_GR_PCLK_DIV_PRESENT 0u
/* Number of 8.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_8_VECT 5u
/* Number of 16.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_VECT 4u
/* Number of 16.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_16_5_VECT 2u
/* Number of 24.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_DIV_24_5_VECT 1u
/* Number of programmable clocks [1, 256] */
#define PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_CLOCK_VECT 16u
/* If Direct Clocks PCLK DIVIDER would be zero, other wise 1 */
#define PERI_PERI_PCLK_PCLK_GROUP_NR2_GR_PCLK_DIV_PRESENT 1u
/* Number of 8.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_8_VECT 0u
/* Number of 16.0 dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_VECT 0u
/* Number of 16.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_16_5_VECT 3u
/* Number of 24.5 (fractional) dividers */
#define PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_DIV_24_5_VECT 0u
/* Number of programmable clocks [1, 256] */
#define PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_CLOCK_VECT 2u
/* If Direct Clocks PCLK DIVIDER would be zero, other wise 1 */
#define PERI_PERI_PCLK_PCLK_GROUP_NR3_GR_PCLK_DIV_PRESENT 1u
/* Number of protection contexts supported. Legal range [3, 4, 6, 8] (CDT-336698) */
#define PERI_PPC_PC_NR                  8u
/* Security extension present ('0': no, '1': yes) */
#define PERI_PPC_SECEXT                 1u
/* Security Aware */
#define PERI_PPC_PPC_NR0_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR1_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR2_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR3_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR4_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR5_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR6_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR7_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR8_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR9_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR10_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR11_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR12_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR13_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR14_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR15_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR16_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR17_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR18_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR19_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR20_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR21_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR22_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR23_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR24_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR25_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR26_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR27_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR28_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR29_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR30_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR31_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR32_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR33_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR34_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR35_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR36_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR37_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR38_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR39_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR40_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR41_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR42_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR43_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR44_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR45_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR46_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR47_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR48_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR49_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR50_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR51_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR52_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR53_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR54_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR55_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR56_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR57_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR58_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR59_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR60_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR61_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR62_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR63_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR64_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR65_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR66_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR67_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR68_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR69_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR70_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR71_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR72_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR73_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR74_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR75_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR76_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR77_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR78_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR79_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR80_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR81_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR82_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR83_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR84_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR85_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR86_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR87_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR88_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR89_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR90_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR91_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR92_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR93_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR94_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR95_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR96_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR97_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR98_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR99_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR100_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR101_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR102_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR103_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR104_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR105_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR106_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR107_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR108_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR109_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR110_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR111_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR112_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR113_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR114_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR115_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR116_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR117_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR118_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR119_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR120_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR121_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR122_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR123_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR124_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR125_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR126_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR127_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR128_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR129_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR130_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR131_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR132_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR133_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR134_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR135_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR136_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR137_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR138_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR139_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR140_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR141_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR142_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR143_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR144_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR145_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR146_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR147_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR148_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR149_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR150_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR151_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR152_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR153_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR154_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR155_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR156_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR157_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR158_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR159_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR160_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR161_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR162_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR163_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR164_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR165_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR166_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR167_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR168_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR169_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR170_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR171_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR172_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR173_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR174_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR175_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR176_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR177_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR178_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR179_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR180_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR181_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR182_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR183_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR184_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR185_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR186_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR187_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR188_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR189_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR190_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR191_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR192_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR193_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR194_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR195_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR196_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR197_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR198_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR199_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR200_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR201_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR202_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR203_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR204_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR205_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR206_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR207_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR208_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR209_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR210_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR211_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR212_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR213_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR214_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR215_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR216_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR217_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR218_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR219_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR220_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR221_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR222_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR223_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR224_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR225_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR226_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR227_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR228_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR229_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR230_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR231_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR232_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR233_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR234_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR235_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR236_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR237_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR238_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR239_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR240_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR241_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR242_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR243_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR244_SECURITY_AWARE 1u
/* Security Aware */
#define PERI_PPC_PPC_NR245_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR246_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR247_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR248_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR249_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR250_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR251_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR252_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR253_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR254_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR255_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR256_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR257_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR258_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR259_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR260_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR261_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR262_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR263_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR264_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR265_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR266_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR267_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR268_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR269_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR270_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR271_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR272_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR273_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR274_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR275_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR276_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR277_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR278_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR279_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR280_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR281_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR282_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR283_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR284_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR285_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR286_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR287_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR288_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR289_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR290_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR291_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR292_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR293_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR294_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR295_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR296_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR297_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR298_SECURITY_AWARE 0u
/* Security Aware */
#define PERI_PPC_PPC_NR299_SECURITY_AWARE 0u
/* Width of AHB5 user signals. */
#define RAMC_USER_WIDTH                 4u
/* Width of AHB5 hprot signals. */
#define RAMC_HPROT_WIDTH                7u
/* 2^MASTER_WIDTH bit mask value. There is one bit in the value for each master
   which if set enables the EAM feature for that master. If the bit is 0, the
   EAM logic for the corresponding master is not generated. */
#define RAMC_ID_PRESENT                 1u
/* 0: All secure-nonscure checks will be disabled 1: All secure-nonscure checks
   will be enabled */
#define RAMC_SECEXT                     1u
/* Address width that represents total SRAM size. 2^(RAMC_ADDR_WIDTH) bytes */
#define RAMC_RAMC_ADDR_WIDTH            18u
/* Number of physical SRAM macros used */
#define RAMC_RAMC_MACRO_NR              16u
/* Address with that represents each physical macro size. 2^m bytes. */
#define RAMC_RAMC_MACRO_ADDR_WIDTH      14u
/* Number of power groups. Each power group contains
   RAMC_MACRO_NR/RAMC_PWR_GROUP_NR number of macros. Each group is controller
   using 1-bit in PWR_MACRO_CTL register. */
#define RAMC_RAMC_PWR_GROUP_NR          16u
/* 1: SRAMC power switch persent 0: SRAMC power switch not present */
#define RAMC_RAMC_SWITCH_PRESENT        1u
/* Number of power switches per group */
#define RAMC_RAMC_SWITCH_NR             1u
/* 1: Address is part of ECC; 0 : Address is not part of ECC */
#define RAMC_ECC_ADDR_PRESENT           0u
/* Choose Platform Variant {0=ULL65, 1=MXS40-ULP, 2=MXS40E, 3=M0S8, 4=MXS40-HD,
   5=F45, 6=MXS40v2, 7=T28HPM, 8=T28HPL, 9=T28HPC, 10=MXS22} */
#define RAMC_PLATFORM_VARIANT           10u
/* Select RAM Vendor {0=CYP, 1=SNPS, 2=ARM, 3=BRCM} */
#define RAMC_RAM_VEND                   2u
/* SRAM TRIM width. Default value is 32 */
#define RAMC_TRIM_WIDTH                 32u
/* Decides Trim variant in MXS22 Platform - SRAM_TYPE = 0: S22:ULL:D114:HVT:SRAM -
   SRAM_TYPE = 1: S22:ULL:D114:RVT:SRAM - SRAM_TYPE = 2: S22:ULL:D140:HVT:SRAM -
   SRAM_TYPE = 3: S22:ULL:D140:RVT:SRAM - SRAM_TYPE = 4: S22:ULL:D140:HVT:RF -
   SRAM_TYPE = 5: S22:ULL:D140:RVT:RF - SRAM_TYPE = 6: S22:ULL:D217:HVT:RF -
   SRAM_TYPE = 7: S22:ULL:D217:RVT:RF For MXS40Sv2, this value should be -1 */
#define RAMC_SRAM_TYPE_RAMC_SRAM        0u
/* Decides Trim variant in MXS22 Platform - SRAM_TYPE = 0: S22:ULL:D114:HVT:SRAM -
   SRAM_TYPE = 1: S22:ULL:D114:RVT:SRAM - SRAM_TYPE = 2: S22:ULL:D140:HVT:SRAM -
   SRAM_TYPE = 3: S22:ULL:D140:RVT:SRAM - SRAM_TYPE = 4: S22:ULL:D140:HVT:RF -
   SRAM_TYPE = 5: S22:ULL:D140:RVT:RF - SRAM_TYPE = 6: S22:ULL:D217:HVT:RF -
   SRAM_TYPE = 7: S22:ULL:D217:RVT:RF For MXS40Sv2, this value should be -1 */
#define RAMC_SRAM_TYPE_RAMC_MPC         4u
/* MPC Switch present or not. 0: MPC Switch not present. 1: MPC Switch is present. */
#define RAMC_RAMC_MPC_SW_PRESENT        0u
/* Number of MPC switches in parallel. */
#define RAMC_RAMC_MPC_SW_NR             0u
/* MPC Peripheral Power Switch present or not. 0: MPC Peripheral power switch not
   present 1: MPC Peripheral power switch present */
#define RAMC_RAMC_MPC_PER_PWRSW_PRESENT 0u
/* 0. No Switch in RTL, need to be inserted in UPF by SS/IP (currently not
   supported) 1. ireg Switch in RTL (default) 2. 0.5mA Bulk Switch in RTL 3. 1mA
   Bulk Switch in RTL */
#define RAMC_RAMC_MPC_PWRSW_TYPE        1u
/* Peripheral Power Switch present or not. 0: Peripheral power switch not present
   1: Peripheral power switch present */
#define RAMC_RAMC_PER_PWRSW_PRESENT     0u
/* Each nibble will have a switch */
#define RAMC_RAMC_PWRSW_TYPE_0          0x22222222u
/* Encodes power switch type in 4-bit for each switch. This represents upper 8
   power switches. Where, 0. No Switch in RTL, need to be inserted in UPF by
   SS/IP (currently not supported) 1. ireg Switch in RTL (default) 2. 0.5mA Bulk
   Switch in RTL 3. 1mA Bulk Switch in RTL */
#define RAMC_RAMC_PWRSW_TYPE_1          0x22222222u
/* Encodes number of MACROS per power group. Each group uses 4-bit to encode the
   value. This represent lower 8 power groups with number of MACROs in each
   group. For ex. 32'h0001_1144 represents that power group 0 and 1 contains 4
   Macros each respectively. while power group 2,3 and 4 contain 1 Macros each
   respectively. */
#define RAMC_RAMC_NUM_MACRO_PWR_GRP_0   0x11111111u
/* Encodes number of MACROS per power group. Each group uses 4-bit to encode the
   value. This represent upper 8 power groups with number of MACROs in each
   group. */
#define RAMC_RAMC_NUM_MACRO_PWR_GRP_1   0x11111111u
/* SRAM Controller Starting address. */
#define RAMC_RAMC_START_ADDR_OFFSET     0x24000000u
/* SRAM ECC present or not ('0': no, '1': yes) */
#define RAMC_ECC_PRESENT                1u
/* VT type of instantiated tech cells through mxtk. */
#define RAMC_CELL_VT_TYPE               0u
/* Width of AHB5 "hmaster[]" singal. */
#define RAMC_MPC_MASTER_WIDTH           6u
#define RAMC_MPC_PC_WIDTH               4u
/* Number of protection contexts used. Valid values: 3,4,6,8 (CDT-336698) */
#define RAMC_MPC_PC_NR                  8u
#define RAMC_MPC_BLK_IDX_MAX            3u
#define RAMC_MPC_BLK_IDX_WIDTH          2u
#define RAMC_MPC_EXT_PRESENT            0u
#define RAMC_MPC_BLK_IDX_MAX_TIMES_FOUR_PLUS_THREE 15u
#define RAMC_MPC_BLK_IDX_WIDTH_PLUS_TWO 4u
/* MPC Block Size. 0: 32B 1: 64B ... 15: 1MB */
#define RAMC_MPC_BLOCK_SIZE             6u
/* Security extension is present or not */
#define RRAMC_SECEXT                    1u
/* Number of Protection Contexts. */
#define RRAMC_PC_NR                     8u
/* Number of macros configured. Minimum 1, Maximum 16. */
#define RRAMC_NUM_MACROS                1u
/* If M0SEC is present. */
#define RRAMC_PROTECTED_INTF_PRESENT    0u
/* If M0SEC is not present */
#define RRAMC_PROTECTED_INTF_NOT_PRESENT 1u
/* Main NVM region start address */
#define RRAMC_MAIN_START_ADDRESS        0x02000000u
/* WORK NVM region start address */
#define RRAMC_WORK_START_ADDRESS        0x03000000u
/* SFLASH NVM region start address */
#define RRAMC_SFLASH_START_ADDRESS      0x03600000u
/* Secure NVM region start address */
#define RRAMC_PROTECTED_START_ADDRESS   0x03C00000u
/* Secure OTP region start address */
#define RRAMC_PROTECTED_OTP_START_ADDRESS 0x4C600000u
/* General OTP region start address */
#define RRAMC_GENERAL_OTP_START_ADDRESS 0x4C600000u
/* GENERAL_OTP_2_1 region start address */
#define RRAMC_GENERAL_OTP_1_START_ADDRESS 0x4C600000u
/* GENERAL_OTP_2_2 region start address */
#define RRAMC_GENERAL_OTP_2_START_ADDRESS 0x4C608000u
/* GENERAL_OTP_2_3 region start address */
#define RRAMC_GENERAL_OTP_3_START_ADDRESS 0x4C610000u
/* GENERAL_OTP_2_4 region start address */
#define RRAMC_GENERAL_OTP_4_START_ADDRESS 0x4C618000u
/* GENERAL_OTP_2_5 region start address */
#define RRAMC_GENERAL_OTP_5_START_ADDRESS 0x4C620000u
/* GENERAL_OTP_2_6 region start address */
#define RRAMC_GENERAL_OTP_6_START_ADDRESS 0x4C628000u
/* SRAM REPAIR OTP region start address */
#define RRAMC_SRAM_REPAIR_OTP_START_ADDRESS 0x4C640000u
/* RRAM configuration space region start address */
#define RRAMC_CONFIGURATION_SPACE_START_ADDRESS 0x4C660000u
/* RRAM redundancy region start address */
#define RRAMC_REDUNDANCY_REGION_START_ADDRESS 0x4C670000u
/* RRAM SFR start address */
#define RRAMC_RRAM_SFR_START_ADDRESS    0x4C720000u
/* MXS22RRAMC MMIO start address */
#define RRAMC_MXS22RRAMC_MMIO_START_ADDRESS 0x4C700000u
/* Start address of MPC for protected interface if Protected interface is
   presenting or host interface 0 if Protected interface is not presenting */
#define RRAMC_MPC_START_ADDRESS         0x4C710000u
/* Address of Session key for encoding/decoding Secure data */
#define RRAMC_SESSION_KEY_ADDRESS       0x40051000u
/* Default value of the 32-bit Session key */
#define RRAMC_SESSION_KEY_VALUE         0x16071971u
/* Bootrow Block Address [21:4] */
#define RRAMC_BOOTROW_BLOCK_ADDRESS     0x00010000u
/* Region blocked by "test_block_nvm". Blocking PROTECTED_OTP accesses from
   BLOCK_START to BLOCK_END */
#define RRAMC_BLOCK_START               16u
#define RRAMC_BLOCK_END                 0x0000106Fu
/* Main NVM region size in multiples of 8KB (8KB*N) */
#define RRAMC_MAIN_N                    128u
/* Work NVM region size in multiples of 8KB (8KB*Z) */
#define RRAMC_WORK_Z                    0u
/* Sflash NVM region size in multiples of 8KB (8KB*Y) */
#define RRAMC_SFLASH_Y                  0u
/* Protected NVM region size in multiples of 8KB (8KB*X) */
#define RRAMC_PROTECTED_X               0u
/* GENERAL_OTP_2_1 region size in KB */
#define RRAMC_GENERAL_OTP_1_REGION_SIZE 2048u
/* GENERAL_OTP_2_2 region size in KB */
#define RRAMC_GENERAL_OTP_2_REGION_SIZE 2048u
/* GENERAL_OTP_2_3 region size in KB */
#define RRAMC_GENERAL_OTP_3_REGION_SIZE 2048u
/* GENERAL_OTP_2_4 region size in KB */
#define RRAMC_GENERAL_OTP_4_REGION_SIZE 2048u
/* GENERAL_OTP_2_5 region size in KB */
#define RRAMC_GENERAL_OTP_5_REGION_SIZE 2048u
/* GENERAL_OTP_2_6 region size in KB */
#define RRAMC_GENERAL_OTP_6_REGION_SIZE 3584u
/* Memories trim width */
#define RRAMC_TRIM_WIDTH                32u
/* One less than total number of RRAM macros (NUM_MACROS-1) */
#define RRAMC_NUM_MACROS_MINUS1         0u
/* Number of Protection Contexts. */
#define RRAMC_MPC_PC_NR                 8u
/* Number of Protection Contexts. */
#define RRAMC_MPC_PROTECTED_PC_NR       8u
/* DeepSleep support ('0':no, '1': yes) */
#define SCB0_DEEPSLEEP                  0u
/* Externally clocked support? ('0': no, '1': yes) */
#define SCB0_EC                         1u
/* I2C master support? ('0': no, '1': yes) */
#define SCB0_I2C_M                      1u
/* I2C slave support? ('0': no, '1': yes) */
#define SCB0_I2C_S                      1u
/* I2C support? (I2C_M | I2C_S) */
#define SCB0_I2C                        1u
/* I2C glitch filters present? ('0': no, '1': yes) */
#define SCB0_I2C_GLITCH                 1u
/* Support I2C Hs-mode (3.4Mbps) ('0': no, '1': yes) */
#define SCB0_I2C_HS                     0u
/* I2C externally clocked support? ('0': no, '1': yes) */
#define SCB0_I2C_EC                     1u
/* I2C master and slave support? (I2C_M & I2C_S) */
#define SCB0_I2C_M_S                    1u
/* I2C master and slave support? (I2C_M & I2C_HS) */
#define SCB0_I2C_M_HS                   0u
/* I2C master and slave support? (I2C_S & I2C_HS) */
#define SCB0_I2C_S_HS                   0u
/* I2C slave with EC? (I2C_S & I2C_EC) */
#define SCB0_I2C_S_EC                   1u
/* SPI master support? ('0': no, '1': yes) */
#define SCB0_SPI_M                      1u
/* SPI slave support? ('0': no, '1': yes) */
#define SCB0_SPI_S                      1u
/* SPI support? (SPI_M | SPI_S) */
#define SCB0_SPI                        1u
/* SPI externally clocked support? ('0': no, '1': yes) */
#define SCB0_SPI_EC                     1u
/* SPI slave with EC? (SPI_S & SPI_EC) */
#define SCB0_SPI_S_EC                   1u
/* UART support? ('0': no, '1': yes) */
#define SCB0_UART                       1u
/* SPI or UART (SPI | UART) */
#define SCB0_SPI_UART                   1u
/* Number of EZ memory Bytes ([32, 256, 512]). This memory is used in EZ mode,
   CMD_RESP mode and FIFO mode. Note that in EZ mode, if EZ_DATA_NR is 512, only
   256 B are used. This is because the EZ mode uses 8-bit addresses. */
#define SCB0_EZ_DATA_NR                 256u
/* Command/response mode support? ('0': no, '1': yes) */
#define SCB0_CMD_RESP                   1u
/* EZ mode support? ('0': no, '1': yes) */
#define SCB0_EZ                         1u
/* Command/response mode or EZ mode support? (CMD_RESP | EZ) */
#define SCB0_EZ_CMD_RESP                1u
/* I2C slave with EZ mode (I2C_S & EZ) */
#define SCB0_I2C_S_EZ                   1u
/* SPI slave with EZ mode (SPI_S & EZ) */
#define SCB0_SPI_S_EZ                   1u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define SCB0_MASTER_WIDTH               6u
/* Number of used spi_select signals (max 4) */
#define SCB0_CHIP_TOP_SPI_SEL_NR        3u
/* Support I2C FM+/1Mbps speed ('0': no, '1': yes) */
#define SCB0_CHIP_TOP_I2C_FAST_PLUS     1u
/* ddft_in[1:0] and ddft_out[1:0] are used (not used on M0S8 platform) */
#define SCB0_CHIP_TOP_DDFT_USED         4u
/* DeepSleep support ('0':no, '1': yes) */
#define SCB1_DEEPSLEEP                  0u
/* Externally clocked support? ('0': no, '1': yes) */
#define SCB1_EC                         1u
/* I2C master support? ('0': no, '1': yes) */
#define SCB1_I2C_M                      1u
/* I2C slave support? ('0': no, '1': yes) */
#define SCB1_I2C_S                      1u
/* I2C support? (I2C_M | I2C_S) */
#define SCB1_I2C                        1u
/* I2C glitch filters present? ('0': no, '1': yes) */
#define SCB1_I2C_GLITCH                 1u
/* Support I2C Hs-mode (3.4Mbps) ('0': no, '1': yes) */
#define SCB1_I2C_HS                     0u
/* I2C externally clocked support? ('0': no, '1': yes) */
#define SCB1_I2C_EC                     1u
/* I2C master and slave support? (I2C_M & I2C_S) */
#define SCB1_I2C_M_S                    1u
/* I2C master and slave support? (I2C_M & I2C_HS) */
#define SCB1_I2C_M_HS                   0u
/* I2C master and slave support? (I2C_S & I2C_HS) */
#define SCB1_I2C_S_HS                   0u
/* I2C slave with EC? (I2C_S & I2C_EC) */
#define SCB1_I2C_S_EC                   1u
/* SPI master support? ('0': no, '1': yes) */
#define SCB1_SPI_M                      1u
/* SPI slave support? ('0': no, '1': yes) */
#define SCB1_SPI_S                      1u
/* SPI support? (SPI_M | SPI_S) */
#define SCB1_SPI                        1u
/* SPI externally clocked support? ('0': no, '1': yes) */
#define SCB1_SPI_EC                     1u
/* SPI slave with EC? (SPI_S & SPI_EC) */
#define SCB1_SPI_S_EC                   1u
/* UART support? ('0': no, '1': yes) */
#define SCB1_UART                       1u
/* SPI or UART (SPI | UART) */
#define SCB1_SPI_UART                   1u
/* Number of EZ memory Bytes ([32, 256, 512]). This memory is used in EZ mode,
   CMD_RESP mode and FIFO mode. Note that in EZ mode, if EZ_DATA_NR is 512, only
   256 B are used. This is because the EZ mode uses 8-bit addresses. */
#define SCB1_EZ_DATA_NR                 256u
/* Command/response mode support? ('0': no, '1': yes) */
#define SCB1_CMD_RESP                   1u
/* EZ mode support? ('0': no, '1': yes) */
#define SCB1_EZ                         1u
/* Command/response mode or EZ mode support? (CMD_RESP | EZ) */
#define SCB1_EZ_CMD_RESP                1u
/* I2C slave with EZ mode (I2C_S & EZ) */
#define SCB1_I2C_S_EZ                   1u
/* SPI slave with EZ mode (SPI_S & EZ) */
#define SCB1_SPI_S_EZ                   1u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define SCB1_MASTER_WIDTH               6u
/* Number of used spi_select signals (max 4) */
#define SCB1_CHIP_TOP_SPI_SEL_NR        3u
/* Support I2C FM+/1Mbps speed ('0': no, '1': yes) */
#define SCB1_CHIP_TOP_I2C_FAST_PLUS     1u
/* ddft_in[1:0] and ddft_out[1:0] are used (not used on M0S8 platform) */
#define SCB1_CHIP_TOP_DDFT_USED         4u
/* DeepSleep support ('0':no, '1': yes) */
#define SCB2_DEEPSLEEP                  0u
/* Externally clocked support? ('0': no, '1': yes) */
#define SCB2_EC                         1u
/* I2C master support? ('0': no, '1': yes) */
#define SCB2_I2C_M                      1u
/* I2C slave support? ('0': no, '1': yes) */
#define SCB2_I2C_S                      1u
/* I2C support? (I2C_M | I2C_S) */
#define SCB2_I2C                        1u
/* I2C glitch filters present? ('0': no, '1': yes) */
#define SCB2_I2C_GLITCH                 1u
/* Support I2C Hs-mode (3.4Mbps) ('0': no, '1': yes) */
#define SCB2_I2C_HS                     0u
/* I2C externally clocked support? ('0': no, '1': yes) */
#define SCB2_I2C_EC                     1u
/* I2C master and slave support? (I2C_M & I2C_S) */
#define SCB2_I2C_M_S                    1u
/* I2C master and slave support? (I2C_M & I2C_HS) */
#define SCB2_I2C_M_HS                   0u
/* I2C master and slave support? (I2C_S & I2C_HS) */
#define SCB2_I2C_S_HS                   0u
/* I2C slave with EC? (I2C_S & I2C_EC) */
#define SCB2_I2C_S_EC                   1u
/* SPI master support? ('0': no, '1': yes) */
#define SCB2_SPI_M                      1u
/* SPI slave support? ('0': no, '1': yes) */
#define SCB2_SPI_S                      1u
/* SPI support? (SPI_M | SPI_S) */
#define SCB2_SPI                        1u
/* SPI externally clocked support? ('0': no, '1': yes) */
#define SCB2_SPI_EC                     1u
/* SPI slave with EC? (SPI_S & SPI_EC) */
#define SCB2_SPI_S_EC                   1u
/* UART support? ('0': no, '1': yes) */
#define SCB2_UART                       1u
/* SPI or UART (SPI | UART) */
#define SCB2_SPI_UART                   1u
/* Number of EZ memory Bytes ([32, 256, 512]). This memory is used in EZ mode,
   CMD_RESP mode and FIFO mode. Note that in EZ mode, if EZ_DATA_NR is 512, only
   256 B are used. This is because the EZ mode uses 8-bit addresses. */
#define SCB2_EZ_DATA_NR                 256u
/* Command/response mode support? ('0': no, '1': yes) */
#define SCB2_CMD_RESP                   1u
/* EZ mode support? ('0': no, '1': yes) */
#define SCB2_EZ                         1u
/* Command/response mode or EZ mode support? (CMD_RESP | EZ) */
#define SCB2_EZ_CMD_RESP                1u
/* I2C slave with EZ mode (I2C_S & EZ) */
#define SCB2_I2C_S_EZ                   1u
/* SPI slave with EZ mode (SPI_S & EZ) */
#define SCB2_SPI_S_EZ                   1u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define SCB2_MASTER_WIDTH               6u
/* Number of used spi_select signals (max 4) */
#define SCB2_CHIP_TOP_SPI_SEL_NR        1u
/* Support I2C FM+/1Mbps speed ('0': no, '1': yes) */
#define SCB2_CHIP_TOP_I2C_FAST_PLUS     1u
/* ddft_in[1:0] and ddft_out[1:0] are used (not used on M0S8 platform) */
#define SCB2_CHIP_TOP_DDFT_USED         4u
/* DeepSleep support ('0':no, '1': yes) */
#define SCB3_DEEPSLEEP                  0u
/* Externally clocked support? ('0': no, '1': yes) */
#define SCB3_EC                         1u
/* I2C master support? ('0': no, '1': yes) */
#define SCB3_I2C_M                      1u
/* I2C slave support? ('0': no, '1': yes) */
#define SCB3_I2C_S                      1u
/* I2C support? (I2C_M | I2C_S) */
#define SCB3_I2C                        1u
/* I2C glitch filters present? ('0': no, '1': yes) */
#define SCB3_I2C_GLITCH                 1u
/* Support I2C Hs-mode (3.4Mbps) ('0': no, '1': yes) */
#define SCB3_I2C_HS                     0u
/* I2C externally clocked support? ('0': no, '1': yes) */
#define SCB3_I2C_EC                     1u
/* I2C master and slave support? (I2C_M & I2C_S) */
#define SCB3_I2C_M_S                    1u
/* I2C master and slave support? (I2C_M & I2C_HS) */
#define SCB3_I2C_M_HS                   0u
/* I2C master and slave support? (I2C_S & I2C_HS) */
#define SCB3_I2C_S_HS                   0u
/* I2C slave with EC? (I2C_S & I2C_EC) */
#define SCB3_I2C_S_EC                   1u
/* SPI master support? ('0': no, '1': yes) */
#define SCB3_SPI_M                      1u
/* SPI slave support? ('0': no, '1': yes) */
#define SCB3_SPI_S                      1u
/* SPI support? (SPI_M | SPI_S) */
#define SCB3_SPI                        1u
/* SPI externally clocked support? ('0': no, '1': yes) */
#define SCB3_SPI_EC                     1u
/* SPI slave with EC? (SPI_S & SPI_EC) */
#define SCB3_SPI_S_EC                   1u
/* UART support? ('0': no, '1': yes) */
#define SCB3_UART                       1u
/* SPI or UART (SPI | UART) */
#define SCB3_SPI_UART                   1u
/* Number of EZ memory Bytes ([32, 256, 512]). This memory is used in EZ mode,
   CMD_RESP mode and FIFO mode. Note that in EZ mode, if EZ_DATA_NR is 512, only
   256 B are used. This is because the EZ mode uses 8-bit addresses. */
#define SCB3_EZ_DATA_NR                 256u
/* Command/response mode support? ('0': no, '1': yes) */
#define SCB3_CMD_RESP                   1u
/* EZ mode support? ('0': no, '1': yes) */
#define SCB3_EZ                         1u
/* Command/response mode or EZ mode support? (CMD_RESP | EZ) */
#define SCB3_EZ_CMD_RESP                1u
/* I2C slave with EZ mode (I2C_S & EZ) */
#define SCB3_I2C_S_EZ                   1u
/* SPI slave with EZ mode (SPI_S & EZ) */
#define SCB3_SPI_S_EZ                   1u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define SCB3_MASTER_WIDTH               6u
/* Number of used spi_select signals (max 4) */
#define SCB3_CHIP_TOP_SPI_SEL_NR        1u
/* Support I2C FM+/1Mbps speed ('0': no, '1': yes) */
#define SCB3_CHIP_TOP_I2C_FAST_PLUS     1u
/* ddft_in[1:0] and ddft_out[1:0] are used (not used on M0S8 platform) */
#define SCB3_CHIP_TOP_DDFT_USED         4u
/* DeepSleep support ('0':no, '1': yes) */
#define SCB4_DEEPSLEEP                  0u
/* Externally clocked support? ('0': no, '1': yes) */
#define SCB4_EC                         0u
/* I2C master support? ('0': no, '1': yes) */
#define SCB4_I2C_M                      0u
/* I2C slave support? ('0': no, '1': yes) */
#define SCB4_I2C_S                      0u
/* I2C support? (I2C_M | I2C_S) */
#define SCB4_I2C                        0u
/* I2C glitch filters present? ('0': no, '1': yes) */
#define SCB4_I2C_GLITCH                 0u
/* Support I2C Hs-mode (3.4Mbps) ('0': no, '1': yes) */
#define SCB4_I2C_HS                     0u
/* I2C externally clocked support? ('0': no, '1': yes) */
#define SCB4_I2C_EC                     0u
/* I2C master and slave support? (I2C_M & I2C_S) */
#define SCB4_I2C_M_S                    0u
/* I2C master and slave support? (I2C_M & I2C_HS) */
#define SCB4_I2C_M_HS                   0u
/* I2C master and slave support? (I2C_S & I2C_HS) */
#define SCB4_I2C_S_HS                   0u
/* I2C slave with EC? (I2C_S & I2C_EC) */
#define SCB4_I2C_S_EC                   0u
/* SPI master support? ('0': no, '1': yes) */
#define SCB4_SPI_M                      0u
/* SPI slave support? ('0': no, '1': yes) */
#define SCB4_SPI_S                      0u
/* SPI support? (SPI_M | SPI_S) */
#define SCB4_SPI                        0u
/* SPI externally clocked support? ('0': no, '1': yes) */
#define SCB4_SPI_EC                     0u
/* SPI slave with EC? (SPI_S & SPI_EC) */
#define SCB4_SPI_S_EC                   0u
/* UART support? ('0': no, '1': yes) */
#define SCB4_UART                       1u
/* SPI or UART (SPI | UART) */
#define SCB4_SPI_UART                   1u
/* Number of EZ memory Bytes ([32, 256, 512]). This memory is used in EZ mode,
   CMD_RESP mode and FIFO mode. Note that in EZ mode, if EZ_DATA_NR is 512, only
   256 B are used. This is because the EZ mode uses 8-bit addresses. */
#define SCB4_EZ_DATA_NR                 256u
/* Command/response mode support? ('0': no, '1': yes) */
#define SCB4_CMD_RESP                   0u
/* EZ mode support? ('0': no, '1': yes) */
#define SCB4_EZ                         0u
/* Command/response mode or EZ mode support? (CMD_RESP | EZ) */
#define SCB4_EZ_CMD_RESP                0u
/* I2C slave with EZ mode (I2C_S & EZ) */
#define SCB4_I2C_S_EZ                   0u
/* SPI slave with EZ mode (SPI_S & EZ) */
#define SCB4_SPI_S_EZ                   0u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define SCB4_MASTER_WIDTH               6u
/* Number of used spi_select signals (max 4) */
#define SCB4_CHIP_TOP_SPI_SEL_NR        0u
/* Support I2C FM+/1Mbps speed ('0': no, '1': yes) */
#define SCB4_CHIP_TOP_I2C_FAST_PLUS     0u
/* ddft_in[1:0] and ddft_out[1:0] are used (not used on M0S8 platform) */
#define SCB4_CHIP_TOP_DDFT_USED         4u
/* Slow AHB XIP cache is present ([0,1]). If SLOW_AHB_XIP_IF_PRESENT=0 then set
   this to 0 as well. */
#define SMIF_SLOW_CACHE_PRESENT         0u
/* Fast AHB XIP cache is present ([0,1]). If FAST_AHB_XIP_IF_PRESENT=0 then set
   this to 0 as well. */
#define SMIF_FAST_CACHE_PRESENT         0u
/* Number of Protection Contexts [1..8] for MPC; only valid when SLOW or
   FAST_AHB_XIP_IF_IS_AHB5 */
#define SMIF_PC_NR                      8u
/* Granularity of the MPC block size; 0: 32B, 1: 64B, ... 15: 1MB; only valid when
   SLOW or FAST_AHB_XIP_IF_IS_AHB5 */
#define SMIF_BLOCK_SIZE                 12u
/* Base address of the SMIF XIP memory region. This address must be a multiple of
   the SMIF XIP memory capacity. This address must be a multiple of the SMIF XIP
   memory region capacity (see SMIP_XIP_MASK below). The SMIF XIP memory region
   should NOT overlap with other memory regions. This adress must be in the
   [0x0000:0000, 0xffff:0000] memory region. However, for MXS40 CM4 based
   platform variant, this address must be in the [0x0000:0000, 0x1fff:0000]
   memory region (to ensure a connection to the ARM CM4 CPU ICode/DCode memory
   region [0x0000:0000, 0x1fff:ffff]). The external memory devices are located
   within the SMIF XIP memory region. */
#define SMIF_SMIF_XIP_ADDR              0x60000000u
/* Capacity of the SMIF XIP memory region. The capacity must be a power of 2 and
   greater or equal than 64 KB). The more significant bits of this parameter are
   '1' and the lesser significant bits of this parameter are '0'. E.g.,
   0xfff0:0000 specifies a 1 MB memory region. Legal values are {0xffff:0000,
   0xfffe:0000, 0xfffc:0000, 0xfff8:0000, 0xfff0:0000, 0xffe0:0000, ...,
   0x8000:0000, 0x0000:0000}. */
#define SMIF_SMIF_XIP_MASK              0xFC000000u
/* Cryptography (AES) support. This is a 1-bit parameter: '0' = no support, '1' =
   support. */
#define SMIF_CRYPTO                     1u
/* Number of cryptography keys [0,1,2,4,8]; set to 0 if CRYPTO=0 */
#define SMIF_CRYPTO_KEY_NR              1u
/* Hardcoded 8-bit parameter (do NOT override) that allows crypto key 0 to take on
   additional registers to support MMIO encryption */
#define SMIF_CRYPTO_KEY_MMIO_CAPABLE    1u
/* Bus CRC support is present ([0,1]) Note: In MXS40 SMIF version 2 this option is
   currently not available (BUS_CRC_PRESENT=0). Based on project schedules this
   feature may be added already to MXS40 SMIF version 2 or to a later SMIF
   version. */
#define SMIF_BUS_CRC_PRESENT            0u
/* Number of external memory devices supported. This parameter is in the range
   [1,4]. */
#define SMIF_DEVICE_NR                  2u
/* External memory devices write support. This is a 4-bit field. Each external
   memory device has a dedicated bit. E.g., if bit 2 is '1', external device 2
   has write support. */
#define SMIF_DEVICE_WR_EN               3u
/* Number of delay lines ([1..8]). */
#define SMIF_DELAY_LINES_NR             4u
/* Number of delay taps in clock delay line. */
#define SMIF_DELAY_TAPS_NR              32u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define SMIF_MASTER_WIDTH               6u
/* AXI ID width. Legal range [11,16] */
#define SMIF_AXIS_ID_WIDTH              16u
/* MPC SECEXT Present */
#define SMIF_MPC_SECEXT                 1u
/* Chip top connect all 8 data pins (0= connect 4 data pins, 1= connect 8 data
   pins) */
#define SMIF_CHIP_TOP_DATA8_PRESENT     0u
/* Number of used spi_select signals (max 4) */
#define SMIF_CHIP_TOP_SPI_SEL_NR        2u
/* Number of LP DPLLs present. */
#define SRSS_NUM_DPLL_LP                1u
/* Number of HP DPLLs present. */
#define SRSS_NUM_DPLL_HP                0u
/* Total number of DPLLs present. It is calculated by NUM_DPLL_LP+NUM_DPLL_HP. It
   cannot exceed max value of this parameter from IP xls or NUM_CLKPATH-1. */
#define SRSS_NUM_TOTAL_DPLL             1u
/* Precision ILO (PILO) is present */
#define SRSS_PILO_PRESENT               1u
/* ILO is present */
#define SRSS_ILO_PRESENT                0u
/* WCO is present */
#define SRSS_WCO_PRESENT                1u
/* IMO is present */
#define SRSS_IMO_PRESENT                0u
/* External Crystal Oscillator is present (high frequency) */
#define SRSS_ECO_PRESENT                0u
/* Alternate high-frequency clock is present. This is used for logic optimization. */
#define SRSS_NUM_ALTHF                  1u
/* Alternate low-frequency clock is present. This is used for logic optimization. */
#define SRSS_ALTLF_PRESENT              0u
/* Use the hardened clkmux block */
#define SRSS_USE_HARD_CLKMUX            0u
/* Number of clock paths, including direct paths in hardened clkmux block Must be
   >NUM_CLKPATH because implementation internally reserves one path for IMO
   direct mux. Requires a hardened cell to match the setting. See table in SRSS
   Parameters_* tab for valid combinations. */
#define SRSS_HARD_CLKPATH               0u
/* Number of clock paths with muxes in hardened clkmux block Must be >=
   NUM_TOTAL_PLL+1. Requires a hardened cell to match the setting. See table in
   SRSS Parameters_* tab for valid combinations. */
#define SRSS_HARD_CLKPATHMUX            0u
/* Number of HFCLKS present in hardened clkmux block Must be >= NUM_HFROOT.
   Requires a hardened cell to match the setting. See table in SRSS Parameters_*
   tab for valid combinations. */
#define SRSS_HARD_HFROOT                0u
/* Number of clock paths. Must be > 0. Recommend
   NUM_CLKPATH>=NUM_TOTAL_PLL+CSV_PRESENT+2. CSV and FLL requires special paths,
   and one extra is recommended for programming flexibility. minimum is 1.
   Maximum is 15, because one is reserved for IHO direct mux. */
#define SRSS_NUM_CLKPATH                4u
/* Number of HFCLK roots present. Must be > 0. Recommend NUM_HFROOT=<# chipwide
   roots>+CSV_PRESENT. minimum is 1 */
#define SRSS_NUM_HFROOT                 5u
/* Mask to include Pre-Divider logic in the HFROOT if bit is set. */
#define SRSS_CLK_HF_PREDIV_PRESENT      31u
/* Mask of DIRECT_MUX defaults. For each clock root i, if bit[i] is low the
   DIRECT_MUX defaults to IHO. If bit[0] is high, the DIRECT_MUX selects the
   output of ROOT_MUX. For backward compatibility, M33-only systems can have all
   mask bits high. In all cases, must have bit[0]==1 to start the chip. Must
   have bit[0]==1 to start the chip properly. */
#define SRSS_MASK_DIRECTMUX_DEF         0x0000FFFFu
/* Mask of which HFCLK roots are enabled when the debugger requests power up
   (CDBGPWRUPREQ). For each clock root i, SRSS enables the clock in response to
   CDBGPWRUPREQ, if bit[i] of mask is high. SRSS automatically enables clk_hf0,
   regardless of setting of mask bit0. */
#define SRSS_MASK_DEBUG_CLK             1u
/* CSV present. User must add one NUM_CLKPATH and one NUM_HFROOT to monitor ILO0
   with CSV_HF_REF clock. */
#define SRSS_CSV_PRESENT                0u
/* CSV_LF present. Monitors clk_lf with CSV_LF_REF clock. */
#define SRSS_CSV_LF_PRESENT             0u
/* CSV_PILO present. Monitors clk_pilo with CSV_PILO_REF clock. */
#define SRSS_CSV_PILO_PRESENT           0u
/* CSV_RTC is present. Monitors clk_rtc_hv with CSV_RTC_REF_SEL clock. Must have
   RTC_PRESENT==1. */
#define SRSS_CSV_RTC_PRESENT            0u
/* WDT type A is present (backward compatible version) Must have WDT_A_PRESENT or
   WDT_B_PRESENT, but not both */
#define SRSS_NUM_WDT_A                  2u
/* Number of multi-counter watchdog timers (type A). Min is zero. If backward
   compatibility is not needed, it is recommended to use type B instead. */
#define SRSS_NUM_MCWDT                  0u
/* Width of the WDT (Type A) counter. For backward compatibility, the minimum
   allowed is 16b. */
#define SRSS_NUM_WDT_A_BITS             32u
/* POR present. It should be 1 for s22 platform products */
#define SRSS_POR_PRESENT                1u
/* OVD present on VCCD */
#define SRSS_OVD_PRESENT                0u
/* S22 Regulator Set A system is present (not used in design after SRSS
   refactoring) */
#define SRSS_REGSETA_PRESENT            0u
/* S22 Regulator Set B system is present (not used in design after SRSS
   refactoring) */
#define SRSS_REGSETB_PRESENT            0u
/* Mask for whether a PD is present in the PDCM. The zeroth bit is the PD
   controlled by the main PPU and must always be set. Must have
   PDCM_PD_PRESENT[0]==1. */
#define SRSS_PDCM_PD_PRESENT            255u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT0_PDCM_PD_DEFAULT_ON 166u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT0_PDCM_PD_CONFIG_ON 225u
/* TBD */
#define SRSS_PDCM_PD_PRESENT0_RESOURCE_CONFIG_ON 0x00140000u
/* TBD */
#define SRSS_PDCM_PD_PRESENT0_RESOURCE_DEFAULT_ON 0x00100000u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT1_PDCM_PD_DEFAULT_ON 16u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT1_PDCM_PD_CONFIG_ON 3u
/* TBD */
#define SRSS_PDCM_PD_PRESENT1_RESOURCE_CONFIG_ON 0x7E1C0001u
/* TBD */
#define SRSS_PDCM_PD_PRESENT1_RESOURCE_DEFAULT_ON 0x10240000u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT2_PDCM_PD_DEFAULT_ON 24u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT2_PDCM_PD_CONFIG_ON 21u
/* TBD */
#define SRSS_PDCM_PD_PRESENT2_RESOURCE_CONFIG_ON 0x72040001u
/* TBD */
#define SRSS_PDCM_PD_PRESENT2_RESOURCE_DEFAULT_ON 0x101C0000u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT3_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT3_PDCM_PD_CONFIG_ON 9u
/* TBD */
#define SRSS_PDCM_PD_PRESENT3_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT3_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT4_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT4_PDCM_PD_CONFIG_ON 17u
/* TBD */
#define SRSS_PDCM_PD_PRESENT4_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT4_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT5_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT5_PDCM_PD_CONFIG_ON 49u
/* TBD */
#define SRSS_PDCM_PD_PRESENT5_RESOURCE_CONFIG_ON 0x72040001u
/* TBD */
#define SRSS_PDCM_PD_PRESENT5_RESOURCE_DEFAULT_ON 0x00040000u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT6_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT6_PDCM_PD_CONFIG_ON 65u
/* TBD */
#define SRSS_PDCM_PD_PRESENT6_RESOURCE_CONFIG_ON 0x02040001u
/* TBD */
#define SRSS_PDCM_PD_PRESENT6_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT7_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT7_PDCM_PD_CONFIG_ON 129u
/* TBD */
#define SRSS_PDCM_PD_PRESENT7_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT7_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT8_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT8_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT8_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT8_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT9_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT9_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT9_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT9_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT10_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT10_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT10_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT10_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT11_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT11_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT11_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT11_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT12_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT12_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT12_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT12_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT13_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT13_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT13_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT13_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT14_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT14_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT14_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT14_RESOURCE_DEFAULT_ON 0u
/* Mask of PDCM PD_FORCE_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_FORCE_ON[k%16]. For a non-configurable sense bit, a high
   value for bit k indicates whether PD<k/16> is always kept on when PD<k%16> is
   on. For configurable sense bits, this indicates the reset value of the
   configuration register. */
#define SRSS_PDCM_PD_PRESENT15_PDCM_PD_DEFAULT_ON 0u
/* Mask of PDCM PD_CONFIG_ON bits. Each bit k maps to
   PD_SPT[k/16].PD_CONFIG_ON[k%16]. A high value for bit k indicates whether
   PD<k/16> can be configured on when PD<k%16> is on. */
#define SRSS_PDCM_PD_PRESENT15_PDCM_PD_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT15_RESOURCE_CONFIG_ON 0u
/* TBD */
#define SRSS_PDCM_PD_PRESENT15_RESOURCE_DEFAULT_ON 0u
/* Bus width of PMU target interface */
#define SRSS_PMU_TARGET_WIDTH           15u
/* Number of PWR_HIB_DATA registers. Min is zero. */
#define SRSS_NUM_HIBDATA                0u
/* Number of additional HIBERNATE wakeup sources It is recommended to have min 4
   and assign them to GPIOs for backward compatibility with previous products.
   Encoding is product-specific. */
#define SRSS_NUM_HIB_WAKE               5u
/* RTC Logic is present. */
#define SRSS_RTC_PRESENT                1u
/* Number of RTC Alarms */
#define SRSS_NUM_RTC_ALARM              2u
/* Number of Backup registers to include (each is 32b). Only used when
   BACKUP_PRESENT==1. Approximate size is 850squm per register. */
#define SRSS_NUM_BREG0                  4u
/* Number of Backup registers to include (each is 32b). Only used when
   BACKUP_PRESENT==1. Approximate size is 850squm per register. */
#define SRSS_NUM_BREG1                  4u
/* Number of Backup registers to include (each is 32b). Only used when
   BACKUP_PRESENT==1. Approximate size is 850squm per register. */
#define SRSS_NUM_BREG2                  8u
/* Number of Backup registers to include (each is 32b). Only used when
   BACKUP_PRESENT==1. Approximate size is 850squm per register. */
#define SRSS_NUM_BREG3                  0u
/* Digtial Die Temperature Sensor (DTS) present. This also enables Digital Voltage
   Sense (DVS) capability for NUM_DVS channels that is time multiplexed with DTS
   conversions */
#define SRSS_DTS_PRESENT                1u
/* DTS Deepsleep Counter Bit Width running on clk_lf. Limits the period of DTS/DVS
   conversions to save DS gates. Max period in seconds = 2^ (DTS_CNTR_WIDTH) /
   32768 If DTS_CNTR_WIDTH=1, counter logic will be optimized out, PERIOD will
   always read "0", and DEEPSLEEP logic is not supported. If DTS_CNTR_WIDTH > 1,
   counter width of DTS_CNTR_WIDTH will be created. */
#define SRSS_DTS_CNTR_WIDTH             18u
/* Number of Digital Voltage Sense (DVS) channels to include. Each channel
   includes an analog input (range 0V - Reference) and control / status
   registers for independent settings per channel. */
#define SRSS_NUM_DVS                    1u
/* Number of control bits to drive during a DVS conversion (All will be 0 during
   DTS conversion). Can be used to enable resistor dividers. */
#define SRSS_DVS_CTRL_SIZE              1u
/* Number of divide stages between clk_sys and clk_aib_hv; 0 - no division; 3
   devide by 8 (2^3) Technically there is no max but values higher than 3 are
   most likely overkill */
#define SRSS_CLOCK_AIB_HV_DIV_STAGES    2u
/* Number of divide stages between clk_sys and clk_aib; 0 - no division; 3 devide
   by 8 (2^3) Technically there is no max but values higher than 3 are most
   likely overkill */
#define SRSS_CLOCK_AIB_LV_DIV_STAGES    0u
/* Number of Wounding bits */
#define SRSS_NUM_WOUNDING_BITS          0u
/* WDT type B is present - Not yet supported, do not use. In place for backwards
   compatibility in case we create a WDT_B component. */
#define SRSS_WDT_B_PRESENT              0u
/* NUM_MCWDT_B - Not yet supported, do not use. In place for backwards
   compatibility in case we create a MCWDT_B component. */
#define SRSS_NUM_MCWDT_B                0u
/* Mask of HFCLK root clock supervisors (CSV). For each clock root i, bit[i] of
   mask indicates presence of a CSV. Requires CSV_PRESENT==1. */
#define SRSS_CSV_HF_MASK_HFCSV          31u
/* Cold Start Core LDO target voltage index setting */
#define SRSS_DECODE_COLDSTART_CORE_INDEX 2u
/* Cold Start SR target voltage index setting */
#define SRSS_DECODE_COLDSTART_INDEX     5u
/* Cold Start SR target load current */
#define SRSS_DECODE_COLDSTART_LOAD      20u
/* Cold Start SR mode. This specifies SR primary mode and sub-mode */
#define SRSS_DECODE_COLDSTART_MODE      5u
/* ARM SRAM DVFS Support */
#define SRSS_OPMAC_OPMAC_ARM_DVFS_SUPPORT 0u
/* Width of each SRAM trim bus. All types have the same width. */
#define SRSS_OPMAC_MAIN_TRIM_WIDTH      15u
/* Numer of SRAM trim registers. The number denotes the types of SRAMs used in the
   platform. */
#define SRSS_OPMAC_MAIN_TRIM_NR         3u
/* This is a vector parameter that defines the default value of the trim register
   for each SRAM type. There are TRIM_NR of members */
#define SRSS_OPMAC_MAIN_TRIM_NR0_TRIM_DEFAULT 1990u
/* This is a vector parameter that defines the default value of the trim register
   for each SRAM type. There are TRIM_NR of members */
#define SRSS_OPMAC_MAIN_TRIM_NR1_TRIM_DEFAULT 1540u
/* This is a vector parameter that defines the default value of the trim register
   for each SRAM type. There are TRIM_NR of members */
#define SRSS_OPMAC_MAIN_TRIM_NR2_TRIM_DEFAULT 0u
/* Core LDO target voltage index setting */
#define SRSS_OPMAC_MAIN_SRSS_CORE_INDEX 0u
/* SR target voltage index setting */
#define SRSS_OPMAC_MAIN_SRSS_INDEX      0u
/* SR target load current */
#define SRSS_OPMAC_MAIN_SRSS_LOAD       0u
/* SR mode. This specifies SR primary mode and sub-mode */
#define SRSS_OPMAC_MAIN_SRSS_MODE       0u
/* Number of DEEPSLEEP trim registers */
#define SRSS_OPMAC_MAIN_DS_TRIM_NR      0u
/* DEEPSLEEP Trim Width */
#define SRSS_OPMAC_MAIN_DS_TRIM_WIDTH   32u
/* Number of profiles per Device Decode for OPMAC */
#define SRSS_OPMAC_MAIN_DEVICE_PROFILE_NUM 4u
/* Default value of profiles for OPMAC */
#define SRSS_OPMAC_MAIN_DEVICE_PROFILE_NUM0_DEVICE_DEVICE_PROFILE_DEPTH 3u
/* Default value of profiles for OPMAC */
#define SRSS_OPMAC_MAIN_DEVICE_PROFILE_NUM1_DEVICE_DEVICE_PROFILE_DEPTH 2u
/* Default value of profiles for OPMAC */
#define SRSS_OPMAC_MAIN_DEVICE_PROFILE_NUM2_DEVICE_DEVICE_PROFILE_DEPTH 0u
/* Default value of profiles for OPMAC */
#define SRSS_OPMAC_MAIN_DEVICE_PROFILE_NUM3_DEVICE_DEVICE_PROFILE_DEPTH 0u
/* CLDO is present */
#define SRSS_PMU_CLDO_PRESENT           1u
/* SRAMLDO is present */
#define SRSS_PMU_SRAMLDO_PRESENT        0u
/* This is WIFI PA LDO, it is not present in Atomic2 */
#define SRSS_PMU_PALDO_PRESENT          0u
/* BT PA LDO */
#define SRSS_PMU_BTLDO_PRESENT          1u
/* LVD present. DVS can suffice similar usecase. If DVS is available in a product,
   need to review if LVD is required or not. */
#define SRSS_PWRCTL_MAIN_LV_REG_LVD_PRESENT 0u
/* Number of main power domains */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD 3u
/* A 1 in each array element indicates that the default state of the given PD is
   on. Order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_PPU_PD_DEFAULT_ON 1u
/* Number of Qchannels associated with the logic Qchannel. A 1 indicates the
   channel is present, order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_LOGIC_QCHANNEL 1u
/* A 1 in each array element indicates that the default state of the given PD is
   on. Order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_PD_DEFAULT_ON 1u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE0_CHAIN_PD 2u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE0_MUX1 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE0_MUX2 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE1_CHAIN_PD 2u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE1_MUX1 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE1_MUX2 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_PHASE2_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD0_SRSS_NUM_RETENTION_CHAIN_PD 2u
/* A 1 in each array element indicates that the default state of the given PD is
   on. Order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_PPU_PD_DEFAULT_ON 1u
/* Number of Qchannels associated with the logic Qchannel. A 1 indicates the
   channel is present, order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_LOGIC_QCHANNEL 0u
/* A 1 in each array element indicates that the default state of the given PD is
   on. Order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_PD_DEFAULT_ON 1u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE0_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE0_MUX1 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE0_MUX2 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE1_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE1_MUX1 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE1_MUX2 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_PHASE2_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD1_SRSS_NUM_RETENTION_CHAIN_PD 0u
/* A 1 in each array element indicates that the default state of the given PD is
   on. Order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_PPU_PD_DEFAULT_ON 1u
/* Number of Qchannels associated with the logic Qchannel. A 1 indicates the
   channel is present, order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_LOGIC_QCHANNEL 0u
/* A 1 in each array element indicates that the default state of the given PD is
   on. Order is PD_SRSS, PD1, ... NUM_PD. */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_PD_DEFAULT_ON 1u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE0_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE0_MUX1 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE0_MUX2 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE1_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE1_MUX1 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE1_MUX2 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_PHASE2_CHAIN_PD 0u
/* TBD - Order is PD_SRSS, PD1, ... NUM_PD */
#define SRSS_PWRCTL_MAIN_LV_REG_NUM_GLOBAL_PD2_SRSS_NUM_RETENTION_CHAIN_PD 0u
/* Number of AHB-Lite "hmaster[]" bits ([1, 8]). */
#define TCPWM_MASTER_WIDTH              6u
/* Number of input triggers per counter only routed to one counter (0..8) */
#define TCPWM_TR_ONE_CNT_NR             1u
/* Number of input triggers routed to all counters (0..254),
   NR_TR_ONE_CNT+NR_TR_ALL CNT <= 254 */
#define TCPWM_TR_ALL_CNT_NR             14u
/* Number of TCPWM counter groups (1..4) */
#define TCPWM_GRP_NR                    2u
/* Counter width in number of bits per TCPWM group (16: 16-bits, 32: 32-bits) */
#define TCPWM_GRP_NR0_CNT_GRP_CNT_WIDTH 32u
/* Second Capture / Compare Unit is present (0, 1) */
#define TCPWM_GRP_NR0_CNT_GRP_CC1_PRESENT 0u
/* Advanced Motor Control features are present (0, 1). Should only be 1 when
   GRP_CC1_PRESENT = 1 */
#define TCPWM_GRP_NR0_CNT_GRP_AMC_PRESENT 0u
/* Stepper Motor Control features are present (0, 1). */
#define TCPWM_GRP_NR0_CNT_GRP_SMC_PRESENT 0u
/* Number of counters per TCPWM group (1..256) */
#define TCPWM_GRP_NR0_GRP_GRP_CNT_NR    2u
/* Counter width in number of bits per TCPWM group (16: 16-bits, 32: 32-bits) */
#define TCPWM_GRP_NR1_CNT_GRP_CNT_WIDTH 16u
/* Second Capture / Compare Unit is present (0, 1) */
#define TCPWM_GRP_NR1_CNT_GRP_CC1_PRESENT 1u
/* Advanced Motor Control features are present (0, 1). Should only be 1 when
   GRP_CC1_PRESENT = 1 */
#define TCPWM_GRP_NR1_CNT_GRP_AMC_PRESENT 1u
/* Stepper Motor Control features are present (0, 1). */
#define TCPWM_GRP_NR1_CNT_GRP_SMC_PRESENT 1u
/* Number of counters per TCPWM group (1..256) */
#define TCPWM_GRP_NR1_GRP_GRP_CNT_NR    7u
/* Number of channels per TDM structure. */
#define TDM_NR_CH_NR                    2u
/* Number of channels per TDM structure. */
#define TDM_NR_TDM_RX_STRUCT_CH_NR      2u
/* Number of channels per TDM structure. */
#define TDM_NR_TDM_TX_STRUCT_CH_NR      2u

/* MMIO Targets Defines */
/* SYS_MMIO0.SRSS22 - PERI0, CLK_HF0 */
#define CY_MMIO_SRSS22_GROUP_NR         0u
#define CY_MMIO_SRSS22_SLAVE_NR         4u
#define CY_MMIO_SRSS22_PERI_NR          0u
#define CY_MMIO_SRSS22_CLK_HF_NR        0u
/* SYS_MMIO0.DEBUG600 - PERI0, CLK_HF0 */
#define CY_MMIO_DEBUG600_GROUP_NR       0u
#define CY_MMIO_DEBUG600_SLAVE_NR       5u
#define CY_MMIO_DEBUG600_PERI_NR        0u
#define CY_MMIO_DEBUG600_CLK_HF_NR      0u
/* SYS_MMIO0.RRAMC0 - PERI0, CLK_HF0 */
#define CY_MMIO_RRAMC0_GROUP_NR         0u
#define CY_MMIO_RRAMC0_SLAVE_NR         6u
#define CY_MMIO_RRAMC0_PERI_NR          0u
#define CY_MMIO_RRAMC0_CLK_HF_NR        0u
/* SYS_MMIO1.HSIOM - PERI0, CLK_HF2 */
#define CY_MMIO_HSIOM_GROUP_NR          1u
#define CY_MMIO_HSIOM_SLAVE_NR          0u
#define CY_MMIO_HSIOM_PERI_NR           0u
#define CY_MMIO_HSIOM_CLK_HF_NR         2u
/* SYS_MMIO1.GPIO - PERI0, CLK_HF2 */
#define CY_MMIO_GPIO_GROUP_NR           1u
#define CY_MMIO_GPIO_SLAVE_NR           1u
#define CY_MMIO_GPIO_PERI_NR            0u
#define CY_MMIO_GPIO_CLK_HF_NR          2u
/* SYS_MMIO1.CANFD0 - PERI0, CLK_HF2 */
#define CY_MMIO_CANFD0_GROUP_NR         1u
#define CY_MMIO_CANFD0_SLAVE_NR         2u
#define CY_MMIO_CANFD0_PERI_NR          0u
#define CY_MMIO_CANFD0_CLK_HF_NR        2u
/* SYS_MMIO1.TCPWM0 - PERI0, CLK_HF2 */
#define CY_MMIO_TCPWM0_GROUP_NR         1u
#define CY_MMIO_TCPWM0_SLAVE_NR         3u
#define CY_MMIO_TCPWM0_PERI_NR          0u
#define CY_MMIO_TCPWM0_CLK_HF_NR        2u
/* SYS_MMIO1.SCB0 - PERI0, CLK_HF2 */
#define CY_MMIO_SCB0_GROUP_NR           1u
#define CY_MMIO_SCB0_SLAVE_NR           4u
#define CY_MMIO_SCB0_PERI_NR            0u
#define CY_MMIO_SCB0_CLK_HF_NR          2u
/* SYS_MMIO1.SCB1 - PERI0, CLK_HF2 */
#define CY_MMIO_SCB1_GROUP_NR           1u
#define CY_MMIO_SCB1_SLAVE_NR           5u
#define CY_MMIO_SCB1_PERI_NR            0u
#define CY_MMIO_SCB1_CLK_HF_NR          2u
/* SYS_MMIO1.SCB2 - PERI0, CLK_HF2 */
#define CY_MMIO_SCB2_GROUP_NR           1u
#define CY_MMIO_SCB2_SLAVE_NR           6u
#define CY_MMIO_SCB2_PERI_NR            0u
#define CY_MMIO_SCB2_CLK_HF_NR          2u
/* SYS_MMIO1.SCB3 - PERI0, CLK_HF2 */
#define CY_MMIO_SCB3_GROUP_NR           1u
#define CY_MMIO_SCB3_SLAVE_NR           7u
#define CY_MMIO_SCB3_PERI_NR            0u
#define CY_MMIO_SCB3_CLK_HF_NR          2u
/* SYS_MMIO1.SCB4 - PERI0, CLK_HF2 */
#define CY_MMIO_SCB4_GROUP_NR           1u
#define CY_MMIO_SCB4_SLAVE_NR           8u
#define CY_MMIO_SCB4_PERI_NR            0u
#define CY_MMIO_SCB4_CLK_HF_NR          2u
/* SYS_MMIO2.SMIF0 - PERI0, CLK_HF0 */
#define CY_MMIO_SMIF0_GROUP_NR          2u
#define CY_MMIO_SMIF0_SLAVE_NR          0u
#define CY_MMIO_SMIF0_PERI_NR           0u
#define CY_MMIO_SMIF0_CLK_HF_NR         0u
/* SYS_MMIO2.ASAR - PERI0, CLK_HF0 */
#define CY_MMIO_ASAR_GROUP_NR           2u
#define CY_MMIO_ASAR_SLAVE_NR           1u
#define CY_MMIO_ASAR_PERI_NR            0u
#define CY_MMIO_ASAR_CLK_HF_NR          0u
/* SYS_MMIO2.DFT - PERI0, CLK_HF0 */
#define CY_MMIO_DFT_GROUP_NR            2u
#define CY_MMIO_DFT_SLAVE_NR            2u
#define CY_MMIO_DFT_PERI_NR             0u
#define CY_MMIO_DFT_CLK_HF_NR           0u
/* SYS_MMIO2.PDM0 - PERI0, CLK_HF0 */
#define CY_MMIO_PDM0_GROUP_NR           2u
#define CY_MMIO_PDM0_SLAVE_NR           3u
#define CY_MMIO_PDM0_PERI_NR            0u
#define CY_MMIO_PDM0_CLK_HF_NR          0u
/* SYS_MMIO2.TDM0 - PERI0, CLK_HF0 */
#define CY_MMIO_TDM0_GROUP_NR           2u
#define CY_MMIO_TDM0_SLAVE_NR           4u
#define CY_MMIO_TDM0_PERI_NR            0u
#define CY_MMIO_TDM0_CLK_HF_NR          0u
/* SYS_MMIO2.SVGS - PERI0, CLK_HF0 */
#define CY_MMIO_SVGS_GROUP_NR           2u
#define CY_MMIO_SVGS_SLAVE_NR           5u
#define CY_MMIO_SVGS_PERI_NR            0u
#define CY_MMIO_SVGS_CLK_HF_NR          0u
/* SYS_MMIO3.BTSS - PERI0, CLK_HF0 */
#define CY_MMIO_BTSS_GROUP_NR           3u
#define CY_MMIO_BTSS_SLAVE_NR           0u
#define CY_MMIO_BTSS_PERI_NR            0u
#define CY_MMIO_BTSS_CLK_HF_NR          0u
/* SYS_MMIO4.CRYPTO - PERI0, CLK_HF0 */
#define CY_MMIO_CRYPTO_GROUP_NR         4u
#define CY_MMIO_CRYPTO_SLAVE_NR         0u
#define CY_MMIO_CRYPTO_PERI_NR          0u
#define CY_MMIO_CRYPTO_CLK_HF_NR        0u
/* SYS_MMIO4.MXTRNG - PERI0, CLK_HF0 */
#define CY_MMIO_MXTRNG_GROUP_NR         4u
#define CY_MMIO_MXTRNG_SLAVE_NR         1u
#define CY_MMIO_MXTRNG_PERI_NR          0u
#define CY_MMIO_MXTRNG_CLK_HF_NR        0u
/* SYS_MMIO4.MXAES - PERI0, CLK_HF0 */
#define CY_MMIO_MXAES_GROUP_NR          4u
#define CY_MMIO_MXAES_SLAVE_NR          2u
#define CY_MMIO_MXAES_PERI_NR           0u
#define CY_MMIO_MXAES_CLK_HF_NR         0u
/* SYS_MMIO4.MXACE64 - PERI0, CLK_HF0 */
#define CY_MMIO_MXACE64_GROUP_NR        4u
#define CY_MMIO_MXACE64_SLAVE_NR        3u
#define CY_MMIO_MXACE64_PERI_NR         0u
#define CY_MMIO_MXACE64_CLK_HF_NR       0u

/* Protection regions */
typedef enum
{
    PROT_START                      =   0,
    PROT_PERI0_MAIN                 =   0,      /* Address 0x4c000000, size 0x00004000 */
    PROT_PERI0_GR0_GROUP            =   1,      /* Address 0x4c004010, size 0x00000008 */
    PROT_PERI0_GR1_GROUP            =   2,      /* Address 0x4c004200, size 0x00000020 */
    PROT_PERI0_GR2_GROUP            =   3,      /* Address 0x4c004410, size 0x00000008 */
    PROT_PERI0_GR3_GROUP            =   4,      /* Address 0x4c004610, size 0x00000010 */
    PROT_PERI0_GR4_GROUP            =   5,      /* Address 0x4c004810, size 0x00000008 */
    PROT_PERI0_GR0_BOOT             =   6,      /* Address 0x4c004100, size 0x00000008 */
    PROT_PERI0_GR1_BOOT             =   7,      /* Address 0x4c004300, size 0x00000008 */
    PROT_PERI0_GR2_BOOT             =   8,      /* Address 0x4c004500, size 0x00000008 */
    PROT_PERI0_GR3_BOOT             =   9,      /* Address 0x4c004700, size 0x00000008 */
    PROT_PERI0_GR4_BOOT             =  10,      /* Address 0x4c004900, size 0x00000008 */
    PROT_PERI0_TR                   =  11,      /* Address 0x4c008000, size 0x00008000 */
    PROT_PPC0_PPC_PPC_SECURE        =  12,      /* Address 0x4c020000, size 0x00004000 */
    PROT_PPC0_PPC_PPC_NONSECURE     =  13,      /* Address 0x4c024000, size 0x00004000 */
    PROT_PERI_PCLK0_MAIN            =  14,      /* Address 0x4c040000, size 0x00008000 */
    PROT_M33SYSCPUSS                =  15,      /* Address 0x4c200000, size 0x00010000 */
    PROT_ASAR                       =  16,      /* Address 0x4cc10000, size 0x00010000 */
    PROT_RAMC0_CM33                 =  17,      /* Address 0x4c210000, size 0x00000040 */
    PROT_RAMC0_BOOT                 =  18,      /* Address 0x4c210100, size 0x00000008 */
    PROT_RAMC0_RAM_PWR              =  19,      /* Address 0x4c210200, size 0x00000100 */
    PROT_RAMC0_MPC0_PPC_MPC_MAIN    =  20,      /* Address 0x4c214000, size 0x00000004 */
    PROT_RAMC0_MPC0_PPC_MPC_PC      =  21,      /* Address 0x4c214100, size 0x00000020 */
    PROT_RAMC0_MPC0_PPC_MPC_ROT     =  22,      /* Address 0x4c214200, size 0x00000020 */
    PROT_PROMC_CM33                 =  23,      /* Address 0x4c240000, size 0x00000004 */
    PROT_PROMC_MPC0_PPC_MPC_MAIN    =  24,      /* Address 0x4c241000, size 0x00000004 */
    PROT_PROMC_MPC0_PPC_MPC_PC      =  25,      /* Address 0x4c241100, size 0x00000020 */
    PROT_PROMC_MPC0_PPC_MPC_ROT     =  26,      /* Address 0x4c241200, size 0x00000020 */
    PROT_MXCM33_CM33                =  27,      /* Address 0x4c260000, size 0x00000100 */
    PROT_MXCM33_CM33_S              =  28,      /* Address 0x4c261000, size 0x00000004 */
    PROT_MXCM33_CM33_NS             =  29,      /* Address 0x4c261004, size 0x00000004 */
    PROT_MXCM33_BOOT_PC0            =  30,      /* Address 0x4c262000, size 0x00000080 */
    PROT_MXCM33_BOOT_PC1            =  31,      /* Address 0x4c262100, size 0x00000004 */
    PROT_MXCM33_BOOT_PC2            =  32,      /* Address 0x4c262140, size 0x00000004 */
    PROT_MXCM33_BOOT_PC3            =  33,      /* Address 0x4c262180, size 0x00000004 */
    PROT_MXCM33_BOOT                =  34,      /* Address 0x4c2621c0, size 0x00000004 */
    PROT_MXCM33_CM33_INT            =  35,      /* Address 0x4c268000, size 0x00000200 */
    PROT_DW0_DW                     =  36,      /* Address 0x4c280000, size 0x00000080 */
    PROT_DW0_DW_CRC                 =  37,      /* Address 0x4c280100, size 0x00000080 */
    PROT_DW0_CH_STRUCT0_CH          =  38,      /* Address 0x4c288000, size 0x00000040 */
    PROT_DW0_CH_STRUCT1_CH          =  39,      /* Address 0x4c288040, size 0x00000040 */
    PROT_DW0_CH_STRUCT2_CH          =  40,      /* Address 0x4c288080, size 0x00000040 */
    PROT_DW0_CH_STRUCT3_CH          =  41,      /* Address 0x4c2880c0, size 0x00000040 */
    PROT_DW0_CH_STRUCT4_CH          =  42,      /* Address 0x4c288100, size 0x00000040 */
    PROT_DW0_CH_STRUCT5_CH          =  43,      /* Address 0x4c288140, size 0x00000040 */
    PROT_DW0_CH_STRUCT6_CH          =  44,      /* Address 0x4c288180, size 0x00000040 */
    PROT_DW0_CH_STRUCT7_CH          =  45,      /* Address 0x4c2881c0, size 0x00000040 */
    PROT_DW0_CH_STRUCT8_CH          =  46,      /* Address 0x4c288200, size 0x00000040 */
    PROT_DW0_CH_STRUCT9_CH          =  47,      /* Address 0x4c288240, size 0x00000040 */
    PROT_DW0_CH_STRUCT10_CH         =  48,      /* Address 0x4c288280, size 0x00000040 */
    PROT_DW0_CH_STRUCT11_CH         =  49,      /* Address 0x4c2882c0, size 0x00000040 */
    PROT_DW0_CH_STRUCT12_CH         =  50,      /* Address 0x4c288300, size 0x00000040 */
    PROT_DW0_CH_STRUCT13_CH         =  51,      /* Address 0x4c288340, size 0x00000040 */
    PROT_DW0_CH_STRUCT14_CH         =  52,      /* Address 0x4c288380, size 0x00000040 */
    PROT_DW0_CH_STRUCT15_CH         =  53,      /* Address 0x4c2883c0, size 0x00000040 */
    PROT_CPUSS_ALL_PC               =  54,      /* Address 0x4c2a0000, size 0x00000080 */
    PROT_CPUSS_DDFT                 =  55,      /* Address 0x4c2a0080, size 0x00000004 */
    PROT_CPUSS_CM33_S               =  56,      /* Address 0x4c2a0100, size 0x00000004 */
    PROT_CPUSS_CM33_NS              =  57,      /* Address 0x4c2a0120, size 0x00000004 */
    PROT_CPUSS_MSC_INT              =  58,      /* Address 0x4c2a0200, size 0x00000010 */
    PROT_CPUSS_AP                   =  59,      /* Address 0x4c2a1000, size 0x00000004 */
    PROT_CPUSS_BOOT                 =  60,      /* Address 0x4c2a2000, size 0x00000008 */
    PROT_MS0_MAIN                   =  61,      /* Address 0x4c2a4000, size 0x00000004 */
    PROT_MS4_MAIN                   =  62,      /* Address 0x4c2a4040, size 0x00000004 */
    PROT_MS7_MAIN                   =  63,      /* Address 0x4c2a4070, size 0x00000004 */
    PROT_MS9_MAIN                   =  64,      /* Address 0x4c2a4090, size 0x00000004 */
    PROT_MS29_MAIN                  =  65,      /* Address 0x4c2a41d0, size 0x00000004 */
    PROT_MS31_MAIN                  =  66,      /* Address 0x4c2a41f0, size 0x00000004 */
    PROT_MS_PC0_PRIV                =  67,      /* Address 0x4c2a5000, size 0x00000004 */
    PROT_MS_PC9_PRIV                =  68,      /* Address 0x4c2a5090, size 0x00000004 */
    PROT_MS_PC31_PRIV               =  69,      /* Address 0x4c2a51f0, size 0x00000004 */
    PROT_MS_PC0_PRIV_MIR            =  70,      /* Address 0x4c2a5004, size 0x00000004 */
    PROT_MS_PC9_PRIV_MIR            =  71,      /* Address 0x4c2a5094, size 0x00000004 */
    PROT_MS_PC31_PRIV_MIR           =  72,      /* Address 0x4c2a51f4, size 0x00000004 */
    PROT_MSC_ACG                    =  73,      /* Address 0x4c2a6000, size 0x00000040 */
    PROT_CPUSS_SL_CTL_GROUP         =  74,      /* Address 0x4c2a8000, size 0x00000008 */
    PROT_IPC0_STRUCT0_IPC           =  75,      /* Address 0x4c2d0000, size 0x00000020 */
    PROT_IPC0_STRUCT1_IPC           =  76,      /* Address 0x4c2d0020, size 0x00000020 */
    PROT_IPC0_STRUCT2_IPC           =  77,      /* Address 0x4c2d0040, size 0x00000020 */
    PROT_IPC0_STRUCT3_IPC           =  78,      /* Address 0x4c2d0060, size 0x00000020 */
    PROT_IPC0_INTR_STRUCT0_INTR     =  79,      /* Address 0x4c2d1000, size 0x00000010 */
    PROT_IPC0_INTR_STRUCT1_INTR     =  80,      /* Address 0x4c2d1020, size 0x00000010 */
    PROT_FAULT_STRUCT0_MAIN         =  81,      /* Address 0x4c2e0000, size 0x00000100 */
    PROT_FAULT_STRUCT1_MAIN         =  82,      /* Address 0x4c2e0100, size 0x00000100 */
    PROT_FAULT_STRUCT2_MAIN         =  83,      /* Address 0x4c2e0200, size 0x00000100 */
    PROT_SRSS_MAIN                  =  84,      /* Address 0x4c400000, size 0x00000800 */
    PROT_SRSS_MAIN1                 =  85,      /* Address 0x4c400800, size 0x00000400 */
    PROT_SRSS_WDT                   =  86,      /* Address 0x4c400c00, size 0x00000080 */
    PROT_SUPCTL_MAIN_HV_B_BREG0     =  87,      /* Address 0x4c400e00, size 0x00000010 */
    PROT_SUPCTL_MAIN_HV_B_BREG1     =  88,      /* Address 0x4c400e10, size 0x00000010 */
    PROT_SUPCTL_MAIN_HV_B_BREG2     =  89,      /* Address 0x4c400e20, size 0x00000020 */
    PROT_SRSS_SECURE3               =  90,      /* Address 0x4c402000, size 0x00000800 */
    PROT_SRSS_SECURE4               =  91,      /* Address 0x4c402800, size 0x00000400 */
    PROT_SRSS_SECURE5               =  92,      /* Address 0x4c402e00, size 0x00000100 */
    PROT_SRSS_MAIN2                 =  93,      /* Address 0x4c404000, size 0x00000800 */
    PROT_SRSS_MAIN6                 =  94,      /* Address 0x4c404800, size 0x00000100 */
    PROT_SRSS_MAIN7                 =  95,      /* Address 0x4c404900, size 0x00000020 */
    PROT_SRSS_MAIN8                 =  96,      /* Address 0x4c404a00, size 0x00000020 */
    PROT_SRSS_MAIN9                 =  97,      /* Address 0x4c404b00, size 0x00000080 */
    PROT_SRSS_MAIN10                =  98,      /* Address 0x4c404c00, size 0x00000020 */
    PROT_SRSS_SECURE                =  99,      /* Address 0x4c406000, size 0x00000800 */
    PROT_SRSS_SECURE7               = 100,      /* Address 0x4c406800, size 0x00000400 */
    PROT_SRSS_SECURE8               = 101,      /* Address 0x4c406c00, size 0x00000020 */
    PROT_SUPCTL_AUX_LV_SRSS_SUPCTL  = 102,      /* Address 0x4c407800, size 0x00000020 */
    PROT_SUPCTL_AUX_LV_SRSS_WOUND   = 103,      /* Address 0x4c407840, size 0x00000040 */
    PROT_SRSS_MAIN4                 = 104,      /* Address 0x4c408000, size 0x00000100 */
    PROT_SRSS_MAIN5                 = 105,      /* Address 0x4c420000, size 0x00010000 */
    PROT_DEBUG600_DEBUG600          = 106,      /* Address 0x4c440000, size 0x00000004 */
    PROT_DEBUG600_MXDEBUG600_All_0  = 107,      /* Address 0x4c440100, size 0x00000080 */
    PROT_DEBUG600_MXDEBUG600_All_1  = 108,      /* Address 0x4c440180, size 0x00000080 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_GENERAL_OTP_2_1 = 109, /* Address 0x4c600000, size 0x00000800 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_GENERAL_OTP_2_2 = 110, /* Address 0x4c608000, size 0x00000800 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_GENERAL_OTP_2_3 = 111, /* Address 0x4c610000, size 0x00000800 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_GENERAL_OTP_2_4 = 112, /* Address 0x4c618000, size 0x00000800 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_GENERAL_OTP_2_5 = 113, /* Address 0x4c620000, size 0x00000800 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_GENERAL_OTP_2_6 = 114, /* Address 0x4c628000, size 0x00001000 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_RRAMC_REPAIR = 115, /* Address 0x4c640000, size 0x00000200 */
    PROT_RRAMC0_RRAM_EXTRA_AREA_RRAMC_EXTRA = 116, /* Address 0x4c660000, size 0x00020000 */
    PROT_RRAMC0_RRAMC0_RRAMC_USER   = 117,      /* Address 0x4c700000, size 0x00000004 */
    PROT_RRAMC0_RRAMC0_RRAMC_ALLUSER = 118,     /* Address 0x4c700080, size 0x00000040 */
    PROT_RRAMC0_RRAMC0_RRAMC_M0SEC  = 119,      /* Address 0x4c700100, size 0x00000040 */
    PROT_RRAMC0_MPC0_PPC_MPC_MAIN   = 120,      /* Address 0x4c710000, size 0x00000004 */
    PROT_RRAMC0_MPC1_PPC_MPC_MAIN   = 121,      /* Address 0x4c711000, size 0x00000004 */
    PROT_RRAMC0_MPC2_PPC_MPC_MAIN   = 122,      /* Address 0x4c712000, size 0x00000004 */
    PROT_RRAMC0_MPC3_PPC_MPC_MAIN   = 123,      /* Address 0x4c713000, size 0x00000004 */
    PROT_RRAMC0_MPC4_PPC_MPC_MAIN   = 124,      /* Address 0x4c714000, size 0x00000004 */
    PROT_RRAMC0_MPC5_PPC_MPC_MAIN   = 125,      /* Address 0x4c715000, size 0x00000004 */
    PROT_RRAMC0_MPC6_PPC_MPC_MAIN   = 126,      /* Address 0x4c716000, size 0x00000004 */
    PROT_RRAMC0_MPC7_PPC_MPC_MAIN   = 127,      /* Address 0x4c717000, size 0x00000004 */
    PROT_RRAMC0_MPC8_PPC_MPC_MAIN   = 128,      /* Address 0x4c718000, size 0x00000004 */
    PROT_RRAMC0_MPC9_PPC_MPC_MAIN   = 129,      /* Address 0x4c719000, size 0x00000004 */
    PROT_RRAMC0_MPC10_PPC_MPC_MAIN  = 130,      /* Address 0x4c71a000, size 0x00000004 */
    PROT_RRAMC0_MPC11_PPC_MPC_MAIN  = 131,      /* Address 0x4c71b000, size 0x00000004 */
    PROT_RRAMC0_MPC12_PPC_MPC_MAIN  = 132,      /* Address 0x4c71c000, size 0x00000004 */
    PROT_RRAMC0_MPC13_PPC_MPC_MAIN  = 133,      /* Address 0x4c71d000, size 0x00000004 */
    PROT_RRAMC0_MPC14_PPC_MPC_MAIN  = 134,      /* Address 0x4c71e000, size 0x00000004 */
    PROT_RRAMC0_MPC15_PPC_MPC_MAIN  = 135,      /* Address 0x4c71f000, size 0x00000004 */
    PROT_RRAMC0_MPC0_PPC_MPC_PC     = 136,      /* Address 0x4c710100, size 0x00000020 */
    PROT_RRAMC0_MPC1_PPC_MPC_PC     = 137,      /* Address 0x4c711100, size 0x00000020 */
    PROT_RRAMC0_MPC2_PPC_MPC_PC     = 138,      /* Address 0x4c712100, size 0x00000020 */
    PROT_RRAMC0_MPC3_PPC_MPC_PC     = 139,      /* Address 0x4c713100, size 0x00000020 */
    PROT_RRAMC0_MPC4_PPC_MPC_PC     = 140,      /* Address 0x4c714100, size 0x00000020 */
    PROT_RRAMC0_MPC5_PPC_MPC_PC     = 141,      /* Address 0x4c715100, size 0x00000020 */
    PROT_RRAMC0_MPC6_PPC_MPC_PC     = 142,      /* Address 0x4c716100, size 0x00000020 */
    PROT_RRAMC0_MPC7_PPC_MPC_PC     = 143,      /* Address 0x4c717100, size 0x00000020 */
    PROT_RRAMC0_MPC8_PPC_MPC_PC     = 144,      /* Address 0x4c718100, size 0x00000020 */
    PROT_RRAMC0_MPC9_PPC_MPC_PC     = 145,      /* Address 0x4c719100, size 0x00000020 */
    PROT_RRAMC0_MPC10_PPC_MPC_PC    = 146,      /* Address 0x4c71a100, size 0x00000020 */
    PROT_RRAMC0_MPC11_PPC_MPC_PC    = 147,      /* Address 0x4c71b100, size 0x00000020 */
    PROT_RRAMC0_MPC12_PPC_MPC_PC    = 148,      /* Address 0x4c71c100, size 0x00000020 */
    PROT_RRAMC0_MPC13_PPC_MPC_PC    = 149,      /* Address 0x4c71d100, size 0x00000020 */
    PROT_RRAMC0_MPC14_PPC_MPC_PC    = 150,      /* Address 0x4c71e100, size 0x00000020 */
    PROT_RRAMC0_MPC15_PPC_MPC_PC    = 151,      /* Address 0x4c71f100, size 0x00000020 */
    PROT_RRAMC0_MPC0_PPC_MPC_ROT    = 152,      /* Address 0x4c710200, size 0x00000020 */
    PROT_RRAMC0_MPC1_PPC_MPC_ROT    = 153,      /* Address 0x4c711200, size 0x00000020 */
    PROT_RRAMC0_MPC2_PPC_MPC_ROT    = 154,      /* Address 0x4c712200, size 0x00000020 */
    PROT_RRAMC0_MPC3_PPC_MPC_ROT    = 155,      /* Address 0x4c713200, size 0x00000020 */
    PROT_RRAMC0_MPC4_PPC_MPC_ROT    = 156,      /* Address 0x4c714200, size 0x00000020 */
    PROT_RRAMC0_MPC5_PPC_MPC_ROT    = 157,      /* Address 0x4c715200, size 0x00000020 */
    PROT_RRAMC0_MPC6_PPC_MPC_ROT    = 158,      /* Address 0x4c716200, size 0x00000020 */
    PROT_RRAMC0_MPC7_PPC_MPC_ROT    = 159,      /* Address 0x4c717200, size 0x00000020 */
    PROT_RRAMC0_MPC8_PPC_MPC_ROT    = 160,      /* Address 0x4c718200, size 0x00000020 */
    PROT_RRAMC0_MPC9_PPC_MPC_ROT    = 161,      /* Address 0x4c719200, size 0x00000020 */
    PROT_RRAMC0_MPC10_PPC_MPC_ROT   = 162,      /* Address 0x4c71a200, size 0x00000020 */
    PROT_RRAMC0_MPC11_PPC_MPC_ROT   = 163,      /* Address 0x4c71b200, size 0x00000020 */
    PROT_RRAMC0_MPC12_PPC_MPC_ROT   = 164,      /* Address 0x4c71c200, size 0x00000020 */
    PROT_RRAMC0_MPC13_PPC_MPC_ROT   = 165,      /* Address 0x4c71d200, size 0x00000020 */
    PROT_RRAMC0_MPC14_PPC_MPC_ROT   = 166,      /* Address 0x4c71e200, size 0x00000020 */
    PROT_RRAMC0_MPC15_PPC_MPC_ROT   = 167,      /* Address 0x4c71f200, size 0x00000020 */
    PROT_RRAMC0_RRAM_SFR0_RRAMC_SFR_USER = 168, /* Address 0x4c720000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR1_RRAMC_SFR_USER = 169, /* Address 0x4c721000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR2_RRAMC_SFR_USER = 170, /* Address 0x4c722000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR3_RRAMC_SFR_USER = 171, /* Address 0x4c723000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR4_RRAMC_SFR_USER = 172, /* Address 0x4c724000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR5_RRAMC_SFR_USER = 173, /* Address 0x4c725000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR6_RRAMC_SFR_USER = 174, /* Address 0x4c726000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR7_RRAMC_SFR_USER = 175, /* Address 0x4c727000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR8_RRAMC_SFR_USER = 176, /* Address 0x4c728000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR9_RRAMC_SFR_USER = 177, /* Address 0x4c729000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR10_RRAMC_SFR_USER = 178, /* Address 0x4c72a000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR11_RRAMC_SFR_USER = 179, /* Address 0x4c72b000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR12_RRAMC_SFR_USER = 180, /* Address 0x4c72c000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR13_RRAMC_SFR_USER = 181, /* Address 0x4c72d000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR14_RRAMC_SFR_USER = 182, /* Address 0x4c72e000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR15_RRAMC_SFR_USER = 183, /* Address 0x4c72f000, size 0x00000040 */
    PROT_RRAMC0_RRAM_SFR0_RRAMC_SFR_FPGA = 184, /* Address 0x4c720040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR1_RRAMC_SFR_FPGA = 185, /* Address 0x4c721040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR2_RRAMC_SFR_FPGA = 186, /* Address 0x4c722040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR3_RRAMC_SFR_FPGA = 187, /* Address 0x4c723040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR4_RRAMC_SFR_FPGA = 188, /* Address 0x4c724040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR5_RRAMC_SFR_FPGA = 189, /* Address 0x4c725040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR6_RRAMC_SFR_FPGA = 190, /* Address 0x4c726040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR7_RRAMC_SFR_FPGA = 191, /* Address 0x4c727040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR8_RRAMC_SFR_FPGA = 192, /* Address 0x4c728040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR9_RRAMC_SFR_FPGA = 193, /* Address 0x4c729040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR10_RRAMC_SFR_FPGA = 194, /* Address 0x4c72a040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR11_RRAMC_SFR_FPGA = 195, /* Address 0x4c72b040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR12_RRAMC_SFR_FPGA = 196, /* Address 0x4c72c040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR13_RRAMC_SFR_FPGA = 197, /* Address 0x4c72d040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR14_RRAMC_SFR_FPGA = 198, /* Address 0x4c72e040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR15_RRAMC_SFR_FPGA = 199, /* Address 0x4c72f040, size 0x00000010 */
    PROT_RRAMC0_RRAM_SFR0_RRAMC_SFR_NONUSER = 200, /* Address 0x4c720800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR1_RRAMC_SFR_NONUSER = 201, /* Address 0x4c721800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR2_RRAMC_SFR_NONUSER = 202, /* Address 0x4c722800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR3_RRAMC_SFR_NONUSER = 203, /* Address 0x4c723800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR4_RRAMC_SFR_NONUSER = 204, /* Address 0x4c724800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR5_RRAMC_SFR_NONUSER = 205, /* Address 0x4c725800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR6_RRAMC_SFR_NONUSER = 206, /* Address 0x4c726800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR7_RRAMC_SFR_NONUSER = 207, /* Address 0x4c727800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR8_RRAMC_SFR_NONUSER = 208, /* Address 0x4c728800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR9_RRAMC_SFR_NONUSER = 209, /* Address 0x4c729800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR10_RRAMC_SFR_NONUSER = 210, /* Address 0x4c72a800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR11_RRAMC_SFR_NONUSER = 211, /* Address 0x4c72b800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR12_RRAMC_SFR_NONUSER = 212, /* Address 0x4c72c800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR13_RRAMC_SFR_NONUSER = 213, /* Address 0x4c72d800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR14_RRAMC_SFR_NONUSER = 214, /* Address 0x4c72e800, size 0x00000800 */
    PROT_RRAMC0_RRAM_SFR15_RRAMC_SFR_NONUSER = 215, /* Address 0x4c72f800, size 0x00000800 */
    PROT_HSIOM_PRT0_PRT             = 216,      /* Address 0x4c800000, size 0x00000008 */
    PROT_HSIOM_PRT1_PRT             = 217,      /* Address 0x4c800010, size 0x00000008 */
    PROT_HSIOM_PRT2_PRT             = 218,      /* Address 0x4c800020, size 0x00000008 */
    PROT_HSIOM_PRT3_PRT             = 219,      /* Address 0x4c800030, size 0x00000008 */
    PROT_HSIOM_PRT4_PRT             = 220,      /* Address 0x4c800040, size 0x00000008 */
    PROT_HSIOM_PRT5_PRT             = 221,      /* Address 0x4c800050, size 0x00000008 */
    PROT_HSIOM_SEC_PRT0_SECURE_PRT  = 222,      /* Address 0x4c801000, size 0x00000004 */
    PROT_HSIOM_SEC_PRT1_SECURE_PRT  = 223,      /* Address 0x4c801010, size 0x00000004 */
    PROT_HSIOM_SEC_PRT2_SECURE_PRT  = 224,      /* Address 0x4c801020, size 0x00000004 */
    PROT_HSIOM_SEC_PRT3_SECURE_PRT  = 225,      /* Address 0x4c801030, size 0x00000004 */
    PROT_HSIOM_SEC_PRT4_SECURE_PRT  = 226,      /* Address 0x4c801040, size 0x00000004 */
    PROT_HSIOM_SEC_PRT5_SECURE_PRT  = 227,      /* Address 0x4c801050, size 0x00000004 */
    PROT_HSIOM_AMUX                 = 228,      /* Address 0x4c802000, size 0x00000020 */
    PROT_HSIOM_MON                  = 229,      /* Address 0x4c802100, size 0x00000010 */
    PROT_HSIOM_TEST                 = 230,      /* Address 0x4c802200, size 0x00000008 */
    PROT_GPIO_PRT0_PRT              = 231,      /* Address 0x4c810000, size 0x00000020 */
    PROT_GPIO_PRT1_PRT              = 232,      /* Address 0x4c810080, size 0x00000020 */
    PROT_GPIO_PRT2_PRT              = 233,      /* Address 0x4c810100, size 0x00000020 */
    PROT_GPIO_PRT3_PRT              = 234,      /* Address 0x4c810180, size 0x00000020 */
    PROT_GPIO_PRT4_PRT              = 235,      /* Address 0x4c810200, size 0x00000020 */
    PROT_GPIO_PRT5_PRT              = 236,      /* Address 0x4c810280, size 0x00000020 */
    PROT_GPIO_PRT0_CFG              = 237,      /* Address 0x4c810040, size 0x00000040 */
    PROT_GPIO_PRT1_CFG              = 238,      /* Address 0x4c8100c0, size 0x00000040 */
    PROT_GPIO_PRT2_CFG              = 239,      /* Address 0x4c810140, size 0x00000040 */
    PROT_GPIO_PRT3_CFG              = 240,      /* Address 0x4c8101c0, size 0x00000040 */
    PROT_GPIO_PRT4_CFG              = 241,      /* Address 0x4c810240, size 0x00000040 */
    PROT_GPIO_PRT5_CFG              = 242,      /* Address 0x4c8102c0, size 0x00000040 */
    PROT_GPIO_SUPPLY_INTERRUPT_SEC_GPIO = 243,  /* Address 0x4c814000, size 0x00000020 */
    PROT_GPIO_SUPPLY_INTERRUPT_GPIO = 244,      /* Address 0x4c814400, size 0x00000040 */
    PROT_CANFD0_CH0_CH              = 245,      /* Address 0x4c840000, size 0x00000200 */
    PROT_CANFD0_CH1_CH              = 246,      /* Address 0x4c840200, size 0x00000200 */
    PROT_CANFD0_MAIN                = 247,      /* Address 0x4c841000, size 0x00000040 */
    PROT_CANFD0_BUF                 = 248,      /* Address 0x4c850000, size 0x00010000 */
    PROT_TCPWM0_GRP0_CNT0_CNT       = 249,      /* Address 0x4c8a0000, size 0x00000080 */
    PROT_TCPWM0_GRP0_CNT1_CNT       = 250,      /* Address 0x4c8a0080, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT0_CNT       = 251,      /* Address 0x4c8a8000, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT1_CNT       = 252,      /* Address 0x4c8a8080, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT2_CNT       = 253,      /* Address 0x4c8a8100, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT3_CNT       = 254,      /* Address 0x4c8a8180, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT4_CNT       = 255,      /* Address 0x4c8a8200, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT5_CNT       = 256,      /* Address 0x4c8a8280, size 0x00000080 */
    PROT_TCPWM0_GRP1_CNT6_CNT       = 257,      /* Address 0x4c8a8300, size 0x00000080 */
    PROT_SCB0                       = 258,      /* Address 0x4c990000, size 0x00010000 */
    PROT_SCB1                       = 259,      /* Address 0x4c9a0000, size 0x00010000 */
    PROT_SCB2                       = 260,      /* Address 0x4c9b0000, size 0x00010000 */
    PROT_SCB3                       = 261,      /* Address 0x4c9c0000, size 0x00010000 */
    PROT_SCB4                       = 262,      /* Address 0x4c9d0000, size 0x00010000 */
    PROT_SMIF0_MAIN                 = 263,      /* Address 0x4cc00000, size 0x00001000 */
    PROT_SMIF0_MPC0_PPC_MPC_MAIN    = 264,      /* Address 0x4cc01000, size 0x00000004 */
    PROT_SMIF0_MPC0_PPC_MPC_PC      = 265,      /* Address 0x4cc01100, size 0x00000020 */
    PROT_SMIF0_MPC0_PPC_MPC_ROT     = 266,      /* Address 0x4cc01200, size 0x00000020 */
    PROT_DFT                        = 267,      /* Address 0x4cc20000, size 0x00001000 */
    PROT_PDM0_MAIN                  = 268,      /* Address 0x4cc30000, size 0x00000200 */
    PROT_PDM0_CH0_RX                = 269,      /* Address 0x4cc38000, size 0x00000100 */
    PROT_PDM0_CH1_RX                = 270,      /* Address 0x4cc38100, size 0x00000100 */
    PROT_TDM0_TDM_STRUCT0_TDM_TX_STRUCT_TX = 271, /* Address 0x4cc48000, size 0x00000100 */
    PROT_TDM0_TDM_STRUCT0_TDM_RX_STRUCT_RX = 272, /* Address 0x4cc48100, size 0x00000100 */
    PROT_SVGS_SVGS_MAIN             = 273,      /* Address 0x4cc50000, size 0x00000040 */
    PROT_SVGS_SVGS_AUX              = 274,      /* Address 0x4cc50040, size 0x00000040 */
    PROT_BTSS_ROM                   = 275,      /* Address 0x4d000000, size 0x00080000 */
    PROT_BTSS_PATCH_SRAM            = 276,      /* Address 0x4d600000, size 0x00040000 */
    PROT_MXS22BTSS_SYS_RAM          = 277,      /* Address 0x4d700000, size 0x00010000 */
    PROT_MXS22BTSS_SYS_RAM_1        = 278,      /* Address 0x4d710000, size 0x00010000 */
    PROT_MXS22BTSS_2_0              = 279,      /* Address 0x4d900000, size 0x00100000 */
    PROT_MXS22BTSS_RW               = 280,      /* Address 0x4da00000, size 0x00000200 */
    PROT_MXS22BTSS_R                = 281,      /* Address 0x4da00200, size 0x00000200 */
    PROT_MXS22BTSS_SEC              = 282,      /* Address 0x4da00400, size 0x00000200 */
    PROT_CRYPTO_MAIN                = 283,      /* Address 0x4e000000, size 0x00000200 */
    PROT_CRYPTO_CRYPTO              = 284,      /* Address 0x4e001000, size 0x00000800 */
    PROT_CRYPTO_BOOT                = 285,      /* Address 0x4e002000, size 0x00000100 */
    PROT_CRYPTO_KEY0                = 286,      /* Address 0x4e002100, size 0x00000004 */
    PROT_CRYPTO_KEY1                = 287,      /* Address 0x4e002120, size 0x00000004 */
    PROT_CRYPTO_BUF                 = 288,      /* Address 0x4e008000, size 0x00001000 */
    PROT_MXTRNG_MAIN1               = 289,      /* Address 0x4e010000, size 0x00000400 */
    PROT_MXTRNG_DEBUG               = 290,      /* Address 0x4e010620, size 0x00000004 */
    PROT_MXTRNG_BOOT1               = 291,      /* Address 0x4e010840, size 0x00000004 */
    PROT_MXTRNG_MAIN2               = 292,      /* Address 0x4e011000, size 0x00000080 */
    PROT_MXTRNG_BOOT2               = 293,      /* Address 0x4e011800, size 0x00000008 */
    PROT_MXAES_MAIN1                = 294,      /* Address 0x4e020000, size 0x00000800 */
    PROT_MXAES_BOOT1                = 295,      /* Address 0x4e020800, size 0x00000800 */
    PROT_MXAES_MAIN2                = 296,      /* Address 0x4e021000, size 0x00000800 */
    PROT_MXAES_BOOT2                = 297,      /* Address 0x4e021800, size 0x00000800 */
    PROT_MXACE64_MAIN1              = 298,      /* Address 0x4e040000, size 0x00000200 */
    PROT_MXACE64_MAIN2              = 299,      /* Address 0x4e050000, size 0x00010000 */
    PROT_END                        = 299
} cy_en_prot_region_t;

#endif /* _PSB3_CONFIG_H_ */


/* [] END OF FILE */
