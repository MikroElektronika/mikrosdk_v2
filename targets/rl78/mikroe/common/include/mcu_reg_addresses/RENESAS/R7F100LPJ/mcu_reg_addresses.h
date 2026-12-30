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
* @file  mcu_reg_addresses.h
* @brief MCU specific register address definitions.
* @details R7F100LPJ register address definitions.
*/

#ifndef MCU_REG_ADDRESSES_H_
#define MCU_REG_ADDRESSES_H_

// R7F100LPJ REGISTER DEFINITIONS
#define GPIO_PORT0_BASE (0xFFF00UL)
#define GPIO_PORT1_BASE (0xFFF01UL)
#define GPIO_PORT2_BASE (0xFFF02UL)
#define GPIO_PORT3_BASE (0xFFF03UL)
#define GPIO_PORT4_BASE (0xFFF04UL)
#define GPIO_PORT5_BASE (0xFFF05UL)
#define GPIO_PORT6_BASE (0xFFF06UL)
#define GPIO_PORT7_BASE (0xFFF07UL)
#define GPIO_PORT8_BASE (0xFFF08UL)
#define GPIO_PORT9_BASE (0xFFF09UL)
#define GPIO_PORT12_BASE (0xFFF0CUL)
#define GPIO_PORT13_BASE (0xFFF0DUL)
#define GPIO_PORT14_BASE (0xFFF0EUL)
static const hal_ll_base_addr_t HAL_LL_ADC0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF30UL); // ADM0
static const hal_ll_base_addr_t HAL_LL_I2C0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF50UL); // IICA0
static const hal_ll_base_addr_t HAL_LL_I2C1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF54UL); // IICA1
static const hal_ll_base_addr_t HAL_LL_I2C2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF10UL); // SDR00 (IIC00)
static const hal_ll_base_addr_t HAL_LL_I2C3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF12UL); // SDR01 (IIC01)
static const hal_ll_base_addr_t HAL_LL_I2C4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF44UL); // SDR02 (IIC10)
static const hal_ll_base_addr_t HAL_LL_I2C5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF46UL); // SDR03 (IIC11)
static const hal_ll_base_addr_t HAL_LL_I2C6_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF48UL); // SDR10 (IIC20)
static const hal_ll_base_addr_t HAL_LL_I2C7_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF4AUL); // SDR11 (IIC21)
static const hal_ll_base_addr_t HAL_LL_I2C8_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF14UL); // SDR12 (IIC30)
static const hal_ll_base_addr_t HAL_LL_I2C9_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF16UL); // SDR13 (IIC31)
static const hal_ll_base_addr_t HAL_LL_SAU0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0100UL); // SSR00
static const hal_ll_base_addr_t HAL_LL_SAU1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0140UL); // SSR10
static const hal_ll_base_addr_t HAL_LL_SPI0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF10UL); // SDR00 (CSI00)
static const hal_ll_base_addr_t HAL_LL_SPI1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF12UL); // SDR01 (CSI01)
static const hal_ll_base_addr_t HAL_LL_SPI2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF44UL); // SDR02 (CSI10)
static const hal_ll_base_addr_t HAL_LL_SPI3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF46UL); // SDR03 (CSI11)
static const hal_ll_base_addr_t HAL_LL_SPI4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF48UL); // SDR10 (CSI20)
static const hal_ll_base_addr_t HAL_LL_SPI5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF4AUL); // SDR11 (CSI21)
static const hal_ll_base_addr_t HAL_LL_SPI6_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF14UL); // SDR12 (CSI30)
static const hal_ll_base_addr_t HAL_LL_SPI7_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF16UL); // SDR13 (CSI31)
static const hal_ll_base_addr_t HAL_LL_TAU0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0190UL); // TMR00
static const hal_ll_base_addr_t HAL_LL_TIM0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF1AUL); // TDR01 (TO01 slave)
static const hal_ll_base_addr_t HAL_LL_TIM1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF66UL); // TDR03 (TO03 slave)
static const hal_ll_base_addr_t HAL_LL_TIM2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF6AUL); // TDR05 (TO05 slave)
static const hal_ll_base_addr_t HAL_LL_TIM3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF6EUL); // TDR07 (TO07 slave)
static const hal_ll_base_addr_t HAL_LL_TIM4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0742UL); // TKBCR01 (TKBO00)
static const hal_ll_base_addr_t HAL_LL_TIM5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0746UL); // TKBCR03 (TKBO01)
static const hal_ll_base_addr_t HAL_LL_TIM6_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0782UL); // TKBCR11 (TKBO10)
static const hal_ll_base_addr_t HAL_LL_TIM7_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0786UL); // TKBCR13 (TKBO11)
static const hal_ll_base_addr_t HAL_LL_TIM8_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF04A2UL); // TKBCR21 (TKBO20)
static const hal_ll_base_addr_t HAL_LL_TIM9_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF04A6UL); // TKBCR23 (TKBO21)
static const hal_ll_base_addr_t HAL_LL_UART0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF10UL); // SDR00 (TXD0)
static const hal_ll_base_addr_t HAL_LL_UART1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF44UL); // SDR02 (TXD1)
static const hal_ll_base_addr_t HAL_LL_UART2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF48UL); // SDR10 (TXD2)
static const hal_ll_base_addr_t HAL_LL_UART3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF14UL); // SDR12 (TXD3)
static const hal_ll_base_addr_t HAL_LL_UART4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0300UL); // TXBA0 (TXDA0)
static const hal_ll_base_addr_t HAL_LL_UART5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0610UL); // TXBA1 (TXDA1)
static const hal_ll_base_addr_t HAL_LL_UART6_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0630UL); // TXBA2 (TXDA2)
static const hal_ll_base_addr_t HAL_LL_UART7_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0650UL); // TXBA3 (TXDA3)
// EOF REGISTER DEFINITIONS

// R7F100LPJ MODULE SPECIFICS
// PIOR0-PIOR13 are consecutive.
#define hal_ll_pior_reg_addr(_index) ( 0xF04E0UL + ( _index ) )

// GPIO
// PMCAn sits at HAL_LL_GPIO_PMCA_BASE + n, masks list the analog capable pins per port.
#define HAL_LL_GPIO_PMCA_BASE (0xF0060UL)
#define HAL_LL_GPIO_PMCA_MASKS { 0x00, 0x1F, 0xFF, 0x00, 0x3C }
// PDIDISn sits at HAL_LL_GPIO_PDIDIS_BASE + n, bit n of the mask is set if port n has one.
#define HAL_LL_GPIO_PDIDIS_BASE (0xF02B0UL)
#define HAL_LL_GPIO_PDIDIS_PORTS (0x73FFU)
// POMn sits at HAL_LL_GPIO_POM_BASE + n, bit n of the mask is set if port n has one.
#define HAL_LL_GPIO_POM_BASE (0xF0050UL)
#define HAL_LL_GPIO_POM_PORTS (0x73FFU)
// LCD port function and input switch control registers.
#define HAL_LL_GPIO_PFSEG0_ADDR (0xF0290UL)
#define HAL_LL_GPIO_PFSEG1_ADDR (0xF0291UL)
#define HAL_LL_GPIO_ISCLCD_ADDR (0xF0298UL)

// ADC
#define HAL_LL_ADC_RESULT_ADDR (0xF0020UL) // ADCR0, ADCR0H at +1
#define HAL_LL_ADC_IF_ADDR (0xFFFE3UL) // IF1H
#define HAL_LL_ADC_IF_BIT (0) // ADIF0
#define HAL_LL_ADC_AVREFP_PIN ( ( hal_ll_pin_name_t )GPIO_P21 )

// I2C, IICAn 2nd SFR area, INTIICAn flag/mask and PIOR12 field.
#define HAL_LL_I2C0_CTRL_BASE_ADDR (0xF0230UL) // IICCTL00
#define HAL_LL_I2C0_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_I2C0_MK_ADDR (0xFFFE6UL) // MK1L
#define HAL_LL_I2C0_INT_BIT (3)
#define HAL_LL_I2C0_PIOR_REG (12)
#define HAL_LL_I2C0_PIOR_MASK (0x03)
#define HAL_LL_I2C0_SAU_CHANNEL (0)
#define HAL_LL_I2C0_IS_SAU (false)
#define HAL_LL_I2C1_CTRL_BASE_ADDR (0xF0238UL) // IICCTL10
#define HAL_LL_I2C1_IF_ADDR (0xFFFD1UL) // IF2H
#define HAL_LL_I2C1_MK_ADDR (0xFFFD5UL) // MK2H
#define HAL_LL_I2C1_INT_BIT (7)
#define HAL_LL_I2C1_PIOR_REG (12)
#define HAL_LL_I2C1_PIOR_MASK (0x0C)
#define HAL_LL_I2C1_SAU_CHANNEL (0)
#define HAL_LL_I2C1_IS_SAU (false)
// Simplified I2C, registers, interrupt and PIOR bits are common with the SPI on the same SAU channel.
#define HAL_LL_I2C2_CTRL_BASE_ADDR (0xF0100UL) // SSR00
#define HAL_LL_I2C2_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_I2C2_MK_ADDR (0xFFFE5UL) // MK0H
#define HAL_LL_I2C2_INT_BIT (5)
#define HAL_LL_I2C2_PIOR_REG (10)
#define HAL_LL_I2C2_PIOR_MASK (0x03)
#define HAL_LL_I2C2_SAU_CHANNEL (0)
#define HAL_LL_I2C2_IS_SAU (true)
#define HAL_LL_I2C3_CTRL_BASE_ADDR (0xF0100UL) // SSR00
#define HAL_LL_I2C3_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_I2C3_MK_ADDR (0xFFFE6UL) // MK1L
#define HAL_LL_I2C3_INT_BIT (4)
#define HAL_LL_I2C3_PIOR_REG (10)
#define HAL_LL_I2C3_PIOR_MASK (0x0C)
#define HAL_LL_I2C3_SAU_CHANNEL (1)
#define HAL_LL_I2C3_IS_SAU (true)
#define HAL_LL_I2C4_CTRL_BASE_ADDR (0xF0100UL) // SSR00
#define HAL_LL_I2C4_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_I2C4_MK_ADDR (0xFFFE6UL) // MK1L
#define HAL_LL_I2C4_INT_BIT (0)
#define HAL_LL_I2C4_PIOR_REG (10)
#define HAL_LL_I2C4_PIOR_MASK (0x30)
#define HAL_LL_I2C4_SAU_CHANNEL (2)
#define HAL_LL_I2C4_IS_SAU (true)
#define HAL_LL_I2C5_CTRL_BASE_ADDR (0xF0100UL) // SSR00
#define HAL_LL_I2C5_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_I2C5_MK_ADDR (0xFFFE6UL) // MK1L
#define HAL_LL_I2C5_INT_BIT (1)
#define HAL_LL_I2C5_PIOR_REG (10)
#define HAL_LL_I2C5_PIOR_MASK (0xC0)
#define HAL_LL_I2C5_SAU_CHANNEL (3)
#define HAL_LL_I2C5_IS_SAU (true)
#define HAL_LL_I2C6_CTRL_BASE_ADDR (0xF0140UL) // SSR10
#define HAL_LL_I2C6_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_I2C6_MK_ADDR (0xFFFE5UL) // MK0H
#define HAL_LL_I2C6_INT_BIT (0)
#define HAL_LL_I2C6_PIOR_REG (11)
#define HAL_LL_I2C6_PIOR_MASK (0x03)
#define HAL_LL_I2C6_SAU_CHANNEL (0)
#define HAL_LL_I2C6_IS_SAU (true)
#define HAL_LL_I2C7_CTRL_BASE_ADDR (0xF0140UL) // SSR10
#define HAL_LL_I2C7_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_I2C7_MK_ADDR (0xFFFE5UL) // MK0H
#define HAL_LL_I2C7_INT_BIT (1)
#define HAL_LL_I2C7_PIOR_REG (11)
#define HAL_LL_I2C7_PIOR_MASK (0x0C)
#define HAL_LL_I2C7_SAU_CHANNEL (1)
#define HAL_LL_I2C7_IS_SAU (true)
#define HAL_LL_I2C8_CTRL_BASE_ADDR (0xF0140UL) // SSR10
#define HAL_LL_I2C8_IF_ADDR (0xFFFE3UL) // IF1H
#define HAL_LL_I2C8_MK_ADDR (0xFFFE7UL) // MK1H
#define HAL_LL_I2C8_INT_BIT (4)
#define HAL_LL_I2C8_PIOR_REG (11)
#define HAL_LL_I2C8_PIOR_MASK (0x30)
#define HAL_LL_I2C8_SAU_CHANNEL (2)
#define HAL_LL_I2C8_IS_SAU (true)
#define HAL_LL_I2C9_CTRL_BASE_ADDR (0xF0140UL) // SSR10
#define HAL_LL_I2C9_IF_ADDR (0xFFFE3UL) // IF1H
#define HAL_LL_I2C9_MK_ADDR (0xFFFE7UL) // MK1H
#define HAL_LL_I2C9_INT_BIT (5)
#define HAL_LL_I2C9_PIOR_REG (11)
#define HAL_LL_I2C9_PIOR_MASK (0xC0)
#define HAL_LL_I2C9_SAU_CHANNEL (3)
#define HAL_LL_I2C9_IS_SAU (true)

// SPI, INTCSIp flag and PIOR10/PIOR11 field.
#define HAL_LL_SPI0_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_SPI0_IF_BIT (5)
#define HAL_LL_SPI0_PIOR_REG (10)
#define HAL_LL_SPI0_PIOR_MASK (0x03)
#define HAL_LL_SPI1_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_SPI1_IF_BIT (4)
#define HAL_LL_SPI1_PIOR_REG (10)
#define HAL_LL_SPI1_PIOR_MASK (0x0C)
#define HAL_LL_SPI2_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_SPI2_IF_BIT (0)
#define HAL_LL_SPI2_PIOR_REG (10)
#define HAL_LL_SPI2_PIOR_MASK (0x30)
#define HAL_LL_SPI3_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_SPI3_IF_BIT (1)
#define HAL_LL_SPI3_PIOR_REG (10)
#define HAL_LL_SPI3_PIOR_MASK (0xC0)
#define HAL_LL_SPI4_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_SPI4_IF_BIT (0)
#define HAL_LL_SPI4_PIOR_REG (11)
#define HAL_LL_SPI4_PIOR_MASK (0x03)
#define HAL_LL_SPI5_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_SPI5_IF_BIT (1)
#define HAL_LL_SPI5_PIOR_REG (11)
#define HAL_LL_SPI5_PIOR_MASK (0x0C)
#define HAL_LL_SPI6_IF_ADDR (0xFFFE3UL) // IF1H
#define HAL_LL_SPI6_IF_BIT (4)
#define HAL_LL_SPI6_PIOR_REG (11)
#define HAL_LL_SPI6_PIOR_MASK (0x30)
#define HAL_LL_SPI7_IF_ADDR (0xFFFE3UL) // IF1H
#define HAL_LL_SPI7_IF_BIT (5)
#define HAL_LL_SPI7_PIOR_REG (11)
#define HAL_LL_SPI7_PIOR_MASK (0xC0)

// TIM, PIOR field routing TO0(2n+1).
#define HAL_LL_TIM0_PIOR_REG (0)
#define HAL_LL_TIM0_PIOR_MASK (0x1C)
#define HAL_LL_TIM0_CHANNEL (1) // TO01
#define HAL_LL_TIM0_IS_TKB (false)
#define HAL_LL_TIM1_PIOR_REG (1)
#define HAL_LL_TIM1_PIOR_MASK (0x07)
#define HAL_LL_TIM1_CHANNEL (3) // TO03
#define HAL_LL_TIM1_IS_TKB (false)
#define HAL_LL_TIM2_PIOR_REG (1)
#define HAL_LL_TIM2_PIOR_MASK (0xE0)
#define HAL_LL_TIM2_CHANNEL (5) // TO05
#define HAL_LL_TIM2_IS_TKB (false)
#define HAL_LL_TIM3_PIOR_REG (2)
#define HAL_LL_TIM3_PIOR_MASK (0x0C)
#define HAL_LL_TIM3_CHANNEL (7) // TO07
#define HAL_LL_TIM3_IS_TKB (false)
// TIM4 and up are the outputs of timer KB.
#define HAL_LL_TIM4_PIOR_REG (3)
#define HAL_LL_TIM4_PIOR_MASK (0x07)
#define HAL_LL_TIM4_CHANNEL (0) // TKBO00
#define HAL_LL_TIM4_IS_TKB (true)
#define HAL_LL_TIM5_PIOR_REG (3)
#define HAL_LL_TIM5_PIOR_MASK (0x07)
#define HAL_LL_TIM5_CHANNEL (1) // TKBO01
#define HAL_LL_TIM5_IS_TKB (true)
#define HAL_LL_TIM6_PIOR_REG (3)
#define HAL_LL_TIM6_PIOR_MASK (0x18)
#define HAL_LL_TIM6_CHANNEL (2) // TKBO10
#define HAL_LL_TIM6_IS_TKB (true)
#define HAL_LL_TIM7_PIOR_REG (3)
#define HAL_LL_TIM7_PIOR_MASK (0x18)
#define HAL_LL_TIM7_CHANNEL (3) // TKBO11
#define HAL_LL_TIM7_IS_TKB (true)
#define HAL_LL_TIM8_PIOR_REG (3)
#define HAL_LL_TIM8_PIOR_MASK (0x60)
#define HAL_LL_TIM8_CHANNEL (4) // TKBO20
#define HAL_LL_TIM8_IS_TKB (true)
#define HAL_LL_TIM9_PIOR_REG (3)
#define HAL_LL_TIM9_PIOR_MASK (0x60)
#define HAL_LL_TIM9_CHANNEL (5) // TKBO21
#define HAL_LL_TIM9_IS_TKB (true)
// Clock selection of timer KB, only on MCUs which have it.
#define HAL_LL_TKB_TPS2_ADDR (0xF037FUL) // TPS2
#define HAL_LL_TKB_FIHST_ADDR (0x000C2UL) // Option byte
#define HAL_LL_TKB_FIHST_BIT (4U) // FRQSEL4, fIH is a half of fHOCO.

// UART, receive data register (SDRm1/SDRm3) and PIOR10/PIOR11 field.
#define HAL_LL_UART0_RX_DATA_ADDR (0xFFF12UL) // SDR01
#define HAL_LL_UART0_PIOR_REG (10)
#define HAL_LL_UART0_PIOR_MASK (0x03)
#define HAL_LL_UART0_UNIT_ADDR (0xF0100UL) // SSR00
#define HAL_LL_UART0_TX_ISR INT_ST0
#define HAL_LL_UART0_RX_ISR INT_SR0
#define HAL_LL_UART0_IS_SAU (true)
#define HAL_LL_UART1_RX_DATA_ADDR (0xFFF46UL) // SDR03
#define HAL_LL_UART1_PIOR_REG (10)
#define HAL_LL_UART1_PIOR_MASK (0x30)
#define HAL_LL_UART1_UNIT_ADDR (0xF0100UL) // SSR00
#define HAL_LL_UART1_TX_ISR INT_ST1
#define HAL_LL_UART1_RX_ISR INT_SR1
#define HAL_LL_UART1_IS_SAU (true)
#define HAL_LL_UART2_RX_DATA_ADDR (0xFFF4AUL) // SDR11
#define HAL_LL_UART2_PIOR_REG (11)
#define HAL_LL_UART2_PIOR_MASK (0x03)
#define HAL_LL_UART2_UNIT_ADDR (0xF0140UL) // SSR10
#define HAL_LL_UART2_TX_ISR INT_ST2
#define HAL_LL_UART2_RX_ISR INT_SR2
#define HAL_LL_UART2_IS_SAU (true)
#define HAL_LL_UART3_RX_DATA_ADDR (0xFFF16UL) // SDR13
#define HAL_LL_UART3_PIOR_REG (11)
#define HAL_LL_UART3_PIOR_MASK (0x30)
#define HAL_LL_UART3_UNIT_ADDR (0xF0140UL) // SSR10
#define HAL_LL_UART3_TX_ISR INT_ST3
#define HAL_LL_UART3_RX_ISR INT_SR3
#define HAL_LL_UART3_IS_SAU (true)
// UART4 and up are UARTA units, PIOR13 field.
#define HAL_LL_UART4_RX_DATA_ADDR (0xF0301UL) // RXBA0
#define HAL_LL_UART4_PIOR_REG (13)
#define HAL_LL_UART4_PIOR_MASK (0x03)
#define HAL_LL_UART4_UNIT_ADDR (0xF0300UL) // TXBA0
#define HAL_LL_UART4_TX_ISR INT_UT0
#define HAL_LL_UART4_RX_ISR INT_UR0
#define HAL_LL_UART4_IS_SAU (false)
#define HAL_LL_UART5_RX_DATA_ADDR (0xF0611UL) // RXBA1
#define HAL_LL_UART5_PIOR_REG (13)
#define HAL_LL_UART5_PIOR_MASK (0x0C)
#define HAL_LL_UART5_UNIT_ADDR (0xF0610UL) // TXBA1
#define HAL_LL_UART5_TX_ISR INT_UT1
#define HAL_LL_UART5_RX_ISR INT_UR1
#define HAL_LL_UART5_IS_SAU (false)
#define HAL_LL_UART6_RX_DATA_ADDR (0xF0631UL) // RXBA2
#define HAL_LL_UART6_PIOR_REG (13)
#define HAL_LL_UART6_PIOR_MASK (0x30)
#define HAL_LL_UART6_UNIT_ADDR (0xF0630UL) // TXBA2
#define HAL_LL_UART6_TX_ISR INT_UT2
#define HAL_LL_UART6_RX_ISR INT_UR2
#define HAL_LL_UART6_IS_SAU (false)
#define HAL_LL_UART7_RX_DATA_ADDR (0xF0651UL) // RXBA3
#define HAL_LL_UART7_PIOR_REG (13)
#define HAL_LL_UART7_PIOR_MASK (0xC0)
#define HAL_LL_UART7_UNIT_ADDR (0xF0650UL) // TXBA3
#define HAL_LL_UART7_TX_ISR INT_UT3
#define HAL_LL_UART7_RX_ISR INT_UR3
#define HAL_LL_UART7_IS_SAU (false)
// EOF MODULE SPECIFICS

#endif // MCU_REG_ADDRESSES_H_
// ------------------------------------------------------------------------- END
