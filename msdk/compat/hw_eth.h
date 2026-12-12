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
 * @file  hw_eth.h
 * @brief Ethernet clock and pin setup of the selected MCU and board.
 *
 * Replaces the per-MCU include folders middleware/hw/hw_eth/include/...: the
 * MCU profile names the header, and a board that wires its PHY chip
 * differently names another one.
 *
 * Include it in exactly one file of the project, as today: it defines the
 * function that CycloneTCP's driver calls to set up the pins. Without it, or
 * on another board, write that function yourself. That is why mikrosdk.h does
 * not include it.
 */

#ifndef MSDK_COMPAT_HW_ETH_H
#define MSDK_COMPAT_HW_ETH_H

#include "os_port_config.h"

#if defined(MSDK_BOARD_ETH_HW_HEADER)
#include MSDK_BOARD_ETH_HW_HEADER
#else
#include MSDK_ETH_HW_HEADER
#endif

#endif /* MSDK_COMPAT_HW_ETH_H */
// ------------------------------------------------------------------------- END
