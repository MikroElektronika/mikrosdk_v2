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
 * @details MSP432P401R register address definitions.
 */

#ifndef _MCU_REG_ADDRESSES_H_
#define _MCU_REG_ADDRESSES_H_

// REGISTER DEFINITIONS
#define EUSCI_A0_BASE_ADDRESS (0x40001000UL)
#define EUSCI_A1_BASE_ADDRESS (0x40001400UL)
#define EUSCI_A2_BASE_ADDRESS (0x40001800UL)
#define EUSCI_A3_BASE_ADDRESS (0x40001C00UL)
#define EUSCI_B0_BASE_ADDRESS (0x40002000UL)
#define EUSCI_B1_BASE_ADDRESS (0x40002400UL)
#define EUSCI_B2_BASE_ADDRESS (0x40002800UL)
#define EUSCI_B3_BASE_ADDRESS (0x40002C00UL)
#define TIMER_A0_BASE_ADDRESS (0x40000000UL)
#define TIMER_A1_BASE_ADDRESS (0x40000400UL)
#define TIMER_A2_BASE_ADDRESS (0x40000800UL)
#define TIMER_A3_BASE_ADDRESS (0x40000C00UL)
#define ADC14_BASE_ADDRESS (0x40012000UL)
#define DIO_BASE_ADDRESS (0x40004C00UL)
#define CS_CTL0_REG_ADDRESS (0x40010404UL)
#define CS_CTL1_REG_ADDRESS (0x40010408UL)
// EOF REGISTER DEFINITIONS

#endif // _MCU_REG_ADDRESSES_H_
// ------------------------------------------------------------------------- END
