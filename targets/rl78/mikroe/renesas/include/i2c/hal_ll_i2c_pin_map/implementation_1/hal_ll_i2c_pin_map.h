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
 * @brief I2C HAL LOW LEVEL PIN MAP.
 */

#ifndef HAL_LL_I2C_PIN_MAP_H_
#define HAL_LL_I2C_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

/*!< @brief Helper macro for getting adequate module index number */
#define hal_ll_i2c_module_num(_module_num) ((_module_num) - 1)

/*!< @brief I2C pin structure. */
typedef struct {
    hal_ll_pin_name_t pin;
    hal_ll_base_addr_t base;
    hal_ll_pin_name_t module_index;
    uint8_t af;
} hal_ll_i2c_pin_map_t;

/*!< I2C SCL Pins. */
static const hal_ll_i2c_pin_map_t hal_ll_i2c_scl_map[] = {
    #ifdef I2C0_SCL_P60_AF0
    {GPIO_P60, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 0},
    #endif
    #ifdef I2C0_SCL_P14_AF1
    {GPIO_P14, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1},
    #endif
    #ifdef I2C0_SCL_P42_AF1
    {GPIO_P42, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1},
    #endif
    #ifdef I2C0_SCL_P144_AF2
    {GPIO_P144, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 2},
    #endif
    #ifdef I2C1_SCL_P62_AF0
    {GPIO_P62, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 0},
    #endif
    #ifdef I2C1_SCL_P65_AF1
    {GPIO_P65, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 1},
    #endif
    #ifdef I2C1_SCL_P97_AF2
    {GPIO_P97, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 2},
    #endif
    #ifdef I2C1_SCL_P84_AF3
    {GPIO_P84, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 3},
    #endif
    #ifdef I2C2_SCL_P16_AF0
    {GPIO_P16, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 0},
    #endif
    #ifdef I2C2_SCL_P22_AF1
    {GPIO_P22, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 1},
    #endif
    #ifdef I2C2_SCL_P40_AF2
    {GPIO_P40, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 2},
    #endif
    #ifdef I2C3_SCL_P54_AF0
    {GPIO_P54, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 0},
    #endif
    #ifdef I2C3_SCL_P46_AF1
    {GPIO_P46, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 1},
    #endif
    #ifdef I2C3_SCL_P93_AF2
    {GPIO_P93, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 2},
    #endif
    #ifdef I2C3_SCL_P97_AF3
    {GPIO_P97, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 3},
    #endif
    #ifdef I2C4_SCL_P05_AF0
    {GPIO_P05, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 0},
    #endif
    #ifdef I2C4_SCL_P66_AF1
    {GPIO_P66, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 1},
    #endif
    #ifdef I2C4_SCL_P82_AF2
    {GPIO_P82, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 2},
    #endif
    #ifdef I2C4_SCL_P85_AF3
    {GPIO_P85, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 3},
    #endif
    #ifdef I2C5_SCL_P10_AF0
    {GPIO_P10, HAL_LL_I2C5_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_5 ), 0},
    #endif
    #ifdef I2C5_SCL_P44_AF1
    {GPIO_P44, HAL_LL_I2C5_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_5 ), 1},
    #endif
    #ifdef I2C6_SCL_P75_AF0
    {GPIO_P75, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 0},
    #endif
    #ifdef I2C6_SCL_P80_AF1
    {GPIO_P80, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 1},
    #endif
    #ifdef I2C6_SCL_P02_AF2
    {GPIO_P02, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 2},
    #endif
    #ifdef I2C7_SCL_P22_AF0
    {GPIO_P22, HAL_LL_I2C7_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_7 ), 0},
    #endif
    #ifdef I2C7_SCL_P46_AF1
    {GPIO_P46, HAL_LL_I2C7_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_7 ), 1},
    #endif
    #ifdef I2C8_SCL_P45_AF0
    {GPIO_P45, HAL_LL_I2C8_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_8 ), 0},
    #endif
    #ifdef I2C8_SCL_P85_AF1
    {GPIO_P85, HAL_LL_I2C8_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_8 ), 1},
    #endif
    #ifdef I2C8_SCL_P33_AF2
    {GPIO_P33, HAL_LL_I2C8_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_8 ), 2},
    #endif
    #ifdef I2C9_SCL_P140_AF0
    {GPIO_P140, HAL_LL_I2C9_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_9 ), 0},
    #endif
    #ifdef I2C9_SCL_P02_AF1
    {GPIO_P02, HAL_LL_I2C9_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_9 ), 1},
    #endif
    #ifdef I2C9_SCL_P02_AF2
    {GPIO_P02, HAL_LL_I2C9_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_9 ), 2},
    #endif
    #ifdef I2C1_SCL_P10_AF0
    {GPIO_P10, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 0},
    #endif
    #ifdef I2C2_SCL_P75_AF0
    {GPIO_P75, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 0},
    #endif
    #ifdef I2C3_SCL_P04_AF0
    {GPIO_P04, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 0},
    #endif
    #ifdef I2C4_SCL_P30_AF0
    {GPIO_P30, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 0},
    #endif
    #ifdef I2C5_SCL_P15_AF0
    {GPIO_P15, HAL_LL_I2C5_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_5 ), 0},
    #endif
    #ifdef I2C6_SCL_P70_AF0
    {GPIO_P70, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 0},
    #endif

    {HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC}
};

/*!< I2C SDA Pins. */
static const hal_ll_i2c_pin_map_t hal_ll_i2c_sda_map[] = {
    #ifdef I2C0_SDA_P61_AF0
    {GPIO_P61, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 0},
    #endif
    #ifdef I2C0_SDA_P15_AF1
    {GPIO_P15, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1},
    #endif
    #ifdef I2C0_SDA_P41_AF1
    {GPIO_P41, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1},
    #endif
    #ifdef I2C0_SDA_P145_AF2
    {GPIO_P145, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 2},
    #endif
    #ifdef I2C1_SDA_P63_AF0
    {GPIO_P63, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 0},
    #endif
    #ifdef I2C1_SDA_P64_AF1
    {GPIO_P64, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 1},
    #endif
    #ifdef I2C1_SDA_P96_AF2
    {GPIO_P96, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 2},
    #endif
    #ifdef I2C1_SDA_P83_AF3
    {GPIO_P83, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 3},
    #endif
    #ifdef I2C2_SDA_P17_AF0
    {GPIO_P17, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 0},
    #endif
    #ifdef I2C2_SDA_P26_AF1
    {GPIO_P26, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 1},
    #endif
    #ifdef I2C2_SDA_P42_AF2
    {GPIO_P42, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 2},
    #endif
    #ifdef I2C3_SDA_P53_AF0
    {GPIO_P53, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 0},
    #endif
    #ifdef I2C3_SDA_P47_AF1
    {GPIO_P47, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 1},
    #endif
    #ifdef I2C3_SDA_P94_AF2
    {GPIO_P94, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 2},
    #endif
    #ifdef I2C3_SDA_P96_AF3
    {GPIO_P96, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 3},
    #endif
    #ifdef I2C4_SDA_P06_AF0
    {GPIO_P06, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 0},
    #endif
    #ifdef I2C4_SDA_P41_AF1
    {GPIO_P41, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 1},
    #endif
    #ifdef I2C4_SDA_P81_AF2
    {GPIO_P81, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 2},
    #endif
    #ifdef I2C4_SDA_P86_AF3
    {GPIO_P86, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 3},
    #endif
    #ifdef I2C5_SDA_P11_AF0
    {GPIO_P11, HAL_LL_I2C5_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_5 ), 0},
    #endif
    #ifdef I2C5_SDA_P43_AF1
    {GPIO_P43, HAL_LL_I2C5_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_5 ), 1},
    #endif
    #ifdef I2C6_SDA_P76_AF0
    {GPIO_P76, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 0},
    #endif
    #ifdef I2C6_SDA_P147_AF1
    {GPIO_P147, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 1},
    #endif
    #ifdef I2C6_SDA_P03_AF2
    {GPIO_P03, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 2},
    #endif
    #ifdef I2C7_SDA_P26_AF0
    {GPIO_P26, HAL_LL_I2C7_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_7 ), 0},
    #endif
    #ifdef I2C7_SDA_P47_AF1
    {GPIO_P47, HAL_LL_I2C7_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_7 ), 1},
    #endif
    #ifdef I2C8_SDA_P44_AF0
    {GPIO_P44, HAL_LL_I2C8_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_8 ), 0},
    #endif
    #ifdef I2C8_SDA_P125_AF1
    {GPIO_P125, HAL_LL_I2C8_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_8 ), 1},
    #endif
    #ifdef I2C8_SDA_P34_AF2
    {GPIO_P34, HAL_LL_I2C8_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_8 ), 2},
    #endif
    #ifdef I2C9_SDA_P46_AF0
    {GPIO_P46, HAL_LL_I2C9_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_9 ), 0},
    #endif
    #ifdef I2C9_SDA_P03_AF1
    {GPIO_P03, HAL_LL_I2C9_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_9 ), 1},
    #endif
    #ifdef I2C9_SDA_P03_AF2
    {GPIO_P03, HAL_LL_I2C9_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_9 ), 2},
    #endif
    #ifdef I2C0_SDA_P13_AF1
    {GPIO_P13, HAL_LL_I2C0_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_0 ), 1},
    #endif
    #ifdef I2C1_SDA_P11_AF0
    {GPIO_P11, HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), 0},
    #endif
    #ifdef I2C2_SDA_P74_AF0
    {GPIO_P74, HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), 0},
    #endif
    #ifdef I2C3_SDA_P03_AF0
    {GPIO_P03, HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), 0},
    #endif
    #ifdef I2C4_SDA_P17_AF0
    {GPIO_P17, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 0},
    #endif
    #ifdef I2C4_SDA_P50_AF0
    {GPIO_P50, HAL_LL_I2C4_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_4 ), 0},
    #endif
    #ifdef I2C5_SDA_P14_AF0
    {GPIO_P14, HAL_LL_I2C5_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_5 ), 0},
    #endif
    #ifdef I2C6_SDA_P71_AF0
    {GPIO_P71, HAL_LL_I2C6_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_6 ), 0},
    #endif

    {HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC}
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_I2C_PIN_MAP_H_
// ------------------------------------------------------------------------- END
