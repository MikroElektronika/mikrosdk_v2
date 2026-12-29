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

#ifndef _MCU_DEFINITIONS_H_
#define _MCU_DEFINITIONS_H_

#include "mcu_reg_addresses.h"

//ADC
#define ADC0_P55_AIN0
#define ADC0_P54_AIN1
#define ADC0_P53_AIN2
#define ADC0_P52_AIN3
#define ADC0_P51_AIN4
#define ADC0_P50_AIN5
#define ADC0_P47_AIN6
#define ADC0_P46_AIN7
#define ADC0_P45_AIN8
#define ADC0_P44_AIN9
#define ADC0_P43_AIN10
#define ADC0_P42_AIN11
#define ADC0_P41_AIN12
#define ADC0_P40_AIN13
#define ADC0_P61_AIN14
#define ADC0_P60_AIN15
#define ADC0_P91_AIN16
#define ADC0_P90_AIN17
#define ADC0_P87_AIN18
#define ADC0_P86_AIN19
#define ADC0_P85_AIN20
#define ADC0_P84_AIN21
#define ADC0_P83_AIN22
#define ADC0_P82_AIN23
#define ADC_MODULE_0 (1)
#define ADC_MODULE_COUNT (1)
//EOF ADC

//I2C
#define I2C0_SCL_P17_AF1
#define I2C0_SDA_P16_AF1
#define I2C1_SCL_P65_AF1
#define I2C1_SDA_P64_AF1
#define I2C2_SCL_P37_AF1
#define I2C2_SDA_P36_AF1
#define I2C3_SCL_P67_AF2
#define I2C3_SCL_P103_AF1
#define I2C3_SDA_P66_AF2
#define I2C3_SDA_P102_AF1
#define I2C_MODULE_0 (1)
#define I2C_MODULE_1 (2)
#define I2C_MODULE_2 (3)
#define I2C_MODULE_3 (4)
#define I2C_MODULE_COUNT (4)
//EOF I2C

//UART
#define UART0_TX_P13_AF1
#define UART0_RX_P12_AF1
#define UART1_TX_P23_AF1
#define UART1_RX_P22_AF1
#define UART2_TX_P33_AF1
#define UART2_RX_P32_AF1
#define UART3_TX_P97_AF1
#define UART3_RX_P96_AF1
#define UART_MODULE_0 (1)
#define UART_MODULE_1 (2)
#define UART_MODULE_2 (3)
#define UART_MODULE_3 (4)
#define UART_MODULE_COUNT (4)
//EOF UART

//SPI (modules 0-3 are eUSCI_A0-A3, modules 4-7 are eUSCI_B0-B3)
#define SPI0_SCK_P11_AF1
#define SPI0_MISO_P12_AF1
#define SPI0_MOSI_P13_AF1
#define SPI1_SCK_P21_AF1
#define SPI1_MISO_P22_AF1
#define SPI1_MOSI_P23_AF1
#define SPI2_SCK_P31_AF1
#define SPI2_MISO_P32_AF1
#define SPI2_MOSI_P33_AF1
#define SPI3_SCK_P95_AF1
#define SPI3_MISO_P96_AF1
#define SPI3_MOSI_P97_AF1
#define SPI4_SCK_P15_AF1
#define SPI4_MISO_P17_AF1
#define SPI4_MOSI_P16_AF1
#define SPI5_SCK_P63_AF1
#define SPI5_MISO_P65_AF1
#define SPI5_MOSI_P64_AF1
#define SPI6_SCK_P35_AF1
#define SPI6_MISO_P37_AF1
#define SPI6_MOSI_P36_AF1
#define SPI7_SCK_P81_AF1
#define SPI7_SCK_P101_AF1
#define SPI7_MISO_P67_AF2
#define SPI7_MISO_P103_AF1
#define SPI7_MOSI_P66_AF2
#define SPI7_MOSI_P102_AF1
#define SPI_MODULE_0 (1)
#define SPI_MODULE_1 (2)
#define SPI_MODULE_2 (3)
#define SPI_MODULE_3 (4)
#define SPI_MODULE_4 (5)
#define SPI_MODULE_5 (6)
#define SPI_MODULE_6 (7)
#define SPI_MODULE_7 (8)
#define SPI_MODULE_COUNT (8)
//EOF SPI

//TIM (every capture/compare channel is a separate module)
#define TIM0_CCR1_P24_AF1
#define TIM0_CCR2_P25_AF1
#define TIM0_CCR3_P26_AF1
#define TIM0_CCR4_P27_AF1
#define TIM1_CCR4_P74_AF1
#define TIM1_CCR3_P75_AF1
#define TIM1_CCR2_P76_AF1
#define TIM1_CCR1_P77_AF1
#define TIM2_CCR1_P56_AF1
#define TIM2_CCR2_P57_AF1
#define TIM2_CCR3_P66_AF1
#define TIM2_CCR4_P67_AF1
#define TIM3_CCR0_P104_AF1
#define TIM3_CCR1_P105_AF1
#define TIM3_CCR2_P82_AF1
#define TIM3_CCR3_P92_AF1
#define TIM3_CCR4_P93_AF1
#define TIM_MODULE_COUNT (16)
//EOF TIM

//GPIO
#define __P10_CN
#define __P11_CN
#define __P12_CN
#define __P13_CN
#define __P14_CN
#define __P15_CN
#define __P16_CN
#define __P17_CN
#define __P20_CN
#define __P21_CN
#define __P22_CN
#define __P23_CN
#define __P24_CN
#define __P25_CN
#define __P26_CN
#define __P27_CN
#define __P30_CN
#define __P31_CN
#define __P32_CN
#define __P33_CN
#define __P34_CN
#define __P35_CN
#define __P36_CN
#define __P37_CN
#define __P40_CN
#define __P41_CN
#define __P42_CN
#define __P43_CN
#define __P44_CN
#define __P45_CN
#define __P46_CN
#define __P47_CN
#define __P50_CN
#define __P51_CN
#define __P52_CN
#define __P53_CN
#define __P54_CN
#define __P55_CN
#define __P56_CN
#define __P57_CN
#define __P60_CN
#define __P61_CN
#define __P62_CN
#define __P63_CN
#define __P64_CN
#define __P65_CN
#define __P66_CN
#define __P67_CN
#define __P70_CN
#define __P71_CN
#define __P72_CN
#define __P73_CN
#define __P74_CN
#define __P75_CN
#define __P76_CN
#define __P77_CN
#define __P80_CN
#define __P81_CN
#define __P82_CN
#define __P83_CN
#define __P84_CN
#define __P85_CN
#define __P86_CN
#define __P87_CN
#define __P90_CN
#define __P91_CN
#define __P92_CN
#define __P93_CN
#define __P94_CN
#define __P95_CN
#define __P96_CN
#define __P97_CN
#define __P100_CN
#define __P101_CN
#define __P102_CN
#define __P103_CN
#define __P104_CN
#define __P105_CN
#define __PJ0_CN
#define __PJ1_CN
#define __PJ2_CN
#define __PJ3_CN
#define __PJ4_CN
#define __PJ5_CN
#define __PORT_1_CN
#define __PORT_2_CN
#define __PORT_3_CN
#define __PORT_4_CN
#define __PORT_5_CN
#define __PORT_6_CN
#define __PORT_7_CN
#define __PORT_8_CN
#define __PORT_9_CN
#define __PORT_10_CN
#define __PORT_J_CN
#define PORT_SIZE (8)
#define PORT_COUNT (11)
//EOF GPIO

//IVT_TABLE
#define TIM3_CCR0_NVIC (30)
#define TIM3_CCRN_NVIC (31)
#define UART0_NVIC (32)
#define UART1_NVIC (33)
#define UART2_NVIC (34)
#define UART3_NVIC (35)
//EOF IVT_TABLE

#endif // _MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END
