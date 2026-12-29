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
 * @details CEC1302 register address definitions.
 */

#ifndef _MCU_REG_ADDRESSES_H_
#define _MCU_REG_ADDRESSES_H_

// REGISTER DEFINITIONS
#define PCR_BASE_ADDRESS (0x40080100UL)
#define EC_REG_BANK_BASE_ADDRESS (0x4000FC00UL)
#define ECIA_BASE_ADDRESS (0x4000C000UL)
#define GPIO_BASE_ADDRESS (0x40081000UL)
#define UART0_BASE_ADDRESS (0x400F1C00UL)
#define ADC0_BASE_ADDRESS (0x40007C00UL)
#define PWM0_BASE_ADDRESS (0x40005800UL)
#define PWM1_BASE_ADDRESS (0x40005810UL)
#define PWM2_BASE_ADDRESS (0x40005820UL)
#define PWM3_BASE_ADDRESS (0x40005830UL)
#define SPI0_BASE_ADDRESS (0x40009400UL)
#define SPI1_BASE_ADDRESS (0x40009480UL)
#define SMB0_BASE_ADDRESS (0x40001800UL)
#define SMB1_BASE_ADDRESS (0x4000AC00UL)
#define SMB2_BASE_ADDRESS (0x4000B000UL)
#define SMB3_BASE_ADDRESS (0x4000B400UL)
// EOF REGISTER DEFINITIONS

#endif // _MCU_REG_ADDRESSES_H_
// ------------------------------------------------------------------------- END
