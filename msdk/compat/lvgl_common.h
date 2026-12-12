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
 * @file  lvgl_common.h (compat redirect)
 * @brief Redirects to the LVGL display routines of the selected display.
 *
 * The CMake build puts the folder that fits the display (ili9341, ssd1963 or
 * st7789) on the include path. In the header-configured build this file is
 * found instead, and forwards to the one MSDK_CFG_TFT_BOARD selects.
 * It is only on the include path of the header-configured build.
 */

#ifndef MSDK_COMPAT_LVGL_COMMON_H
#define MSDK_COMPAT_LVGL_COMMON_H

#include "msdk_config.h"

#if (MSDK_DISPLAY_TFT7 == 1)
#include "components/tft7/common/ili9341/include/lvgl_common.h"
#elif (MSDK_DISPLAY_TFT8 == 1)
#include "components/tft8/common/ssd1963/include/lvgl_common.h"
#elif (MSDK_DISPLAY_IPS == 1)
#include "components/ips/common/st7789/include/lvgl_common.h"
#else
#error "lvgl_common.h: no display is selected (MSDK_CFG_TFT_BOARD)."
#endif

#endif /* MSDK_COMPAT_LVGL_COMMON_H */
// ------------------------------------------------------------------------- END
