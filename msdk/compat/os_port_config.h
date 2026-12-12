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
 * @file  os_port_config.h
 * @brief CycloneTCP settings the CMake build passes as definitions.
 *
 * Every CycloneTCP file includes os_port_config.h first, so this file comes
 * before thirdparty/ethernet/cyclonetcp/config on the include path, adds the
 * definitions of cmake/ethUtils.cmake and then includes the one in that folder.
 */

#ifndef MSDK_COMPAT_OS_PORT_CONFIG_H
#define MSDK_COMPAT_OS_PORT_CONFIG_H

#include "msdk_config.h"

#if (MSDK_MCU_HAS_ETH != 1)
#error "os_port_config.h: the selected MCU has no supported Ethernet MAC (MSDK_MCU_HAS_ETH)."
#endif

#ifndef __PROJECT_MIKROSDK_MIKROE__
#define __PROJECT_MIKROSDK_MIKROE__ 1
#endif

/* CycloneTCP is under the GPL, or a commercial license from Oryx Embedded. */
#ifndef GPL_LICENSE_TERMS_ACCEPTED
#define GPL_LICENSE_TERMS_ACCEPTED 1
#endif

/* No operating system, and no file system in CycloneTCP. */
#ifndef NET_RTOS_SUPPORT
#define NET_RTOS_SUPPORT DISABLED
#endif
#define FsFile void
#define FsDir  void

/* Names the vendor headers test. The profile defines the device's own name
 * (STM32F407xx, CPU_MK64FN1M0VLL12, PART_TM4C129XNCZAD). */
#if (MSDK_ETH_STM32_FAMILY == 1)
#define STM32F1 1
#elif (MSDK_ETH_STM32_FAMILY == 2)
#define STM32F2 1
#elif (MSDK_ETH_STM32_FAMILY == 4)
#define STM32F4 1
#elif (MSDK_ETH_STM32_FAMILY == 7)
#define STM32F7 1
#elif (MSDK_MCU_VENDOR_TIVA == 1)
#define CLASS_IS_TM4C129 1
#endif

/* The PHY chip on the board, or else on the MCU card. NULL: the user names one. */
#ifndef ETHERNET_PHY_CHIP
#if defined(MSDK_BOARD_ETH_PHY)
#define ETHERNET_PHY_CHIP &MSDK_BOARD_ETH_PHY
#elif defined(MSDK_MCU_CARD_ETH_PHY)
#define ETHERNET_PHY_CHIP &MSDK_MCU_CARD_ETH_PHY
#else
#define ETHERNET_PHY_CHIP NULL
#endif
#endif

#include "thirdparty/ethernet/cyclonetcp/config/os_port_config.h"

#endif /* MSDK_COMPAT_OS_PORT_CONFIG_H */
// ------------------------------------------------------------------------- END
