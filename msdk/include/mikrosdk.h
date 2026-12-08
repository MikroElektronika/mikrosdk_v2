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
 * @file  mikrosdk.h
 * @brief mikroSDK main header: the only SDK header a project needs.
 *
 * Pulls in the configuration (see msdk_config.h) and the public API of
 * every module enabled with MSDK_CFG_USE_*. The selected board header,
 * named by MSDK_CFG_BOARD_HEADER, is included last.
 *
 * Configure the SDK in the project's config/msdk_user_config.h, not with
 * #define in main.c: a #define in main.c is only seen while compiling
 * main.c, not while compiling the SDK's own source files.
 */

#ifndef MIKROSDK_H
#define MIKROSDK_H

#include "msdk_config.h"

#if (MSDK_CFG_USE_GPIO == 1)
#include "drv_digital_out.h"
#include "drv_digital_in.h"
#endif

#if (MSDK_CFG_USE_UART == 1)
#include "drv_uart.h"
#endif

#if defined(MSDK_CFG_BOARD_HEADER)
#include MSDK_CFG_BOARD_HEADER
#endif

#endif /* MIKROSDK_H */
// ------------------------------------------------------------------------- END
