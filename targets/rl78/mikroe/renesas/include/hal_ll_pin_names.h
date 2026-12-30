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
 * @brief Header file containing symbolic pin name definitions.
 */

#ifndef HAL_LL_PIN_NAMES_H_
#define HAL_LL_PIN_NAMES_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "mcu_definitions.h"
#include "hal_ll_target_names.h"

#define GPIO_FEATURE_8BIT_PORT

// PORT 0
#ifdef P00_CN
#define GPIO_P00 (0x00)
#endif
#ifdef P01_CN
#define GPIO_P01 (0x01)
#endif
#ifdef P02_CN
#define GPIO_P02 (0x02)
#endif
#ifdef P03_CN
#define GPIO_P03 (0x03)
#endif
#ifdef P04_CN
#define GPIO_P04 (0x04)
#endif
#ifdef P05_CN
#define GPIO_P05 (0x05)
#endif
#ifdef P06_CN
#define GPIO_P06 (0x06)
#endif
#ifdef P07_CN
#define GPIO_P07 (0x07)
#endif

// PORT 1
#ifdef P10_CN
#define GPIO_P10 (0x10)
#endif
#ifdef P11_CN
#define GPIO_P11 (0x11)
#endif
#ifdef P12_CN
#define GPIO_P12 (0x12)
#endif
#ifdef P13_CN
#define GPIO_P13 (0x13)
#endif
#ifdef P14_CN
#define GPIO_P14 (0x14)
#endif
#ifdef P15_CN
#define GPIO_P15 (0x15)
#endif
#ifdef P16_CN
#define GPIO_P16 (0x16)
#endif
#ifdef P17_CN
#define GPIO_P17 (0x17)
#endif

// PORT 2
#ifdef P20_CN
#define GPIO_P20 (0x20)
#endif
#ifdef P21_CN
#define GPIO_P21 (0x21)
#endif
#ifdef P22_CN
#define GPIO_P22 (0x22)
#endif
#ifdef P23_CN
#define GPIO_P23 (0x23)
#endif
#ifdef P24_CN
#define GPIO_P24 (0x24)
#endif
#ifdef P25_CN
#define GPIO_P25 (0x25)
#endif
#ifdef P26_CN
#define GPIO_P26 (0x26)
#endif
#ifdef P27_CN
#define GPIO_P27 (0x27)
#endif

// PORT 3
#ifdef P30_CN
#define GPIO_P30 (0x30)
#endif
#ifdef P31_CN
#define GPIO_P31 (0x31)
#endif
#ifdef P32_CN
#define GPIO_P32 (0x32)
#endif
#ifdef P33_CN
#define GPIO_P33 (0x33)
#endif
#ifdef P34_CN
#define GPIO_P34 (0x34)
#endif
#ifdef P35_CN
#define GPIO_P35 (0x35)
#endif
#ifdef P36_CN
#define GPIO_P36 (0x36)
#endif
#ifdef P37_CN
#define GPIO_P37 (0x37)
#endif

// PORT 4
#ifdef P40_CN
#define GPIO_P40 (0x40)
#endif
#ifdef P41_CN
#define GPIO_P41 (0x41)
#endif
#ifdef P42_CN
#define GPIO_P42 (0x42)
#endif
#ifdef P43_CN
#define GPIO_P43 (0x43)
#endif
#ifdef P44_CN
#define GPIO_P44 (0x44)
#endif
#ifdef P45_CN
#define GPIO_P45 (0x45)
#endif
#ifdef P46_CN
#define GPIO_P46 (0x46)
#endif
#ifdef P47_CN
#define GPIO_P47 (0x47)
#endif

// PORT 5
#ifdef P50_CN
#define GPIO_P50 (0x50)
#endif
#ifdef P51_CN
#define GPIO_P51 (0x51)
#endif
#ifdef P52_CN
#define GPIO_P52 (0x52)
#endif
#ifdef P53_CN
#define GPIO_P53 (0x53)
#endif
#ifdef P54_CN
#define GPIO_P54 (0x54)
#endif
#ifdef P55_CN
#define GPIO_P55 (0x55)
#endif
#ifdef P56_CN
#define GPIO_P56 (0x56)
#endif
#ifdef P57_CN
#define GPIO_P57 (0x57)
#endif

// PORT 6
#ifdef P60_CN
#define GPIO_P60 (0x60)
#endif
#ifdef P61_CN
#define GPIO_P61 (0x61)
#endif
#ifdef P62_CN
#define GPIO_P62 (0x62)
#endif
#ifdef P63_CN
#define GPIO_P63 (0x63)
#endif
#ifdef P64_CN
#define GPIO_P64 (0x64)
#endif
#ifdef P65_CN
#define GPIO_P65 (0x65)
#endif
#ifdef P66_CN
#define GPIO_P66 (0x66)
#endif
#ifdef P67_CN
#define GPIO_P67 (0x67)
#endif

// PORT 7
#ifdef P70_CN
#define GPIO_P70 (0x70)
#endif
#ifdef P71_CN
#define GPIO_P71 (0x71)
#endif
#ifdef P72_CN
#define GPIO_P72 (0x72)
#endif
#ifdef P73_CN
#define GPIO_P73 (0x73)
#endif
#ifdef P74_CN
#define GPIO_P74 (0x74)
#endif
#ifdef P75_CN
#define GPIO_P75 (0x75)
#endif
#ifdef P76_CN
#define GPIO_P76 (0x76)
#endif
#ifdef P77_CN
#define GPIO_P77 (0x77)
#endif

// PORT 8
#ifdef P80_CN
#define GPIO_P80 (0x80)
#endif
#ifdef P81_CN
#define GPIO_P81 (0x81)
#endif
#ifdef P82_CN
#define GPIO_P82 (0x82)
#endif
#ifdef P83_CN
#define GPIO_P83 (0x83)
#endif
#ifdef P84_CN
#define GPIO_P84 (0x84)
#endif
#ifdef P85_CN
#define GPIO_P85 (0x85)
#endif
#ifdef P86_CN
#define GPIO_P86 (0x86)
#endif
#ifdef P87_CN
#define GPIO_P87 (0x87)
#endif

// PORT 9
#ifdef P90_CN
#define GPIO_P90 (0x90)
#endif
#ifdef P91_CN
#define GPIO_P91 (0x91)
#endif
#ifdef P92_CN
#define GPIO_P92 (0x92)
#endif
#ifdef P93_CN
#define GPIO_P93 (0x93)
#endif
#ifdef P94_CN
#define GPIO_P94 (0x94)
#endif
#ifdef P95_CN
#define GPIO_P95 (0x95)
#endif
#ifdef P96_CN
#define GPIO_P96 (0x96)
#endif
#ifdef P97_CN
#define GPIO_P97 (0x97)
#endif

// PORT 10
#ifdef P100_CN
#define GPIO_P100 (0xA0)
#endif
#ifdef P101_CN
#define GPIO_P101 (0xA1)
#endif
#ifdef P102_CN
#define GPIO_P102 (0xA2)
#endif
#ifdef P103_CN
#define GPIO_P103 (0xA3)
#endif
#ifdef P104_CN
#define GPIO_P104 (0xA4)
#endif
#ifdef P105_CN
#define GPIO_P105 (0xA5)
#endif
#ifdef P106_CN
#define GPIO_P106 (0xA6)
#endif
#ifdef P107_CN
#define GPIO_P107 (0xA7)
#endif

// PORT 11
#ifdef P110_CN
#define GPIO_P110 (0xB0)
#endif
#ifdef P111_CN
#define GPIO_P111 (0xB1)
#endif
#ifdef P112_CN
#define GPIO_P112 (0xB2)
#endif
#ifdef P113_CN
#define GPIO_P113 (0xB3)
#endif
#ifdef P114_CN
#define GPIO_P114 (0xB4)
#endif
#ifdef P115_CN
#define GPIO_P115 (0xB5)
#endif
#ifdef P116_CN
#define GPIO_P116 (0xB6)
#endif
#ifdef P117_CN
#define GPIO_P117 (0xB7)
#endif

// PORT 12
#ifdef P120_CN
#define GPIO_P120 (0xC0)
#endif
#ifdef P121_CN
#define GPIO_P121 (0xC1)
#endif
#ifdef P122_CN
#define GPIO_P122 (0xC2)
#endif
#ifdef P123_CN
#define GPIO_P123 (0xC3)
#endif
#ifdef P124_CN
#define GPIO_P124 (0xC4)
#endif
#ifdef P125_CN
#define GPIO_P125 (0xC5)
#endif
#ifdef P126_CN
#define GPIO_P126 (0xC6)
#endif
#ifdef P127_CN
#define GPIO_P127 (0xC7)
#endif

// PORT 13
#ifdef P130_CN
#define GPIO_P130 (0xD0)
#endif
#ifdef P131_CN
#define GPIO_P131 (0xD1)
#endif
#ifdef P132_CN
#define GPIO_P132 (0xD2)
#endif
#ifdef P133_CN
#define GPIO_P133 (0xD3)
#endif
#ifdef P134_CN
#define GPIO_P134 (0xD4)
#endif
#ifdef P135_CN
#define GPIO_P135 (0xD5)
#endif
#ifdef P136_CN
#define GPIO_P136 (0xD6)
#endif
#ifdef P137_CN
#define GPIO_P137 (0xD7)
#endif

// PORT 14
#ifdef P140_CN
#define GPIO_P140 (0xE0)
#endif
#ifdef P141_CN
#define GPIO_P141 (0xE1)
#endif
#ifdef P142_CN
#define GPIO_P142 (0xE2)
#endif
#ifdef P143_CN
#define GPIO_P143 (0xE3)
#endif
#ifdef P144_CN
#define GPIO_P144 (0xE4)
#endif
#ifdef P145_CN
#define GPIO_P145 (0xE5)
#endif
#ifdef P146_CN
#define GPIO_P146 (0xE6)
#endif
#ifdef P147_CN
#define GPIO_P147 (0xE7)
#endif

// PORT 15
#ifdef P150_CN
#define GPIO_P150 (0xF0)
#endif
#ifdef P151_CN
#define GPIO_P151 (0xF1)
#endif
#ifdef P152_CN
#define GPIO_P152 (0xF2)
#endif
#ifdef P153_CN
#define GPIO_P153 (0xF3)
#endif
#ifdef P154_CN
#define GPIO_P154 (0xF4)
#endif
#ifdef P155_CN
#define GPIO_P155 (0xF5)
#endif
#ifdef P156_CN
#define GPIO_P156 (0xF6)
#endif
#ifdef P157_CN
#define GPIO_P157 (0xF7)
#endif

#define GPIO_PIN_0 (0x00)
#define PIN_0 GPIO_PIN_0 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_0!
#define GPIO_PIN_1 (0x01)
#define PIN_1 GPIO_PIN_1 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_1!
#define GPIO_PIN_2 (0x02)
#define PIN_2 GPIO_PIN_2 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_2!
#define GPIO_PIN_3 (0x03)
#define PIN_3 GPIO_PIN_3 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_3!
#define GPIO_PIN_4 (0x04)
#define PIN_4 GPIO_PIN_4 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_4!
#define GPIO_PIN_5 (0x05)
#define PIN_5 GPIO_PIN_5 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_5!
#define GPIO_PIN_6 (0x06)
#define PIN_6 GPIO_PIN_6 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_6!
#define GPIO_PIN_7 (0x07)
#define PIN_7 GPIO_PIN_7 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PIN_7!

#ifdef PORT_0_CN
#define GPIO_PORT_0 (0x00)
#define PORT_0 GPIO_PORT_0 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_0!
#endif
#ifdef PORT_1_CN
#define GPIO_PORT_1 (0x01)
#define PORT_1 GPIO_PORT_1 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_1!
#endif
#ifdef PORT_2_CN
#define GPIO_PORT_2 (0x02)
#define PORT_2 GPIO_PORT_2 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_2!
#endif
#ifdef PORT_3_CN
#define GPIO_PORT_3 (0x03)
#define PORT_3 GPIO_PORT_3 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_3!
#endif
#ifdef PORT_4_CN
#define GPIO_PORT_4 (0x04)
#define PORT_4 GPIO_PORT_4 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_4!
#endif
#ifdef PORT_5_CN
#define GPIO_PORT_5 (0x05)
#define PORT_5 GPIO_PORT_5 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_5!
#endif
#ifdef PORT_6_CN
#define GPIO_PORT_6 (0x06)
#define PORT_6 GPIO_PORT_6 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_6!
#endif
#ifdef PORT_7_CN
#define GPIO_PORT_7 (0x07)
#define PORT_7 GPIO_PORT_7 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_7!
#endif
#ifdef PORT_8_CN
#define GPIO_PORT_8 (0x08)
#define PORT_8 GPIO_PORT_8 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_8!
#endif
#ifdef PORT_9_CN
#define GPIO_PORT_9 (0x09)
#define PORT_9 GPIO_PORT_9 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_9!
#endif
#ifdef PORT_10_CN
#define GPIO_PORT_10 (0x0A)
#define PORT_10 GPIO_PORT_10 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_10!
#endif
#ifdef PORT_11_CN
#define GPIO_PORT_11 (0x0B)
#define PORT_11 GPIO_PORT_11 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_11!
#endif
#ifdef PORT_12_CN
#define GPIO_PORT_12 (0x0C)
#define PORT_12 GPIO_PORT_12 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_12!
#endif
#ifdef PORT_13_CN
#define GPIO_PORT_13 (0x0D)
#define PORT_13 GPIO_PORT_13 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_13!
#endif
#ifdef PORT_14_CN
#define GPIO_PORT_14 (0x0E)
#define PORT_14 GPIO_PORT_14 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_14!
#endif
#ifdef PORT_15_CN
#define GPIO_PORT_15 (0x0F)
#define PORT_15 GPIO_PORT_15 // Notice: Will be removed in one of the upcoming releases. Use GPIO_PORT_15!
#endif

#ifdef __cplusplus
}
#endif

#endif // _HAL_PIN_NAMES_H_
// ------------------------------------------------------------------------- END
