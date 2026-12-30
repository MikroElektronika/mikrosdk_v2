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
#define P62_CN
#define P63_CN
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
#ifdef P10_CN
#define ADC0_P10_AN020
#endif
#ifdef P11_CN
#define ADC0_P11_AN021
#endif
#ifdef P12_CN
#define ADC0_P12_AN022
#endif
#ifdef P13_CN
#define ADC0_P13_AN023
#endif
#ifdef P14_CN
#define ADC0_P14_AN024
#endif
#ifdef P15_CN
#define ADC0_P15_AN025
#endif
#ifdef P16_CN
#define ADC0_P16_AN026
#endif
#ifdef P17_CN
#define ADC0_P17_AN027
#endif
#ifdef P146_CN
#define ADC0_P146_AN028
#endif
#ifdef P00_CN
#define ADC0_P00_AN029
#endif
#ifdef P01_CN
#define ADC0_P01_AN030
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
#ifdef P15_CN
#define I2C0_SDA_P15_AF1
#endif

#define I2C_MODULE_0 1

#define I2C_MODULE_COUNT 1
//EOF I2C

//UART
#ifdef P51_CN
#define UART0_TX_P51_AF0
#endif
#ifdef P17_CN
#define UART0_TX_P17_AF1
#endif
#ifdef P12_CN
#define UART0_TX_P12_AF2
#endif
#ifdef P50_CN
#define UART0_RX_P50_AF0
#endif
#ifdef P16_CN
#define UART0_RX_P16_AF1
#endif
#ifdef P11_CN
#define UART0_RX_P11_AF2
#endif
#ifdef P02_CN
#define UART1_TX_P02_AF0
#endif
#ifdef P72_CN
#define UART1_TX_P72_AF1
#endif
#ifdef P03_CN
#define UART1_RX_P03_AF0
#endif
#ifdef P73_CN
#define UART1_RX_P73_AF1
#endif
#ifdef P13_CN
#define UART2_TX_P13_AF0
#endif
#ifdef P77_CN
#define UART2_TX_P77_AF1
#endif
#ifdef P14_CN
#define UART2_RX_P14_AF0
#endif
#ifdef P76_CN
#define UART2_RX_P76_AF1
#endif

#define UART_MODULE_0 1
#define UART_MODULE_1 2
#define UART_MODULE_2 3

#define UART_MODULE_COUNT 3
//EOF UART

//SPI
#ifdef P30_CN
#define SPI0_SCK_P30_AF0
#endif
#ifdef P55_CN
#define SPI0_SCK_P55_AF1
#endif
#ifdef P50_CN
#define SPI0_MISO_P50_AF0
#endif
#ifdef P16_CN
#define SPI0_MISO_P16_AF1
#endif
#ifdef P51_CN
#define SPI0_MOSI_P51_AF0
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
#ifdef P10_CN
#define SPI3_SCK_P10_AF0
#endif
#ifdef P11_CN
#define SPI3_MISO_P11_AF0
#endif
#ifdef P12_CN
#define SPI3_MOSI_P12_AF0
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
#ifdef P71_CN
#define TIM0_P71_CH1_AF1
#endif
#ifdef P31_CN
#define TIM1_P31_CH3_AF0
#endif
#ifdef P11_CN
#define TIM1_P11_CH3_AF1
#endif
#ifdef P12_CN
#define TIM2_P12_KBO00
#endif
#ifdef P13_CN
#define TIM3_P13_KBO01
#endif
#ifdef P14_CN
#define TIM4_P14_KBO10
#endif
#ifdef P15_CN
#define TIM5_P15_KBO11
#endif
#ifdef P16_CN
#define TIM6_P16_KBO20
#endif
#ifdef P17_CN
#define TIM7_P17_KBO21
#endif

#define TIM_MODULE_0 1
#define TIM_MODULE_1 2
#define TIM_MODULE_2 3
#define TIM_MODULE_3 4
#define TIM_MODULE_4 5
#define TIM_MODULE_5 6
#define TIM_MODULE_6 7
#define TIM_MODULE_7 8

#define TIM_MODULE_COUNT 8
//EOF TIM

//IVT_TABLE
#define UART2_TX_IVT    0x14 // INTST2
#define UART2_RX_IVT    0x16 // INTSR2
#define UART0_TX_IVT    0x1E // INTST0
#define UART1_TX_IVT    0x24 // INTST1
#define UART1_RX_IVT    0x26 // INTSR1
#define UART0_RX_IVT    0x2C // INTSR0
//EOF IVT_TABLE

#endif // MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END
