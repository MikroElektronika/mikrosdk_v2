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
* @details R7F103GBJ register address definitions.
*/

#ifndef MCU_REG_ADDRESSES_H_
#define MCU_REG_ADDRESSES_H_

// R7F103GBJ REGISTER DEFINITIONS
#define GPIO_PORT0_BASE (0xFFF00UL)
#define GPIO_PORT1_BASE (0xFFF01UL)
#define GPIO_PORT2_BASE (0xFFF02UL)
#define GPIO_PORT3_BASE (0xFFF03UL)
#define GPIO_PORT4_BASE (0xFFF04UL)
#define GPIO_PORT5_BASE (0xFFF05UL)
#define GPIO_PORT6_BASE (0xFFF06UL)
#define GPIO_PORT7_BASE (0xFFF07UL)
#define GPIO_PORT12_BASE (0xFFF0CUL)
#define GPIO_PORT13_BASE (0xFFF0DUL)
#define GPIO_PORT14_BASE (0xFFF0EUL)
static const hal_ll_base_addr_t HAL_LL_ADC0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF30UL); // ADM0
static const hal_ll_base_addr_t HAL_LL_I2C0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF50UL); // IICA0
static const hal_ll_base_addr_t HAL_LL_I2C1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF10UL); // SDR00 (IIC00)
static const hal_ll_base_addr_t HAL_LL_I2C2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF12UL); // SDR01 (IIC01)
static const hal_ll_base_addr_t HAL_LL_I2C3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF44UL); // SDR02 (IIC10)
static const hal_ll_base_addr_t HAL_LL_I2C4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF46UL); // SDR03 (IIC11)
static const hal_ll_base_addr_t HAL_LL_I2C5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF48UL); // SDR10 (IIC20)
static const hal_ll_base_addr_t HAL_LL_I2C6_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF4AUL); // SDR11 (IIC21)
static const hal_ll_base_addr_t HAL_LL_SAU0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0100UL); // SSR00
static const hal_ll_base_addr_t HAL_LL_SAU1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0140UL); // SSR10
static const hal_ll_base_addr_t HAL_LL_SPI0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF10UL); // SDR00 (CSI00)
static const hal_ll_base_addr_t HAL_LL_SPI1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF12UL); // SDR01 (CSI01)
static const hal_ll_base_addr_t HAL_LL_SPI2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF44UL); // SDR02 (CSI10)
static const hal_ll_base_addr_t HAL_LL_SPI3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF46UL); // SDR03 (CSI11)
static const hal_ll_base_addr_t HAL_LL_SPI4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF48UL); // SDR10 (CSI20)
static const hal_ll_base_addr_t HAL_LL_SPI5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF4AUL); // SDR11 (CSI21)
static const hal_ll_base_addr_t HAL_LL_TAU0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0190UL); // TMR00
static const hal_ll_base_addr_t HAL_LL_TIM0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF1AUL); // TDR01 (TO01 slave)
static const hal_ll_base_addr_t HAL_LL_TIM1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF66UL); // TDR03 (TO03 slave)
static const hal_ll_base_addr_t HAL_LL_TIM2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF6AUL); // TDR05 (TO05 slave)
static const hal_ll_base_addr_t HAL_LL_TIM3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF6EUL); // TDR07 (TO07 slave)
static const hal_ll_base_addr_t HAL_LL_TIM4_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF64UL); // TDR02 (TO02 slave)
static const hal_ll_base_addr_t HAL_LL_TIM5_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF68UL); // TDR04 (TO04 slave)
static const hal_ll_base_addr_t HAL_LL_TIM6_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF6CUL); // TDR06 (TO06 slave)
static const hal_ll_base_addr_t HAL_LL_UART0_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF10UL); // SDR00 (TXD0)
static const hal_ll_base_addr_t HAL_LL_UART1_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF44UL); // SDR02 (TXD1)
static const hal_ll_base_addr_t HAL_LL_UART2_BASE_ADDR = ( hal_ll_base_addr_t ) (0xFFF48UL); // SDR10 (TXD2)
static const hal_ll_base_addr_t HAL_LL_UART3_BASE_ADDR = ( hal_ll_base_addr_t ) (0xF0300UL); // TXBA0 (TXDA0)
// EOF REGISTER DEFINITIONS

// R7F103GBJ MODULE SPECIFICS
// PIOR1 is not next to PIOR0.
#define hal_ll_pior_reg_addr(_index) ( ( _index ) ? 0xF007AUL : 0xF0077UL )

// GPIO
// PMCAn sits at HAL_LL_GPIO_PMCA_BASE + n, masks list the analog capable pins per port.
#define HAL_LL_GPIO_PMCA_BASE (0xF0060UL)
#define HAL_LL_GPIO_PMCA_MASKS { 0x03, 0x00, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x80 }
// PDIDISn sits at HAL_LL_GPIO_PDIDIS_BASE + n, bit n of the mask is set if port n has one.
#define HAL_LL_GPIO_PDIDIS_BASE (0xF02B0UL)
#define HAL_LL_GPIO_PDIDIS_PORTS (0x202BU)
// POMn sits at HAL_LL_GPIO_POM_BASE + n, bit n of the mask is set if port n has one.
#define HAL_LL_GPIO_POM_BASE (0xF0050UL)
#define HAL_LL_GPIO_POM_PORTS (0x002BU)

// ADC
// 8/10-bit converter with conversion clocks from fCLK/2 to fCLK/64.
#define HAL_LL_ADC_10BIT_CONVERTER
#define HAL_LL_ADC_RESULT_ADDR (0xFFF1EUL) // ADCR, ADCRH at +1
#define HAL_LL_ADC_IF_ADDR (0xFFFE3UL) // IF1H
#define HAL_LL_ADC_IF_BIT (0) // ADIF
#define HAL_LL_ADC_AVREFP_PIN ( ( hal_ll_pin_name_t )GPIO_P20 )

// I2C, IICA0 2nd SFR area, INTIICA0 flag/mask and PIOR bits.
#define HAL_LL_I2C0_CTRL_BASE_ADDR (0xF0230UL) // IICCTL00
#define HAL_LL_I2C0_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_I2C0_MK_ADDR (0xFFFE6UL) // MK1L
#define HAL_LL_I2C0_INT_BIT (3)
#define HAL_LL_I2C0_PIOR_REG (0)
#define HAL_LL_I2C0_PIOR_MASK (0x04)
// I2C1 and up are simplified I2C channels of the SAU units.
#define HAL_LL_I2C_SAU_FIRST_MODULE (1U)

// SPI, INTCSIp flag and PIOR bits.
#define HAL_LL_SPI0_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_SPI0_IF_BIT (5)
#define HAL_LL_SPI0_PIOR_REG (0)
#define HAL_LL_SPI0_PIOR_MASK (0x02)
#define HAL_LL_SPI1_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_SPI1_IF_BIT (4)
#define HAL_LL_SPI1_PIOR_REG (0)
#define HAL_LL_SPI1_PIOR_MASK (0x00)
#define HAL_LL_SPI2_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_SPI2_IF_BIT (0)
#define HAL_LL_SPI2_PIOR_REG (0)
#define HAL_LL_SPI2_PIOR_MASK (0x00)
#define HAL_LL_SPI3_IF_ADDR (0xFFFE2UL) // IF1L
#define HAL_LL_SPI3_IF_BIT (1)
#define HAL_LL_SPI3_PIOR_REG (0)
#define HAL_LL_SPI3_PIOR_MASK (0x00)
#define HAL_LL_SPI4_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_SPI4_IF_BIT (0)
#define HAL_LL_SPI4_PIOR_REG (1)
#define HAL_LL_SPI4_PIOR_MASK (0x30)
#define HAL_LL_SPI5_IF_ADDR (0xFFFE1UL) // IF0H
#define HAL_LL_SPI5_IF_BIT (1)
#define HAL_LL_SPI5_PIOR_REG (0)
#define HAL_LL_SPI5_PIOR_MASK (0x00)

// TIM, PIOR bit routing TO0p. TIM0 to TIM3 are TO01, TO03, TO05 and TO07.
#define HAL_LL_TIM0_PIOR_REG (0)
#define HAL_LL_TIM0_PIOR_MASK (0x00)
#define HAL_LL_TIM1_PIOR_REG (0)
#define HAL_LL_TIM1_PIOR_MASK (0x01)
#define HAL_LL_TIM2_PIOR_REG (0)
#define HAL_LL_TIM2_PIOR_MASK (0x01)
#define HAL_LL_TIM3_PIOR_REG (0)
#define HAL_LL_TIM3_PIOR_MASK (0x01)
// TIM4 and up are TO02, TO04 and TO06.
#define HAL_LL_TIM_EVEN_FIRST_MODULE (4U)
#define HAL_LL_TIM4_PIOR_REG (0)
#define HAL_LL_TIM4_PIOR_MASK (0x01)
#define HAL_LL_TIM5_PIOR_REG (0)
#define HAL_LL_TIM5_PIOR_MASK (0x01)
#define HAL_LL_TIM6_PIOR_REG (0)
#define HAL_LL_TIM6_PIOR_MASK (0x01)

// UART, receive data register (SDRm1/SDRm3) and PIOR bits.
#define HAL_LL_UART0_RX_DATA_ADDR (0xFFF12UL) // SDR01
#define HAL_LL_UART0_PIOR_REG (0)
#define HAL_LL_UART0_PIOR_MASK (0x02)
#define HAL_LL_UART1_RX_DATA_ADDR (0xFFF46UL) // SDR03
#define HAL_LL_UART1_PIOR_REG (0)
#define HAL_LL_UART1_PIOR_MASK (0x00)
#define HAL_LL_UART2_RX_DATA_ADDR (0xFFF4AUL) // SDR11
#define HAL_LL_UART2_PIOR_REG (1)
#define HAL_LL_UART2_PIOR_MASK (0x30)
// UART3 is UARTA0.
#define HAL_LL_UART3_UARTA
#define HAL_LL_UART_UARTA_FIRST_MODULE (3U)
#define HAL_LL_UART3_RX_DATA_ADDR (0xF0301UL) // RXBA0
#define HAL_LL_UART3_PIOR_REG (1)
#define HAL_LL_UART3_PIOR_MASK (0xC0)
// EOF MODULE SPECIFICS

#endif // MCU_REG_ADDRESSES_H_
// ------------------------------------------------------------------------- END
