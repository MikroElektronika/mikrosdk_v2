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
 * @details CEC1302 pin and module definitions.
 */

#ifndef _MCU_DEFINITIONS_H_
#define _MCU_DEFINITIONS_H_

#include "mcu_reg_addresses.h"

//ADC
#define ADC0_P056_AIN0
#define ADC0_P057_AIN1
#define ADC0_P060_AIN2
#define ADC0_P061_AIN3
#define ADC0_P062_AIN4
#define ADC_MODULE_0 (1)
#define ADC_MODULE_COUNT (1)
//EOF ADC

//I2C
#define I2C0_SCL_P015_AF2
#define I2C0_SCL_P134_AF2
#define I2C1_SCL_P022_AF2
#define I2C2_SCL_P020_AF2
#define I2C3_SCL_P024_AF2
#define I2C0_SDA_P016_AF2
#define I2C0_SDA_P017_AF2
#define I2C1_SDA_P023_AF2
#define I2C2_SDA_P021_AF2
#define I2C3_SDA_P025_AF2
#define I2C_MODULE_0 (1)
#define I2C_MODULE_1 (2)
#define I2C_MODULE_2 (3)
#define I2C_MODULE_3 (4)
#define I2C_MODULE_COUNT (4)
//EOF I2C

//UART
#define UART0_TX_P165_AF1
#define UART0_RX_P162_AF1
#define UART_MODULE_0 (1)
#define UART_MODULE_COUNT (1)
#define UART0_NVIC (29)
//EOF UART

//SPI
#define SPI0_SCK_P122_AF1
#define SPI1_SCK_P153_AF1
#define SPI0_MISO_P124_AF1
#define SPI1_MISO_P164_AF1
#define SPI0_MOSI_P064_AF1
#define SPI1_MOSI_P054_AF1
#define SPI_MODULE_0 (1)
#define SPI_MODULE_1 (2)
#define SPI_MODULE_COUNT (2)
//EOF SPI

//TIM
#define TIM0_CH1_P133_AF1
#define TIM1_CH1_P136_AF1
#define TIM2_CH1_P034_AF1
#define TIM3_CH1_P141_AF1
#define TIM_MODULE_0 (1)
#define TIM_MODULE_1 (2)
#define TIM_MODULE_2 (3)
#define TIM_MODULE_3 (4)
#define TIM_MODULE_COUNT (4)
//EOF TIM

//GPIO
#define __P000_CN
#define __P001_CN
#define __P002_CN
#define __P003_CN
#define __P004_CN
#define __P005_CN
#define __P006_CN
#define __P007_CN
#define __P010_CN
#define __P011_CN
#define __P012_CN
#define __P013_CN
#define __P014_CN
#define __P015_CN
#define __P016_CN
#define __P017_CN
#define __P020_CN
#define __P021_CN
#define __P022_CN
#define __P023_CN
#define __P024_CN
#define __P025_CN
#define __P026_CN
#define __P027_CN
#define __P030_CN
#define __P031_CN
#define __P032_CN
#define __P033_CN
#define __P034_CN
#define __P035_CN
#define __P036_CN
#define __P040_CN
#define __P041_CN
#define __P042_CN
#define __P043_CN
#define __P044_CN
#define __P045_CN
#define __P046_CN
#define __P047_CN
#define __P050_CN
#define __P051_CN
#define __P052_CN
#define __P053_CN
#define __P054_CN
#define __P055_CN
#define __P056_CN
#define __P057_CN
#define __P060_CN
#define __P061_CN
#define __P062_CN
#define __P063_CN
#define __P064_CN
#define __P065_CN
#define __P066_CN
#define __P067_CN
#define __P100_CN
#define __P101_CN
#define __P102_CN
#define __P103_CN
#define __P104_CN
#define __P105_CN
#define __P106_CN
#define __P107_CN
#define __P110_CN
#define __P111_CN
#define __P112_CN
#define __P113_CN
#define __P114_CN
#define __P115_CN
#define __P116_CN
#define __P117_CN
#define __P120_CN
#define __P121_CN
#define __P122_CN
#define __P123_CN
#define __P124_CN
#define __P125_CN
#define __P126_CN
#define __P127_CN
#define __P130_CN
#define __P132_CN
#define __P133_CN
#define __P134_CN
#define __P135_CN
#define __P136_CN
#define __P140_CN
#define __P141_CN
#define __P142_CN
#define __P143_CN
#define __P144_CN
#define __P145_CN
#define __P146_CN
#define __P147_CN
#define __P150_CN
#define __P151_CN
#define __P152_CN
#define __P153_CN
#define __P154_CN
#define __P155_CN
#define __P156_CN
#define __P157_CN
#define __P160_CN
#define __P161_CN
#define __P162_CN
#define __P163_CN
#define __P164_CN
#define __P165_CN
#define __P200_CN
#define __P201_CN
#define __P202_CN
#define __P203_CN
#define __P204_CN
#define __P206_CN
#define __P210_CN
#define __P211_CN
#define __PORT_00_CN
#define __PORT_01_CN
#define __PORT_02_CN
#define __PORT_03_CN
#define __PORT_04_CN
#define __PORT_05_CN
#define __PORT_06_CN
#define __PORT_10_CN
#define __PORT_11_CN
#define __PORT_12_CN
#define __PORT_13_CN
#define __PORT_14_CN
#define __PORT_15_CN
#define __PORT_16_CN
#define __PORT_20_CN
#define __PORT_21_CN
#define PORT_SIZE (8)
#define PORT_COUNT (18)
//EOF GPIO

//IVT_TABLE
#define RESET_IRQn (1)
#define NMI_IRQn (2)
#define HardFault_IRQn (3)
#define MemManage_IRQn (4)
#define BusFault_IRQn (5)
#define UsageFault_IRQn (6)
#define SVCall_IRQn (11)
#define DebugMonitor_IRQn (12)
#define PendSV_IRQn (14)
#define SysTick_IRQn (15)
#define UART0_IRQn (29)
//EOF IVT_TABLE

#endif // _MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END
