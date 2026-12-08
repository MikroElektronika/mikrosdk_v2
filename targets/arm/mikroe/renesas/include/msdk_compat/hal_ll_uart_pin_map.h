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
 * @file  hal_ll_uart_pin_map.h (compat redirect, Renesas RA)
 * @brief Selects the UART pin-map variant from MSDK_IMPL_UART_PIN_MAP.
 *
 * The CMake build put one of hal_ll_uart_pin_map/implementation_N on the
 * include path; both folders hold a file with this name. The
 * header-configured build includes this redirect instead.
 */

#ifndef MSDK_COMPAT_RENESAS_HAL_LL_UART_PIN_MAP_H
#define MSDK_COMPAT_RENESAS_HAL_LL_UART_PIN_MAP_H

#include "msdk_config.h"

#if (MSDK_IMPL_UART_PIN_MAP == 1)
#include "../uart/hal_ll_uart_pin_map/implementation_1/hal_ll_uart_pin_map.h"
#elif (MSDK_IMPL_UART_PIN_MAP == 2)
#include "../uart/hal_ll_uart_pin_map/implementation_2/hal_ll_uart_pin_map.h"
#else
#error "MSDK_IMPL_UART_PIN_MAP must be 1 or 2 for Renesas RA."
#endif

#endif /* MSDK_COMPAT_RENESAS_HAL_LL_UART_PIN_MAP_H */
// ------------------------------------------------------------------------- END
