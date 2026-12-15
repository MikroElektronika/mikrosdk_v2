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

//GPIO
#define __P000_CN
#define __P001_CN
#define __P100_CN
#define __P101_CN
#define __P102_CN
#define __P103_CN
#define __P104_CN
#define __P105_CN
#define __P106_CN
#define __P107_CN
#define __P200_CN
#define __P201_CN
#define __P202_CN
#define __P203_CN
#define __P204_CN
#define __P205_CN
#define __P206_CN
#define __P207_CN
#define __P300_CN
#define __P301_CN
#define __P302_CN
#define __P303_CN
#define __P304_CN
#define __P305_CN
#define __P306_CN
#define __P307_CN
#define __P400_CN
#define __P401_CN
#define __P402_CN
#define __P403_CN
#define __P404_CN
#define __P405_CN
#define __P406_CN
#define __P407_CN
#define __P500_CN
#define __P501_CN
#define __P502_CN
#define __P503_CN
#define __P504_CN
#define __P505_CN
#define __P600_CN
#define __P601_CN
#define __P602_CN
#define __P603_CN
#define __P604_CN
#define __P605_CN
#define __P700_CN
#define __P701_CN
#define __P702_CN
#define __P703_CN
#define __P704_CN
#define __P705_CN
#define __P706_CN
#define __P800_CN
#define __P801_CN
#define __P802_CN
#define __P900_CN
#define __P901_CN
#define __P902_CN
#define __P903_CN
#define __P904_CN
#define __P905_CN
#define __P906_CN
#define __PA00_CN
#define __PA01_CN
#define __PA02_CN
#define __PA03_CN
#define __PA04_CN
#define __PA05_CN
#define __PA06_CN
#define __PA07_CN
#define __PB00_CN
#define __PB01_CN
#define __PB02_CN
#define __PB03_CN
#define __PB04_CN
#define __PB05_CN
#define __PB06_CN
#define __PB07_CN
#define __PC00_CN
#define __PC01_CN
#define __PC02_CN
#define __PC03_CN
#define __PC04_CN
#define __PC05_CN
#define __PC06_CN
#define __PD00_CN
#define __PD01_CN
#define __PD02_CN
#define __PD03_CN
#define __PD04_CN
#define __PD05_CN
#define __PD06_CN
#define __PD07_CN
#define __PE00_CN
#define __PE01_CN
#define __PE02_CN
#define __PE03_CN
#define __PE04_CN
#define __PE05_CN
#define __PE06_CN
#define __PF00_CN
#define __PF01_CN
#define __PF02_CN
#define __PF03_CN
#define __PG00_CN
#define __PG01_CN
#define __PG02_CN
#define __PH00_CN
#define __PH01_CN
#define __PH02_CN
#define __PH03_CN
#define __PH04_CN
#define __PH05_CN
#define __PH06_CN
#define __PH07_CN
#define __PK00_CN
#define __PK01_CN
#define __PK02_CN

#define __PORT_0_CN
#define __PORT_1_CN
#define __PORT_2_CN
#define __PORT_3_CN
#define __PORT_4_CN
#define __PORT_5_CN
#define __PORT_6_CN
#define __PORT_7_CN
#define __PORT_8_CN
#define __PORT_9_CN
#define __PORT_A_CN
#define __PORT_B_CN
#define __PORT_C_CN
#define __PORT_D_CN
#define __PORT_E_CN
#define __PORT_F_CN
#define __PORT_G_CN
#define __PORT_H_CN
#define __PORT_K_CN

#define PORT_SIZE (8)
#define PORT_COUNT (19)
//EOF GPIO

//ADC
#ifdef __P200_CN
#define ADC2_P200_AN216
#endif
#ifdef __P201_CN
#define ADC2_P201_AN217
#endif
#ifdef __P400_CN
#define ADC0_P400_AN000
#endif
#ifdef __P401_CN
#define ADC0_P401_AN001
#endif
#ifdef __P402_CN
#define ADC0_P402_AN002
#endif
#ifdef __P403_CN
#define ADC0_P403_AN003
#endif
#ifdef __P404_CN
#define ADC1_P404_AN100
#endif
#ifdef __P405_CN
#define ADC1_P405_AN101
#endif
#ifdef __P406_CN
#define ADC1_P406_AN102
#endif
#ifdef __P407_CN
#define ADC1_P407_AN103
#endif
#ifdef __P500_CN
#define ADC2_P500_AN204
#endif
#ifdef __P501_CN
#define ADC2_P501_AN205
#endif
#ifdef __P502_CN
#define ADC2_P502_AN200
#endif
#ifdef __P503_CN
#define ADC2_P503_AN201
#endif
#ifdef __P504_CN
#define ADC2_P504_AN202
#endif
#ifdef __P505_CN
#define ADC2_P505_AN203
#endif
#ifdef __P600_CN
#define ADC2_P600_AN206
#endif
#ifdef __P601_CN
#define ADC2_P601_AN207
#endif
#ifdef __P602_CN
#define ADC2_P602_AN208
#endif
#ifdef __P603_CN
#define ADC2_P603_AN209
#endif
#ifdef __P604_CN
#define ADC2_P604_AN210
#endif
#ifdef __P605_CN
#define ADC2_P605_AN211
#endif
#ifdef __PH00_CN
#define ADC0_PH00_AN007
#endif
#ifdef __PH01_CN
#define ADC0_PH01_AN004
#endif
#ifdef __PH02_CN
#define ADC0_PH02_AN005
#endif
#ifdef __PH03_CN
#define ADC0_PH03_AN006
#endif
#ifdef __PH04_CN
#define ADC1_PH04_AN107
#endif
#ifdef __PH05_CN
#define ADC1_PH05_AN104
#endif
#ifdef __PH06_CN
#define ADC1_PH06_AN105
#endif
#ifdef __PH07_CN
#define ADC1_PH07_AN106
#endif

#define ADC_MODULE_0 1
#define ADC_MODULE_1 2
#define ADC_MODULE_2 3

#define ADC_MODULE_COUNT 3
//EOF ADC

//SCI
#ifdef __P000_CN
#define SCI12_MISO_P000_AF12
#define SCI12_RX_P000_AF12
#define SCI12_SCL_P000_AF12
#define SCI9_MISO_P000_AF10
#define SCI9_RX_P000_AF10
#define SCI9_SCL_P000_AF10
#endif
#ifdef __P001_CN
#define SCI12_MOSI_P001_AF12
#define SCI12_SDA_P001_AF12
#define SCI12_TX_P001_AF12
#define SCI9_MOSI_P001_AF10
#define SCI9_SDA_P001_AF10
#define SCI9_TX_P001_AF10
#endif
#ifdef __P200_CN
#define SCI8_SCK_P200_AF11
#endif
#ifdef __P201_CN
#define SCI12_MOSI_P201_AF12
#define SCI12_SDA_P201_AF12
#define SCI12_TX_P201_AF12
#define SCI8_MOSI_P201_AF10
#define SCI8_SDA_P201_AF10
#define SCI8_TX_P201_AF10
#endif
#ifdef __P202_CN
#define SCI12_MISO_P202_AF12
#define SCI12_RX_P202_AF12
#define SCI12_SCL_P202_AF12
#define SCI8_MISO_P202_AF10
#define SCI8_RX_P202_AF10
#define SCI8_SCL_P202_AF10
#endif
#ifdef __P203_CN
#define SCI12_MOSI_P203_AF12
#define SCI12_SDA_P203_AF12
#define SCI12_TX_P203_AF12
#define SCI8_MOSI_P203_AF10
#define SCI8_SDA_P203_AF10
#define SCI8_TX_P203_AF10
#endif
#ifdef __P204_CN
#define SCI8_SCK_P204_AF11
#endif
#ifdef __P205_CN
#define SCI1_SCK_P205_AF10
#endif
#ifdef __P300_CN
#define SCI8_SCK_P300_AF10
#endif
#ifdef __P304_CN
#define SCI1_MISO_P304_AF11
#define SCI1_RX_P304_AF11
#define SCI1_SCL_P304_AF11
#endif
#ifdef __P305_CN
#define SCI1_MOSI_P305_AF11
#define SCI1_SDA_P305_AF11
#define SCI1_TX_P305_AF11
#endif
#ifdef __P800_CN
#define SCI12_MISO_P800_AF12
#define SCI12_RX_P800_AF12
#define SCI12_SCL_P800_AF12
#define SCI6_MISO_P800_AF10
#define SCI6_RX_P800_AF10
#define SCI6_SCL_P800_AF10
#endif
#ifdef __P801_CN
#define SCI12_MOSI_P801_AF12
#define SCI12_SDA_P801_AF12
#define SCI12_TX_P801_AF12
#define SCI6_MOSI_P801_AF10
#define SCI6_SDA_P801_AF10
#define SCI6_TX_P801_AF10
#endif
#ifdef __P802_CN
#define SCI12_SCK_P802_AF12
#define SCI6_SCK_P802_AF10
#endif
#ifdef __PA00_CN
#define SCI11_MOSI_PA00_AF11
#define SCI11_SDA_PA00_AF11
#define SCI11_TX_PA00_AF11
#define SCI9_SCK_PA00_AF10
#endif
#ifdef __PA01_CN
#define SCI11_MISO_PA01_AF11
#define SCI11_RX_PA01_AF11
#define SCI11_SCL_PA01_AF11
#define SCI9_MOSI_PA01_AF10
#define SCI9_SDA_PA01_AF10
#define SCI9_TX_PA01_AF10
#endif
#ifdef __PA02_CN
#define SCI11_SCK_PA02_AF12
#define SCI9_MISO_PA02_AF11
#define SCI9_RX_PA02_AF11
#define SCI9_SCL_PA02_AF11
#endif
#ifdef __PA03_CN
#define SCI8_SCK_PA03_AF11
#define SCI9_MOSI_PA03_AF10
#define SCI9_SDA_PA03_AF10
#define SCI9_TX_PA03_AF10
#endif
#ifdef __PA04_CN
#define SCI6_SCK_PA04_AF10
#define SCI8_MOSI_PA04_AF11
#define SCI8_SDA_PA04_AF11
#define SCI8_TX_PA04_AF11
#endif
#ifdef __PA05_CN
#define SCI6_MISO_PA05_AF10
#define SCI6_RX_PA05_AF10
#define SCI6_SCL_PA05_AF10
#define SCI8_MISO_PA05_AF11
#define SCI8_RX_PA05_AF11
#define SCI8_SCL_PA05_AF11
#endif
#ifdef __PA06_CN
#define SCI11_MOSI_PA06_AF11
#define SCI11_SDA_PA06_AF11
#define SCI11_TX_PA06_AF11
#define SCI12_MOSI_PA06_AF12
#define SCI12_SDA_PA06_AF12
#define SCI12_TX_PA06_AF12
#endif
#ifdef __PA07_CN
#define SCI11_MISO_PA07_AF11
#define SCI11_RX_PA07_AF11
#define SCI11_SCL_PA07_AF11
#define SCI12_MISO_PA07_AF12
#define SCI12_RX_PA07_AF12
#define SCI12_SCL_PA07_AF12
#endif
#ifdef __PB00_CN
#define SCI6_MOSI_PB00_AF10
#define SCI6_SDA_PB00_AF10
#define SCI6_TX_PB00_AF10
#endif
#ifdef __PB01_CN
#define SCI6_MISO_PB01_AF10
#define SCI6_RX_PB01_AF10
#define SCI6_SCL_PB01_AF10
#endif
#ifdef __PB02_CN
#define SCI6_MOSI_PB02_AF10
#define SCI6_SDA_PB02_AF10
#define SCI6_TX_PB02_AF10
#endif
#ifdef __PB03_CN
#define SCI6_SCK_PB03_AF10
#endif
#ifdef __PB04_CN
#define SCI11_SCK_PB04_AF11
#endif
#ifdef __PB05_CN
#define SCI11_MOSI_PB05_AF11
#define SCI11_SDA_PB05_AF11
#define SCI11_TX_PB05_AF11
#define SCI12_MOSI_PB05_AF12
#define SCI12_SDA_PB05_AF12
#define SCI12_TX_PB05_AF12
#define SCI5_MOSI_PB05_AF10
#define SCI5_SDA_PB05_AF10
#define SCI5_TX_PB05_AF10
#endif
#ifdef __PB06_CN
#define SCI11_MISO_PB06_AF11
#define SCI11_RX_PB06_AF11
#define SCI11_SCL_PB06_AF11
#define SCI12_MISO_PB06_AF12
#define SCI12_RX_PB06_AF12
#define SCI12_SCL_PB06_AF12
#define SCI5_MISO_PB06_AF10
#define SCI5_RX_PB06_AF10
#define SCI5_SCL_PB06_AF10
#endif
#ifdef __PB07_CN
#define SCI11_SCK_PB07_AF11
#define SCI12_SCK_PB07_AF12
#define SCI5_SCK_PB07_AF10
#endif
#ifdef __PC00_CN
#define SCI8_MISO_PC00_AF10
#define SCI8_RX_PC00_AF10
#define SCI8_SCL_PC00_AF10
#endif
#ifdef __PC01_CN
#define SCI8_MOSI_PC01_AF10
#define SCI8_SDA_PC01_AF10
#define SCI8_TX_PC01_AF10
#endif
#ifdef __PC02_CN
#define SCI8_SCK_PC02_AF10
#endif
#ifdef __PC03_CN
#define SCI12_MISO_PC03_AF12
#define SCI12_RX_PC03_AF12
#define SCI12_SCL_PC03_AF12
#define SCI1_MISO_PC03_AF10
#define SCI1_RX_PC03_AF10
#define SCI1_SCL_PC03_AF10
#endif
#ifdef __PC04_CN
#define SCI12_MOSI_PC04_AF12
#define SCI12_SDA_PC04_AF12
#define SCI12_TX_PC04_AF12
#define SCI1_MOSI_PC04_AF10
#define SCI1_SDA_PC04_AF10
#define SCI1_TX_PC04_AF10
#endif
#ifdef __PC05_CN
#define SCI11_MOSI_PC05_AF11
#define SCI11_SDA_PC05_AF11
#define SCI11_TX_PC05_AF11
#endif
#ifdef __PC06_CN
#define SCI11_MISO_PC06_AF11
#define SCI11_RX_PC06_AF11
#define SCI11_SCL_PC06_AF11
#endif
#ifdef __PD00_CN
#define SCI8_MOSI_PD00_AF11
#define SCI8_SDA_PD00_AF11
#define SCI8_TX_PD00_AF11
#endif
#ifdef __PD01_CN
#define SCI8_MISO_PD01_AF11
#define SCI8_RX_PD01_AF11
#define SCI8_SCL_PD01_AF11
#endif
#ifdef __PD02_CN
#define SCI5_SCK_PD02_AF10
#define SCI8_SCK_PD02_AF11
#endif
#ifdef __PD03_CN
#define SCI11_MOSI_PD03_AF11
#define SCI11_SDA_PD03_AF11
#define SCI11_TX_PD03_AF11
#define SCI1_MOSI_PD03_AF10
#define SCI1_SDA_PD03_AF10
#define SCI1_TX_PD03_AF10
#endif
#ifdef __PD04_CN
#define SCI11_SCK_PD04_AF11
#define SCI1_SCK_PD04_AF10
#endif
#ifdef __PD05_CN
#define SCI11_MISO_PD05_AF11
#define SCI11_RX_PD05_AF11
#define SCI11_SCL_PD05_AF11
#define SCI1_MISO_PD05_AF10
#define SCI1_RX_PD05_AF10
#define SCI1_SCL_PD05_AF10
#endif
#ifdef __PD07_CN
#define SCI5_MOSI_PD07_AF10
#define SCI5_SDA_PD07_AF10
#define SCI5_TX_PD07_AF10
#endif
#ifdef __PE00_CN
#define SCI5_MISO_PE00_AF10
#define SCI5_RX_PE00_AF10
#define SCI5_SCL_PE00_AF10
#endif
#ifdef __PE04_CN
#define SCI9_SCK_PE04_AF10
#endif
#ifdef __PE05_CN
#define SCI9_SCK_PE05_AF10
#endif
#ifdef __PF00_CN
#define SCI11_MOSI_PF00_AF11
#define SCI11_SDA_PF00_AF11
#define SCI11_TX_PF00_AF11
#endif
#ifdef __PF01_CN
#define SCI11_MISO_PF01_AF11
#define SCI11_RX_PF01_AF11
#define SCI11_SCL_PF01_AF11
#endif
#ifdef __PF02_CN
#define SCI11_SCK_PF02_AF11
#endif
#ifdef __PG00_CN
#define SCI9_MISO_PG00_AF10
#define SCI9_RX_PG00_AF10
#define SCI9_SCL_PG00_AF10
#endif
#ifdef __PG01_CN
#define SCI9_MOSI_PG01_AF10
#define SCI9_SDA_PG01_AF10
#define SCI9_TX_PG01_AF10
#endif
#ifdef __PG02_CN
#define SCI9_SCK_PG02_AF10
#endif
#ifdef __PK00_CN
#define SCI5_MISO_PK00_AF11
#define SCI5_RX_PK00_AF11
#define SCI5_SCL_PK00_AF11
#endif
#ifdef __PK01_CN
#define SCI5_MOSI_PK01_AF11
#define SCI5_SDA_PK01_AF11
#define SCI5_TX_PK01_AF11
#endif
#ifdef __PK02_CN
#define SCI5_SCK_PK02_AF11
#endif

#define SCI_MODULE_1 1
#define SCI_MODULE_5 2
#define SCI_MODULE_6 3
#define SCI_MODULE_8 4
#define SCI_MODULE_9 5
#define SCI_MODULE_11 6
#define SCI_MODULE_12 7

#define SCI_MODULE_COUNT 7
//EOF SCI

//I2C
#ifdef __PB01_CN
#define I2C0_SCL_PB01_AF15
#endif
#ifdef __PB02_CN
#define I2C0_SDA_PB02_AF15
#endif

#define I2C_MODULE_0 (SCI_MODULE_COUNT + 1)

#define I2C_MODULE_COUNT (SCI_MODULE_COUNT + 1)
//EOF I2C

//UART
#define UART_MODULE_COUNT (SCI_MODULE_COUNT + 0)
//EOF UART

//SPI
#ifdef __P200_CN
#define SPI0_SCK_P200_AF13
#endif
#ifdef __P201_CN
#define SPI0_MOSI_P201_AF13
#endif
#ifdef __P202_CN
#define SPI0_MISO_P202_AF13
#endif
#ifdef __P203_CN
#define SPI0_MOSI_P203_AF13
#endif
#ifdef __P204_CN
#define SPI0_SCK_P204_AF13
#endif
#ifdef __PA04_CN
#define SPI0_SCK_PA04_AF13
#endif
#ifdef __PA05_CN
#define SPI0_MISO_PA05_AF13
#endif
#ifdef __PB00_CN
#define SPI0_MOSI_PB00_AF13
#endif
#ifdef __PB03_CN
#define SPI0_SCK_PB03_AF13
#endif
#ifdef __PD00_CN
#define SPI0_SCK_PD00_AF13
#endif
#ifdef __PD01_CN
#define SPI0_MISO_PD01_AF13
#endif
#ifdef __PD02_CN
#define SPI0_MOSI_PD02_AF13
#endif

#define SPI_MODULE_0 (SCI_MODULE_COUNT + 1)

#define SPI_MODULE_COUNT (SCI_MODULE_COUNT + 1)
//EOF SPI

//TIM
#ifdef __P101_CN
#define TIM3_P101_CHB_AF20
#endif
#ifdef __P102_CN
#define TIM0_P102_CHA_AF20
#define TIM7_P102_CHA_AF21
#endif
#ifdef __P103_CN
#define TIM1_P103_CHA_AF20
#define TIM8_P103_CHA_AF21
#endif
#ifdef __P104_CN
#define TIM2_P104_CHA_AF20
#define TIM9_P104_CHA_AF21
#endif
#ifdef __P105_CN
#define TIM0_P105_CHB_AF20
#define TIM7_P105_CHB_AF21
#endif
#ifdef __P106_CN
#define TIM1_P106_CHB_AF20
#define TIM8_P106_CHB_AF21
#endif
#ifdef __P107_CN
#define TIM2_P107_CHB_AF20
#define TIM9_P107_CHB_AF21
#endif
#ifdef __P302_CN
#define TIM3_P302_CHA_AF20
#endif
#ifdef __P303_CN
#define TIM3_P303_CHB_AF20
#endif
#ifdef __P701_CN
#define TIM0_P701_CHA_AF20
#define TIM4_P701_CHA_AF21
#endif
#ifdef __P702_CN
#define TIM1_P702_CHA_AF20
#define TIM5_P702_CHA_AF21
#endif
#ifdef __P703_CN
#define TIM2_P703_CHA_AF20
#define TIM6_P703_CHA_AF21
#endif
#ifdef __P704_CN
#define TIM0_P704_CHB_AF20
#define TIM4_P704_CHB_AF21
#endif
#ifdef __P705_CN
#define TIM1_P705_CHB_AF20
#define TIM5_P705_CHB_AF21
#endif
#ifdef __P706_CN
#define TIM2_P706_CHB_AF20
#define TIM6_P706_CHB_AF21
#endif
#ifdef __P900_CN
#define TIM6_P900_CHB_AF20
#define TIM9_P900_CHB_AF21
#endif
#ifdef __P901_CN
#define TIM5_P901_CHB_AF20
#define TIM8_P901_CHB_AF21
#endif
#ifdef __P902_CN
#define TIM4_P902_CHB_AF20
#define TIM7_P902_CHB_AF21
#endif
#ifdef __P903_CN
#define TIM6_P903_CHA_AF20
#define TIM9_P903_CHA_AF21
#endif
#ifdef __P904_CN
#define TIM5_P904_CHA_AF20
#define TIM8_P904_CHA_AF21
#endif
#ifdef __P905_CN
#define TIM4_P905_CHA_AF20
#define TIM7_P905_CHA_AF21
#endif
#ifdef __PB05_CN
#define TIM2_PB05_CHB_AF20
#endif
#ifdef __PB06_CN
#define TIM2_PB06_CHA_AF20
#endif
#ifdef __PB07_CN
#define TIM1_PB07_CHB_AF20
#endif
#ifdef __PD00_CN
#define TIM1_PD00_CHA_AF21
#define TIM3_PD00_CHB_AF20
#endif
#ifdef __PD01_CN
#define TIM0_PD01_CHB_AF21
#define TIM3_PD01_CHA_AF20
#endif
#ifdef __PD02_CN
#define TIM0_PD02_CHA_AF21
#define TIM2_PD02_CHB_AF20
#endif
#ifdef __PD03_CN
#define TIM2_PD03_CHA_AF20
#endif
#ifdef __PD04_CN
#define TIM1_PD04_CHB_AF20
#endif
#ifdef __PD05_CN
#define TIM1_PD05_CHA_AF20
#endif
#ifdef __PD06_CN
#define TIM0_PD06_CHB_AF20
#define TIM3_PD06_CHB_AF21
#endif
#ifdef __PD07_CN
#define TIM0_PD07_CHA_AF20
#define TIM3_PD07_CHA_AF21
#endif
#ifdef __PE05_CN
#define TIM3_PE05_CHA_AF20
#endif
#ifdef __PG00_CN
#define TIM1_PG00_CHB_AF21
#endif
#ifdef __PG01_CN
#define TIM0_PG01_CHA_AF21
#endif
#ifdef __PG02_CN
#define TIM0_PG02_CHB_AF21
#endif
#ifdef __PK00_CN
#define TIM2_PK00_CHA_AF21
#endif
#ifdef __PK01_CN
#define TIM2_PK01_CHB_AF21
#endif
#ifdef __PK02_CN
#define TIM1_PK02_CHA_AF21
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
#define SCI1_RXI_VECTOR                          (60)
#define SCI1_TXI_VECTOR                          (61)
#define SCI5_RXI_VECTOR                          (84)
#define SCI5_TXI_VECTOR                          (85)
#define SCI6_RXI_VECTOR                          (86)
#define SCI6_TXI_VECTOR                          (87)
#define SCI8_RXI_VECTOR                          (100)
#define SCI8_TXI_VECTOR                          (101)
#define SCI9_RXI_VECTOR                          (102)
#define SCI9_TXI_VECTOR                          (103)
#define SCI11_RXI_VECTOR                         (114)
#define SCI11_TXI_VECTOR                         (115)
#define SCI12_RXI_VECTOR                         (116)
#define SCI12_TXI_VECTOR                         (117)
#define ICU_GROUPBL0_VECTOR                      (110)
#define ICU_GROUPBL1_VECTOR                      (111)
#define ICU_GROUPAL0_VECTOR                      (112)
#define SCI1_ERI_GROUP_VECTOR                    ICU_GROUPBL0_VECTOR
#define SCI1_ERI_GROUP_ENABLE_REG                HAL_LL_ICU_GENBL0
#define SCI1_ERI_GROUP_STATUS_REG                HAL_LL_ICU_GRPBL0
#define SCI1_ERI_GROUP_BIT                       (3)
#define SCI5_ERI_GROUP_VECTOR                    ICU_GROUPBL0_VECTOR
#define SCI5_ERI_GROUP_ENABLE_REG                HAL_LL_ICU_GENBL0
#define SCI5_ERI_GROUP_STATUS_REG                HAL_LL_ICU_GRPBL0
#define SCI5_ERI_GROUP_BIT                       (11)
#define SCI6_ERI_GROUP_VECTOR                    ICU_GROUPBL0_VECTOR
#define SCI6_ERI_GROUP_ENABLE_REG                HAL_LL_ICU_GENBL0
#define SCI6_ERI_GROUP_STATUS_REG                HAL_LL_ICU_GRPBL0
#define SCI6_ERI_GROUP_BIT                       (13)
#define SCI8_ERI_GROUP_VECTOR                    ICU_GROUPBL1_VECTOR
#define SCI8_ERI_GROUP_ENABLE_REG                HAL_LL_ICU_GENBL1
#define SCI8_ERI_GROUP_STATUS_REG                HAL_LL_ICU_GRPBL1
#define SCI8_ERI_GROUP_BIT                       (25)
#define SCI9_ERI_GROUP_VECTOR                    ICU_GROUPBL1_VECTOR
#define SCI9_ERI_GROUP_ENABLE_REG                HAL_LL_ICU_GENBL1
#define SCI9_ERI_GROUP_STATUS_REG                HAL_LL_ICU_GRPBL1
#define SCI9_ERI_GROUP_BIT                       (27)
#define SCI11_ERI_GROUP_VECTOR                   ICU_GROUPAL0_VECTOR
#define SCI11_ERI_GROUP_ENABLE_REG               HAL_LL_ICU_GENAL0
#define SCI11_ERI_GROUP_STATUS_REG               HAL_LL_ICU_GRPAL0
#define SCI11_ERI_GROUP_BIT                      (13)
#define SCI12_ERI_GROUP_VECTOR                   ICU_GROUPBL0_VECTOR
#define SCI12_ERI_GROUP_ENABLE_REG               HAL_LL_ICU_GENBL0
#define SCI12_ERI_GROUP_STATUS_REG               HAL_LL_ICU_GRPBL0
#define SCI12_ERI_GROUP_BIT                      (17)
//EOF IVT_TABLE

#endif // _MCU_DEFINITIONS_H_
// ------------------------------------------------------------------------- END
