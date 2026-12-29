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
 * @file  hal_ll_adc_pin_map.h
 * @brief ADC pin map.
 */

#ifndef _HAL_LL_ADC_PIN_MAP_H_
#define _HAL_LL_ADC_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

#define hal_ll_adc_module_num(_module_num) (_module_num - 1)

typedef struct
{
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t channel;
} hal_ll_adc_pin_map_t;

static const hal_ll_adc_pin_map_t hal_ll_adc_pin_map[] =
{
    #ifdef ADC0_P5_5_AIN0
    { GPIO_P5_5, hal_ll_adc_module_num( ADC_MODULE_0 ), 0 },
    #endif
    #ifdef ADC0_P5_4_AIN1
    { GPIO_P5_4, hal_ll_adc_module_num( ADC_MODULE_0 ), 1 },
    #endif
    #ifdef ADC0_P5_3_AIN2
    { GPIO_P5_3, hal_ll_adc_module_num( ADC_MODULE_0 ), 2 },
    #endif
    #ifdef ADC0_P5_2_AIN3
    { GPIO_P5_2, hal_ll_adc_module_num( ADC_MODULE_0 ), 3 },
    #endif
    #ifdef ADC0_P5_1_AIN4
    { GPIO_P5_1, hal_ll_adc_module_num( ADC_MODULE_0 ), 4 },
    #endif
    #ifdef ADC0_P5_0_AIN5
    { GPIO_P5_0, hal_ll_adc_module_num( ADC_MODULE_0 ), 5 },
    #endif
    #ifdef ADC0_P4_7_AIN6
    { GPIO_P4_7, hal_ll_adc_module_num( ADC_MODULE_0 ), 6 },
    #endif
    #ifdef ADC0_P4_6_AIN7
    { GPIO_P4_6, hal_ll_adc_module_num( ADC_MODULE_0 ), 7 },
    #endif
    #ifdef ADC0_P4_5_AIN8
    { GPIO_P4_5, hal_ll_adc_module_num( ADC_MODULE_0 ), 8 },
    #endif
    #ifdef ADC0_P4_4_AIN9
    { GPIO_P4_4, hal_ll_adc_module_num( ADC_MODULE_0 ), 9 },
    #endif
    #ifdef ADC0_P4_3_AIN10
    { GPIO_P4_3, hal_ll_adc_module_num( ADC_MODULE_0 ), 10 },
    #endif
    #ifdef ADC0_P4_2_AIN11
    { GPIO_P4_2, hal_ll_adc_module_num( ADC_MODULE_0 ), 11 },
    #endif
    #ifdef ADC0_P4_1_AIN12
    { GPIO_P4_1, hal_ll_adc_module_num( ADC_MODULE_0 ), 12 },
    #endif
    #ifdef ADC0_P4_0_AIN13
    { GPIO_P4_0, hal_ll_adc_module_num( ADC_MODULE_0 ), 13 },
    #endif
    #ifdef ADC0_P6_1_AIN14
    { GPIO_P6_1, hal_ll_adc_module_num( ADC_MODULE_0 ), 14 },
    #endif
    #ifdef ADC0_P6_0_AIN15
    { GPIO_P6_0, hal_ll_adc_module_num( ADC_MODULE_0 ), 15 },
    #endif
    #ifdef ADC0_P9_1_AIN16
    { GPIO_P9_1, hal_ll_adc_module_num( ADC_MODULE_0 ), 16 },
    #endif
    #ifdef ADC0_P9_0_AIN17
    { GPIO_P9_0, hal_ll_adc_module_num( ADC_MODULE_0 ), 17 },
    #endif
    #ifdef ADC0_P8_7_AIN18
    { GPIO_P8_7, hal_ll_adc_module_num( ADC_MODULE_0 ), 18 },
    #endif
    #ifdef ADC0_P8_6_AIN19
    { GPIO_P8_6, hal_ll_adc_module_num( ADC_MODULE_0 ), 19 },
    #endif
    #ifdef ADC0_P8_5_AIN20
    { GPIO_P8_5, hal_ll_adc_module_num( ADC_MODULE_0 ), 20 },
    #endif
    #ifdef ADC0_P8_4_AIN21
    { GPIO_P8_4, hal_ll_adc_module_num( ADC_MODULE_0 ), 21 },
    #endif
    #ifdef ADC0_P8_3_AIN22
    { GPIO_P8_3, hal_ll_adc_module_num( ADC_MODULE_0 ), 22 },
    #endif
    #ifdef ADC0_P8_2_AIN23
    { GPIO_P8_2, hal_ll_adc_module_num( ADC_MODULE_0 ), 23 },
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_ADC_PIN_MAP_H_
// ------------------------------------------------------------------------- END
