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
 * @file  mcu_card.h
 * @brief MCU card connections mapping.
 */

#ifndef _MCU_CARD_H_
#define _MCU_CARD_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_target.h"

// Hardware revision number
#define MCU_CARD_REV_MAJOR (0)
#define MCU_CARD_REV_MINOR (84)

#define NC HAL_PIN_NC

// Left connector
#define LEFT_CN_PIN_001 GPIO_P000
#define LEFT_CN_PIN_002 GPIO_P001
#define LEFT_CN_PIN_003 GPIO_P002
#define LEFT_CN_PIN_004 GPIO_P003
#define LEFT_CN_PIN_005 GPIO_P004
#define LEFT_CN_PIN_006 GPIO_P005
#define LEFT_CN_PIN_007 GPIO_P006
#define LEFT_CN_PIN_008 GPIO_P007
#define LEFT_CN_PIN_009     // Pin not routed.
#define LEFT_CN_PIN_010     // Pin not routed.
#define LEFT_CN_PIN_011     // Pin not routed.
#define LEFT_CN_PIN_012 GPIO_P010
#define LEFT_CN_PIN_013 GPIO_P011
#define LEFT_CN_PIN_014 GPIO_P012
#define LEFT_CN_PIN_015 GPIO_P013
#define LEFT_CN_PIN_016 GPIO_P014
#define LEFT_CN_PIN_017 GPIO_P015
#define LEFT_CN_PIN_018 GPIO_P016
#define LEFT_CN_PIN_019 GPIO_P017
#define LEFT_CN_PIN_020     // Pin not routed.
#define LEFT_CN_PIN_021 GPIO_P001
#define LEFT_CN_PIN_022 GPIO_P002
#define LEFT_CN_PIN_023 GPIO_P003
#define LEFT_CN_PIN_024 GPIO_P004
#define LEFT_CN_PIN_025 GPIO_P006
#define LEFT_CN_PIN_026 GPIO_P011
#define LEFT_CN_PIN_027 GPIO_P030
#define LEFT_CN_PIN_028 GPIO_P106
#define LEFT_CN_PIN_029 GPIO_P107
#define LEFT_CN_PIN_030 GPIO_P110
#define LEFT_CN_PIN_031 GPIO_P111
#define LEFT_CN_PIN_032 GPIO_P112
#define LEFT_CN_PIN_033 GPIO_P113
#define LEFT_CN_PIN_034 GPIO_P114
#define LEFT_CN_PIN_035 GPIO_P115
#define LEFT_CN_PIN_036 GPIO_P116
#define LEFT_CN_PIN_037 GPIO_P117
#define LEFT_CN_PIN_038 GPIO_P040
#define LEFT_CN_PIN_039 GPIO_P041
#define LEFT_CN_PIN_040 GPIO_P042
#define LEFT_CN_PIN_041 GPIO_P043
#define LEFT_CN_PIN_042 GPIO_P044
#define LEFT_CN_PIN_043 GPIO_P045
#define LEFT_CN_PIN_044 GPIO_P046
#define LEFT_CN_PIN_045 GPIO_P047
#define LEFT_CN_PIN_046     // Pin not routed.
#define LEFT_CN_PIN_047     // Pin not routed.
#define LEFT_CN_PIN_048     // Pin not routed.
#define LEFT_CN_PIN_049     // Pin not routed.
#define LEFT_CN_PIN_050     // Pin not routed.
#define LEFT_CN_PIN_051     // Pin not routed.
#define LEFT_CN_PIN_052     // Pin not routed.
#define LEFT_CN_PIN_053     // Pin not routed.
#define LEFT_CN_PIN_054 GPIO_P010
#define LEFT_CN_PIN_055 GPIO_P012
#define LEFT_CN_PIN_056 GPIO_P133
#define LEFT_CN_PIN_057 GPIO_P026
#define LEFT_CN_PIN_058 GPIO_P020
#define LEFT_CN_PIN_059 GPIO_P021
#define LEFT_CN_PIN_060 GPIO_P027
#define LEFT_CN_PIN_061 GPIO_P035
#define LEFT_CN_PIN_062 GPIO_P036
#define LEFT_CN_PIN_063     // Pin not routed.
#define LEFT_CN_PIN_064     // Pin not routed.
#define LEFT_CN_PIN_065     // Pin not routed.
#define LEFT_CN_PIN_066     // Pin not routed.
#define LEFT_CN_PIN_067     // Pin not routed.
#define LEFT_CN_PIN_068     // Pin not routed.
#define LEFT_CN_PIN_069 GPIO_P020
#define LEFT_CN_PIN_070 GPIO_P021
#define LEFT_CN_PIN_071 GPIO_P022
#define LEFT_CN_PIN_072 GPIO_P023
#define LEFT_CN_PIN_073 GPIO_P024
#define LEFT_CN_PIN_074 GPIO_P025
#define LEFT_CN_PIN_075 GPIO_P026
#define LEFT_CN_PIN_076 GPIO_P027
#define LEFT_CN_PIN_077 GPIO_P030
#define LEFT_CN_PIN_078 GPIO_P031
#define LEFT_CN_PIN_079 GPIO_P032
#define LEFT_CN_PIN_080 GPIO_P033
#define LEFT_CN_PIN_081 GPIO_P034
#define LEFT_CN_PIN_082 GPIO_P035
#define LEFT_CN_PIN_083 GPIO_P036
#define LEFT_CN_PIN_084     // Pin not routed.
#define LEFT_CN_PIN_085 GPIO_P023
#define LEFT_CN_PIN_086 GPIO_P022
#define LEFT_CN_PIN_087 GPIO_P165
#define LEFT_CN_PIN_088 GPIO_P162
#define LEFT_CN_PIN_089 GPIO_P163
#define LEFT_CN_PIN_090 GPIO_P133
#define LEFT_CN_PIN_091 GPIO_P054
#define LEFT_CN_PIN_092 GPIO_P164
#define LEFT_CN_PIN_093 GPIO_P153
#define LEFT_CN_PIN_094 GPIO_P120
#define LEFT_CN_PIN_095 GPIO_P105
#define LEFT_CN_PIN_096 GPIO_P056
#define LEFT_CN_PIN_097 GPIO_P023
#define LEFT_CN_PIN_098 GPIO_P022
#define LEFT_CN_PIN_099 GPIO_P165
#define LEFT_CN_PIN_100 GPIO_P162
#define LEFT_CN_PIN_101 GPIO_P065
#define LEFT_CN_PIN_102 GPIO_P136
#define LEFT_CN_PIN_103 GPIO_P054
#define LEFT_CN_PIN_104 GPIO_P164
#define LEFT_CN_PIN_105 GPIO_P153
#define LEFT_CN_PIN_106 GPIO_P031
#define LEFT_CN_PIN_107 GPIO_P063
#define LEFT_CN_PIN_108 GPIO_P057
#define LEFT_CN_PIN_109 GPIO_P017
#define LEFT_CN_PIN_110 GPIO_P134
#define LEFT_CN_PIN_111 GPIO_P165
#define LEFT_CN_PIN_112 GPIO_P162
#define LEFT_CN_PIN_113 GPIO_P053
#define LEFT_CN_PIN_114 GPIO_P136
#define LEFT_CN_PIN_115 GPIO_P054
#define LEFT_CN_PIN_116 GPIO_P164
#define LEFT_CN_PIN_117 GPIO_P153
#define LEFT_CN_PIN_118 GPIO_P050
#define LEFT_CN_PIN_119 GPIO_P033
#define LEFT_CN_PIN_120 GPIO_P060
#define LEFT_CN_PIN_121 GPIO_P016
#define LEFT_CN_PIN_122 GPIO_P015
#define LEFT_CN_PIN_123 GPIO_P165
#define LEFT_CN_PIN_124 GPIO_P162
#define LEFT_CN_PIN_125 GPIO_P014
#define LEFT_CN_PIN_126 GPIO_P034
#define LEFT_CN_PIN_127 GPIO_P054
#define LEFT_CN_PIN_128 GPIO_P164
#define LEFT_CN_PIN_129 GPIO_P153
#define LEFT_CN_PIN_130 GPIO_P146
#define LEFT_CN_PIN_131 GPIO_P007
#define LEFT_CN_PIN_132 GPIO_P061
#define LEFT_CN_PIN_133 GPIO_P025
#define LEFT_CN_PIN_134 GPIO_P024
#define LEFT_CN_PIN_135 GPIO_P165
#define LEFT_CN_PIN_136 GPIO_P162
#define LEFT_CN_PIN_137 GPIO_P201
#define LEFT_CN_PIN_138 GPIO_P034
#define LEFT_CN_PIN_139 GPIO_P054
#define LEFT_CN_PIN_140 GPIO_P164
#define LEFT_CN_PIN_141 GPIO_P153
#define LEFT_CN_PIN_142 GPIO_P203
#define LEFT_CN_PIN_143 GPIO_P140
#define LEFT_CN_PIN_144 GPIO_P062
#define LEFT_CN_PIN_145 GPIO_P130
#define LEFT_CN_PIN_146 GPIO_P127
#define LEFT_CN_PIN_147 GPIO_P123
#define LEFT_CN_PIN_148 GPIO_P104
#define LEFT_CN_PIN_149 GPIO_P103
#define LEFT_CN_PIN_150 GPIO_P067
#define LEFT_CN_PIN_151 GPIO_P066
#define LEFT_CN_PIN_152 GPIO_P055
#define LEFT_CN_PIN_153 GPIO_P052
#define LEFT_CN_PIN_154 GPIO_P051
#define LEFT_CN_PIN_155     // Pin not routed.
#define LEFT_CN_PIN_156     // Pin not routed.
#define LEFT_CN_PIN_157     // Pin not routed.
#define LEFT_CN_PIN_158     // Pin not routed.
#define LEFT_CN_PIN_159     // Pin not routed.
#define LEFT_CN_PIN_160     // Pin not routed.
#define LEFT_CN_PIN_161     // Pin not routed.
#define LEFT_CN_PIN_162     // Pin not routed.
#define LEFT_CN_PIN_163     // Pin not routed.
#define LEFT_CN_PIN_164     // Pin not routed.
#define LEFT_CN_PIN_165     // Pin not routed.
#define LEFT_CN_PIN_166     // Pin not routed.
#define LEFT_CN_PIN_167     // Pin not routed.
#define LEFT_CN_PIN_168 GPIO_P150

// Right connector
#define RIGHT_CN_PIN_001 GPIO_P040
#define RIGHT_CN_PIN_002 GPIO_P041
#define RIGHT_CN_PIN_003 GPIO_P042
#define RIGHT_CN_PIN_004 GPIO_P043
#define RIGHT_CN_PIN_005 GPIO_P044
#define RIGHT_CN_PIN_006 GPIO_P045
#define RIGHT_CN_PIN_007 GPIO_P046
#define RIGHT_CN_PIN_008 GPIO_P047
#define RIGHT_CN_PIN_009     // Pin not routed.
#define RIGHT_CN_PIN_010     // Pin not routed.
#define RIGHT_CN_PIN_011     // Pin not routed.
#define RIGHT_CN_PIN_012 GPIO_P060
#define RIGHT_CN_PIN_013 GPIO_P061
#define RIGHT_CN_PIN_014 GPIO_P062
#define RIGHT_CN_PIN_015 GPIO_P063
#define RIGHT_CN_PIN_016 GPIO_P064
#define RIGHT_CN_PIN_017 GPIO_P065
#define RIGHT_CN_PIN_018 GPIO_P066
#define RIGHT_CN_PIN_019 GPIO_P067
#define RIGHT_CN_PIN_020 GPIO_P110
#define RIGHT_CN_PIN_021 GPIO_P111
#define RIGHT_CN_PIN_022 GPIO_P112
#define RIGHT_CN_PIN_023 GPIO_P113
#define RIGHT_CN_PIN_024 GPIO_P114
#define RIGHT_CN_PIN_025 GPIO_P115
#define RIGHT_CN_PIN_026 GPIO_P116
#define RIGHT_CN_PIN_027 GPIO_P117
#define RIGHT_CN_PIN_028 GPIO_P130
#define RIGHT_CN_PIN_029     // Pin not routed.
#define RIGHT_CN_PIN_030 GPIO_P132
#define RIGHT_CN_PIN_031 GPIO_P133
#define RIGHT_CN_PIN_032 GPIO_P134
#define RIGHT_CN_PIN_033 GPIO_P135
#define RIGHT_CN_PIN_034 GPIO_P136
#define RIGHT_CN_PIN_035     // Pin not routed.
#define RIGHT_CN_PIN_036     // Pin not routed.
#define RIGHT_CN_PIN_037     // Pin not routed.
#define RIGHT_CN_PIN_038     // Pin not routed.
#define RIGHT_CN_PIN_039     // Pin not routed.
#define RIGHT_CN_PIN_040     // Pin not routed.
#define RIGHT_CN_PIN_041     // Pin not routed.
#define RIGHT_CN_PIN_042     // Pin not routed.
#define RIGHT_CN_PIN_043     // Pin not routed.
#define RIGHT_CN_PIN_044     // Pin not routed.
#define RIGHT_CN_PIN_045 GPIO_P150
#define RIGHT_CN_PIN_046 GPIO_P151
#define RIGHT_CN_PIN_047 GPIO_P152
#define RIGHT_CN_PIN_048 GPIO_P153
#define RIGHT_CN_PIN_049 GPIO_P154
#define RIGHT_CN_PIN_050 GPIO_P155
#define RIGHT_CN_PIN_051 GPIO_P156
#define RIGHT_CN_PIN_052 GPIO_P157
#define RIGHT_CN_PIN_053 GPIO_P200
#define RIGHT_CN_PIN_054 GPIO_P201
#define RIGHT_CN_PIN_055 GPIO_P202
#define RIGHT_CN_PIN_056 GPIO_P203
#define RIGHT_CN_PIN_057 GPIO_P204
#define RIGHT_CN_PIN_058     // Pin not routed.
#define RIGHT_CN_PIN_059 GPIO_P206
#define RIGHT_CN_PIN_060     // Pin not routed.
#define RIGHT_CN_PIN_061 GPIO_P155
#define RIGHT_CN_PIN_062 GPIO_P156
#define RIGHT_CN_PIN_063 GPIO_P157
#define RIGHT_CN_PIN_064 GPIO_P160
#define RIGHT_CN_PIN_065 GPIO_P161
#define RIGHT_CN_PIN_066     // Pin not routed.
#define RIGHT_CN_PIN_067     // Pin not routed.
#define RIGHT_CN_PIN_068     // Pin not routed.
#define RIGHT_CN_PIN_069     // Pin not routed.
#define RIGHT_CN_PIN_070     // Pin not routed.
#define RIGHT_CN_PIN_071     // Pin not routed.
#define RIGHT_CN_PIN_072     // Pin not routed.
#define RIGHT_CN_PIN_073     // Pin not routed.
#define RIGHT_CN_PIN_074     // Pin not routed.
#define RIGHT_CN_PIN_075     // Pin not routed.
#define RIGHT_CN_PIN_076     // Pin not routed.
#define RIGHT_CN_PIN_077     // Pin not routed.
#define RIGHT_CN_PIN_078     // Pin not routed.
#define RIGHT_CN_PIN_079     // Pin not routed.
#define RIGHT_CN_PIN_080     // Pin not routed.
#define RIGHT_CN_PIN_081     // Pin not routed.
#define RIGHT_CN_PIN_082     // Pin not routed.
#define RIGHT_CN_PIN_083     // Pin not routed.
#define RIGHT_CN_PIN_084     // Pin not routed.
#define RIGHT_CN_PIN_085     // Pin not routed.
#define RIGHT_CN_PIN_086     // Pin not routed.
#define RIGHT_CN_PIN_087     // Pin not routed.
#define RIGHT_CN_PIN_088     // Pin not routed.
#define RIGHT_CN_PIN_089     // Pin not routed.
#define RIGHT_CN_PIN_090     // Pin not routed.
#define RIGHT_CN_PIN_091     // Pin not routed.
#define RIGHT_CN_PIN_092     // Pin not routed.
#define RIGHT_CN_PIN_093     // Pin not routed.
#define RIGHT_CN_PIN_094     // Pin not routed.
#define RIGHT_CN_PIN_095     // Pin not routed.
#define RIGHT_CN_PIN_096     // Pin not routed.
#define RIGHT_CN_PIN_097     // Pin not routed.
#define RIGHT_CN_PIN_098     // Pin not routed.
#define RIGHT_CN_PIN_099     // Pin not routed.
#define RIGHT_CN_PIN_100     // Pin not routed.
#define RIGHT_CN_PIN_101 GPIO_P154
#define RIGHT_CN_PIN_102 GPIO_P152
#define RIGHT_CN_PIN_103 GPIO_P151
#define RIGHT_CN_PIN_104 GPIO_P147
#define RIGHT_CN_PIN_105 GPIO_P145
#define RIGHT_CN_PIN_106 GPIO_P141
#define RIGHT_CN_PIN_107 GPIO_P135
#define RIGHT_CN_PIN_108 GPIO_P132
#define RIGHT_CN_PIN_109     // Pin not routed.
#define RIGHT_CN_PIN_110     // Pin not routed.
#define RIGHT_CN_PIN_111     // Pin not routed.
#define RIGHT_CN_PIN_112     // Pin not routed.
#define RIGHT_CN_PIN_113     // Pin not routed.
#define RIGHT_CN_PIN_114     // Pin not routed.
#define RIGHT_CN_PIN_115 GPIO_P211
#define RIGHT_CN_PIN_116 GPIO_P210
#define RIGHT_CN_PIN_117     // Pin not routed.
#define RIGHT_CN_PIN_118     // Pin not routed.
#define RIGHT_CN_PIN_119 GPIO_P165
#define RIGHT_CN_PIN_120 GPIO_P164
#define RIGHT_CN_PIN_121 GPIO_P163
#define RIGHT_CN_PIN_122 GPIO_P162
#define RIGHT_CN_PIN_123 GPIO_P161
#define RIGHT_CN_PIN_124 GPIO_P160
#define RIGHT_CN_PIN_125 GPIO_P061
#define RIGHT_CN_PIN_126 GPIO_P060
#define RIGHT_CN_PIN_127 GPIO_P057
#define RIGHT_CN_PIN_128 GPIO_P056
#define RIGHT_CN_PIN_129     // Pin not routed.
#define RIGHT_CN_PIN_130     // Pin not routed.
#define RIGHT_CN_PIN_131     // Pin not routed.
#define RIGHT_CN_PIN_132     // Pin not routed.
#define RIGHT_CN_PIN_133     // Pin not routed.
#define RIGHT_CN_PIN_134 GPIO_P147
#define RIGHT_CN_PIN_135 GPIO_P146
#define RIGHT_CN_PIN_136 GPIO_P145
#define RIGHT_CN_PIN_137 GPIO_P144
#define RIGHT_CN_PIN_138     // Pin not routed.
#define RIGHT_CN_PIN_139 GPIO_P142
#define RIGHT_CN_PIN_140 GPIO_P141
#define RIGHT_CN_PIN_141 GPIO_P140
#define RIGHT_CN_PIN_142 GPIO_P127
#define RIGHT_CN_PIN_143 GPIO_P126
#define RIGHT_CN_PIN_144 GPIO_P125
#define RIGHT_CN_PIN_145 GPIO_P124
#define RIGHT_CN_PIN_146 GPIO_P123
#define RIGHT_CN_PIN_147 GPIO_P122
#define RIGHT_CN_PIN_148     // Pin not routed.
#define RIGHT_CN_PIN_149 GPIO_P120
#define RIGHT_CN_PIN_150 GPIO_P107
#define RIGHT_CN_PIN_151 GPIO_P106
#define RIGHT_CN_PIN_152 GPIO_P105
#define RIGHT_CN_PIN_153 GPIO_P104
#define RIGHT_CN_PIN_154 GPIO_P103
#define RIGHT_CN_PIN_155 GPIO_P102
#define RIGHT_CN_PIN_156 GPIO_P101
#define RIGHT_CN_PIN_157 GPIO_P100
#define RIGHT_CN_PIN_158     // Pin not routed.
#define RIGHT_CN_PIN_159 GPIO_P162
#define RIGHT_CN_PIN_160 GPIO_P165
#define RIGHT_CN_PIN_161 GPIO_P057
#define RIGHT_CN_PIN_162 GPIO_P056
#define RIGHT_CN_PIN_163 GPIO_P055
#define RIGHT_CN_PIN_164 GPIO_P054
#define RIGHT_CN_PIN_165 GPIO_P053
#define RIGHT_CN_PIN_166 GPIO_P052
#define RIGHT_CN_PIN_167 GPIO_P051
#define RIGHT_CN_PIN_168 GPIO_P050

#define LCD_TFT_8BIT_CH0 GPIO_PORT_11
#define LCD_TFT_CH0_8BIT_MASK 0x00FF

#define LCD_TFT_16BIT_CH0 GPIO_PORT_11
#define LCD_TFT_16BIT_CH0_MASK 0x00FF

#define LCD_TFT_16BIT_CH1 GPIO_PORT_04
#define LCD_TFT_16BIT_CH1_MASK 0x00FF

#ifdef __cplusplus
}
#endif

#endif // _MCU_CARD_H_
// ------------------------------------------------------------------------- END
