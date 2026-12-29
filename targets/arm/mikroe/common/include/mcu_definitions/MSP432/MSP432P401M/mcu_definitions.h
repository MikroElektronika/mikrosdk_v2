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
#define ADC0_P5_5_AIN0
#define ADC0_P5_4_AIN1
#define ADC0_P5_3_AIN2
#define ADC0_P5_2_AIN3
#define ADC0_P5_1_AIN4
#define ADC0_P5_0_AIN5
#define ADC0_P4_7_AIN6
#define ADC0_P4_6_AIN7
#define ADC0_P4_5_AIN8
#define ADC0_P4_4_AIN9
#define ADC0_P4_3_AIN10
#define ADC0_P4_2_AIN11
#define ADC0_P4_1_AIN12
#define ADC0_P4_0_AIN13
#define ADC0_P6_1_AIN14
#define ADC0_P6_0_AIN15
#define ADC0_P9_1_AIN16
#define ADC0_P9_0_AIN17
#define ADC0_P8_7_AIN18
#define ADC0_P8_6_AIN19
#define ADC0_P8_5_AIN20
#define ADC0_P8_4_AIN21
#define ADC0_P8_3_AIN22
#define ADC0_P8_2_AIN23
#define ADC_MODULE_0 (1)
#define ADC_MODULE_COUNT (1)
//EOF ADC

//I2C
#define I2C0_SCL_P1_7_AF1
#define I2C0_SDA_P1_6_AF1
#define I2C1_SCL_P6_5_AF1
#define I2C1_SDA_P6_4_AF1
#define I2C2_SCL_P3_7_AF1
#define I2C2_SDA_P3_6_AF1
#define I2C3_SCL_P6_7_AF2
#define I2C3_SCL_P10_3_AF1
#define I2C3_SDA_P6_6_AF2
#define I2C3_SDA_P10_2_AF1
#define I2C_MODULE_0 (1)
#define I2C_MODULE_1 (2)
#define I2C_MODULE_2 (3)
#define I2C_MODULE_3 (4)
#define I2C_MODULE_COUNT (4)
//EOF I2C

//UART
#define UART0_TX_P1_3_AF1
#define UART0_RX_P1_2_AF1
#define UART1_TX_P2_3_AF1
#define UART1_RX_P2_2_AF1
#define UART2_TX_P3_3_AF1
#define UART2_RX_P3_2_AF1
#define UART3_TX_P9_7_AF1
#define UART3_RX_P9_6_AF1
#define UART_MODULE_0 (1)
#define UART_MODULE_1 (2)
#define UART_MODULE_2 (3)
#define UART_MODULE_3 (4)
#define UART_MODULE_COUNT (4)
//EOF UART

//SPI (modules 0-3 are eUSCI_A0-A3, modules 4-7 are eUSCI_B0-B3)
#define SPI0_SCK_P1_1_AF1
#define SPI0_MISO_P1_2_AF1
#define SPI0_MOSI_P1_3_AF1
#define SPI1_SCK_P2_1_AF1
#define SPI1_MISO_P2_2_AF1
#define SPI1_MOSI_P2_3_AF1
#define SPI2_SCK_P3_1_AF1
#define SPI2_MISO_P3_2_AF1
#define SPI2_MOSI_P3_3_AF1
#define SPI3_SCK_P9_5_AF1
#define SPI3_MISO_P9_6_AF1
#define SPI3_MOSI_P9_7_AF1
#define SPI4_SCK_P1_5_AF1
#define SPI4_MISO_P1_7_AF1
#define SPI4_MOSI_P1_6_AF1
#define SPI5_SCK_P6_3_AF1
#define SPI5_MISO_P6_5_AF1
#define SPI5_MOSI_P6_4_AF1
#define SPI6_SCK_P3_5_AF1
#define SPI6_MISO_P3_7_AF1
#define SPI6_MOSI_P3_6_AF1
#define SPI7_SCK_P8_1_AF1
#define SPI7_SCK_P10_1_AF1
#define SPI7_MISO_P6_7_AF2
#define SPI7_MISO_P10_3_AF1
#define SPI7_MOSI_P6_6_AF2
#define SPI7_MOSI_P10_2_AF1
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
#define TIM0_CCR1_P2_4_AF1
#define TIM0_CCR2_P2_5_AF1
#define TIM0_CCR3_P2_6_AF1
#define TIM0_CCR4_P2_7_AF1
#define TIM1_CCR4_P7_4_AF1
#define TIM1_CCR3_P7_5_AF1
#define TIM1_CCR2_P7_6_AF1
#define TIM1_CCR1_P7_7_AF1
#define TIM2_CCR1_P5_6_AF1
#define TIM2_CCR2_P5_7_AF1
#define TIM2_CCR3_P6_6_AF1
#define TIM2_CCR4_P6_7_AF1
#define TIM3_CCR0_P10_4_AF1
#define TIM3_CCR1_P10_5_AF1
#define TIM3_CCR2_P8_2_AF1
#define TIM3_CCR3_P9_2_AF1
#define TIM3_CCR4_P9_3_AF1
#define TIM_MODULE_COUNT (16)
//EOF TIM

//GPIO
#define __P1_0_CN
#define __P1_1_CN
#define __P1_2_CN
#define __P1_3_CN
#define __P1_4_CN
#define __P1_5_CN
#define __P1_6_CN
#define __P1_7_CN
#define __P2_0_CN
#define __P2_1_CN
#define __P2_2_CN
#define __P2_3_CN
#define __P2_4_CN
#define __P2_5_CN
#define __P2_6_CN
#define __P2_7_CN
#define __P3_0_CN
#define __P3_1_CN
#define __P3_2_CN
#define __P3_3_CN
#define __P3_4_CN
#define __P3_5_CN
#define __P3_6_CN
#define __P3_7_CN
#define __P4_0_CN
#define __P4_1_CN
#define __P4_2_CN
#define __P4_3_CN
#define __P4_4_CN
#define __P4_5_CN
#define __P4_6_CN
#define __P4_7_CN
#define __P5_0_CN
#define __P5_1_CN
#define __P5_2_CN
#define __P5_3_CN
#define __P5_4_CN
#define __P5_5_CN
#define __P5_6_CN
#define __P5_7_CN
#define __P6_0_CN
#define __P6_1_CN
#define __P6_2_CN
#define __P6_3_CN
#define __P6_4_CN
#define __P6_5_CN
#define __P6_6_CN
#define __P6_7_CN
#define __P7_0_CN
#define __P7_1_CN
#define __P7_2_CN
#define __P7_3_CN
#define __P7_4_CN
#define __P7_5_CN
#define __P7_6_CN
#define __P7_7_CN
#define __P8_0_CN
#define __P8_1_CN
#define __P8_2_CN
#define __P8_3_CN
#define __P8_4_CN
#define __P8_5_CN
#define __P8_6_CN
#define __P8_7_CN
#define __P9_0_CN
#define __P9_1_CN
#define __P9_2_CN
#define __P9_3_CN
#define __P9_4_CN
#define __P9_5_CN
#define __P9_6_CN
#define __P9_7_CN
#define __P10_0_CN
#define __P10_1_CN
#define __P10_2_CN
#define __P10_3_CN
#define __P10_4_CN
#define __P10_5_CN
#define __PJ_0_CN
#define __PJ_1_CN
#define __PJ_2_CN
#define __PJ_3_CN
#define __PJ_4_CN
#define __PJ_5_CN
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
