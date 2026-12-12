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
 * @file  eth_stm32_hal_rcc.c
 * @brief Selects ST's HAL file of the STM32 family, for CycloneTCP.
 *
 * The files of one family do not compile for another, so they cannot all be in
 * the file list. CycloneTCP's drivers and hw_eth.h use this HAL.
 */

#include "msdk_config.h"
#if (MSDK_LEGACY_CMAKE_BUILD == 1) || ((MSDK_CFG_USE_ETH == 1)) /* MSDK_SOURCE_GUARD */

#include "os_port_config.h"

/* ST's file calls flash macros of a HAL header that CycloneTCP leaves out, in
 * functions nothing here uses. CMake also lowers this error to a warning. */
#pragma GCC diagnostic ignored "-Wimplicit-function-declaration"

#if (MSDK_ETH_STM32_FAMILY == 1)
#include "thirdparty/ethernet/cyclonetcp/config/arm/st/f1xx/stm32f1xx_hal_rcc.c"
#elif (MSDK_ETH_STM32_FAMILY == 2)
#include "thirdparty/ethernet/cyclonetcp/config/arm/st/f2xx/stm32f2xx_hal_rcc.c"
#elif (MSDK_ETH_STM32_FAMILY == 4)
#include "thirdparty/ethernet/cyclonetcp/config/arm/st/f4xx/stm32f4xx_hal_rcc.c"
#elif (MSDK_ETH_STM32_FAMILY == 7)
#include "thirdparty/ethernet/cyclonetcp/config/arm/st/f7xx/stm32f7xx_hal_rcc.c"
#endif

#endif /* MSDK_SOURCE_GUARD */
// ------------------------------------------------------------------------- END
