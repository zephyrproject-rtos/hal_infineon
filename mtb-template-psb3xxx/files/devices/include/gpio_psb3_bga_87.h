/***************************************************************************//**
* PSB3 device GPIO header for BGA-87 package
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

#ifndef _GPIO_PSB3_BGA_87_H_
#define _GPIO_PSB3_BGA_87_H_

#define CY_GPIO_PACKAGE_TYPE_BGA
#define CY_GPIO_PIN_COUNT               87u

/* AMUXBUS Segments */
enum
{
    AMUXBUS_2,
    AMUXBUS_MAIN,
    AMUXBUS_TEST,
};

/* AMUX Splitter Controls */
typedef enum
{
    AMUX_SPLIT_CTL_NONE             = 0x0000u   /* Device doesn't have AMux bus splitter cells */
} cy_en_amux_split_t;

/* Port List */
/* PORT 0 */
#define P0_0_PORT                       GPIO_PRT0
#define P0_0_PIN                        0u
#define P0_0_NUM                        0u
#define P0_1_PORT                       GPIO_PRT0
#define P0_1_PIN                        1u
#define P0_1_NUM                        1u
#define P0_2_PORT                       GPIO_PRT0
#define P0_2_PIN                        2u
#define P0_2_NUM                        2u
#define P0_3_PORT                       GPIO_PRT0
#define P0_3_PIN                        3u
#define P0_3_NUM                        3u
#define P0_4_PORT                       GPIO_PRT0
#define P0_4_PIN                        4u
#define P0_4_NUM                        4u
#define P0_5_PORT                       GPIO_PRT0
#define P0_5_PIN                        5u
#define P0_5_NUM                        5u
#define P0_6_PORT                       GPIO_PRT0
#define P0_6_PIN                        6u
#define P0_6_NUM                        6u
#define P0_7_PORT                       GPIO_PRT0
#define P0_7_PIN                        7u
#define P0_7_NUM                        7u

/* PORT 1 */
#define P1_0_PORT                       GPIO_PRT1
#define P1_0_PIN                        0u
#define P1_0_NUM                        0u
#define P1_1_PORT                       GPIO_PRT1
#define P1_1_PIN                        1u
#define P1_1_NUM                        1u
#define P1_2_PORT                       GPIO_PRT1
#define P1_2_PIN                        2u
#define P1_2_NUM                        2u
#define P1_3_PORT                       GPIO_PRT1
#define P1_3_PIN                        3u
#define P1_3_NUM                        3u
#define P1_4_PORT                       GPIO_PRT1
#define P1_4_PIN                        4u
#define P1_4_NUM                        4u
#define P1_5_PORT                       GPIO_PRT1
#define P1_5_PIN                        5u
#define P1_5_NUM                        5u
#define P1_6_PORT                       GPIO_PRT1
#define P1_6_PIN                        6u
#define P1_6_NUM                        6u
#define P1_7_PORT                       GPIO_PRT1
#define P1_7_PIN                        7u
#define P1_7_NUM                        7u

/* PORT 2 */
#define P2_0_PORT                       GPIO_PRT2
#define P2_0_PIN                        0u
#define P2_0_NUM                        0u
#define P2_1_PORT                       GPIO_PRT2
#define P2_1_PIN                        1u
#define P2_1_NUM                        1u
#define P2_2_PORT                       GPIO_PRT2
#define P2_2_PIN                        2u
#define P2_2_NUM                        2u
#define P2_3_PORT                       GPIO_PRT2
#define P2_3_PIN                        3u
#define P2_3_NUM                        3u
#define P2_4_PORT                       GPIO_PRT2
#define P2_4_PIN                        4u
#define P2_4_NUM                        4u
#define P2_5_PORT                       GPIO_PRT2
#define P2_5_PIN                        5u
#define P2_5_NUM                        5u
#define P2_6_PORT                       GPIO_PRT2
#define P2_6_PIN                        6u
#define P2_6_NUM                        6u
#define P2_7_PORT                       GPIO_PRT2
#define P2_7_PIN                        7u
#define P2_7_NUM                        7u

/* PORT 3 */
#define P3_0_PORT                       GPIO_PRT3
#define P3_0_PIN                        0u
#define P3_0_NUM                        0u
#define P3_1_PORT                       GPIO_PRT3
#define P3_1_PIN                        1u
#define P3_1_NUM                        1u
#define P3_2_PORT                       GPIO_PRT3
#define P3_2_PIN                        2u
#define P3_2_NUM                        2u
#define P3_3_PORT                       GPIO_PRT3
#define P3_3_PIN                        3u
#define P3_3_NUM                        3u
#define P3_4_PORT                       GPIO_PRT3
#define P3_4_PIN                        4u
#define P3_4_NUM                        4u
#define P3_5_PORT                       GPIO_PRT3
#define P3_5_PIN                        5u
#define P3_5_NUM                        5u
#define P3_6_PORT                       GPIO_PRT3
#define P3_6_PIN                        6u
#define P3_6_NUM                        6u
#define P3_7_PORT                       GPIO_PRT3
#define P3_7_PIN                        7u
#define P3_7_NUM                        7u

/* PORT 4 */
#define P4_0_PORT                       GPIO_PRT4
#define P4_0_PIN                        0u
#define P4_0_NUM                        0u
#define P4_1_PORT                       GPIO_PRT4
#define P4_1_PIN                        1u
#define P4_1_NUM                        1u
#define P4_2_PORT                       GPIO_PRT4
#define P4_2_PIN                        2u
#define P4_2_NUM                        2u
#define P4_3_PORT                       GPIO_PRT4
#define P4_3_PIN                        3u
#define P4_3_NUM                        3u
#define P4_4_PORT                       GPIO_PRT4
#define P4_4_PIN                        4u
#define P4_4_NUM                        4u
#define P4_5_PORT                       GPIO_PRT4
#define P4_5_PIN                        5u
#define P4_5_NUM                        5u
#define P4_6_PORT                       GPIO_PRT4
#define P4_6_PIN                        6u
#define P4_6_NUM                        6u
#define P4_7_PORT                       GPIO_PRT4
#define P4_7_PIN                        7u
#define P4_7_NUM                        7u

/* PORT 5 */
#define P5_0_PORT                       GPIO_PRT5
#define P5_0_PIN                        0u
#define P5_0_NUM                        0u
#define P5_1_PORT                       GPIO_PRT5
#define P5_1_PIN                        1u
#define P5_1_NUM                        1u
#define P5_2_PORT                       GPIO_PRT5
#define P5_2_PIN                        2u
#define P5_2_NUM                        2u
#define P5_3_PORT                       GPIO_PRT5
#define P5_3_PIN                        3u
#define P5_3_NUM                        3u
#define P5_4_PORT                       GPIO_PRT5
#define P5_4_PIN                        4u
#define P5_4_NUM                        4u
#define P5_4_AMUXSEGMENT                AMUXBUS_MAIN
#define P5_5_PORT                       GPIO_PRT5
#define P5_5_PIN                        5u
#define P5_5_NUM                        5u
#define P5_6_PORT                       GPIO_PRT5
#define P5_6_PIN                        6u
#define P5_6_NUM                        6u
#define P5_7_PORT                       GPIO_PRT5
#define P5_7_PIN                        7u
#define P5_7_NUM                        7u

/* Analog Connections */
#define ADFT0_PORT                      5u
#define ADFT0_PIN                       4u
#define ADFT1_PORT                      5u
#define ADFT1_PIN                       5u
#define ASAR_ASAR_DIVN_AI0_PORT         5u
#define ASAR_ASAR_DIVN_AI0_PIN          6u
#define ASAR_ASAR_DIVN_AI1_PORT         5u
#define ASAR_ASAR_DIVN_AI1_PIN          4u
#define ASAR_ASAR_DIVN_AI2_PORT         5u
#define ASAR_ASAR_DIVN_AI2_PIN          2u
#define ASAR_ASAR_DIVN_AI3_PORT         5u
#define ASAR_ASAR_DIVN_AI3_PIN          0u
#define ASAR_ASAR_DIVN_AI4_PORT         4u
#define ASAR_ASAR_DIVN_AI4_PIN          3u
#define ASAR_ASAR_DIVP_AI0_PORT         5u
#define ASAR_ASAR_DIVP_AI0_PIN          7u
#define ASAR_ASAR_DIVP_AI1_PORT         5u
#define ASAR_ASAR_DIVP_AI1_PIN          5u
#define ASAR_ASAR_DIVP_AI2_PORT         5u
#define ASAR_ASAR_DIVP_AI2_PIN          3u
#define ASAR_ASAR_DIVP_AI3_PORT         5u
#define ASAR_ASAR_DIVP_AI3_PIN          1u
#define ASAR_ASAR_DIVP_AI4_PORT         4u
#define ASAR_ASAR_DIVP_AI4_PIN          7u
#define SRSS_ADFT_POR_PAD_HV_PORT       1u
#define SRSS_ADFT_POR_PAD_HV_PIN        5u
#define SRSS_WCO_IN_PORT                3u
#define SRSS_WCO_IN_PIN                 0u
#define SRSS_WCO_OUT_PORT               3u
#define SRSS_WCO_OUT_PIN                1u

/* HSIOM Connections */
typedef enum
{
    /* Generic HSIOM connections */
    HSIOM_SEL_GPIO                  =  0,       /* GPIO controls 'out' */
    HSIOM_SEL_GPIO_DSI              =  1,       /* GPIO controls 'out', DSI controls 'output enable' */
    HSIOM_SEL_DSI_DSI               =  2,       /* DSI controls 'out' and 'output enable' */
    HSIOM_SEL_DSI_GPIO              =  3,       /* DSI controls 'out', GPIO controls 'output enable' */
    HSIOM_SEL_AMUXA                 =  4,       /* Analog mux bus A */
    HSIOM_SEL_AMUXB                 =  5,       /* Analog mux bus B */
    HSIOM_SEL_AMUXA_DSI             =  6,       /* Analog mux bus A, DSI control */
    HSIOM_SEL_AMUXB_DSI             =  7,       /* Analog mux bus B, DSI control */
    HSIOM_SEL_ACT_0                 =  8,       /* Active functionality 0 */
    HSIOM_SEL_ACT_1                 =  9,       /* Active functionality 1 */
    HSIOM_SEL_ACT_2                 = 10,       /* Active functionality 2 */
    HSIOM_SEL_ACT_3                 = 11,       /* Active functionality 3 */
    HSIOM_SEL_DS_0                  = 12,       /* DeepSleep functionality 0 */
    HSIOM_SEL_DS_1                  = 13,       /* DeepSleep functionality 1 */
    HSIOM_SEL_DS_2                  = 14,       /* DeepSleep functionality 2 */
    HSIOM_SEL_DS_3                  = 15,       /* DeepSleep functionality 3 */
    HSIOM_SEL_ACT_4                 = 16,       /* Active functionality 4 */
    HSIOM_SEL_ACT_5                 = 17,       /* Active functionality 5 */
    HSIOM_SEL_ACT_6                 = 18,       /* Active functionality 6 */
    HSIOM_SEL_ACT_7                 = 19,       /* Active functionality 7 */
    HSIOM_SEL_ACT_8                 = 20,       /* Active functionality 8 */
    HSIOM_SEL_ACT_9                 = 21,       /* Active functionality 9 */
    HSIOM_SEL_ACT_10                = 22,       /* Active functionality 10 */
    HSIOM_SEL_ACT_11                = 23,       /* Active functionality 11 */
    HSIOM_SEL_ACT_12                = 24,       /* Active functionality 12 */
    HSIOM_SEL_ACT_13                = 25,       /* Active functionality 13 */
    HSIOM_SEL_ACT_14                = 26,       /* Active functionality 14 */
    HSIOM_SEL_ACT_15                = 27,       /* Active functionality 15 */
    HSIOM_SEL_DS_4                  = 28,       /* DeepSleep functionality 4 */
    HSIOM_SEL_DS_5                  = 29,       /* DeepSleep functionality 5 */
    HSIOM_SEL_DS_6                  = 30,       /* DeepSleep functionality 6 */
    HSIOM_SEL_DS_7                  = 31,       /* DeepSleep functionality 7 */

    /* P0.0 */
    P0_0_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_0_TCPWM0_LINE_COMPL261       = 10,       /* Digital Active - tcpwm[0].line_compl[261]:1 */
    P0_0_BTSS_GPIO0                 = 11,       /* Digital Active - btss.gpio[0]:0 */
    P0_0_BTSS_COEX_RF_ACTIVE        = 16,       /* Digital Active - btss.coex_rf_active:1 */
    P0_0_SCB1_UART_RTS              = 22,       /* Digital Active - scb[1].uart_rts:0 */
    P0_0_BTSS_DEBUG7                = 23,       /* Digital Active - btss.debug7:1 */
    P0_0_BTSS_DEBUG15               = 24,       /* Digital Active - btss.debug15:1 */
    P0_0_SCB1_SPI_SELECT2           = 27,       /* Digital Active - scb[1].spi_select2:0 */

    /* P0.1 */
    P0_1_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_1_TCPWM0_LINE260             = 10,       /* Digital Active - tcpwm[0].line[260]:0 */
    P0_1_BTSS_GPIO1                 = 11,       /* Digital Active - btss.gpio[1]:0 */
    P0_1_CANFD0_TTCAN_RX0           = 16,       /* Digital Active - canfd[0].ttcan_rx[0]:1 */
    P0_1_IOCL_TR_IO_INPUT6          = 19,       /* Digital Active - iocl.tr_io_input[6]:0 */
    P0_1_DFT_RODIV8K                = 20,       /* Digital Active - dft.ROdiv8k:0 */
    P0_1_SCB1_UART_RX               = 22,       /* Digital Active - scb[1].uart_rx:0 */
    P0_1_BTSS_DEBUG0                = 23,       /* Digital Active - btss.debug0:0 */
    P0_1_BTSS_DEBUG8                = 24,       /* Digital Active - btss.debug8:0 */
    P0_1_DEBUG600_CLK_SWJ_SWCLK_TCLK = 29,      /* Digital Deep Sleep - debug600.clk_swj_swclk_tclk */

    /* P0.2 */
    P0_2_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_2_SRSS0_DDFT_CLK_DIRECT      =  9,       /* Digital Active - srss[0].ddft_clk_direct:0 */
    P0_2_TCPWM0_LINE_COMPL260       = 10,       /* Digital Active - tcpwm[0].line_compl[260]:0 */
    P0_2_BTSS_GPIO2                 = 11,       /* Digital Active - btss.gpio[2]:1 */
    P0_2_BTSS_COEX_TXCONF           = 16,       /* Digital Active - btss.coex_txconf:1 */
    P0_2_SCB1_I2C_SDA               = 18,       /* Digital Active - scb[1].i2c_sda:0 */
    P0_2_IOCL_TR_IO_INPUT7          = 19,       /* Digital Active - iocl.tr_io_input[7]:0 */
    P0_2_BTSS_DEBUG1                = 23,       /* Digital Active - btss.debug1:0 */
    P0_2_BTSS_DEBUG9                = 24,       /* Digital Active - btss.debug9:0 */
    P0_2_CANFD0_TTCAN_TX1           = 25,       /* Digital Active - canfd[0].ttcan_tx[1]:2 */
    P0_2_SCB1_SPI_MISO              = 27,       /* Digital Active - scb[1].spi_miso:0 */
    P0_2_DEBUG600_SWJ_SWO_TDO       = 29,       /* Digital Deep Sleep - debug600.swj_swo_tdo */
    P0_2_IOCL_DDFT_PIN0             = 30,       /* Digital Deep Sleep - iocl.ddft_pin[0]:0 */

    /* P0.3 */
    P0_3_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_3_TCPWM0_LINE261             = 10,       /* Digital Active - tcpwm[0].line[261]:1 */
    P0_3_BTSS_GPIO3                 = 11,       /* Digital Active - btss.gpio[3]:1 */
    P0_3_CANFD0_TTCAN_TX0           = 16,       /* Digital Active - canfd[0].ttcan_tx[0]:1 */
    P0_3_BTSS_ANTENNA_SWITCH_CTRL3_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl3_out:2 */
    P0_3_SCB1_I2C_SCL               = 18,       /* Digital Active - scb[1].i2c_scl:0 */
    P0_3_IOCL_TR_IO_INPUT3          = 19,       /* Digital Active - iocl.tr_io_input[3]:1 */
    P0_3_SCB1_UART_TX               = 22,       /* Digital Active - scb[1].uart_tx:0 */
    P0_3_BTSS_DEBUG2                = 23,       /* Digital Active - btss.debug2:0 */
    P0_3_BTSS_DEBUG10               = 24,       /* Digital Active - btss.debug10:0 */
    P0_3_SCB1_SPI_MOSI              = 27,       /* Digital Active - scb[1].spi_mosi:0 */
    P0_3_DEBUG600_SWJ_SWDIO_TMS     = 29,       /* Digital Deep Sleep - debug600.swj_swdio_tms */

    /* P0.4 */
    P0_4_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_4_BTSS_GPIO4                 = 11,       /* Digital Active - btss.gpio[4]:1 */
    P0_4_BTSS_ANTENNA_SWITCH_CTRL0_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl0_out:1 */
    P0_4_SCB1_I2C_SDA               = 18,       /* Digital Active - scb[1].i2c_sda:1 */
    P0_4_IOCL_TR_IO_INPUT4          = 19,       /* Digital Active - iocl.tr_io_input[4]:1 */
    P0_4_BTSS_DEBUG3                = 23,       /* Digital Active - btss.debug3:0 */
    P0_4_BTSS_DEBUG11               = 24,       /* Digital Active - btss.debug11:0 */
    P0_4_CANFD0_TTCAN_RX1           = 25,       /* Digital Active - canfd[0].ttcan_rx[1]:2 */
    P0_4_SCB1_SPI_CLK               = 27,       /* Digital Active - scb[1].spi_clk:0 */

    /* P0.5 */
    P0_5_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_5_BTSS_GPIO5                 = 11,       /* Digital Active - btss.gpio[5]:0 */
    P0_5_BTSS_ANTENNA_SWITCH_CTRL1_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl1_out:1 */
    P0_5_SCB1_I2C_SCL               = 18,       /* Digital Active - scb[1].i2c_scl:1 */
    P0_5_IOCL_TR_IO_INPUT5          = 19,       /* Digital Active - iocl.tr_io_input[5]:1 */
    P0_5_BTSS_DEBUG4                = 23,       /* Digital Active - btss.debug4:0 */
    P0_5_BTSS_DEBUG12               = 24,       /* Digital Active - btss.debug12:0 */
    P0_5_SCB1_SPI_SELECT0           = 27,       /* Digital Active - scb[1].spi_select0:0 */

    /* P0.6 */
    P0_6_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_6_BTSS_GPIO6                 = 11,       /* Digital Active - btss.gpio[6]:0 */
    P0_6_BTSS_ANTENNA_SWITCH_CTRL2_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl2_out:1 */
    P0_6_IOCL_TR_IO_INPUT6          = 19,       /* Digital Active - iocl.tr_io_input[6]:1 */
    P0_6_SCB4_UART_CTS              = 20,       /* Digital Active - scb[4].uart_cts:1 */
    P0_6_BTSS_DEBUG5                = 23,       /* Digital Active - btss.debug5:1 */
    P0_6_BTSS_DEBUG13               = 24,       /* Digital Active - btss.debug13:1 */
    P0_6_SCB1_SPI_SELECT1           = 27,       /* Digital Active - scb[1].spi_select1:0 */

    /* P0.7 */
    P0_7_GPIO                       =  0,       /* GPIO controls 'out' */
    P0_7_BTSS_GPIO7                 = 11,       /* Digital Active - btss.gpio[7]:0 */
    P0_7_BTSS_COEX_STATUS           = 16,       /* Digital Active - btss.coex_status:2 */
    P0_7_IOCL_TR_IO_INPUT7          = 19,       /* Digital Active - iocl.tr_io_input[7]:1 */
    P0_7_SCB4_UART_RTS              = 20,       /* Digital Active - scb[4].uart_rts:1 */
    P0_7_BTSS_DEBUG6                = 23,       /* Digital Active - btss.debug6:1 */
    P0_7_BTSS_DEBUG14               = 24,       /* Digital Active - btss.debug14:1 */
    P0_7_SMIF_SPIHB_SELECT1         = 27,       /* Digital Active - smif.spihb_select1:1 */

    /* P1.0 */
    P1_0_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_0_CANFD0_TTCAN_RX0           = 16,       /* Digital Active - canfd[0].ttcan_rx[0]:2 */
    P1_0_SCB4_UART_RX               = 20,       /* Digital Active - scb[4].uart_rx:1 */
    P1_0_DEBUG600_TRACE_DATA2       = 26,       /* Digital Active - debug600.trace_data[2]:0 */
    P1_0_SMIF_SPIHB_DATA2           = 27,       /* Digital Active - smif.spihb_data2:0 */

    /* P1.1 */
    P1_1_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_1_CANFD0_TTCAN_TX0           = 16,       /* Digital Active - canfd[0].ttcan_tx[0]:2 */
    P1_1_IOCL_TR_IO_INPUT0          = 19,       /* Digital Active - iocl.tr_io_input[0]:1 */
    P1_1_SCB4_UART_TX               = 20,       /* Digital Active - scb[4].uart_tx:1 */
    P1_1_SMIF_SPIHB_SELECT0         = 27,       /* Digital Active - smif.spihb_select0:0 */
    P1_1_DEBUG600_SWJ_SWDOE_TDI     = 29,       /* Digital Deep Sleep - debug600.swj_swdoe_tdi */
    P1_1_IOCL_DDFT_PIN1             = 30,       /* Digital Deep Sleep - iocl.ddft_pin[1]:0 */

    /* P1.2 */
    P1_2_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_2_SCB1_I2C_SDA               = 18,       /* Digital Active - scb[1].i2c_sda:2 */
    P1_2_IOCL_TR_IO_INPUT1          = 19,       /* Digital Active - iocl.tr_io_input[1]:1 */
    P1_2_M33SYSCPUSS_FAULT0         = 20,       /* Digital Active - m33syscpuss.fault[0]:1 */
    P1_2_DEBUG600_TRACE_DATA3       = 26,       /* Digital Active - debug600.trace_data[3]:0 */
    P1_2_SMIF_SPIHB_DATA3           = 27,       /* Digital Active - smif.spihb_data3:0 */

    /* P1.3 */
    P1_3_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_3_SCB1_I2C_SCL               = 18,       /* Digital Active - scb[1].i2c_scl:2 */
    P1_3_IOCL_TR_IO_INPUT2          = 19,       /* Digital Active - iocl.tr_io_input[2]:1 */
    P1_3_M33SYSCPUSS_FAULT1         = 20,       /* Digital Active - m33syscpuss.fault[1]:1 */
    P1_3_SRSS_CLK_EXT               = 21,       /* Digital Active - srss.clk_ext:0 */
    P1_3_DEBUG600_TRACE_CLOCK       = 26,       /* Digital Active - debug600.trace_clock:0 */
    P1_3_SMIF_SPIHB_CLK             = 27,       /* Digital Active - smif.spihb_clk:0 */

    /* P1.4 */
    P1_4_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_4_TCPWM0_LINE256             = 10,       /* Digital Active - tcpwm[0].line[256]:0 */
    P1_4_IOCL_TR_IO_OUTPUT0         = 19,       /* Digital Active - iocl.tr_io_output[0]:0 */
    P1_4_PDM_PDM_DATA1              = 21,       /* Digital Active - pdm.pdm_data[1]:0 */
    P1_4_DEBUG600_TRACE_DATA1       = 26,       /* Digital Active - debug600.trace_data[1]:0 */
    P1_4_SMIF_SPIHB_DATA0           = 27,       /* Digital Active - smif.spihb_data0:0 */

    /* P1.5 */
    P1_5_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_5_IOCL_TR_IO_OUTPUT1         = 19,       /* Digital Active - iocl.tr_io_output[1]:0 */
    P1_5_PDM_PDM_CLK1               = 21,       /* Digital Active - pdm.pdm_clk[1]:0 */
    P1_5_DEBUG600_TRACE_DATA0       = 26,       /* Digital Active - debug600.trace_data[0]:0 */
    P1_5_SMIF_SPIHB_DATA1           = 27,       /* Digital Active - smif.spihb_data1:0 */

    /* P1.6 */
    P1_6_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_6_TCPWM0_LINE258             = 10,       /* Digital Active - tcpwm[0].line[258]:0 */
    P1_6_CANFD0_TTCAN_RX0           = 16,       /* Digital Active - canfd[0].ttcan_rx[0]:3 */
    P1_6_SCB2_SPI_MISO              = 26,       /* Digital Active - scb[2].spi_miso:0 */

    /* P1.7 */
    P1_7_GPIO                       =  0,       /* GPIO controls 'out' */
    P1_7_TCPWM0_LINE259             = 10,       /* Digital Active - tcpwm[0].line[259]:0 */
    P1_7_CANFD0_TTCAN_TX0           = 16,       /* Digital Active - canfd[0].ttcan_tx[0]:3 */
    P1_7_SCB2_SPI_MOSI              = 26,       /* Digital Active - scb[2].spi_mosi:0 */

    /* P2.0 */
    P2_0_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_0_TCPWM0_LINE260             = 10,       /* Digital Active - tcpwm[0].line[260]:1 */
    P2_0_BTSS_GPIO0                 = 11,       /* Digital Active - btss.gpio[0]:1 */
    P2_0_SRSS_CAL_WAVE              = 12,       /* Digital Deep Sleep - srss.cal_wave */
    P2_0_BTSS_COEX_RF_ACTIVE        = 16,       /* Digital Active - btss.coex_rf_active:2 */
    P2_0_BTSS_DEBUG0                = 23,       /* Digital Active - btss.debug0:1 */
    P2_0_BTSS_DEBUG8                = 24,       /* Digital Active - btss.debug8:1 */
    P2_0_SCB2_SPI_CLK               = 26,       /* Digital Active - scb[2].spi_clk:0 */

    /* P2.1 */
    P2_1_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_1_TCPWM0_LINE261             = 10,       /* Digital Active - tcpwm[0].line[261]:2 */
    P2_1_BTSS_GPIO1                 = 11,       /* Digital Active - btss.gpio[1]:1 */
    P2_1_BTSS_COEX_TXCONF           = 16,       /* Digital Active - btss.coex_txconf:2 */
    P2_1_BTSS_ANTENNA_SWITCH_CTRL3_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl3_out:3 */
    P2_1_BTSS_DEBUG1                = 23,       /* Digital Active - btss.debug1:1 */
    P2_1_BTSS_DEBUG9                = 24,       /* Digital Active - btss.debug9:1 */
    P2_1_SCB2_SPI_SELECT0           = 26,       /* Digital Active - scb[2].spi_select0:0 */

    /* P2.2 */
    P2_2_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_2_TCPWM0_LINE_COMPL256       = 10,       /* Digital Active - tcpwm[0].line_compl[256]:0 */
    P2_2_BTSS_GPIO2                 = 11,       /* Digital Active - btss.gpio[2]:2 */
    P2_2_BTSS_ANTENNA_SWITCH_CTRL2_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl2_out:2 */
    P2_2_PDM_PDM_DATA1              = 21,       /* Digital Active - pdm.pdm_data[1]:1 */
    P2_2_BTSS_DEBUG2                = 23,       /* Digital Active - btss.debug2:1 */
    P2_2_BTSS_DEBUG10               = 24,       /* Digital Active - btss.debug10:1 */

    /* P2.3 */
    P2_3_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_3_BTSS_GPIO3                 = 11,       /* Digital Active - btss.gpio[3]:2 */
    P2_3_BTSS_ANTENNA_SWITCH_CTRL1_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl1_out:2 */
    P2_3_PDM_PDM_CLK1               = 21,       /* Digital Active - pdm.pdm_clk[1]:1 */
    P2_3_BTSS_DEBUG3                = 23,       /* Digital Active - btss.debug3:1 */
    P2_3_BTSS_DEBUG11               = 24,       /* Digital Active - btss.debug11:1 */

    /* P2.4 */
    P2_4_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_4_TCPWM0_LINE_COMPL0         = 10,       /* Digital Active - tcpwm[0].line_compl[0]:2 */
    P2_4_BTSS_GPIO4                 = 11,       /* Digital Active - btss.gpio[4]:2 */
    P2_4_BTSS_ANTENNA_SWITCH_CTRL0_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl0_out:2 */
    P2_4_PDM_PDM_CLK0               = 21,       /* Digital Active - pdm.pdm_clk[0]:2 */
    P2_4_SCB2_I2C_SCL               = 22,       /* Digital Active - scb[2].i2c_scl:0 */
    P2_4_BTSS_DEBUG4                = 23,       /* Digital Active - btss.debug4:1 */
    P2_4_BTSS_DEBUG12               = 24,       /* Digital Active - btss.debug12:1 */
    P2_4_SCB2_UART_CTS              = 25,       /* Digital Active - scb[2].uart_cts:0 */
    P2_4_SCB2_SPI_MISO              = 26,       /* Digital Active - scb[2].spi_miso:1 */

    /* P2.5 */
    P2_5_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_5_TCPWM0_LINE_COMPL262       = 10,       /* Digital Active - tcpwm[0].line_compl[262]:0 */
    P2_5_BTSS_GPIO5                 = 11,       /* Digital Active - btss.gpio[5]:1 */
    P2_5_BTSS_COEX_RF_ACTIVE        = 16,       /* Digital Active - btss.coex_rf_active:3 */
    P2_5_PDM_PDM_DATA0              = 21,       /* Digital Active - pdm.pdm_data[0]:2 */
    P2_5_SCB2_I2C_SDA               = 22,       /* Digital Active - scb[2].i2c_sda:0 */
    P2_5_BTSS_DEBUG5                = 23,       /* Digital Active - btss.debug5:2 */
    P2_5_BTSS_DEBUG13               = 24,       /* Digital Active - btss.debug13:2 */
    P2_5_SCB2_UART_RTS              = 25,       /* Digital Active - scb[2].uart_rts:0 */
    P2_5_SCB2_SPI_MOSI              = 26,       /* Digital Active - scb[2].spi_mosi:1 */

    /* P2.6 */
    P2_6_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_6_TCPWM0_LINE262             = 10,       /* Digital Active - tcpwm[0].line[262]:0 */
    P2_6_BTSS_GPIO6                 = 11,       /* Digital Active - btss.gpio[6]:1 */
    P2_6_BTSS_COEX_STATUS           = 16,       /* Digital Active - btss.coex_status:3 */
    P2_6_PDM_PDM_DATA1              = 21,       /* Digital Active - pdm.pdm_data[1]:2 */
    P2_6_SCB2_I2C_SCL               = 22,       /* Digital Active - scb[2].i2c_scl:1 */
    P2_6_BTSS_DEBUG6                = 23,       /* Digital Active - btss.debug6:2 */
    P2_6_BTSS_DEBUG14               = 24,       /* Digital Active - btss.debug14:2 */
    P2_6_SCB2_UART_RX               = 25,       /* Digital Active - scb[2].uart_rx:0 */
    P2_6_SCB2_SPI_CLK               = 26,       /* Digital Active - scb[2].spi_clk:1 */

    /* P2.7 */
    P2_7_GPIO                       =  0,       /* GPIO controls 'out' */
    P2_7_TCPWM0_LINE0               = 10,       /* Digital Active - tcpwm[0].line[0]:2 */
    P2_7_BTSS_GPIO7                 = 11,       /* Digital Active - btss.gpio[7]:1 */
    P2_7_BTSS_COEX_TXCONF           = 16,       /* Digital Active - btss.coex_txconf:3 */
    P2_7_PDM_PDM_CLK1               = 21,       /* Digital Active - pdm.pdm_clk[1]:2 */
    P2_7_SCB2_I2C_SDA               = 22,       /* Digital Active - scb[2].i2c_sda:1 */
    P2_7_BTSS_DEBUG7                = 23,       /* Digital Active - btss.debug7:2 */
    P2_7_BTSS_DEBUG15               = 24,       /* Digital Active - btss.debug15:2 */
    P2_7_SCB2_UART_TX               = 25,       /* Digital Active - scb[2].uart_tx:0 */
    P2_7_SCB2_SPI_SELECT0           = 26,       /* Digital Active - scb[2].spi_select0:1 */

    /* P3.0 */
    P3_0_GPIO                       =  0,       /* GPIO controls 'out' */

    /* P3.1 */
    P3_1_GPIO                       =  0,       /* GPIO controls 'out' */

    /* P3.2 */
    P3_2_GPIO                       =  0,       /* GPIO controls 'out' */
    P3_2_TCPWM0_LINE257             = 10,       /* Digital Active - tcpwm[0].line[257]:0 */
    P3_2_TDM_TDM_RX_FSYNC0          = 19,       /* Digital Active - tdm.tdm_rx_fsync[0]:0 */
    P3_2_SCB0_I2C_SDA               = 22,       /* Digital Active - scb[0].i2c_sda:0 */
    P3_2_SCB3_UART_CTS              = 25,       /* Digital Active - scb[3].uart_cts:0 */
    P3_2_SCB3_SPI_MISO              = 27,       /* Digital Active - scb[3].spi_miso:0 */

    /* P3.3 */
    P3_3_GPIO                       =  0,       /* GPIO controls 'out' */
    P3_3_TCPWM0_LINE_COMPL257       = 10,       /* Digital Active - tcpwm[0].line_compl[257]:0 */
    P3_3_ASAR_ASAR_DOUT0            = 18,       /* Digital Active - asar.asar_dout[0]:0 */
    P3_3_TDM_TDM_RX_MCK0            = 19,       /* Digital Active - tdm.tdm_rx_mck[0]:0 */
    P3_3_SCB3_I2C_SCL               = 22,       /* Digital Active - scb[3].i2c_scl:0 */
    P3_3_SCB3_UART_RTS              = 25,       /* Digital Active - scb[3].uart_rts:0 */
    P3_3_SCB3_SPI_MOSI              = 27,       /* Digital Active - scb[3].spi_mosi:0 */

    /* P3.4 */
    P3_4_GPIO                       =  0,       /* GPIO controls 'out' */
    P3_4_TCPWM0_LINE0               = 10,       /* Digital Active - tcpwm[0].line[0]:0 */
    P3_4_ASAR_ASAR_DOUT1            = 18,       /* Digital Active - asar.asar_dout[1]:0 */
    P3_4_TDM_TDM_RX_SCK0            = 19,       /* Digital Active - tdm.tdm_rx_sck[0]:0 */
    P3_4_SCB3_I2C_SDA               = 22,       /* Digital Active - scb[3].i2c_sda:0 */
    P3_4_SCB3_UART_RX               = 25,       /* Digital Active - scb[3].uart_rx:0 */
    P3_4_SCB3_SPI_CLK               = 27,       /* Digital Active - scb[3].spi_clk:0 */

    /* P3.5 */
    P3_5_GPIO                       =  0,       /* GPIO controls 'out' */
    P3_5_TCPWM0_LINE_COMPL258       = 10,       /* Digital Active - tcpwm[0].line_compl[258]:0 */
    P3_5_ASAR_ASAR_DOUT2            = 18,       /* Digital Active - asar.asar_dout[2]:0 */
    P3_5_TDM_TDM_RX_SD0             = 19,       /* Digital Active - tdm.tdm_rx_sd[0]:0 */
    P3_5_SCB0_I2C_SCL               = 22,       /* Digital Active - scb[0].i2c_scl:0 */
    P3_5_SCB3_UART_TX               = 25,       /* Digital Active - scb[3].uart_tx:0 */
    P3_5_SCB3_SPI_SELECT0           = 27,       /* Digital Active - scb[3].spi_select0:0 */

    /* P3.6 */
    P3_6_GPIO                       =  0,       /* GPIO controls 'out' */
    P3_6_BTSS_ANTENNA_SWITCH_CTRL0_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl0_out:0 */
    P3_6_ASAR_ASAR_DOUT3            = 18,       /* Digital Active - asar.asar_dout[3]:0 */
    P3_6_TDM_TDM_TX_SD0             = 19,       /* Digital Active - tdm.tdm_tx_sd[0]:0 */
    P3_6_SCB0_I2C_SCL               = 22,       /* Digital Active - scb[0].i2c_scl:1 */
    P3_6_CANFD0_TTCAN_RX1           = 25,       /* Digital Active - canfd[0].ttcan_rx[1]:0 */
    P3_6_SCB0_SPI_CLK               = 27,       /* Digital Active - scb[0].spi_clk:0 */

    /* P3.7 */
    P3_7_GPIO                       =  0,       /* GPIO controls 'out' */
    P3_7_TCPWM0_LINE_COMPL259       = 10,       /* Digital Active - tcpwm[0].line_compl[259]:0 */
    P3_7_BTSS_GPIO2                 = 11,       /* Digital Active - btss.gpio[2]:0 */
    P3_7_BTSS_ANTENNA_SWITCH_CTRL1_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl1_out:0 */
    P3_7_ASAR_ASAR_DOUT_STROBE      = 18,       /* Digital Active - asar.asar_dout_strobe:0 */
    P3_7_TDM_TDM_TX_MCK0            = 19,       /* Digital Active - tdm.tdm_tx_mck[0]:0 */
    P3_7_SCB0_I2C_SDA               = 22,       /* Digital Active - scb[0].i2c_sda:1 */
    P3_7_BTSS_DEBUG7                = 23,       /* Digital Active - btss.debug7:0 */
    P3_7_BTSS_DEBUG15               = 24,       /* Digital Active - btss.debug15:0 */
    P3_7_CANFD0_TTCAN_TX1           = 25,       /* Digital Active - canfd[0].ttcan_tx[1]:0 */
    P3_7_SCB0_SPI_MOSI              = 27,       /* Digital Active - scb[0].spi_mosi:0 */
    P3_7_SRSS_CLK_RTC               = 30,       /* Digital Deep Sleep - srss.clk_rtc */

    /* P4.0 */
    P4_0_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_0_TCPWM0_LINE_COMPL0         = 10,       /* Digital Active - tcpwm[0].line_compl[0]:0 */
    P4_0_BTSS_GPIO3                 = 11,       /* Digital Active - btss.gpio[3]:0 */
    P4_0_BTSS_ANTENNA_SWITCH_CTRL3_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl3_out:0 */
    P4_0_BTSS_DEBUG5                = 23,       /* Digital Active - btss.debug5:0 */
    P4_0_BTSS_DEBUG13               = 24,       /* Digital Active - btss.debug13:0 */
    P4_0_SCB0_SPI_MISO              = 27,       /* Digital Active - scb[0].spi_miso:0 */

    /* P4.1 */
    P4_1_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_1_TCPWM0_LINE_COMPL1         = 10,       /* Digital Active - tcpwm[0].line_compl[1]:0 */
    P4_1_CANFD0_TTCAN_RX0           = 16,       /* Digital Active - canfd[0].ttcan_rx[0]:0 */
    P4_1_SCB0_SPI_SELECT2           = 27,       /* Digital Active - scb[0].spi_select2:0 */

    /* P4.2 */
    P4_2_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_2_TCPWM0_LINE1               = 10,       /* Digital Active - tcpwm[0].line[1]:0 */
    P4_2_CANFD0_TTCAN_TX0           = 16,       /* Digital Active - canfd[0].ttcan_tx[0]:0 */
    P4_2_TDM_TDM_TX_SCK0            = 19,       /* Digital Active - tdm.tdm_tx_sck[0]:0 */
    P4_2_SCB0_SPI_SELECT1           = 27,       /* Digital Active - scb[0].spi_select1:0 */

    /* P4.3 */
    P4_3_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_3_BTSS_COEX_STATUS           = 16,       /* Digital Active - btss.coex_status:0 */
    P4_3_TDM_TDM_TX_FSYNC0          = 19,       /* Digital Active - tdm.tdm_tx_fsync[0]:0 */
    P4_3_SCB0_UART_CTS              = 20,       /* Digital Active - scb[0].uart_cts:0 */
    P4_3_SCB0_SPI_SELECT0           = 27,       /* Digital Active - scb[0].spi_select0:0 */

    /* P4.4 */
    P4_4_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_4_SCB0_UART_RTS              = 20,       /* Digital Active - scb[0].uart_rts:0 */

    /* P4.5 */
    P4_5_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_5_SCB0_UART_RX               = 20,       /* Digital Active - scb[0].uart_rx:0 */
    P4_5_PDM_PDM_CLK0               = 21,       /* Digital Active - pdm.pdm_clk[0]:0 */

    /* P4.6 */
    P4_6_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_6_SCB0_UART_TX               = 20,       /* Digital Active - scb[0].uart_tx:0 */
    P4_6_PDM_PDM_DATA0              = 21,       /* Digital Active - pdm.pdm_data[0]:0 */

    /* P4.7 */
    P4_7_GPIO                       =  0,       /* GPIO controls 'out' */
    P4_7_BTSS_COEX_TXCONF           = 16,       /* Digital Active - btss.coex_txconf:0 */
    P4_7_PDM_PDM_CLK0               = 21,       /* Digital Active - pdm.pdm_clk[0]:1 */
    P4_7_SCB0_SPI_MISO              = 27,       /* Digital Active - scb[0].spi_miso:1 */

    /* P5.0 */
    P5_0_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_0_BTSS_GPIO4                 = 11,       /* Digital Active - btss.gpio[4]:0 */
    P5_0_BTSS_ANTENNA_SWITCH_CTRL2_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl2_out:0 */
    P5_0_PDM_PDM_DATA0              = 21,       /* Digital Active - pdm.pdm_data[0]:1 */
    P5_0_BTSS_DEBUG6                = 23,       /* Digital Active - btss.debug6:0 */
    P5_0_BTSS_DEBUG14               = 24,       /* Digital Active - btss.debug14:0 */
    P5_0_SCB0_SPI_SELECT0           = 27,       /* Digital Active - scb[0].spi_select0:1 */
    P5_0_DEBUG600_RST_SWJ_TRSTN     = 29,       /* Digital Deep Sleep - debug600.rst_swj_trstn */

    /* P5.1 */
    P5_1_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_1_TCPWM0_LINE_COMPL261       = 10,       /* Digital Active - tcpwm[0].line_compl[261]:0 */
    P5_1_IOCL_TR_IO_INPUT4          = 19,       /* Digital Active - iocl.tr_io_input[4]:0 */
    P5_1_SCB4_UART_RX               = 20,       /* Digital Active - scb[4].uart_rx:0 */
    P5_1_CANFD0_TTCAN_TX1           = 25,       /* Digital Active - canfd[0].ttcan_tx[1]:1 */
    P5_1_SCB3_SPI_MISO              = 27,       /* Digital Active - scb[3].spi_miso:1 */

    /* P5.2 */
    P5_2_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_2_IOCL_TR_IO_INPUT5          = 19,       /* Digital Active - iocl.tr_io_input[5]:0 */
    P5_2_SCB4_UART_TX               = 20,       /* Digital Active - scb[4].uart_tx:0 */
    P5_2_CANFD0_TTCAN_RX1           = 25,       /* Digital Active - canfd[0].ttcan_rx[1]:1 */
    P5_2_BTSS_DBGSPI_CLK            = 26,       /* Digital Active - btss.dbgspi_clk:0 */
    P5_2_SCB3_SPI_MOSI              = 27,       /* Digital Active - scb[3].spi_mosi:1 */

    /* P5.3 */
    P5_3_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_3_TCPWM0_LINE_COMPL0         = 10,       /* Digital Active - tcpwm[0].line_compl[0]:1 */
    P5_3_IOCL_TR_IO_INPUT1          = 19,       /* Digital Active - iocl.tr_io_input[1]:0 */
    P5_3_BTSS_DBGSPI_DATA           = 26,       /* Digital Active - btss.dbgspi_data:0 */
    P5_3_SMIF_SPIHB_SELECT1         = 27,       /* Digital Active - smif.spihb_select1:0 */

    /* P5.4 */
    P5_4_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_4_BTSS_COEX_RF_ACTIVE        = 16,       /* Digital Active - btss.coex_rf_active:0 */
    P5_4_BTSS_CM33_TCK              = 17,       /* Digital Active - btss.cm33_tck:0 */
    P5_4_IOCL_TR_IO_INPUT2          = 19,       /* Digital Active - iocl.tr_io_input[2]:0 */
    P5_4_SCB4_UART_CTS              = 20,       /* Digital Active - scb[4].uart_cts:0 */
    P5_4_SCB3_SPI_CLK               = 27,       /* Digital Active - scb[3].spi_clk:1 */

    /* P5.5 */
    P5_5_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_5_TCPWM0_LINE261             = 10,       /* Digital Active - tcpwm[0].line[261]:0 */
    P5_5_BTSS_COEX_STATUS           = 16,       /* Digital Active - btss.coex_status:1 */
    P5_5_BTSS_CM33_SWD              = 17,       /* Digital Active - btss.cm33_swd:0 */
    P5_5_IOCL_TR_IO_INPUT3          = 19,       /* Digital Active - iocl.tr_io_input[3]:0 */
    P5_5_SCB4_UART_RTS              = 20,       /* Digital Active - scb[4].uart_rts:0 */
    P5_5_M33SYSCPUSS_FAULT2         = 25,       /* Digital Active - m33syscpuss.fault[2]:0 */
    P5_5_SCB3_SPI_SELECT0           = 27,       /* Digital Active - scb[3].spi_select0:1 */

    /* P5.6 */
    P5_6_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_6_BTSS_ANTENNA_SWITCH_CTRL3_OUT = 17,    /* Digital Active - btss.antenna_switch_ctrl3_out:1 */
    P5_6_SCB1_UART_CTS              = 22,       /* Digital Active - scb[1].uart_cts:0 */

    /* P5.7 */
    P5_7_GPIO                       =  0,       /* GPIO controls 'out' */
    P5_7_TCPWM0_LINE0               = 10,       /* Digital Active - tcpwm[0].line[0]:1 */
    P5_7_IOCL_TR_IO_INPUT0          = 19        /* Digital Active - iocl.tr_io_input[0]:0 */
} en_hsiom_sel_t;

#endif /* _GPIO_PSB3_BGA_87_H_ */


/* [] END OF FILE */
