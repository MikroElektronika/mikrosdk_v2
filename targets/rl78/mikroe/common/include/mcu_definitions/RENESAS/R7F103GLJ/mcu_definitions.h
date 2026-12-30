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
#define P33_CN
#define P34_CN
#define P40_CN
#define P41_CN
#define P42_CN
#define P43_CN
#define P50_CN
#define P51_CN
#define P52_CN
#define P53_CN
#define P54_CN
#define P55_CN
#define P60_CN
#define P61_CN
#define P70_CN
#define P71_CN
#define P72_CN
#define P73_CN
#define P74_CN
#define P75_CN
#define P76_CN
#define P77_CN
#define P120_CN
#define P121_CN
#define P122_CN
#define P123_CN
#define P124_CN
#define P125_CN
#define P130_CN
#define P137_CN
#define P140_CN
#define P141_CN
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
#define PORT_12_CN
#define PORT_13_CN
#define PORT_14_CN

#define PORT_SIZE (8)
#define PORT_COUNT (11)
//EOF GPIO

//ADC
#ifdef P20_CN
#define ADC0_P20_AN000
#endif
#ifdef P21_CN
#define ADC0_P21_AN001
#endif
#ifdef P22_CN
#define ADC0_P22_AN002
#endif
#ifdef P23_CN
#define ADC0_P23_AN003
#endif
#ifdef P24_CN
#define ADC0_P24_AN004
#endif
#ifdef P25_CN
#define ADC0_P25_AN005
#endif
#ifdef P26_CN
#define ADC0_P26_AN006
#endif
#ifdef P27_CN
#define ADC0_P27_AN007
#endif
#ifdef P03_CN
#define ADC0_P03_AN016
#endif
#ifdef P02_CN
#define ADC0_P02_AN017
#endif
#ifdef P147_CN
#define ADC0_P147_AN018
#endif
#ifdef P120_CN
#define ADC0_P120_AN019
#endif

#define ADC_MODULE_0 1

#define ADC_MODULE_COUNT 1
//EOF ADC

//I2C
#ifdef P60_CN
#define I2C0_SCL_P60_AF0
#endif
#ifdef P14_CN
#define I2C0_SCL_P14_AF1
#endif
#ifdef P61_CN
#define I2C0_SDA_P61_AF0
#endif
#ifdef P13_CN
#define I2C0_SDA_P13_AF1
#endif
#ifdef P10_CN
#define I2C1_SCL_P10_AF0
#endif
#ifdef P11_CN
#define I2C1_SDA_P11_AF0
#endif
#ifdef P75_CN
#define I2C2_SCL_P75_AF0
#endif
#ifdef P74_CN
#define I2C2_SDA_P74_AF0
#endif
#ifdef P04_CN
#define I2C3_SCL_P04_AF0
#endif
#ifdef P03_CN
#define I2C3_SDA_P03_AF0
#endif
#ifdef P30_CN
#define I2C4_SCL_P30_AF0
#endif
#ifdef P50_CN
#define I2C4_SDA_P50_AF0
#endif
#ifdef P15_CN
#define I2C5_SCL_P15_AF0
#endif
#ifdef P14_CN
#define I2C5_SDA_P14_AF0
#endif
#ifdef P70_CN
#define I2C6_SCL_P70_AF0
#endif
#ifdef P71_CN
#define I2C6_SDA_P71_AF0
#endif

#define I2C_MODULE_0 1
#define I2C_MODULE_1 2
#define I2C_MODULE_2 3
#define I2C_MODULE_3 4
#define I2C_MODULE_4 5
#define I2C_MODULE_5 6
#define I2C_MODULE_6 7

#define I2C_MODULE_COUNT 7
//EOF I2C

//UART
#ifdef P12_CN
#define UART0_TX_P12_AF0
#endif
#ifdef P17_CN
#define UART0_TX_P17_AF1
#endif
#ifdef P11_CN
#define UART0_RX_P11_AF0
#endif
#ifdef P16_CN
#define UART0_RX_P16_AF1
#endif
#ifdef P02_CN
#define UART1_TX_P02_AF0
#endif
#ifdef P00_CN
#define UART1_TX_P00_AF1
#endif
#ifdef P03_CN
#define UART1_RX_P03_AF0
#endif
#ifdef P01_CN
#define UART1_RX_P01_AF1
#endif
#ifdef P13_CN
#define UART2_TX_P13_AF0
#endif
#ifdef P121_CN
#define UART2_TX_P121_AF1
#endif
#ifdef P51_CN
#define UART2_TX_P51_AF2
#endif
#ifdef P77_CN
#define UART2_TX_P77_AF3
#endif
#ifdef P14_CN
#define UART2_RX_P14_AF0
#endif
#ifdef P122_CN
#define UART2_RX_P122_AF1
#endif
#ifdef P50_CN
#define UART2_RX_P50_AF2
#endif
#ifdef P76_CN
#define UART2_RX_P76_AF3
#endif
#ifdef P72_CN
#define UART3_TX_P72_AF0
#endif
#ifdef P123_CN
#define UART3_TX_P123_AF1
#endif
#ifdef P00_CN
#define UART3_TX_P00_AF2
#endif
#ifdef P33_CN
#define UART3_TX_P33_AF3
#endif
#ifdef P71_CN
#define UART3_RX_P71_AF0
#endif
#ifdef P124_CN
#define UART3_RX_P124_AF1
#endif
#ifdef P01_CN
#define UART3_RX_P01_AF2
#endif
#ifdef P34_CN
#define UART3_RX_P34_AF3
#endif

#define UART_MODULE_0 1
#define UART_MODULE_1 2
#define UART_MODULE_2 3
#define UART_MODULE_3 4

#define UART_MODULE_COUNT 4
//EOF UART

//SPI
#ifdef P10_CN
#define SPI0_SCK_P10_AF0
#endif
#ifdef P55_CN
#define SPI0_SCK_P55_AF1
#endif
#ifdef P11_CN
#define SPI0_MISO_P11_AF0
#endif
#ifdef P16_CN
#define SPI0_MISO_P16_AF1
#endif
#ifdef P12_CN
#define SPI0_MOSI_P12_AF0
#endif
#ifdef P17_CN
#define SPI0_MOSI_P17_AF1
#endif
#ifdef P75_CN
#define SPI1_SCK_P75_AF0
#endif
#ifdef P74_CN
#define SPI1_MISO_P74_AF0
#endif
#ifdef P73_CN
#define SPI1_MOSI_P73_AF0
#endif
#ifdef P04_CN
#define SPI2_SCK_P04_AF0
#endif
#ifdef P03_CN
#define SPI2_MISO_P03_AF0
#endif
#ifdef P02_CN
#define SPI2_MOSI_P02_AF0
#endif
#ifdef P30_CN
#define SPI3_SCK_P30_AF0
#endif
#ifdef P50_CN
#define SPI3_MISO_P50_AF0
#endif
#ifdef P51_CN
#define SPI3_MOSI_P51_AF0
#endif
#ifdef P15_CN
#define SPI4_SCK_P15_AF0
#endif
#ifdef P14_CN
#define SPI4_MISO_P14_AF0
#endif
#ifdef P13_CN
#define SPI4_MOSI_P13_AF0
#endif
#ifdef P70_CN
#define SPI5_SCK_P70_AF0
#endif
#ifdef P71_CN
#define SPI5_MISO_P71_AF0
#endif
#ifdef P72_CN
#define SPI5_MOSI_P72_AF0
#endif

#define SPI_MODULE_0 1
#define SPI_MODULE_1 2
#define SPI_MODULE_2 3
#define SPI_MODULE_3 4
#define SPI_MODULE_4 5
#define SPI_MODULE_5 6

#define SPI_MODULE_COUNT 6
//EOF SPI

//TIM
#ifdef P16_CN
#define TIM0_P16_CH1_AF0
#endif
#ifdef P31_CN
#define TIM1_P31_CH3_AF0
#endif
#ifdef P14_CN
#define TIM1_P14_CH3_AF1
#endif
#ifdef P05_CN
#define TIM2_P05_CH5_AF0
#endif
#ifdef P12_CN
#define TIM2_P12_CH5_AF1
#endif
#ifdef P41_CN
#define TIM3_P41_CH7_AF0
#endif
#ifdef P10_CN
#define TIM3_P10_CH7_AF1
#endif
#ifdef P17_CN
#define TIM4_P17_CH2_AF0
#endif
#ifdef P15_CN
#define TIM4_P15_CH2_AF1
#endif
#ifdef P42_CN
#define TIM5_P42_CH4_AF0
#endif
#ifdef P13_CN
#define TIM5_P13_CH4_AF1
#endif
#ifdef P06_CN
#define TIM6_P06_CH6_AF0
#endif
#ifdef P11_CN
#define TIM6_P11_CH6_AF1
#endif

#define TIM_MODULE_0 1
#define TIM_MODULE_1 2
#define TIM_MODULE_2 3
#define TIM_MODULE_3 4
#define TIM_MODULE_4 5
#define TIM_MODULE_5 6
#define TIM_MODULE_6 7

#define TIM_MODULE_COUNT 7
//EOF TIM

//IVT_TABLE
#define UART2_TX_IVT    0x14 // INTST2
#define UART2_RX_IVT    0x16 // INTSR2
#define UART0_TX_IVT    0x1E // INTST0
#define UART1_TX_IVT    0x24 // INTST1
#define UART1_RX_IVT    0x26 // INTSR1
#define UART0_RX_IVT    0x2C // INTSR0
#define UART3_TX_IVT    0x6A // INTUT0
#define UART3_RX_IVT    0x6C // INTUR0
//EOF IVT_TABLE

#endif // MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END
