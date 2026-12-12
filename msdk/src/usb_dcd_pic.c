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
 * @file  usb_dcd_pic.c
 * @brief Selects TinyUSB's device driver on PIC32MX and PIC24.
 *
 * TinyUSB has two drivers for these MCUs, which define the same functions and
 * test the same MCU option, so they cannot both be in the file list. The MCU
 * profile says which one to use. TinyUSB's other drivers select themselves.
 */

#include "msdk_config.h"
#if (MSDK_LEGACY_CMAKE_BUILD == 1) || ((MSDK_CFG_USE_USB == 1)) /* MSDK_SOURCE_GUARD */

#if (MSDK_USB_PIC32MX460_DRIVER == 1)
#include "thirdparty/usb/tinyusb/lib/portable/microchip/pic32mx460/dcd_pic32mx460.c"
#else
#include "thirdparty/usb/tinyusb/lib/portable/microchip/pic/dcd_pic.c"
#endif

#endif /* MSDK_SOURCE_GUARD */
// ------------------------------------------------------------------------- END
