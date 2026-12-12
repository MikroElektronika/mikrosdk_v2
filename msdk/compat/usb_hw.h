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
 * @file  usb_hw.h
 * @brief USB clock, power and pin setup of the selected MCU.
 *
 * Replaces the per-MCU include folders middleware/hw/hw_usb/include/...: the
 * MCU profile names the header.
 */

#ifndef MSDK_COMPAT_USB_HW_H
#define MSDK_COMPAT_USB_HW_H

#include "msdk_config.h"

#if (MSDK_MCU_HAS_USB != 1)
#error "usb_hw.h: the selected MCU has no supported USB port (MSDK_MCU_HAS_USB)."
#endif

/* The headers use both without including them. */
#include <stdbool.h>
#include <stdint.h>

/* GD32VF103: the crystal of the board. The header has its own switch for the
 * MCU card with 25 MHz, which the CMake build set for that card. */
#if (MSDK_USB_HXTAL_HZ == 25000000)
#ifndef MCU_CARD_FOR_RISC_V
#define MCU_CARD_FOR_RISC_V
#endif
#elif (MSDK_USB_HXTAL_HZ != 0) && !defined(HXTAL_VALUE)
#define HXTAL_VALUE ((uint32_t)MSDK_USB_HXTAL_HZ)
#endif

/* TinyUSB's Kinetis and TIVA drivers call __NOP() of CMSIS, which mcu.h of
 * these two vendors does not include. */
#if ((MSDK_MCU_VENDOR_NXP == 1) || (MSDK_MCU_VENDOR_TIVA == 1)) && !defined(__NOP)
#define __NOP() __asm volatile ("nop")
#endif

#include MSDK_USB_HW_HEADER

#endif /* MSDK_COMPAT_USB_HW_H */
// ------------------------------------------------------------------------- END
