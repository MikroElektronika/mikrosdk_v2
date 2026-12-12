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
 * @file  hal_ll_core_macros.h (compat redirect, dsPIC/PIC24 core)
 * @brief The dsPIC core's UART interrupt control macros, from the MCU profile.
 *
 * The CMake build writes core/include/hal_ll_core_macros.h at configure
 * time (cmake/dsPicUtils.cmake), with values that depend on the device.
 * The MCU profile already defines the same macros, so in the
 * header-configured build this file only checks that they are there.
 * It is only on the include path of the header-configured build.
 */

#ifndef MSDK_COMPAT_DSPIC_HAL_LL_CORE_MACROS_H
#define MSDK_COMPAT_DSPIC_HAL_LL_CORE_MACROS_H

#include "msdk_config.h"

#ifndef UART1_INTERRUPT_CONTROL_BIT_TX
#error "The MCU profile does not define the dsPIC core macros (UART1_INTERRUPT_CONTROL_BIT_TX)."
#endif

#endif /* MSDK_COMPAT_DSPIC_HAL_LL_CORE_MACROS_H */
// ------------------------------------------------------------------------- END
