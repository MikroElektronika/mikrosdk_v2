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
 * @details Pins are named GPIO_P<port><bit>, e.g. GPIO_P36 is P3.6 and GPIO_P104 is P10.4.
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

#ifdef __P10_CN
#define GPIO_P10 (0x00)
#endif
#ifdef __P11_CN
#define GPIO_P11 (0x01)
#endif
#ifdef __P12_CN
#define GPIO_P12 (0x02)
#endif
#ifdef __P13_CN
#define GPIO_P13 (0x03)
#endif
#ifdef __P14_CN
#define GPIO_P14 (0x04)
#endif
#ifdef __P15_CN
#define GPIO_P15 (0x05)
#endif
#ifdef __P16_CN
#define GPIO_P16 (0x06)
#endif
#ifdef __P17_CN
#define GPIO_P17 (0x07)
#endif
#ifdef __P20_CN
#define GPIO_P20 (0x08)
#endif
#ifdef __P21_CN
#define GPIO_P21 (0x09)
#endif
#ifdef __P22_CN
#define GPIO_P22 (0x0A)
#endif
#ifdef __P23_CN
#define GPIO_P23 (0x0B)
#endif
#ifdef __P24_CN
#define GPIO_P24 (0x0C)
#endif
#ifdef __P25_CN
#define GPIO_P25 (0x0D)
#endif
#ifdef __P26_CN
#define GPIO_P26 (0x0E)
#endif
#ifdef __P27_CN
#define GPIO_P27 (0x0F)
#endif
#ifdef __P30_CN
#define GPIO_P30 (0x10)
#endif
#ifdef __P31_CN
#define GPIO_P31 (0x11)
#endif
#ifdef __P32_CN
#define GPIO_P32 (0x12)
#endif
#ifdef __P33_CN
#define GPIO_P33 (0x13)
#endif
#ifdef __P34_CN
#define GPIO_P34 (0x14)
#endif
#ifdef __P35_CN
#define GPIO_P35 (0x15)
#endif
#ifdef __P36_CN
#define GPIO_P36 (0x16)
#endif
#ifdef __P37_CN
#define GPIO_P37 (0x17)
#endif
#ifdef __P40_CN
#define GPIO_P40 (0x18)
#endif
#ifdef __P41_CN
#define GPIO_P41 (0x19)
#endif
#ifdef __P42_CN
#define GPIO_P42 (0x1A)
#endif
#ifdef __P43_CN
#define GPIO_P43 (0x1B)
#endif
#ifdef __P44_CN
#define GPIO_P44 (0x1C)
#endif
#ifdef __P45_CN
#define GPIO_P45 (0x1D)
#endif
#ifdef __P46_CN
#define GPIO_P46 (0x1E)
#endif
#ifdef __P47_CN
#define GPIO_P47 (0x1F)
#endif
#ifdef __P50_CN
#define GPIO_P50 (0x20)
#endif
#ifdef __P51_CN
#define GPIO_P51 (0x21)
#endif
#ifdef __P52_CN
#define GPIO_P52 (0x22)
#endif
#ifdef __P53_CN
#define GPIO_P53 (0x23)
#endif
#ifdef __P54_CN
#define GPIO_P54 (0x24)
#endif
#ifdef __P55_CN
#define GPIO_P55 (0x25)
#endif
#ifdef __P56_CN
#define GPIO_P56 (0x26)
#endif
#ifdef __P57_CN
#define GPIO_P57 (0x27)
#endif
#ifdef __P60_CN
#define GPIO_P60 (0x28)
#endif
#ifdef __P61_CN
#define GPIO_P61 (0x29)
#endif
#ifdef __P62_CN
#define GPIO_P62 (0x2A)
#endif
#ifdef __P63_CN
#define GPIO_P63 (0x2B)
#endif
#ifdef __P64_CN
#define GPIO_P64 (0x2C)
#endif
#ifdef __P65_CN
#define GPIO_P65 (0x2D)
#endif
#ifdef __P66_CN
#define GPIO_P66 (0x2E)
#endif
#ifdef __P67_CN
#define GPIO_P67 (0x2F)
#endif
#ifdef __P70_CN
#define GPIO_P70 (0x30)
#endif
#ifdef __P71_CN
#define GPIO_P71 (0x31)
#endif
#ifdef __P72_CN
#define GPIO_P72 (0x32)
#endif
#ifdef __P73_CN
#define GPIO_P73 (0x33)
#endif
#ifdef __P74_CN
#define GPIO_P74 (0x34)
#endif
#ifdef __P75_CN
#define GPIO_P75 (0x35)
#endif
#ifdef __P76_CN
#define GPIO_P76 (0x36)
#endif
#ifdef __P77_CN
#define GPIO_P77 (0x37)
#endif
#ifdef __P80_CN
#define GPIO_P80 (0x38)
#endif
#ifdef __P81_CN
#define GPIO_P81 (0x39)
#endif
#ifdef __P82_CN
#define GPIO_P82 (0x3A)
#endif
#ifdef __P83_CN
#define GPIO_P83 (0x3B)
#endif
#ifdef __P84_CN
#define GPIO_P84 (0x3C)
#endif
#ifdef __P85_CN
#define GPIO_P85 (0x3D)
#endif
#ifdef __P86_CN
#define GPIO_P86 (0x3E)
#endif
#ifdef __P87_CN
#define GPIO_P87 (0x3F)
#endif
#ifdef __P90_CN
#define GPIO_P90 (0x40)
#endif
#ifdef __P91_CN
#define GPIO_P91 (0x41)
#endif
#ifdef __P92_CN
#define GPIO_P92 (0x42)
#endif
#ifdef __P93_CN
#define GPIO_P93 (0x43)
#endif
#ifdef __P94_CN
#define GPIO_P94 (0x44)
#endif
#ifdef __P95_CN
#define GPIO_P95 (0x45)
#endif
#ifdef __P96_CN
#define GPIO_P96 (0x46)
#endif
#ifdef __P97_CN
#define GPIO_P97 (0x47)
#endif
#ifdef __P100_CN
#define GPIO_P100 (0x48)
#endif
#ifdef __P101_CN
#define GPIO_P101 (0x49)
#endif
#ifdef __P102_CN
#define GPIO_P102 (0x4A)
#endif
#ifdef __P103_CN
#define GPIO_P103 (0x4B)
#endif
#ifdef __P104_CN
#define GPIO_P104 (0x4C)
#endif
#ifdef __P105_CN
#define GPIO_P105 (0x4D)
#endif
#ifdef __PJ0_CN
#define GPIO_PJ0 (0x50)
#endif
#ifdef __PJ1_CN
#define GPIO_PJ1 (0x51)
#endif
#ifdef __PJ2_CN
#define GPIO_PJ2 (0x52)
#endif
#ifdef __PJ3_CN
#define GPIO_PJ3 (0x53)
#endif
#ifdef __PJ4_CN
#define GPIO_PJ4 (0x54)
#endif
#ifdef __PJ5_CN
#define GPIO_PJ5 (0x55)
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
