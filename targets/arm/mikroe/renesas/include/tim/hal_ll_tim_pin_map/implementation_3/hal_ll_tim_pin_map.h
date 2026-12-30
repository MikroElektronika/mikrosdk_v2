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
 * @brief TIM HAL LOW LEVEL PIN MAP.
 */

#ifndef HAL_LL_TIM_PIN_MAP_H_
#define HAL_LL_TIM_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

/*!< @brief Helper macro for getting adequate module index number */
#define hal_ll_tim_module_num(_module_num) ((_module_num) - 1)

/*!< @brief TIM pin structure. */
typedef struct {
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t af;
} hal_ll_tim_pin_map_t;

/*!< TIM pins, every timer drives one fixed pin. */
static const hal_ll_tim_pin_map_t hal_ll_tim_pin_map[] = {
    #ifdef TIM1_P018_AF55
    {GPIO_P018, hal_ll_tim_module_num( TIM_MODULE_1 ), 55U},
    #endif
    #ifdef TIM2_P017_AF55
    {GPIO_P017, hal_ll_tim_module_num( TIM_MODULE_2 ), 55U},
    #endif
    #ifdef TIM3_P019_AF55
    {GPIO_P019, hal_ll_tim_module_num( TIM_MODULE_3 ), 55U},
    #endif
    #ifdef TIM4_P020_AF55
    {GPIO_P020, hal_ll_tim_module_num( TIM_MODULE_4 ), 55U},
    #endif
    #ifdef TIM5_P021_AF55
    {GPIO_P021, hal_ll_tim_module_num( TIM_MODULE_5 ), 55U},
    #endif
    #ifdef TIM6_P022_AF55
    {GPIO_P022, hal_ll_tim_module_num( TIM_MODULE_6 ), 55U},
    #endif
    #ifdef TIM7_P009_AF55
    {GPIO_P009, hal_ll_tim_module_num( TIM_MODULE_7 ), 55U},
    #endif
    #ifdef TIM8_P000_AF55
    {GPIO_P000, hal_ll_tim_module_num( TIM_MODULE_8 ), 55U},
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_TIM_PIN_MAP_H_
// ------------------------------------------------------------------------- END
