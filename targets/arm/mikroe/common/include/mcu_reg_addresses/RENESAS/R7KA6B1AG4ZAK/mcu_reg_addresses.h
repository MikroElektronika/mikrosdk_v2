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
* @details R7KA6B1AG4ZAK register address definitions.
*/

#ifndef MCU_REG_ADDRESSES_H_
#define MCU_REG_ADDRESSES_H_

// R7KA6B1AG4ZAK REGISTER DEFINITIONS
#define GPIO_PORT0_BASE (0x40300C00UL)
#define GPIO_PORT0_MODE_BASE (0x40300C24UL)
#define GPIO_PORT1_BASE (0x40300C04UL)
#define GPIO_PORT1_MODE_BASE (0x40300CA4UL)
#define GPIO_PORT2_BASE (0x40300C08UL)
#define GPIO_PORT2_MODE_BASE (0x40300CC4UL)
#define HAL_LL_PMU_ANA_STATUS_REG_ADDR (0x401005DCUL)
#define HAL_LL_PMU_POWER_CTRL_REG_ADDR (0x401005E0UL)
#define HAL_LL_CRG_COM_CLK_REG_ADDR (0x40300004UL)
#define HAL_LL_CRG_COM_SET_CLK_REG_ADDR (0x40300008UL)
#define HAL_LL_CRG_COM_RESET_CLK_REG_ADDR (0x4030000CUL)
#define HAL_LL_UART1_CLK_ENABLE_BIT (0U)
#define HAL_LL_UART1_CLK_SEL_BIT (1U)
#define HAL_LL_UART2_CLK_ENABLE_BIT (2U)
#define HAL_LL_UART2_CLK_SEL_BIT (3U)
#define HAL_LL_UART3_CLK_ENABLE_BIT (4U)
#define HAL_LL_UART3_CLK_SEL_BIT (5U)
#define HAL_LL_UART4_CLK_ENABLE_BIT (6U)
#define HAL_LL_UART4_CLK_SEL_BIT (7U)
#define HAL_LL_I2C1_CLK_ENABLE_BIT (8U)
#define HAL_LL_I2C1_CLK_SEL_BIT (9U)
#define HAL_LL_I2C2_CLK_ENABLE_BIT (10U)
#define HAL_LL_I2C2_CLK_SEL_BIT (11U)
#define HAL_LL_I2C3_CLK_ENABLE_BIT (12U)
#define HAL_LL_I2C3_CLK_SEL_BIT (13U)
#define HAL_LL_SPI1_CLK_ENABLE_BIT (16U)
#define HAL_LL_SPI2_CLK_ENABLE_BIT (17U)
#define HAL_LL_SPI3_CLK_ENABLE_BIT (18U)
#define HAL_LL_DIVN_CLOCK_HZ (32000000UL)
#define HAL_LL_ADC_VREF_PIN (GPIO_P017)
#define HAL_LL_ICU_IELSR_BASE_ADDRESS (0x25000300UL)
static const hal_ll_base_addr_t HAL_LL_ADC0_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40400200UL);
static const hal_ll_base_addr_t HAL_LL_I2C1_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300800UL);
static const hal_ll_base_addr_t HAL_LL_I2C2_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300900UL);
static const hal_ll_base_addr_t HAL_LL_I2C3_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300A00UL);
static const hal_ll_base_addr_t HAL_LL_SPI1_MASTER_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300500UL);
static const hal_ll_base_addr_t HAL_LL_SPI2_MASTER_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300600UL);
static const hal_ll_base_addr_t HAL_LL_SPI3_MASTER_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300700UL);
static const hal_ll_base_addr_t HAL_LL_TIM1_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200200UL);
static const hal_ll_base_addr_t HAL_LL_TIM2_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200300UL);
static const hal_ll_base_addr_t HAL_LL_TIM3_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200400UL);
static const hal_ll_base_addr_t HAL_LL_TIM4_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200500UL);
static const hal_ll_base_addr_t HAL_LL_TIM5_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200600UL);
static const hal_ll_base_addr_t HAL_LL_TIM6_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200700UL);
static const hal_ll_base_addr_t HAL_LL_TIM7_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40200800UL);
static const hal_ll_base_addr_t HAL_LL_TIM8_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300E00UL);
static const hal_ll_base_addr_t HAL_LL_UART1_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300100UL);
static const hal_ll_base_addr_t HAL_LL_UART2_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300200UL);
static const hal_ll_base_addr_t HAL_LL_UART3_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300300UL);
static const hal_ll_base_addr_t HAL_LL_UART4_BASE_ADDR = ( hal_ll_base_addr_t ) (0x40300400UL);
// EOF REGISTER DEFINITIONS

#endif // MCU_REG_ADDRESSES_H_
// ------------------------------------------------------------------------- END
