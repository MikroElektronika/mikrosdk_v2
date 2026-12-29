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
 * @file  hal_ll_gpio_constants.h
 * @brief GPIO pin configuration constants.
 */

#ifndef _HAL_LL_GPIO_CONSTANTS_H_
#define _HAL_LL_GPIO_CONSTANTS_H_

#ifdef __cplusplus
extern "C"{
#endif

#define GPIO_CFG_MODE_INPUT      (0x0UL)
#define GPIO_CFG_MODE_OUTPUT     (0x1UL)
#define GPIO_CFG_PULL_UP         (0x2UL)
#define GPIO_CFG_PULL_DOWN       (0x4UL)

#define GPIO_CFG_DIGITAL_OUTPUT  ( GPIO_CFG_MODE_OUTPUT )
#define GPIO_CFG_DIGITAL_INPUT   ( GPIO_CFG_MODE_INPUT )

// Pin function, value of the PxSEL1:PxSEL0 bits.
#define GPIO_AF_GPIO             (0)
#define GPIO_AF_PRIMARY          (1)
#define GPIO_AF_SECONDARY        (2)
#define GPIO_AF_ANALOG           (3)

#define GPIO_PIN_NAME_MASK       (0xFFUL)
#define GPIO_AF_MASK             (0x0FUL)

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_GPIO_CONSTANTS_H_
// ------------------------------------------------------------------------- END
