/****************************************************************************
**
** Copyright (C) ${COPYRIGHT_YEAR} MikroElektronika d.o.o.
** Contact: https://www.mikroe.com/contact
**
** This file is part of the mikroSDK package
**
** Commercial License Usage
**
** Licensees holding valid commercial NECTO compilers AI licenses may use this
** file in accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The MikroElektronika Company.
** For licensing terms and conditions see
** https://www.mikroe.com/legal/software-license-agreement.
** For further information use the contact form at
** https://www.mikroe.com/contact.
**
**
** GNU Lesser General Public License Usage
**
** Alternatively, this file may be used for
** non-commercial projects under the terms of the GNU Lesser
** General Public License version 3 as published by the Free Software
** Foundation: https://www.gnu.org/licenses/lgpl-3.0.html.
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
** IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
** DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT
** OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
** OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
****************************************************************************/
/*!
 * @file  mcu_definitions.h
 * @brief MCU specific pin and module definitions.
 */

#ifndef MCU_DEFINITIONS_H_
#define MCU_DEFINITIONS_H_

#include "mcu_reg_addresses.h"

//GPIO
#define P00_CN
#define P01_CN
#define P02_CN
#define P03_CN
#define P04_CN
#define P05_CN
#define P06_CN
#define P07_CN
#define P10_CN
#define P11_CN
#define P12_CN
#define P13_CN
#define P14_CN
#define P15_CN
#define P16_CN
#define P17_CN
#define P20_CN
#define P21_CN
#define P22_CN
#define P23_CN
#define P24_CN
#define P25_CN
#define P26_CN
#define P27_CN
#define P30_CN
#define P31_CN
#define P32_CN
#define P33_CN
#define P34_CN
#define P35_CN
#define P40_CN
#define P41_CN
#define P42_CN
#define P43_CN
#define P44_CN
#define P45_CN
#define P46_CN
#define P47_CN
#define P50_CN
#define P51_CN
#define P52_CN
#define P53_CN
#define P54_CN
#define P55_CN
#define P56_CN
#define P57_CN
#define P60_CN
#define P61_CN
#define P62_CN
#define P63_CN
#define P64_CN
#define P65_CN
#define P66_CN
#define P67_CN
#define P70_CN
#define P71_CN
#define P72_CN
#define P73_CN
#define P74_CN
#define P75_CN
#define P76_CN
#define P77_CN
#define P80_CN
#define P81_CN
#define P82_CN
#define P83_CN
#define P84_CN
#define P85_CN
#define P86_CN
#define P87_CN
#define P90_CN
#define P91_CN
#define P92_CN
#define P93_CN
#define P94_CN
#define P95_CN
#define P96_CN
#define P97_CN
#define P121_CN
#define P122_CN
#define P123_CN
#define P124_CN
#define P125_CN
#define P126_CN
#define P127_CN
#define P130_CN
#define P137_CN
#define P140_CN
#define P141_CN
#define P142_CN
#define P143_CN
#define P144_CN
#define P145_CN
#define P146_CN
#define P147_CN

#define PORT_0_CN
#define PORT_1_CN
#define PORT_2_CN
#define PORT_3_CN
#define PORT_4_CN
#define PORT_5_CN
#define PORT_6_CN
#define PORT_7_CN
#define PORT_8_CN
#define PORT_9_CN
#define PORT_12_CN
#define PORT_13_CN
#define PORT_14_CN

#define PORT_SIZE (8)
#define PORT_COUNT (13)
//EOF GPIO

//ADC
#ifdef P21_CN
#define ADC0_P21_AN000
#endif
#ifdef P20_CN
#define ADC0_P20_AN001
#endif
#ifdef P22_CN
#define ADC0_P22_AN016
#endif
#ifdef P23_CN
#define ADC0_P23_AN017
#endif
#ifdef P24_CN
#define ADC0_P24_AN018
#endif
#ifdef P25_CN
#define ADC0_P25_AN019
#endif
#ifdef P26_CN
#define ADC0_P26_AN020
#endif
#ifdef P27_CN
#define ADC0_P27_AN021
#endif
#ifdef P10_CN
#define ADC0_P10_AN022
#endif
#ifdef P11_CN
#define ADC0_P11_AN023
#endif
#ifdef P12_CN
#define ADC0_P12_AN024
#endif
#ifdef P13_CN
#define ADC0_P13_AN025
#endif
#ifdef P14_CN
#define ADC0_P14_AN026
#endif

#define ADC_MODULE_0 1

#define ADC_MODULE_COUNT 1
//EOF ADC

//I2C
#ifdef P60_CN
#define I2C0_SCL_P60_AF0
#endif
#ifdef P42_CN
#define I2C0_SCL_P42_AF1
#endif
#ifdef P144_CN
#define I2C0_SCL_P144_AF2
#endif
#ifdef P61_CN
#define I2C0_SDA_P61_AF0
#endif
#ifdef P41_CN
#define I2C0_SDA_P41_AF1
#endif
#ifdef P145_CN
#define I2C0_SDA_P145_AF2
#endif
#ifdef P62_CN
#define I2C1_SCL_P62_AF0
#endif
#ifdef P65_CN
#define I2C1_SCL_P65_AF1
#endif
#ifdef P97_CN
#define I2C1_SCL_P97_AF2
#endif
#ifdef P84_CN
#define I2C1_SCL_P84_AF3
#endif
#ifdef P63_CN
#define I2C1_SDA_P63_AF0
#endif
#ifdef P64_CN
#define I2C1_SDA_P64_AF1
#endif
#ifdef P96_CN
#define I2C1_SDA_P96_AF2
#endif
#ifdef P83_CN
#define I2C1_SDA_P83_AF3
#endif
#ifdef P16_CN
#define I2C2_SCL_P16_AF0
#endif
#ifdef P22_CN
#define I2C2_SCL_P22_AF1
#endif
#ifdef P40_CN
#define I2C2_SCL_P40_AF2
#endif
#ifdef P17_CN
#define I2C2_SDA_P17_AF0
#endif
#ifdef P26_CN
#define I2C2_SDA_P26_AF1
#endif
#ifdef P42_CN
#define I2C2_SDA_P42_AF2
#endif
#ifdef P54_CN
#define I2C3_SCL_P54_AF0
#endif
#ifdef P46_CN
#define I2C3_SCL_P46_AF1
#endif
#ifdef P93_CN
#define I2C3_SCL_P93_AF2
#endif
#ifdef P97_CN
#define I2C3_SCL_P97_AF3
#endif
#ifdef P53_CN
#define I2C3_SDA_P53_AF0
#endif
#ifdef P47_CN
#define I2C3_SDA_P47_AF1
#endif
#ifdef P94_CN
#define I2C3_SDA_P94_AF2
#endif
#ifdef P96_CN
#define I2C3_SDA_P96_AF3
#endif
#ifdef P05_CN
#define I2C4_SCL_P05_AF0
#endif
#ifdef P66_CN
#define I2C4_SCL_P66_AF1
#endif
#ifdef P82_CN
#define I2C4_SCL_P82_AF2
#endif
#ifdef P85_CN
#define I2C4_SCL_P85_AF3
#endif
#ifdef P06_CN
#define I2C4_SDA_P06_AF0
#endif
#ifdef P41_CN
#define I2C4_SDA_P41_AF1
#endif
#ifdef P81_CN
#define I2C4_SDA_P81_AF2
#endif
#ifdef P86_CN
#define I2C4_SDA_P86_AF3
#endif
#ifdef P10_CN
#define I2C5_SCL_P10_AF0
#endif
#ifdef P44_CN
#define I2C5_SCL_P44_AF1
#endif
#ifdef P11_CN
#define I2C5_SDA_P11_AF0
#endif
#ifdef P43_CN
#define I2C5_SDA_P43_AF1
#endif
#ifdef P75_CN
#define I2C6_SCL_P75_AF0
#endif
#ifdef P80_CN
#define I2C6_SCL_P80_AF1
#endif
#ifdef P02_CN
#define I2C6_SCL_P02_AF2
#endif
#ifdef P76_CN
#define I2C6_SDA_P76_AF0
#endif
#ifdef P147_CN
#define I2C6_SDA_P147_AF1
#endif
#ifdef P03_CN
#define I2C6_SDA_P03_AF2
#endif
#ifdef P22_CN
#define I2C7_SCL_P22_AF0
#endif
#ifdef P46_CN
#define I2C7_SCL_P46_AF1
#endif
#ifdef P26_CN
#define I2C7_SDA_P26_AF0
#endif
#ifdef P47_CN
#define I2C7_SDA_P47_AF1
#endif
#ifdef P45_CN
#define I2C8_SCL_P45_AF0
#endif
#ifdef P85_CN
#define I2C8_SCL_P85_AF1
#endif
#ifdef P33_CN
#define I2C8_SCL_P33_AF2
#endif
#ifdef P44_CN
#define I2C8_SDA_P44_AF0
#endif
#ifdef P125_CN
#define I2C8_SDA_P125_AF1
#endif
#ifdef P34_CN
#define I2C8_SDA_P34_AF2
#endif
#ifdef P140_CN
#define I2C9_SCL_P140_AF0
#endif
#ifdef P02_CN
#define I2C9_SCL_P02_AF1
#endif
#ifdef P02_CN
#define I2C9_SCL_P02_AF2
#endif
#ifdef P46_CN
#define I2C9_SDA_P46_AF0
#endif
#ifdef P03_CN
#define I2C9_SDA_P03_AF1
#endif
#ifdef P03_CN
#define I2C9_SDA_P03_AF2
#endif

#define I2C_MODULE_0 1
#define I2C_MODULE_1 2
#define I2C_MODULE_2 3
#define I2C_MODULE_3 4
#define I2C_MODULE_4 5
#define I2C_MODULE_5 6
#define I2C_MODULE_6 7
#define I2C_MODULE_7 8
#define I2C_MODULE_8 9
#define I2C_MODULE_9 10

#define I2C_MODULE_COUNT 10
//EOF I2C

//UART
#ifdef P00_CN
#define UART0_TX_P00_AF0
#endif
#ifdef P27_CN
#define UART0_TX_P27_AF1
#endif
#ifdef P41_CN
#define UART0_TX_P41_AF2
#endif
#ifdef P17_CN
#define UART0_RX_P17_AF0
#endif
#ifdef P26_CN
#define UART0_RX_P26_AF1
#endif
#ifdef P42_CN
#define UART0_RX_P42_AF2
#endif
#ifdef P07_CN
#define UART1_TX_P07_AF0
#endif
#ifdef P42_CN
#define UART1_TX_P42_AF1
#endif
#ifdef P07_CN
#define UART1_TX_P07_AF2
#endif
#ifdef P87_CN
#define UART1_TX_P87_AF3
#endif
#ifdef P06_CN
#define UART1_RX_P06_AF0
#endif
#ifdef P41_CN
#define UART1_RX_P41_AF1
#endif
#ifdef P81_CN
#define UART1_RX_P81_AF2
#endif
#ifdef P86_CN
#define UART1_RX_P86_AF3
#endif
#ifdef P77_CN
#define UART2_TX_P77_AF0
#endif
#ifdef P146_CN
#define UART2_TX_P146_AF1
#endif
#ifdef P04_CN
#define UART2_TX_P04_AF2
#endif
#ifdef P76_CN
#define UART2_RX_P76_AF0
#endif
#ifdef P147_CN
#define UART2_RX_P147_AF1
#endif
#ifdef P03_CN
#define UART2_RX_P03_AF2
#endif
#ifdef P43_CN
#define UART3_TX_P43_AF0
#endif
#ifdef P35_CN
#define UART3_TX_P35_AF1
#endif
#ifdef P35_CN
#define UART3_TX_P35_AF2
#endif
#ifdef P44_CN
#define UART3_RX_P44_AF0
#endif
#ifdef P125_CN
#define UART3_RX_P125_AF1
#endif
#ifdef P34_CN
#define UART3_RX_P34_AF2
#endif
#ifdef P10_CN
#define UART4_TX_P10_AF0
#endif
#ifdef P84_CN
#define UART4_TX_P84_AF1
#endif
#ifdef P130_CN
#define UART4_TX_P130_AF2
#endif
#ifdef P11_CN
#define UART4_RX_P11_AF0
#endif
#ifdef P83_CN
#define UART4_RX_P83_AF1
#endif
#ifdef P47_CN
#define UART4_RX_P47_AF2
#endif
#ifdef P26_CN
#define UART5_TX_P26_AF0
#endif
#ifdef P42_CN
#define UART5_TX_P42_AF1
#endif
#ifdef P145_CN
#define UART5_TX_P145_AF2
#endif
#ifdef P27_CN
#define UART5_RX_P27_AF0
#endif
#ifdef P43_CN
#define UART5_RX_P43_AF1
#endif
#ifdef P144_CN
#define UART5_RX_P144_AF2
#endif
#ifdef P45_CN
#define UART6_TX_P45_AF0
#endif
#ifdef P03_CN
#define UART6_TX_P03_AF1
#endif
#ifdef P143_CN
#define UART6_TX_P143_AF2
#endif
#ifdef P44_CN
#define UART6_RX_P44_AF0
#endif
#ifdef P146_CN
#define UART6_RX_P146_AF1
#endif
#ifdef P142_CN
#define UART6_RX_P142_AF2
#endif
#ifdef P50_CN
#define UART7_TX_P50_AF0
#endif
#ifdef P66_CN
#define UART7_TX_P66_AF1
#endif
#ifdef P147_CN
#define UART7_TX_P147_AF2
#endif
#ifdef P51_CN
#define UART7_RX_P51_AF0
#endif
#ifdef P41_CN
#define UART7_RX_P41_AF1
#endif
#ifdef P141_CN
#define UART7_RX_P141_AF2
#endif

#define UART_MODULE_0 1
#define UART_MODULE_1 2
#define UART_MODULE_2 3
#define UART_MODULE_3 4
#define UART_MODULE_4 5
#define UART_MODULE_5 6
#define UART_MODULE_6 7
#define UART_MODULE_7 8

#define UART_MODULE_COUNT 8
//EOF UART

//SPI
#ifdef P16_CN
#define SPI0_SCK_P16_AF0
#endif
#ifdef P22_CN
#define SPI0_SCK_P22_AF1
#endif
#ifdef P40_CN
#define SPI0_SCK_P40_AF2
#endif
#ifdef P17_CN
#define SPI0_MISO_P17_AF0
#endif
#ifdef P26_CN
#define SPI0_MISO_P26_AF1
#endif
#ifdef P42_CN
#define SPI0_MISO_P42_AF2
#endif
#ifdef P00_CN
#define SPI0_MOSI_P00_AF0
#endif
#ifdef P27_CN
#define SPI0_MOSI_P27_AF1
#endif
#ifdef P41_CN
#define SPI0_MOSI_P41_AF2
#endif
#ifdef P54_CN
#define SPI1_SCK_P54_AF0
#endif
#ifdef P46_CN
#define SPI1_SCK_P46_AF1
#endif
#ifdef P93_CN
#define SPI1_SCK_P93_AF2
#endif
#ifdef P97_CN
#define SPI1_SCK_P97_AF3
#endif
#ifdef P53_CN
#define SPI1_MISO_P53_AF0
#endif
#ifdef P47_CN
#define SPI1_MISO_P47_AF1
#endif
#ifdef P94_CN
#define SPI1_MISO_P94_AF2
#endif
#ifdef P96_CN
#define SPI1_MISO_P96_AF3
#endif
#ifdef P52_CN
#define SPI1_MOSI_P52_AF0
#endif
#ifdef P130_CN
#define SPI1_MOSI_P130_AF1
#endif
#ifdef P95_CN
#define SPI1_MOSI_P95_AF2
#endif
#ifdef P95_CN
#define SPI1_MOSI_P95_AF3
#endif
#ifdef P05_CN
#define SPI2_SCK_P05_AF0
#endif
#ifdef P66_CN
#define SPI2_SCK_P66_AF1
#endif
#ifdef P82_CN
#define SPI2_SCK_P82_AF2
#endif
#ifdef P85_CN
#define SPI2_SCK_P85_AF3
#endif
#ifdef P06_CN
#define SPI2_MISO_P06_AF0
#endif
#ifdef P41_CN
#define SPI2_MISO_P41_AF1
#endif
#ifdef P81_CN
#define SPI2_MISO_P81_AF2
#endif
#ifdef P86_CN
#define SPI2_MISO_P86_AF3
#endif
#ifdef P07_CN
#define SPI2_MOSI_P07_AF0
#endif
#ifdef P42_CN
#define SPI2_MOSI_P42_AF1
#endif
#ifdef P07_CN
#define SPI2_MOSI_P07_AF2
#endif
#ifdef P87_CN
#define SPI2_MOSI_P87_AF3
#endif
#ifdef P10_CN
#define SPI3_SCK_P10_AF0
#endif
#ifdef P44_CN
#define SPI3_SCK_P44_AF1
#endif
#ifdef P11_CN
#define SPI3_MISO_P11_AF0
#endif
#ifdef P43_CN
#define SPI3_MISO_P43_AF1
#endif
#ifdef P12_CN
#define SPI3_MOSI_P12_AF0
#endif
#ifdef P42_CN
#define SPI3_MOSI_P42_AF1
#endif
#ifdef P75_CN
#define SPI4_SCK_P75_AF0
#endif
#ifdef P80_CN
#define SPI4_SCK_P80_AF1
#endif
#ifdef P02_CN
#define SPI4_SCK_P02_AF2
#endif
#ifdef P76_CN
#define SPI4_MISO_P76_AF0
#endif
#ifdef P147_CN
#define SPI4_MISO_P147_AF1
#endif
#ifdef P03_CN
#define SPI4_MISO_P03_AF2
#endif
#ifdef P77_CN
#define SPI4_MOSI_P77_AF0
#endif
#ifdef P146_CN
#define SPI4_MOSI_P146_AF1
#endif
#ifdef P04_CN
#define SPI4_MOSI_P04_AF2
#endif
#ifdef P22_CN
#define SPI5_SCK_P22_AF0
#endif
#ifdef P46_CN
#define SPI5_SCK_P46_AF1
#endif
#ifdef P26_CN
#define SPI5_MISO_P26_AF0
#endif
#ifdef P47_CN
#define SPI5_MISO_P47_AF1
#endif
#ifdef P27_CN
#define SPI5_MOSI_P27_AF0
#endif
#ifdef P130_CN
#define SPI5_MOSI_P130_AF1
#endif
#ifdef P45_CN
#define SPI6_SCK_P45_AF0
#endif
#ifdef P85_CN
#define SPI6_SCK_P85_AF1
#endif
#ifdef P33_CN
#define SPI6_SCK_P33_AF2
#endif
#ifdef P44_CN
#define SPI6_MISO_P44_AF0
#endif
#ifdef P125_CN
#define SPI6_MISO_P125_AF1
#endif
#ifdef P34_CN
#define SPI6_MISO_P34_AF2
#endif
#ifdef P43_CN
#define SPI6_MOSI_P43_AF0
#endif
#ifdef P35_CN
#define SPI6_MOSI_P35_AF1
#endif
#ifdef P35_CN
#define SPI6_MOSI_P35_AF2
#endif
#ifdef P140_CN
#define SPI7_SCK_P140_AF0
#endif
#ifdef P02_CN
#define SPI7_SCK_P02_AF1
#endif
#ifdef P02_CN
#define SPI7_SCK_P02_AF2
#endif
#ifdef P46_CN
#define SPI7_MISO_P46_AF0
#endif
#ifdef P03_CN
#define SPI7_MISO_P03_AF1
#endif
#ifdef P03_CN
#define SPI7_MISO_P03_AF2
#endif
#ifdef P47_CN
#define SPI7_MOSI_P47_AF0
#endif
#ifdef P146_CN
#define SPI7_MOSI_P146_AF1
#endif
#ifdef P01_CN
#define SPI7_MOSI_P01_AF2
#endif

#define SPI_MODULE_0 1
#define SPI_MODULE_1 2
#define SPI_MODULE_2 3
#define SPI_MODULE_3 4
#define SPI_MODULE_4 5
#define SPI_MODULE_5 6
#define SPI_MODULE_6 7
#define SPI_MODULE_7 8

#define SPI_MODULE_COUNT 8
//EOF SPI

//TIM
#ifdef P32_CN
#define TIM0_P32_CH1_AF0
#endif
#ifdef P31_CN
#define TIM0_P31_CH1_AF1
#endif
#ifdef P33_CN
#define TIM0_P33_CH1_AF2
#endif
#ifdef P34_CN
#define TIM0_P34_CH1_AF3
#endif
#ifdef P60_CN
#define TIM0_P60_CH1_AF4
#endif
#ifdef P92_CN
#define TIM0_P92_CH1_AF5
#endif
#ifdef P67_CN
#define TIM0_P67_CH1_AF6
#endif
#ifdef P30_CN
#define TIM1_P30_CH3_AF0
#endif
#ifdef P32_CN
#define TIM1_P32_CH3_AF1
#endif
#ifdef P57_CN
#define TIM1_P57_CH3_AF2
#endif
#ifdef P62_CN
#define TIM1_P62_CH3_AF3
#endif
#ifdef P64_CN
#define TIM1_P64_CH3_AF4
#endif
#ifdef P75_CN
#define TIM1_P75_CH3_AF5
#endif
#ifdef P127_CN
#define TIM1_P127_CH3_AF6
#endif
#ifdef P42_CN
#define TIM2_P42_CH5_AF0
#endif
#ifdef P01_CN
#define TIM2_P01_CH5_AF1
#endif
#ifdef P43_CN
#define TIM2_P43_CH5_AF2
#endif
#ifdef P66_CN
#define TIM2_P66_CH5_AF3
#endif
#ifdef P97_CN
#define TIM2_P97_CH5_AF4
#endif
#ifdef P65_CN
#define TIM2_P65_CH5_AF5
#endif
#ifdef P15_CN
#define TIM3_P15_CH7_AF0
#endif
#ifdef P41_CN
#define TIM3_P41_CH7_AF1
#endif
#ifdef P53_CN
#define TIM3_P53_CH7_AF2
#endif
#ifdef P77_CN
#define TIM3_P77_CH7_AF3
#endif
#ifdef P76_CN
#define TIM4_P76_KBO00_AF0
#endif
#ifdef P76_CN
#define TIM4_P76_KBO00_AF1
#endif
#ifdef P76_CN
#define TIM4_P76_KBO00_AF2
#endif
#ifdef P12_CN
#define TIM4_P12_KBO00_AF3
#endif
#ifdef P12_CN
#define TIM4_P12_KBO00_AF4
#endif
#ifdef P12_CN
#define TIM4_P12_KBO00_AF5
#endif
#ifdef P77_CN
#define TIM5_P77_KBO01_AF0
#endif
#ifdef P75_CN
#define TIM5_P75_KBO01_AF1
#endif
#ifdef P74_CN
#define TIM5_P74_KBO01_AF2
#endif
#ifdef P17_CN
#define TIM5_P17_KBO01_AF3
#endif
#ifdef P16_CN
#define TIM5_P16_KBO01_AF4
#endif
#ifdef P00_CN
#define TIM5_P00_KBO01_AF5
#endif
#ifdef P73_CN
#define TIM6_P73_KBO10_AF0
#endif
#ifdef P73_CN
#define TIM6_P73_KBO10_AF1
#endif
#ifdef P10_CN
#define TIM6_P10_KBO10_AF2
#endif
#ifdef P10_CN
#define TIM6_P10_KBO10_AF3
#endif
#ifdef P74_CN
#define TIM7_P74_KBO11_AF0
#endif
#ifdef P75_CN
#define TIM7_P75_KBO11_AF1
#endif
#ifdef P11_CN
#define TIM7_P11_KBO11_AF2
#endif
#ifdef P01_CN
#define TIM7_P01_KBO11_AF3
#endif
#ifdef P70_CN
#define TIM8_P70_KBO20_AF0
#endif
#ifdef P70_CN
#define TIM8_P70_KBO20_AF1
#endif
#ifdef P26_CN
#define TIM8_P26_KBO20_AF2
#endif
#ifdef P26_CN
#define TIM8_P26_KBO20_AF3
#endif
#ifdef P72_CN
#define TIM9_P72_KBO21_AF0
#endif
#ifdef P77_CN
#define TIM9_P77_KBO21_AF1
#endif
#ifdef P02_CN
#define TIM9_P02_KBO21_AF2
#endif
#ifdef P27_CN
#define TIM9_P27_KBO21_AF3
#endif

#define TIM_MODULE_0 1
#define TIM_MODULE_1 2
#define TIM_MODULE_2 3
#define TIM_MODULE_3 4
#define TIM_MODULE_4 5
#define TIM_MODULE_5 6
#define TIM_MODULE_6 7
#define TIM_MODULE_7 8
#define TIM_MODULE_8 9
#define TIM_MODULE_9 10

#define TIM_MODULE_COUNT 10
//EOF TIM

//IVT_TABLE
#define UART2_TX_IVT    0x14 // INTST2
#define UART2_RX_IVT    0x16 // INTSR2
#define UART0_TX_IVT    0x1E // INTST0
#define UART1_TX_IVT    0x24 // INTST1
#define UART1_RX_IVT    0x26 // INTSR1
#define UART0_RX_IVT    0x2C // INTSR0
#define UART3_TX_IVT    0x3C // INTST3
#define UART3_RX_IVT    0x3E // INTSR3
#define UART4_TX_IVT    0x6A // INTUT0
#define UART4_RX_IVT    0x6C // INTUR0
#define UART5_TX_IVT    0x6E // INTUT1
#define UART5_RX_IVT    0x70 // INTUR1
#define UART6_TX_IVT    0x72 // INTUT2
#define UART6_RX_IVT    0x74 // INTUR2
#define UART7_TX_IVT    0x76 // INTUT3
#define UART7_RX_IVT    0x78 // INTUR3
//EOF IVT_TABLE

#endif // MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END
