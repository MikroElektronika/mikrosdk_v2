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
 * @brief ADC HAL LOW LEVEL PIN MAP.
 */

#ifndef HAL_LL_ADC_PIN_MAP_H_
#define HAL_LL_ADC_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

/*!< @brief Helper macro for getting adequate module index number */
#define hal_ll_adc_module_num(_module_num) ((_module_num) - 1)

/*!< @brief Analog input pin structure. */
typedef struct {
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t channel;
} hal_ll_pin_channel_list_t;

/*!< Analog input pins. */
static const hal_ll_pin_channel_list_t hal_ll_analog_in_register_list[] = {
    #ifdef ADC0_P022_AN000
    {GPIO_P022, hal_ll_adc_module_num( ADC_MODULE_0 ), 0U},
    #endif
    #ifdef ADC0_P021_AN001
    {GPIO_P021, hal_ll_adc_module_num( ADC_MODULE_0 ), 1U},
    #endif
    #ifdef ADC0_P020_AN002
    {GPIO_P020, hal_ll_adc_module_num( ADC_MODULE_0 ), 2U},
    #endif
    #ifdef ADC0_P019_AN003
    {GPIO_P019, hal_ll_adc_module_num( ADC_MODULE_0 ), 3U},
    #endif
    #ifdef ADC0_P018_AN004
    {GPIO_P018, hal_ll_adc_module_num( ADC_MODULE_0 ), 4U},
    #endif
    #ifdef ADC0_P009_AN005
    {GPIO_P009, hal_ll_adc_module_num( ADC_MODULE_0 ), 5U},
    #endif
    #ifdef ADC0_P007_AN006
    {GPIO_P007, hal_ll_adc_module_num( ADC_MODULE_0 ), 6U},
    #endif
    #ifdef ADC0_P008_AN007
    {GPIO_P008, hal_ll_adc_module_num( ADC_MODULE_0 ), 7U},
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_ADC_PIN_MAP_H_
// ------------------------------------------------------------------------- END
