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
    hal_ll_base_addr_t base;
    uint8_t af; /*!< PIOR routing value, see hal_ll_pior_af_to_value(). */
    hal_ll_pin_name_t module_index;
} hal_ll_tim_pin_map_t;

/*!< TIM pins. */
static const hal_ll_tim_pin_map_t hal_ll_tim_pin_map[] = {
    #ifdef TIM0_P16_CH1_AF0
    {GPIO_P16, HAL_LL_TIM0_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_0 )},
    #endif
    #ifdef TIM1_P31_CH3_AF0
    {GPIO_P31, HAL_LL_TIM1_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_1 )},
    #endif
    #ifdef TIM1_P64_CH3_AF4
    {GPIO_P64, HAL_LL_TIM1_BASE_ADDR, 4, hal_ll_tim_module_num( TIM_MODULE_1 )},
    #endif
    #ifdef TIM2_P65_CH5_AF5
    {GPIO_P65, HAL_LL_TIM2_BASE_ADDR, 5, hal_ll_tim_module_num( TIM_MODULE_2 )},
    #endif
    #ifdef TIM3_P77_CH7_AF3
    {GPIO_P77, HAL_LL_TIM3_BASE_ADDR, 3, hal_ll_tim_module_num( TIM_MODULE_3 )},
    #endif
    #ifdef TIM0_P15_CH1_AF1
    {GPIO_P15, HAL_LL_TIM0_BASE_ADDR, 1, hal_ll_tim_module_num( TIM_MODULE_0 )},
    #endif
    #ifdef TIM0_P71_CH1_AF1
    {GPIO_P71, HAL_LL_TIM0_BASE_ADDR, 1, hal_ll_tim_module_num( TIM_MODULE_0 )},
    #endif
    #ifdef TIM1_P11_CH3_AF1
    {GPIO_P11, HAL_LL_TIM1_BASE_ADDR, 1, hal_ll_tim_module_num( TIM_MODULE_1 )},
    #endif
    #ifdef TIM2_P12_KBO00
    {GPIO_P12, HAL_LL_TIM2_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_2 )},
    #endif
    #ifdef TIM3_P13_KBO01
    {GPIO_P13, HAL_LL_TIM3_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_3 )},
    #endif
    #ifdef TIM4_P14_KBO10
    {GPIO_P14, HAL_LL_TIM4_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_4 )},
    #endif
    #ifdef TIM5_P15_KBO11
    {GPIO_P15, HAL_LL_TIM5_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_5 )},
    #endif
    #ifdef TIM6_P16_KBO20
    {GPIO_P16, HAL_LL_TIM6_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_6 )},
    #endif
    #ifdef TIM7_P17_KBO21
    {GPIO_P17, HAL_LL_TIM7_BASE_ADDR, 0, hal_ll_tim_module_num( TIM_MODULE_7 )},
    #endif

    { HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC }
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_TIM_PIN_MAP_H_
// ------------------------------------------------------------------------- END
