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
 * @file  hal_ll_pin_names.h
 * @brief GPIO pin names for the MSP432P4 family.
 * @details Pins are named GPIO_P<port>_<bit>, e.g. GPIO_P10_4 is P10.4.
 */

#ifndef _HAL_LL_PIN_NAMES_H_
#define _HAL_LL_PIN_NAMES_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "mcu_definitions.h"
#include "hal_ll_target_names.h"

#define GPIO_FEATURE_8BIT_PORT

#ifdef __PORT_1_CN
#define GPIO_FEATURE_GROUP_1
#endif
#ifdef __PORT_2_CN
#define GPIO_FEATURE_GROUP_2
#endif
#ifdef __PORT_3_CN
#define GPIO_FEATURE_GROUP_3
#endif
#ifdef __PORT_4_CN
#define GPIO_FEATURE_GROUP_4
#endif
#ifdef __PORT_5_CN
#define GPIO_FEATURE_GROUP_5
#endif
#ifdef __PORT_6_CN
#define GPIO_FEATURE_GROUP_6
#endif
#ifdef __PORT_7_CN
#define GPIO_FEATURE_GROUP_7
#endif
#ifdef __PORT_8_CN
#define GPIO_FEATURE_GROUP_8
#endif
#ifdef __PORT_9_CN
#define GPIO_FEATURE_GROUP_9
#endif
#ifdef __PORT_10_CN
#define GPIO_FEATURE_GROUP_10
#endif
#ifdef __PORT_J_CN
#define GPIO_FEATURE_GROUP_11
#endif

#ifdef __P1_0_CN
#define GPIO_P1_0 (0x00)
#endif
#ifdef __P1_1_CN
#define GPIO_P1_1 (0x01)
#endif
#ifdef __P1_2_CN
#define GPIO_P1_2 (0x02)
#endif
#ifdef __P1_3_CN
#define GPIO_P1_3 (0x03)
#endif
#ifdef __P1_4_CN
#define GPIO_P1_4 (0x04)
#endif
#ifdef __P1_5_CN
#define GPIO_P1_5 (0x05)
#endif
#ifdef __P1_6_CN
#define GPIO_P1_6 (0x06)
#endif
#ifdef __P1_7_CN
#define GPIO_P1_7 (0x07)
#endif
#ifdef __P2_0_CN
#define GPIO_P2_0 (0x08)
#endif
#ifdef __P2_1_CN
#define GPIO_P2_1 (0x09)
#endif
#ifdef __P2_2_CN
#define GPIO_P2_2 (0x0A)
#endif
#ifdef __P2_3_CN
#define GPIO_P2_3 (0x0B)
#endif
#ifdef __P2_4_CN
#define GPIO_P2_4 (0x0C)
#endif
#ifdef __P2_5_CN
#define GPIO_P2_5 (0x0D)
#endif
#ifdef __P2_6_CN
#define GPIO_P2_6 (0x0E)
#endif
#ifdef __P2_7_CN
#define GPIO_P2_7 (0x0F)
#endif
#ifdef __P3_0_CN
#define GPIO_P3_0 (0x10)
#endif
#ifdef __P3_1_CN
#define GPIO_P3_1 (0x11)
#endif
#ifdef __P3_2_CN
#define GPIO_P3_2 (0x12)
#endif
#ifdef __P3_3_CN
#define GPIO_P3_3 (0x13)
#endif
#ifdef __P3_4_CN
#define GPIO_P3_4 (0x14)
#endif
#ifdef __P3_5_CN
#define GPIO_P3_5 (0x15)
#endif
#ifdef __P3_6_CN
#define GPIO_P3_6 (0x16)
#endif
#ifdef __P3_7_CN
#define GPIO_P3_7 (0x17)
#endif
#ifdef __P4_0_CN
#define GPIO_P4_0 (0x18)
#endif
#ifdef __P4_1_CN
#define GPIO_P4_1 (0x19)
#endif
#ifdef __P4_2_CN
#define GPIO_P4_2 (0x1A)
#endif
#ifdef __P4_3_CN
#define GPIO_P4_3 (0x1B)
#endif
#ifdef __P4_4_CN
#define GPIO_P4_4 (0x1C)
#endif
#ifdef __P4_5_CN
#define GPIO_P4_5 (0x1D)
#endif
#ifdef __P4_6_CN
#define GPIO_P4_6 (0x1E)
#endif
#ifdef __P4_7_CN
#define GPIO_P4_7 (0x1F)
#endif
#ifdef __P5_0_CN
#define GPIO_P5_0 (0x20)
#endif
#ifdef __P5_1_CN
#define GPIO_P5_1 (0x21)
#endif
#ifdef __P5_2_CN
#define GPIO_P5_2 (0x22)
#endif
#ifdef __P5_3_CN
#define GPIO_P5_3 (0x23)
#endif
#ifdef __P5_4_CN
#define GPIO_P5_4 (0x24)
#endif
#ifdef __P5_5_CN
#define GPIO_P5_5 (0x25)
#endif
#ifdef __P5_6_CN
#define GPIO_P5_6 (0x26)
#endif
#ifdef __P5_7_CN
#define GPIO_P5_7 (0x27)
#endif
#ifdef __P6_0_CN
#define GPIO_P6_0 (0x28)
#endif
#ifdef __P6_1_CN
#define GPIO_P6_1 (0x29)
#endif
#ifdef __P6_2_CN
#define GPIO_P6_2 (0x2A)
#endif
#ifdef __P6_3_CN
#define GPIO_P6_3 (0x2B)
#endif
#ifdef __P6_4_CN
#define GPIO_P6_4 (0x2C)
#endif
#ifdef __P6_5_CN
#define GPIO_P6_5 (0x2D)
#endif
#ifdef __P6_6_CN
#define GPIO_P6_6 (0x2E)
#endif
#ifdef __P6_7_CN
#define GPIO_P6_7 (0x2F)
#endif
#ifdef __P7_0_CN
#define GPIO_P7_0 (0x30)
#endif
#ifdef __P7_1_CN
#define GPIO_P7_1 (0x31)
#endif
#ifdef __P7_2_CN
#define GPIO_P7_2 (0x32)
#endif
#ifdef __P7_3_CN
#define GPIO_P7_3 (0x33)
#endif
#ifdef __P7_4_CN
#define GPIO_P7_4 (0x34)
#endif
#ifdef __P7_5_CN
#define GPIO_P7_5 (0x35)
#endif
#ifdef __P7_6_CN
#define GPIO_P7_6 (0x36)
#endif
#ifdef __P7_7_CN
#define GPIO_P7_7 (0x37)
#endif
#ifdef __P8_0_CN
#define GPIO_P8_0 (0x38)
#endif
#ifdef __P8_1_CN
#define GPIO_P8_1 (0x39)
#endif
#ifdef __P8_2_CN
#define GPIO_P8_2 (0x3A)
#endif
#ifdef __P8_3_CN
#define GPIO_P8_3 (0x3B)
#endif
#ifdef __P8_4_CN
#define GPIO_P8_4 (0x3C)
#endif
#ifdef __P8_5_CN
#define GPIO_P8_5 (0x3D)
#endif
#ifdef __P8_6_CN
#define GPIO_P8_6 (0x3E)
#endif
#ifdef __P8_7_CN
#define GPIO_P8_7 (0x3F)
#endif
#ifdef __P9_0_CN
#define GPIO_P9_0 (0x40)
#endif
#ifdef __P9_1_CN
#define GPIO_P9_1 (0x41)
#endif
#ifdef __P9_2_CN
#define GPIO_P9_2 (0x42)
#endif
#ifdef __P9_3_CN
#define GPIO_P9_3 (0x43)
#endif
#ifdef __P9_4_CN
#define GPIO_P9_4 (0x44)
#endif
#ifdef __P9_5_CN
#define GPIO_P9_5 (0x45)
#endif
#ifdef __P9_6_CN
#define GPIO_P9_6 (0x46)
#endif
#ifdef __P9_7_CN
#define GPIO_P9_7 (0x47)
#endif
#ifdef __P10_0_CN
#define GPIO_P10_0 (0x48)
#endif
#ifdef __P10_1_CN
#define GPIO_P10_1 (0x49)
#endif
#ifdef __P10_2_CN
#define GPIO_P10_2 (0x4A)
#endif
#ifdef __P10_3_CN
#define GPIO_P10_3 (0x4B)
#endif
#ifdef __P10_4_CN
#define GPIO_P10_4 (0x4C)
#endif
#ifdef __P10_5_CN
#define GPIO_P10_5 (0x4D)
#endif
#ifdef __PJ_0_CN
#define GPIO_PJ_0 (0x50)
#endif
#ifdef __PJ_1_CN
#define GPIO_PJ_1 (0x51)
#endif
#ifdef __PJ_2_CN
#define GPIO_PJ_2 (0x52)
#endif
#ifdef __PJ_3_CN
#define GPIO_PJ_3 (0x53)
#endif
#ifdef __PJ_4_CN
#define GPIO_PJ_4 (0x54)
#endif
#ifdef __PJ_5_CN
#define GPIO_PJ_5 (0x55)
#endif

#ifdef __PORT_1_CN
#define GPIO_PORT_1 (0x00)
#endif
#ifdef __PORT_2_CN
#define GPIO_PORT_2 (0x01)
#endif
#ifdef __PORT_3_CN
#define GPIO_PORT_3 (0x02)
#endif
#ifdef __PORT_4_CN
#define GPIO_PORT_4 (0x03)
#endif
#ifdef __PORT_5_CN
#define GPIO_PORT_5 (0x04)
#endif
#ifdef __PORT_6_CN
#define GPIO_PORT_6 (0x05)
#endif
#ifdef __PORT_7_CN
#define GPIO_PORT_7 (0x06)
#endif
#ifdef __PORT_8_CN
#define GPIO_PORT_8 (0x07)
#endif
#ifdef __PORT_9_CN
#define GPIO_PORT_9 (0x08)
#endif
#ifdef __PORT_10_CN
#define GPIO_PORT_10 (0x09)
#endif
#ifdef __PORT_J_CN
#define GPIO_PORT_J (0x0A)
#endif

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_PIN_NAMES_H_
// ------------------------------------------------------------------------- END
