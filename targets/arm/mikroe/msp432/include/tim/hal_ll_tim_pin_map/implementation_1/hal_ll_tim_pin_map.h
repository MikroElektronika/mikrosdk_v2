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
 * @file  hal_ll_tim_pin_map.h
 * @brief TIM pin map.
 */

#ifndef _HAL_LL_TIM_PIN_MAP_H_
#define _HAL_LL_TIM_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

/*
 * Every capture/compare channel is handled as a separate module, so that pins
 * which share one Timer_A instance can be used at the same time.
 * CCR0 always holds the period, therefore a CCR0 pin has no hardware PWM. Its
 * waveform is made by interrupts, with CCR4 of the same timer as the duty
 * compare. That is why TA3.0 ( P10.4 ) and TA3.4 ( P9.3 ) are the same module,
 * and only one of them can be active at a time.
 */
typedef struct
{
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t timer;
    uint8_t compare;
    bool software;
    uint8_t af;
} hal_ll_tim_pin_map_t;

static const hal_ll_tim_pin_map_t hal_ll_tim_pin_map[] =
{
    #ifdef TIM0_CCR1_P2_4_AF1
    { GPIO_P2_4, 0, 0, 1, false, 1 },
    #endif
    #ifdef TIM0_CCR2_P2_5_AF1
    { GPIO_P2_5, 1, 0, 2, false, 1 },
    #endif
    #ifdef TIM0_CCR3_P2_6_AF1
    { GPIO_P2_6, 2, 0, 3, false, 1 },
    #endif
    #ifdef TIM0_CCR4_P2_7_AF1
    { GPIO_P2_7, 3, 0, 4, false, 1 },
    #endif
    #ifdef TIM1_CCR4_P7_4_AF1
    { GPIO_P7_4, 7, 1, 4, false, 1 },
    #endif
    #ifdef TIM1_CCR3_P7_5_AF1
    { GPIO_P7_5, 6, 1, 3, false, 1 },
    #endif
    #ifdef TIM1_CCR2_P7_6_AF1
    { GPIO_P7_6, 5, 1, 2, false, 1 },
    #endif
    #ifdef TIM1_CCR1_P7_7_AF1
    { GPIO_P7_7, 4, 1, 1, false, 1 },
    #endif
    #ifdef TIM2_CCR1_P5_6_AF1
    { GPIO_P5_6, 8, 2, 1, false, 1 },
    #endif
    #ifdef TIM2_CCR2_P5_7_AF1
    { GPIO_P5_7, 9, 2, 2, false, 1 },
    #endif
    #ifdef TIM2_CCR3_P6_6_AF1
    { GPIO_P6_6, 10, 2, 3, false, 1 },
    #endif
    #ifdef TIM2_CCR4_P6_7_AF1
    { GPIO_P6_7, 11, 2, 4, false, 1 },
    #endif
    #ifdef TIM3_CCR0_P10_4_AF1
    { GPIO_P10_4, 15, 3, 4, true, 1 },
    #endif
    #ifdef TIM3_CCR1_P10_5_AF1
    { GPIO_P10_5, 12, 3, 1, false, 1 },
    #endif
    #ifdef TIM3_CCR2_P8_2_AF1
    { GPIO_P8_2, 13, 3, 2, false, 1 },
    #endif
    #ifdef TIM3_CCR3_P9_2_AF1
    { GPIO_P9_2, 14, 3, 3, false, 1 },
    #endif
    #ifdef TIM3_CCR4_P9_3_AF1
    { GPIO_P9_3, 15, 3, 4, false, 1 },
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_TIM_PIN_MAP_H_
// ------------------------------------------------------------------------- END
