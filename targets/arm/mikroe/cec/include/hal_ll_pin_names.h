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
 * @brief GPIO pin names for the CEC1302.
 * @details Names have the octal numbers from the datasheet, e.g. GPIO_P017 is GPIO017.
 * A port is a group of eight pins with the same first two digits, e.g.
 * GPIO_PORT_11 has pins GPIO110 to GPIO117.
 */

#ifndef _HAL_LL_PIN_NAMES_H_
#define _HAL_LL_PIN_NAMES_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "mcu_definitions.h"
#include "hal_ll_target_names.h"

#define GPIO_FEATURE_8BIT_PORT

#ifdef __P000_CN
#define GPIO_P000 (0)
#endif
#ifdef __P001_CN
#define GPIO_P001 (1)
#endif
#ifdef __P002_CN
#define GPIO_P002 (2)
#endif
#ifdef __P003_CN
#define GPIO_P003 (3)
#endif
#ifdef __P004_CN
#define GPIO_P004 (4)
#endif
#ifdef __P005_CN
#define GPIO_P005 (5)
#endif
#ifdef __P006_CN
#define GPIO_P006 (6)
#endif
#ifdef __P007_CN
#define GPIO_P007 (7)
#endif
#ifdef __P010_CN
#define GPIO_P010 (8)
#endif
#ifdef __P011_CN
#define GPIO_P011 (9)
#endif
#ifdef __P012_CN
#define GPIO_P012 (10)
#endif
#ifdef __P013_CN
#define GPIO_P013 (11)
#endif
#ifdef __P014_CN
#define GPIO_P014 (12)
#endif
#ifdef __P015_CN
#define GPIO_P015 (13)
#endif
#ifdef __P016_CN
#define GPIO_P016 (14)
#endif
#ifdef __P017_CN
#define GPIO_P017 (15)
#endif
#ifdef __P020_CN
#define GPIO_P020 (16)
#endif
#ifdef __P021_CN
#define GPIO_P021 (17)
#endif
#ifdef __P022_CN
#define GPIO_P022 (18)
#endif
#ifdef __P023_CN
#define GPIO_P023 (19)
#endif
#ifdef __P024_CN
#define GPIO_P024 (20)
#endif
#ifdef __P025_CN
#define GPIO_P025 (21)
#endif
#ifdef __P026_CN
#define GPIO_P026 (22)
#endif
#ifdef __P027_CN
#define GPIO_P027 (23)
#endif
#ifdef __P030_CN
#define GPIO_P030 (24)
#endif
#ifdef __P031_CN
#define GPIO_P031 (25)
#endif
#ifdef __P032_CN
#define GPIO_P032 (26)
#endif
#ifdef __P033_CN
#define GPIO_P033 (27)
#endif
#ifdef __P034_CN
#define GPIO_P034 (28)
#endif
#ifdef __P035_CN
#define GPIO_P035 (29)
#endif
#ifdef __P036_CN
#define GPIO_P036 (30)
#endif
#ifdef __P040_CN
#define GPIO_P040 (32)
#endif
#ifdef __P041_CN
#define GPIO_P041 (33)
#endif
#ifdef __P042_CN
#define GPIO_P042 (34)
#endif
#ifdef __P043_CN
#define GPIO_P043 (35)
#endif
#ifdef __P044_CN
#define GPIO_P044 (36)
#endif
#ifdef __P045_CN
#define GPIO_P045 (37)
#endif
#ifdef __P046_CN
#define GPIO_P046 (38)
#endif
#ifdef __P047_CN
#define GPIO_P047 (39)
#endif
#ifdef __P050_CN
#define GPIO_P050 (40)
#endif
#ifdef __P051_CN
#define GPIO_P051 (41)
#endif
#ifdef __P052_CN
#define GPIO_P052 (42)
#endif
#ifdef __P053_CN
#define GPIO_P053 (43)
#endif
#ifdef __P054_CN
#define GPIO_P054 (44)
#endif
#ifdef __P055_CN
#define GPIO_P055 (45)
#endif
#ifdef __P056_CN
#define GPIO_P056 (46)
#endif
#ifdef __P057_CN
#define GPIO_P057 (47)
#endif
#ifdef __P060_CN
#define GPIO_P060 (48)
#endif
#ifdef __P061_CN
#define GPIO_P061 (49)
#endif
#ifdef __P062_CN
#define GPIO_P062 (50)
#endif
#ifdef __P063_CN
#define GPIO_P063 (51)
#endif
#ifdef __P064_CN
#define GPIO_P064 (52)
#endif
#ifdef __P065_CN
#define GPIO_P065 (53)
#endif
#ifdef __P066_CN
#define GPIO_P066 (54)
#endif
#ifdef __P067_CN
#define GPIO_P067 (55)
#endif
#ifdef __P100_CN
#define GPIO_P100 (64)
#endif
#ifdef __P101_CN
#define GPIO_P101 (65)
#endif
#ifdef __P102_CN
#define GPIO_P102 (66)
#endif
#ifdef __P103_CN
#define GPIO_P103 (67)
#endif
#ifdef __P104_CN
#define GPIO_P104 (68)
#endif
#ifdef __P105_CN
#define GPIO_P105 (69)
#endif
#ifdef __P106_CN
#define GPIO_P106 (70)
#endif
#ifdef __P107_CN
#define GPIO_P107 (71)
#endif
#ifdef __P110_CN
#define GPIO_P110 (72)
#endif
#ifdef __P111_CN
#define GPIO_P111 (73)
#endif
#ifdef __P112_CN
#define GPIO_P112 (74)
#endif
#ifdef __P113_CN
#define GPIO_P113 (75)
#endif
#ifdef __P114_CN
#define GPIO_P114 (76)
#endif
#ifdef __P115_CN
#define GPIO_P115 (77)
#endif
#ifdef __P116_CN
#define GPIO_P116 (78)
#endif
#ifdef __P117_CN
#define GPIO_P117 (79)
#endif
#ifdef __P120_CN
#define GPIO_P120 (80)
#endif
#ifdef __P121_CN
#define GPIO_P121 (81)
#endif
#ifdef __P122_CN
#define GPIO_P122 (82)
#endif
#ifdef __P123_CN
#define GPIO_P123 (83)
#endif
#ifdef __P124_CN
#define GPIO_P124 (84)
#endif
#ifdef __P125_CN
#define GPIO_P125 (85)
#endif
#ifdef __P126_CN
#define GPIO_P126 (86)
#endif
#ifdef __P127_CN
#define GPIO_P127 (87)
#endif
#ifdef __P130_CN
#define GPIO_P130 (88)
#endif
#ifdef __P132_CN
#define GPIO_P132 (90)
#endif
#ifdef __P133_CN
#define GPIO_P133 (91)
#endif
#ifdef __P134_CN
#define GPIO_P134 (92)
#endif
#ifdef __P135_CN
#define GPIO_P135 (93)
#endif
#ifdef __P136_CN
#define GPIO_P136 (94)
#endif
#ifdef __P140_CN
#define GPIO_P140 (96)
#endif
#ifdef __P141_CN
#define GPIO_P141 (97)
#endif
#ifdef __P142_CN
#define GPIO_P142 (98)
#endif
#ifdef __P143_CN
#define GPIO_P143 (99)
#endif
#ifdef __P144_CN
#define GPIO_P144 (100)
#endif
#ifdef __P145_CN
#define GPIO_P145 (101)
#endif
#ifdef __P146_CN
#define GPIO_P146 (102)
#endif
#ifdef __P147_CN
#define GPIO_P147 (103)
#endif
#ifdef __P150_CN
#define GPIO_P150 (104)
#endif
#ifdef __P151_CN
#define GPIO_P151 (105)
#endif
#ifdef __P152_CN
#define GPIO_P152 (106)
#endif
#ifdef __P153_CN
#define GPIO_P153 (107)
#endif
#ifdef __P154_CN
#define GPIO_P154 (108)
#endif
#ifdef __P155_CN
#define GPIO_P155 (109)
#endif
#ifdef __P156_CN
#define GPIO_P156 (110)
#endif
#ifdef __P157_CN
#define GPIO_P157 (111)
#endif
#ifdef __P160_CN
#define GPIO_P160 (112)
#endif
#ifdef __P161_CN
#define GPIO_P161 (113)
#endif
#ifdef __P162_CN
#define GPIO_P162 (114)
#endif
#ifdef __P163_CN
#define GPIO_P163 (115)
#endif
#ifdef __P164_CN
#define GPIO_P164 (116)
#endif
#ifdef __P165_CN
#define GPIO_P165 (117)
#endif
#ifdef __P200_CN
#define GPIO_P200 (128)
#endif
#ifdef __P201_CN
#define GPIO_P201 (129)
#endif
#ifdef __P202_CN
#define GPIO_P202 (130)
#endif
#ifdef __P203_CN
#define GPIO_P203 (131)
#endif
#ifdef __P204_CN
#define GPIO_P204 (132)
#endif
#ifdef __P206_CN
#define GPIO_P206 (134)
#endif
#ifdef __P210_CN
#define GPIO_P210 (136)
#endif
#ifdef __P211_CN
#define GPIO_P211 (137)
#endif

#ifdef __PORT_00_CN
#define GPIO_PORT_00 (0)
#endif
#ifdef __PORT_01_CN
#define GPIO_PORT_01 (1)
#endif
#ifdef __PORT_02_CN
#define GPIO_PORT_02 (2)
#endif
#ifdef __PORT_03_CN
#define GPIO_PORT_03 (3)
#endif
#ifdef __PORT_04_CN
#define GPIO_PORT_04 (4)
#endif
#ifdef __PORT_05_CN
#define GPIO_PORT_05 (5)
#endif
#ifdef __PORT_06_CN
#define GPIO_PORT_06 (6)
#endif
#ifdef __PORT_10_CN
#define GPIO_PORT_10 (8)
#endif
#ifdef __PORT_11_CN
#define GPIO_PORT_11 (9)
#endif
#ifdef __PORT_12_CN
#define GPIO_PORT_12 (10)
#endif
#ifdef __PORT_13_CN
#define GPIO_PORT_13 (11)
#endif
#ifdef __PORT_14_CN
#define GPIO_PORT_14 (12)
#endif
#ifdef __PORT_15_CN
#define GPIO_PORT_15 (13)
#endif
#ifdef __PORT_16_CN
#define GPIO_PORT_16 (14)
#endif
#ifdef __PORT_20_CN
#define GPIO_PORT_20 (16)
#endif
#ifdef __PORT_21_CN
#define GPIO_PORT_21 (17)
#endif

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_PIN_NAMES_H_
// ------------------------------------------------------------------------- END
