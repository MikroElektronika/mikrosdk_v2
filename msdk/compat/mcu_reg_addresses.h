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
 * @file  mcu_reg_addresses.h (compat redirect)
 * @brief Redirects to the selected MCU's mcu_reg_addresses.h.
 *
 * mcu_definitions.h includes "mcu_reg_addresses.h" by bare name, but the
 * file lives in a different folder. This redirect resolves it through the
 * path named by the MCU profile (MSDK_MCU_REG_ADDRESSES_HEADER), so the
 * ~3,600 per-MCU files need no change.
 */

#ifndef MSDK_COMPAT_MCU_REG_ADDRESSES_H
#define MSDK_COMPAT_MCU_REG_ADDRESSES_H

#include "msdk_config.h"

#ifndef MSDK_MCU_REG_ADDRESSES_HEADER
#error "The MCU profile does not define MSDK_MCU_REG_ADDRESSES_HEADER."
#endif
#include MSDK_MCU_REG_ADDRESSES_HEADER

#endif /* MSDK_COMPAT_MCU_REG_ADDRESSES_H */
// ------------------------------------------------------------------------- END
