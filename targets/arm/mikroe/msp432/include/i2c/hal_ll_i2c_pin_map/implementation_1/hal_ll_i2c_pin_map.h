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
 * @file  hal_ll_i2c_pin_map.h
 * @brief I2C pin map.
 */

#ifndef _HAL_LL_I2C_PIN_MAP_H_
#define _HAL_LL_I2C_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

#define hal_ll_i2c_module_num(_module_num) (_module_num - 1)

typedef struct
{
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t af;
} hal_ll_i2c_pin_map_t;

static const hal_ll_i2c_pin_map_t hal_ll_i2c_scl_map[] =
{
    #ifdef I2C0_SCL_P1_7_AF1
    { GPIO_P1_7, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1 },
    #endif
    #ifdef I2C1_SCL_P6_5_AF1
    { GPIO_P6_5, hal_ll_i2c_module_num( I2C_MODULE_1 ), 1 },
    #endif
    #ifdef I2C2_SCL_P3_7_AF1
    { GPIO_P3_7, hal_ll_i2c_module_num( I2C_MODULE_2 ), 1 },
    #endif
    #ifdef I2C3_SCL_P6_7_AF2
    { GPIO_P6_7, hal_ll_i2c_module_num( I2C_MODULE_3 ), 2 },
    #endif
    #ifdef I2C3_SCL_P10_3_AF1
    { GPIO_P10_3, hal_ll_i2c_module_num( I2C_MODULE_3 ), 1 },
    #endif
};

static const hal_ll_i2c_pin_map_t hal_ll_i2c_sda_map[] =
{
    #ifdef I2C0_SDA_P1_6_AF1
    { GPIO_P1_6, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1 },
    #endif
    #ifdef I2C1_SDA_P6_4_AF1
    { GPIO_P6_4, hal_ll_i2c_module_num( I2C_MODULE_1 ), 1 },
    #endif
    #ifdef I2C2_SDA_P3_6_AF1
    { GPIO_P3_6, hal_ll_i2c_module_num( I2C_MODULE_2 ), 1 },
    #endif
    #ifdef I2C3_SDA_P6_6_AF2
    { GPIO_P6_6, hal_ll_i2c_module_num( I2C_MODULE_3 ), 2 },
    #endif
    #ifdef I2C3_SDA_P10_2_AF1
    { GPIO_P10_2, hal_ll_i2c_module_num( I2C_MODULE_3 ), 1 },
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_I2C_PIN_MAP_H_
// ------------------------------------------------------------------------- END
