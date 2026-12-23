/***************************************************************************//**
* PSOC4100SL device GPIO header for 24-QFN package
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

#ifndef _GPIO_PSOC4100SL_24_QFN_H_
#define _GPIO_PSOC4100SL_24_QFN_H_

/* Package type */
enum
{
    CY_GPIO_PACKAGE_QFN,
    CY_GPIO_PACKAGE_BGA,
    CY_GPIO_PACKAGE_CSP,
    CY_GPIO_PACKAGE_WLCSP,
    CY_GPIO_PACKAGE_LQFP,
    CY_GPIO_PACKAGE_TQFP,
    CY_GPIO_PACKAGE_SMT,
    CY_GPIO_PACKAGE_DFN,
    CY_GPIO_PACKAGE_SOIC,
    CY_GPIO_PACKAGE_SSOP,
    CY_GPIO_PACKAGE_LGA,
};

#define CY_GPIO_PACKAGE_TYPE            CY_GPIO_PACKAGE_QFN
#define CY_GPIO_PIN_COUNT               24u

/* AMUXBUS Segments */
enum
{
    AMUXBUS_AMUXBUS_A,
    AMUXBUS_PASS,
    AMUXBUS_AMUXBUS_B,
};

/* AMUX Splitter Controls */
typedef enum
{
    AMUX_SPLIT_CTL_0                = 0x0000u,  /* Left = AMUXBUS_A; Right = AMUXBUS_PASS */
    AMUX_SPLIT_CTL_1                = 0x0001u   /* Left = AMUXBUS_PASS; Right = AMUXBUS_A */
} cy_en_amux_split_t;

/* Port List */
/* PORT 0 (GPIO) */
#define P0_0_PORT                       GPIO_PRT0
#define P0_0_PIN                        0u
#define P0_0_NUM                        0u
#define P0_0_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P0_1_PORT                       GPIO_PRT0
#define P0_1_PIN                        1u
#define P0_1_NUM                        1u
#define P0_1_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P0_2_PORT                       GPIO_PRT0
#define P0_2_PIN                        2u
#define P0_2_NUM                        2u
#define P0_2_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P0_3_PORT                       GPIO_PRT0
#define P0_3_PIN                        3u
#define P0_3_NUM                        3u
#define P0_3_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P0_4_PORT                       GPIO_PRT0
#define P0_4_PIN                        4u
#define P0_4_NUM                        4u
#define P0_4_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P0_5_PORT                       GPIO_PRT0
#define P0_5_PIN                        5u
#define P0_5_NUM                        5u
#define P0_5_AMUXSEGMENT                AMUXBUS_AMUXBUS_A

/* PORT 1 (GPIO) */
#define P1_0_PORT                       GPIO_PRT1
#define P1_0_PIN                        0u
#define P1_0_NUM                        0u
#define P1_0_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P1_1_PORT                       GPIO_PRT1
#define P1_1_PIN                        1u
#define P1_1_NUM                        1u
#define P1_1_AMUXSEGMENT                AMUXBUS_AMUXBUS_A
#define P1_2_PORT                       GPIO_PRT1
#define P1_2_PIN                        2u
#define P1_2_NUM                        2u
#define P1_2_AMUXSEGMENT                AMUXBUS_AMUXBUS_A

/* PORT 2 (GPIO) */
#define P2_0_PORT                       GPIO_PRT2
#define P2_0_PIN                        0u
#define P2_0_NUM                        0u
#define P2_0_AMUXSEGMENT                AMUXBUS_PASS
#define P2_1_PORT                       GPIO_PRT2
#define P2_1_PIN                        1u
#define P2_1_NUM                        1u
#define P2_1_AMUXSEGMENT                AMUXBUS_PASS
#define P2_2_PORT                       GPIO_PRT2
#define P2_2_PIN                        2u
#define P2_2_NUM                        2u
#define P2_2_AMUXSEGMENT                AMUXBUS_PASS
#define P2_3_PORT                       GPIO_PRT2
#define P2_3_PIN                        3u
#define P2_3_NUM                        3u
#define P2_3_AMUXSEGMENT                AMUXBUS_PASS
#define P2_4_PORT                       GPIO_PRT2
#define P2_4_PIN                        4u
#define P2_4_NUM                        4u
#define P2_4_AMUXSEGMENT                AMUXBUS_PASS
#define P2_5_PORT                       GPIO_PRT2
#define P2_5_PIN                        5u
#define P2_5_NUM                        5u
#define P2_5_AMUXSEGMENT                AMUXBUS_PASS
#define P2_6_PORT                       GPIO_PRT2
#define P2_6_PIN                        6u
#define P2_6_NUM                        6u
#define P2_6_AMUXSEGMENT                AMUXBUS_PASS
#define P2_7_PORT                       GPIO_PRT2
#define P2_7_PIN                        7u
#define P2_7_NUM                        7u
#define P2_7_AMUXSEGMENT                AMUXBUS_PASS

/* PORT 3 (GPIO) */
#define P3_0_PORT                       GPIO_PRT3
#define P3_0_PIN                        0u
#define P3_0_NUM                        0u
#define P3_0_AMUXSEGMENT                AMUXBUS_PASS
#define P3_1_PORT                       GPIO_PRT3
#define P3_1_PIN                        1u
#define P3_1_NUM                        1u
#define P3_1_AMUXSEGMENT                AMUXBUS_PASS

/* Analog Connections */
#define PASS0_CTB0_OA0_OUT_10X_PORT     2u
#define PASS0_CTB0_OA0_OUT_10X_PIN      0u
#define PASS0_CTB0_OA1_OUT_10X_PORT     2u
#define PASS0_CTB0_OA1_OUT_10X_PIN      1u
#define PASS0_CTB0_PADS0_PORT           2u
#define PASS0_CTB0_PADS0_PIN            3u
#define PASS0_CTB0_PADS1_PORT           2u
#define PASS0_CTB0_PADS1_PIN            4u
#define PASS0_CTB0_PADS4_PORT           2u
#define PASS0_CTB0_PADS4_PIN            5u
#define PASS0_CTB0_PADS5_PORT           2u
#define PASS0_CTB0_PADS5_PIN            6u
#define PASS0_CTB0_PADS6_PORT           2u
#define PASS0_CTB0_PADS6_PIN            7u
#define PASS0_CTB0_PADS7_PORT           3u
#define PASS0_CTB0_PADS7_PIN            0u
#define PASS0_SARMUX_PADS0_PORT         2u
#define PASS0_SARMUX_PADS0_PIN          3u
#define PASS0_SARMUX_PADS1_PORT         2u
#define PASS0_SARMUX_PADS1_PIN          4u
#define PASS0_SARMUX_PADS2_PORT         2u
#define PASS0_SARMUX_PADS2_PIN          5u
#define PASS0_SARMUX_PADS3_PORT         2u
#define PASS0_SARMUX_PADS3_PIN          6u
#define PASS0_SARMUX_PADS4_PORT         2u
#define PASS0_SARMUX_PADS4_PIN          7u
#define PASS0_SARMUX_PADS5_PORT         3u
#define PASS0_SARMUX_PADS5_PIN          0u
#define PASS0_SARMUX_PADS6_PORT         3u
#define PASS0_SARMUX_PADS6_PIN          1u
#define PASS0_SAR_EXT_VREF0_PORT        2u
#define PASS0_SAR_EXT_VREF0_PIN         2u
#define PASS0_SAR_EXT_VREF1_PORT        2u
#define PASS0_SAR_EXT_VREF1_PIN         2u
#define SRSS_ADFT_POR_PAD_HV_PORT       1u
#define SRSS_ADFT_POR_PAD_HV_PIN        2u

/* HSIOM Connections */
typedef enum
{
    /* Generic HSIOM connections */
    HSIOM_SEL_GPIO                  =  0,       /* SW controlled GPIO. */
    HSIOM_SEL_GPIO_DSI              =  1,       /* SW controlled 'out', DSI controlled 'oe_n'. */
    HSIOM_SEL_DSI_DSI               =  2,       /* DSI controlled 'out' and 'oe_n'. */
    HSIOM_SEL_DSI_GPIO              =  3,       /* DSI controlled 'out', SW controlled 'oe_n'. */
    HSIOM_SEL_CSD_SENSE             =  4,       /* CSD sense connection (analog mode) */
    HSIOM_SEL_CSD_SHIELD            =  5,       /* CSD shield connection (analog mode) */
    HSIOM_SEL_AMUXA                 =  6,       /* AMUXBUS A connection. */
    HSIOM_SEL_AMUXB                 =  7,       /* AMUXBUS B connection. */
    HSIOM_SEL_ACT_0                 =  8,       /* Chip specific Active source 0 connection. */
    HSIOM_SEL_ACT_1                 =  9,       /* Chip specific Active source 1 connection. */
    HSIOM_SEL_ACT_2                 = 10,       /* Chip specific Active source 2 connection. */
    HSIOM_SEL_ACT_3                 = 11,       /* Chip specific Active source 3 connection. */
    HSIOM_SEL_LCD_COM               = 12,       /* LCD common connection. */
    HSIOM_SEL_LCD_SEG               = 13,       /* LCD segment connection. */
    HSIOM_SEL_DS_0                  = 12,       /* Chip specific DeepSleep source 0 connection. */
    HSIOM_SEL_DS_1                  = 13,       /* Chip specific DeepSleep source 1 connection. */
    HSIOM_SEL_DS_2                  = 14,       /* Chip specific DeepSleep source 2 connection. */
    HSIOM_SEL_DS_3                  = 15,       /* Chip specific DeepSleep source 3 connection. */

    /* P0.0 */
    P0_0_GPIO                       =  0,       /* SW controlled GPIO. */
    P0_0_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P0_0_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P0_0_PASS0_DSI_SAR_DATA_VALID   =  8,       /* Digital Active - pass[0].dsi_sar_data_valid:0 */
    P0_0_TCPWM_LINE_COMPL1          =  9,       /* Digital Active - tcpwm.line_compl[1]:2 */
    P0_0_SCB1_UART_RX               = 10,       /* Digital Active - scb[1].uart_rx:0 */
    P0_0_TCPWM_TR_IN0               = 11,       /* Digital Active - tcpwm.tr_in[0]:1 */
    P0_0_SCB1_I2C_SDA               = 13,       /* Digital Deep Sleep - scb[1].i2c_sda:1 */
    P0_0_SCB1_SPI_MOSI              = 14,       /* Digital Deep Sleep - scb[1].spi_mosi:0 */

    /* P0.1 */
    P0_1_GPIO                       =  0,       /* SW controlled GPIO. */
    P0_1_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P0_1_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P0_1_PASS0_DSI_SAR_DATA0        =  8,       /* Digital Active - pass[0].dsi_sar_data[0]:0 */
    P0_1_TCPWM_LINE_COMPL3          =  9,       /* Digital Active - tcpwm.line_compl[3]:0 */
    P0_1_SCB1_UART_TX               = 10,       /* Digital Active - scb[1].uart_tx:0 */
    P0_1_TCPWM_TR_IN6               = 11,       /* Digital Active - tcpwm.tr_in[6]:0 */
    P0_1_SCB1_I2C_SCL               = 13,       /* Digital Deep Sleep - scb[1].i2c_scl:1 */
    P0_1_SCB1_SPI_MISO              = 14,       /* Digital Deep Sleep - scb[1].spi_miso:0 */

    /* P0.2 */
    P0_2_GPIO                       =  0,       /* SW controlled GPIO. */
    P0_2_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P0_2_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P0_2_PASS0_DSI_SAR_DATA1        =  8,       /* Digital Active - pass[0].dsi_sar_data[1]:0 */
    P0_2_TCPWM_LINE3                =  9,       /* Digital Active - tcpwm.line[3]:0 */
    P0_2_SCB1_UART_CTS              = 10,       /* Digital Active - scb[1].uart_cts:0 */
    P0_2_TCPWM_TR_IN5               = 11,       /* Digital Active - tcpwm.tr_in[5]:0 */
    P0_2_SCB0_I2C_SDA               = 13,       /* Digital Deep Sleep - scb[0].i2c_sda:1 */
    P0_2_SCB1_SPI_CLK               = 14,       /* Digital Deep Sleep - scb[1].spi_clk:0 */
    P0_2_SCB0_SPI_SELECT3           = 15,       /* Digital Deep Sleep - scb[0].spi_select3:0 */

    /* P0.3 */
    P0_3_GPIO                       =  0,       /* SW controlled GPIO. */
    P0_3_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P0_3_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P0_3_PASS0_DSI_SAR_DATA2        =  8,       /* Digital Active - pass[0].dsi_sar_data[2]:0 */
    P0_3_TCPWM_LINE_COMPL2          =  9,       /* Digital Active - tcpwm.line_compl[2]:0 */
    P0_3_SCB1_UART_RTS              = 10,       /* Digital Active - scb[1].uart_rts:0 */
    P0_3_TCPWM_TR_IN4               = 11,       /* Digital Active - tcpwm.tr_in[4]:0 */
    P0_3_SCB0_I2C_SCL               = 13,       /* Digital Deep Sleep - scb[0].i2c_scl:1 */
    P0_3_SCB1_SPI_SELECT0           = 14,       /* Digital Deep Sleep - scb[1].spi_select0:0 */
    P0_3_SCB0_SPI_SELECT2           = 15,       /* Digital Deep Sleep - scb[0].spi_select2:0 */

    /* P0.4 */
    P0_4_GPIO                       =  0,       /* SW controlled GPIO. */
    P0_4_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P0_4_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P0_4_PASS0_TR_SAR_OUT           =  8,       /* Digital Active - pass[0].tr_sar_out */
    P0_4_TCPWM_LINE2                =  9,       /* Digital Active - tcpwm.line[2]:0 */
    P0_4_TCPWM_TR_IN3               = 11,       /* Digital Active - tcpwm.tr_in[3]:0 */
    P0_4_CPUSS_SWD_DATA             = 12,       /* Digital Deep Sleep - cpuss.swd_data */
    P0_4_SCB1_SPI_SELECT1           = 14,       /* Digital Deep Sleep - scb[1].spi_select1:0 */
    P0_4_SCB0_SPI_SELECT1           = 15,       /* Digital Deep Sleep - scb[0].spi_select1:0 */

    /* P0.5 */
    P0_5_GPIO                       =  0,       /* SW controlled GPIO. */
    P0_5_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P0_5_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P0_5_PASS0_DSI_SAR_SAMPLE_DONE  =  8,       /* Digital Active - pass[0].dsi_sar_sample_done */
    P0_5_TCPWM_LINE_COMPL1          =  9,       /* Digital Active - tcpwm.line_compl[1]:0 */
    P0_5_SCB0_UART_RTS              = 10,       /* Digital Active - scb[0].uart_rts:0 */
    P0_5_TCPWM_TR_IN2               = 11,       /* Digital Active - tcpwm.tr_in[2]:0 */
    P0_5_CPUSS_SWD_CLK              = 12,       /* Digital Deep Sleep - cpuss.swd_clk */
    P0_5_SCB1_I2C_SDA               = 13,       /* Digital Deep Sleep - scb[1].i2c_sda:0 */
    P0_5_SCB1_SPI_SELECT2           = 14,       /* Digital Deep Sleep - scb[1].spi_select2:0 */
    P0_5_SCB0_SPI_SELECT0           = 15,       /* Digital Deep Sleep - scb[0].spi_select0:0 */

    /* P1.0 */
    P1_0_GPIO                       =  0,       /* SW controlled GPIO. */
    P1_0_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P1_0_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P1_0_PASS0_DSI_SAR_DATA3        =  8,       /* Digital Active - pass[0].dsi_sar_data[3]:0 */
    P1_0_TCPWM_LINE1                =  9,       /* Digital Active - tcpwm.line[1]:0 */
    P1_0_SCB0_UART_CTS              = 10,       /* Digital Active - scb[0].uart_cts:0 */
    P1_0_TCPWM_TR_IN1               = 11,       /* Digital Active - tcpwm.tr_in[1]:0 */
    P1_0_SCB1_I2C_SCL               = 13,       /* Digital Deep Sleep - scb[1].i2c_scl:0 */
    P1_0_SCB1_SPI_SELECT3           = 14,       /* Digital Deep Sleep - scb[1].spi_select3:0 */
    P1_0_SCB0_SPI_CLK               = 15,       /* Digital Deep Sleep - scb[0].spi_clk:0 */

    /* P1.1 */
    P1_1_GPIO                       =  0,       /* SW controlled GPIO. */
    P1_1_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P1_1_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P1_1_PASS0_DSI_SAR_DATA4        =  8,       /* Digital Active - pass[0].dsi_sar_data[4]:0 */
    P1_1_TCPWM_LINE_COMPL0          =  9,       /* Digital Active - tcpwm.line_compl[0]:0 */
    P1_1_SCB0_UART_TX               = 10,       /* Digital Active - scb[0].uart_tx:0 */
    P1_1_TCPWM_TR_IN0               = 11,       /* Digital Active - tcpwm.tr_in[0]:0 */
    P1_1_SCB0_I2C_SDA               = 13,       /* Digital Deep Sleep - scb[0].i2c_sda:0 */
    P1_1_SCB0_SPI_MISO              = 15,       /* Digital Deep Sleep - scb[0].spi_miso:0 */

    /* P1.2 */
    P1_2_GPIO                       =  0,       /* SW controlled GPIO. */
    P1_2_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P1_2_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P1_2_TCPWM_LINE0                =  9,       /* Digital Active - tcpwm.line[0]:0 */
    P1_2_SCB0_UART_RX               = 10,       /* Digital Active - scb[0].uart_rx:0 */
    P1_2_SRSS_EXT_CLK               = 11,       /* Digital Active - srss.ext_clk */
    P1_2_SCB0_I2C_SCL               = 13,       /* Digital Deep Sleep - scb[0].i2c_scl:0 */
    P1_2_SCB0_SPI_MOSI              = 15,       /* Digital Deep Sleep - scb[0].spi_mosi:0 */

    /* P2.0 */
    P2_0_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_0_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_0_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_0_PASS0_DSI_SAR_DATA5        =  8,       /* Digital Active - pass[0].dsi_sar_data[5]:0 */
    P2_0_TCPWM_LINE0                =  9,       /* Digital Active - tcpwm.line[0]:1 */
    P2_0_SCB0_UART_RX               = 10,       /* Digital Active - scb[0].uart_rx:1 */
    P2_0_TCPWM_TR_IN1               = 11,       /* Digital Active - tcpwm.tr_in[1]:1 */
    P2_0_SCB1_I2C_SDA               = 13,       /* Digital Deep Sleep - scb[1].i2c_sda:2 */
    P2_0_SCB0_SPI_MOSI              = 15,       /* Digital Deep Sleep - scb[0].spi_mosi:1 */

    /* P2.1 */
    P2_1_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_1_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_1_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_1_PASS0_DSI_SAR_DATA6        =  8,       /* Digital Active - pass[0].dsi_sar_data[6]:0 */
    P2_1_TCPWM_LINE_COMPL0          =  9,       /* Digital Active - tcpwm.line_compl[0]:1 */
    P2_1_SCB0_UART_TX               = 10,       /* Digital Active - scb[0].uart_tx:1 */
    P2_1_TCPWM_TR_IN2               = 11,       /* Digital Active - tcpwm.tr_in[2]:1 */
    P2_1_SCB1_I2C_SCL               = 13,       /* Digital Deep Sleep - scb[1].i2c_scl:2 */
    P2_1_SCB0_SPI_MISO              = 15,       /* Digital Deep Sleep - scb[0].spi_miso:1 */

    /* P2.2 */
    P2_2_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_2_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_2_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_2_TCPWM_LINE1                =  9,       /* Digital Active - tcpwm.line[1]:1 */
    P2_2_TCPWM_TR_IN3               = 11,       /* Digital Active - tcpwm.tr_in[3]:1 */

    /* P2.3 */
    P2_3_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_3_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_3_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_3_PASS0_DSI_CTB_CMP0         =  8,       /* Digital Active - pass[0].dsi_ctb_cmp0 */
    P2_3_TCPWM_LINE_COMPL1          =  9,       /* Digital Active - tcpwm.line_compl[1]:1 */
    P2_3_SCB0_UART_CTS              = 10,       /* Digital Active - scb[0].uart_cts:1 */
    P2_3_TCPWM_TR_IN4               = 11,       /* Digital Active - tcpwm.tr_in[4]:1 */
    P2_3_SCB1_SPI_SELECT3           = 14,       /* Digital Deep Sleep - scb[1].spi_select3:1 */
    P2_3_SCB0_SPI_CLK               = 15,       /* Digital Deep Sleep - scb[0].spi_clk:1 */

    /* P2.4 */
    P2_4_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_4_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_4_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_4_PASS0_DSI_CTB_CMP1         =  8,       /* Digital Active - pass[0].dsi_ctb_cmp1 */
    P2_4_TCPWM_LINE2                =  9,       /* Digital Active - tcpwm.line[2]:1 */
    P2_4_SCB0_UART_RTS              = 10,       /* Digital Active - scb[0].uart_rts:1 */
    P2_4_TCPWM_TR_IN5               = 11,       /* Digital Active - tcpwm.tr_in[5]:1 */
    P2_4_SCB1_SPI_SELECT2           = 14,       /* Digital Deep Sleep - scb[1].spi_select2:1 */
    P2_4_SCB0_SPI_SELECT0           = 15,       /* Digital Deep Sleep - scb[0].spi_select0:1 */

    /* P2.5 */
    P2_5_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_5_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_5_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_5_PASS0_DSI_SAR_DATA7        =  8,       /* Digital Active - pass[0].dsi_sar_data[7]:0 */
    P2_5_TCPWM_LINE_COMPL2          =  9,       /* Digital Active - tcpwm.line_compl[2]:1 */
    P2_5_TCPWM_TR_IN6               = 11,       /* Digital Active - tcpwm.tr_in[6]:1 */
    P2_5_SCB1_SPI_SELECT1           = 14,       /* Digital Deep Sleep - scb[1].spi_select1:1 */
    P2_5_SCB0_SPI_SELECT1           = 15,       /* Digital Deep Sleep - scb[0].spi_select1:1 */

    /* P2.6 */
    P2_6_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_6_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_6_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_6_PASS0_DSI_SAR_DATA8        =  8,       /* Digital Active - pass[0].dsi_sar_data[8]:0 */
    P2_6_TCPWM_LINE3                =  9,       /* Digital Active - tcpwm.line[3]:1 */
    P2_6_SCB1_UART_RTS              = 10,       /* Digital Active - scb[1].uart_rts:1 */
    P2_6_TCPWM_TR_IN0               = 11,       /* Digital Active - tcpwm.tr_in[0]:2 */
    P2_6_SCB1_SPI_SELECT0           = 14,       /* Digital Deep Sleep - scb[1].spi_select0:1 */
    P2_6_SCB0_SPI_SELECT2           = 15,       /* Digital Deep Sleep - scb[0].spi_select2:1 */

    /* P2.7 */
    P2_7_GPIO                       =  0,       /* SW controlled GPIO. */
    P2_7_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P2_7_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P2_7_PASS0_DSI_SAR_DATA9        =  8,       /* Digital Active - pass[0].dsi_sar_data[9]:0 */
    P2_7_TCPWM_LINE_COMPL3          =  9,       /* Digital Active - tcpwm.line_compl[3]:1 */
    P2_7_SCB1_UART_CTS              = 10,       /* Digital Active - scb[1].uart_cts:1 */
    P2_7_TCPWM_TR_IN1               = 11,       /* Digital Active - tcpwm.tr_in[1]:2 */
    P2_7_SCB1_SPI_CLK               = 14,       /* Digital Deep Sleep - scb[1].spi_clk:1 */
    P2_7_SCB0_SPI_SELECT3           = 15,       /* Digital Deep Sleep - scb[0].spi_select3:1 */

    /* P3.0 */
    P3_0_GPIO                       =  0,       /* SW controlled GPIO. */
    P3_0_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P3_0_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P3_0_PASS0_DSI_SAR_DATA10       =  8,       /* Digital Active - pass[0].dsi_sar_data[10]:0 */
    P3_0_TCPWM_LINE4                =  9,       /* Digital Active - tcpwm.line[4]:0 */
    P3_0_SCB1_UART_TX               = 10,       /* Digital Active - scb[1].uart_tx:1 */
    P3_0_TCPWM_TR_IN2               = 11,       /* Digital Active - tcpwm.tr_in[2]:2 */
    P3_0_SCB0_I2C_SDA               = 13,       /* Digital Deep Sleep - scb[0].i2c_sda:2 */
    P3_0_SCB1_SPI_MISO              = 14,       /* Digital Deep Sleep - scb[1].spi_miso:1 */

    /* P3.1 */
    P3_1_GPIO                       =  0,       /* SW controlled GPIO. */
    P3_1_AMUXA                      =  6,       /* AMUXBUS A connection. */
    P3_1_AMUXB                      =  7,       /* AMUXBUS B connection. */
    P3_1_PASS0_DSI_SAR_DATA11       =  8,       /* Digital Active - pass[0].dsi_sar_data[11]:0 */
    P3_1_TCPWM_LINE_COMPL4          =  9,       /* Digital Active - tcpwm.line_compl[4]:0 */
    P3_1_SCB1_UART_RX               = 10,       /* Digital Active - scb[1].uart_rx:1 */
    P3_1_TCPWM_TR_IN3               = 11,       /* Digital Active - tcpwm.tr_in[3]:2 */
    P3_1_SCB0_I2C_SCL               = 13,       /* Digital Deep Sleep - scb[0].i2c_scl:2 */
    P3_1_SCB1_SPI_MOSI              = 14        /* Digital Deep Sleep - scb[1].spi_mosi:1 */
} en_hsiom_sel_t;

#endif /* _GPIO_PSOC4100SL_24_QFN_H_ */


/* [] END OF FILE */
