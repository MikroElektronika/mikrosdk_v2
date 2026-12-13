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
 * @file  lv_conf.h (compat redirect)
 * @brief LVGL configuration of the selected MCU.
 *
 * Every LVGL file includes it. As in thirdparty/lvgl/CMakeLists.txt, MCUs with
 * at least 512 KB of flash and 128 KB of RAM get the heavy configuration and
 * the others the light one, which has fewer widgets.
 *
 * A project with its own configuration names it in msdk_user_config.h:
 *     #define MSDK_CFG_LVGL_CONF_HEADER "my_lv_conf.h"
 * Start from a copy of thirdparty/lvgl/lv_conf/heavy/lv_conf.h or light/lv_conf.h.
 */

#ifndef MSDK_COMPAT_LV_CONF_H
#define MSDK_COMPAT_LV_CONF_H

/* msdk_config.h defines mikroC's memory qualifier "code" as empty, but LVGL
 * names variables so. LVGL's own files do without it; a file that included the
 * SDK first keeps it, and mikrosdk.h brings it back. */
#ifndef MSDK_CONFIG_H
#include "msdk_config.h"
#if (MSDK_COMPILER_MIKROC == 0)
#undef code
#endif
#endif

#if defined(MSDK_CFG_LVGL_CONF_HEADER)
#include MSDK_CFG_LVGL_CONF_HEADER
#elif (MSDK_MCU_FLASH_SIZE >= 524288UL) && (MSDK_MCU_RAM_SIZE >= 131072UL)
#include "thirdparty/lvgl/lv_conf/heavy/lv_conf.h"
#else
#include "thirdparty/lvgl/lv_conf/light/lv_conf.h"
#endif

#endif /* MSDK_COMPAT_LV_CONF_H */
// ------------------------------------------------------------------------- END
