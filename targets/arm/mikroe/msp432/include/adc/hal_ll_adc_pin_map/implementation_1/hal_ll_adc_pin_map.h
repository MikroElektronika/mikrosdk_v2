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
    #ifdef ADC0_P55_AIN0
    { GPIO_P55, hal_ll_adc_module_num( ADC_MODULE_0 ), 0 },
    #endif
    #ifdef ADC0_P54_AIN1
    { GPIO_P54, hal_ll_adc_module_num( ADC_MODULE_0 ), 1 },
    #endif
    #ifdef ADC0_P53_AIN2
    { GPIO_P53, hal_ll_adc_module_num( ADC_MODULE_0 ), 2 },
    #endif
    #ifdef ADC0_P52_AIN3
    { GPIO_P52, hal_ll_adc_module_num( ADC_MODULE_0 ), 3 },
    #endif
    #ifdef ADC0_P51_AIN4
    { GPIO_P51, hal_ll_adc_module_num( ADC_MODULE_0 ), 4 },
    #endif
    #ifdef ADC0_P50_AIN5
    { GPIO_P50, hal_ll_adc_module_num( ADC_MODULE_0 ), 5 },
    #endif
    #ifdef ADC0_P47_AIN6
    { GPIO_P47, hal_ll_adc_module_num( ADC_MODULE_0 ), 6 },
    #endif
    #ifdef ADC0_P46_AIN7
    { GPIO_P46, hal_ll_adc_module_num( ADC_MODULE_0 ), 7 },
    #endif
    #ifdef ADC0_P45_AIN8
    { GPIO_P45, hal_ll_adc_module_num( ADC_MODULE_0 ), 8 },
    #endif
    #ifdef ADC0_P44_AIN9
    { GPIO_P44, hal_ll_adc_module_num( ADC_MODULE_0 ), 9 },
    #endif
    #ifdef ADC0_P43_AIN10
    { GPIO_P43, hal_ll_adc_module_num( ADC_MODULE_0 ), 10 },
    #endif
    #ifdef ADC0_P42_AIN11
    { GPIO_P42, hal_ll_adc_module_num( ADC_MODULE_0 ), 11 },
    #endif
    #ifdef ADC0_P41_AIN12
    { GPIO_P41, hal_ll_adc_module_num( ADC_MODULE_0 ), 12 },
    #endif
    #ifdef ADC0_P40_AIN13
    { GPIO_P40, hal_ll_adc_module_num( ADC_MODULE_0 ), 13 },
    #endif
    #ifdef ADC0_P61_AIN14
    { GPIO_P61, hal_ll_adc_module_num( ADC_MODULE_0 ), 14 },
    #endif
    #ifdef ADC0_P60_AIN15
    { GPIO_P60, hal_ll_adc_module_num( ADC_MODULE_0 ), 15 },
    #endif
    #ifdef ADC0_P91_AIN16
    { GPIO_P91, hal_ll_adc_module_num( ADC_MODULE_0 ), 16 },
    #endif
    #ifdef ADC0_P90_AIN17
    { GPIO_P90, hal_ll_adc_module_num( ADC_MODULE_0 ), 17 },
    #endif
    #ifdef ADC0_P87_AIN18
    { GPIO_P87, hal_ll_adc_module_num( ADC_MODULE_0 ), 18 },
    #endif
    #ifdef ADC0_P86_AIN19
    { GPIO_P86, hal_ll_adc_module_num( ADC_MODULE_0 ), 19 },
    #endif
    #ifdef ADC0_P85_AIN20
    { GPIO_P85, hal_ll_adc_module_num( ADC_MODULE_0 ), 20 },
    #endif
    #ifdef ADC0_P84_AIN21
    { GPIO_P84, hal_ll_adc_module_num( ADC_MODULE_0 ), 21 },
    #endif
    #ifdef ADC0_P83_AIN22
    { GPIO_P83, hal_ll_adc_module_num( ADC_MODULE_0 ), 22 },
    #endif
    #ifdef ADC0_P82_AIN23
    { GPIO_P82, hal_ll_adc_module_num( ADC_MODULE_0 ), 23 },
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_ADC_PIN_MAP_H_
// ------------------------------------------------------------------------- END
