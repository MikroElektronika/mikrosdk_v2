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
    uint8_t module_index;
    uint8_t af;
} hal_ll_i2c_pin_map_t;

/*!< I2C SCL pins, af is the pin function (PID) number. */
static const hal_ll_i2c_pin_map_t hal_ll_i2c_scl_map[] = {
    #ifdef I2C1_SCL_P000_AF34
    {GPIO_P000, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P001_AF34
    {GPIO_P001, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P002_AF34
    {GPIO_P002, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P003_AF34
    {GPIO_P003, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P004_AF34
    {GPIO_P004, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P005_AF34
    {GPIO_P005, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P006_AF34
    {GPIO_P006, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P007_AF34
    {GPIO_P007, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P008_AF34
    {GPIO_P008, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P009_AF34
    {GPIO_P009, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P010_AF34
    {GPIO_P010, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P011_AF34
    {GPIO_P011, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P012_AF34
    {GPIO_P012, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P013_AF34
    {GPIO_P013, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P014_AF34
    {GPIO_P014, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P015_AF34
    {GPIO_P015, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P016_AF34
    {GPIO_P016, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P017_AF34
    {GPIO_P017, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P018_AF34
    {GPIO_P018, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P019_AF34
    {GPIO_P019, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P020_AF34
    {GPIO_P020, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P021_AF34
    {GPIO_P021, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P022_AF34
    {GPIO_P022, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P023_AF34
    {GPIO_P023, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P024_AF34
    {GPIO_P024, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P025_AF34
    {GPIO_P025, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P026_AF34
    {GPIO_P026, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P027_AF34
    {GPIO_P027, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P028_AF34
    {GPIO_P028, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P029_AF34
    {GPIO_P029, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P030_AF34
    {GPIO_P030, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P031_AF34
    {GPIO_P031, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P100_AF34
    {GPIO_P100, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P101_AF34
    {GPIO_P101, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P102_AF34
    {GPIO_P102, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P103_AF34
    {GPIO_P103, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P104_AF34
    {GPIO_P104, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P105_AF34
    {GPIO_P105, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P106_AF34
    {GPIO_P106, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P107_AF34
    {GPIO_P107, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P200_AF34
    {GPIO_P200, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P201_AF34
    {GPIO_P201, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P202_AF34
    {GPIO_P202, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P203_AF34
    {GPIO_P203, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P204_AF34
    {GPIO_P204, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P205_AF34
    {GPIO_P205, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C1_SCL_P206_AF34
    {GPIO_P206, hal_ll_i2c_module_num( I2C_MODULE_1 ), 34U},
    #endif
    #ifdef I2C2_SCL_P000_AF36
    {GPIO_P000, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P001_AF36
    {GPIO_P001, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P002_AF36
    {GPIO_P002, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P003_AF36
    {GPIO_P003, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P004_AF36
    {GPIO_P004, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P005_AF36
    {GPIO_P005, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P006_AF36
    {GPIO_P006, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P007_AF36
    {GPIO_P007, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P008_AF36
    {GPIO_P008, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P009_AF36
    {GPIO_P009, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P010_AF36
    {GPIO_P010, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P011_AF36
    {GPIO_P011, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P012_AF36
    {GPIO_P012, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P013_AF36
    {GPIO_P013, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P014_AF36
    {GPIO_P014, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P015_AF36
    {GPIO_P015, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P016_AF36
    {GPIO_P016, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P017_AF36
    {GPIO_P017, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P018_AF36
    {GPIO_P018, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P019_AF36
    {GPIO_P019, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P020_AF36
    {GPIO_P020, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P021_AF36
    {GPIO_P021, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P022_AF36
    {GPIO_P022, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P023_AF36
    {GPIO_P023, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P024_AF36
    {GPIO_P024, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P025_AF36
    {GPIO_P025, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P026_AF36
    {GPIO_P026, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P027_AF36
    {GPIO_P027, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P028_AF36
    {GPIO_P028, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P029_AF36
    {GPIO_P029, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P030_AF36
    {GPIO_P030, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P031_AF36
    {GPIO_P031, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P100_AF36
    {GPIO_P100, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P101_AF36
    {GPIO_P101, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P102_AF36
    {GPIO_P102, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P103_AF36
    {GPIO_P103, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P104_AF36
    {GPIO_P104, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P105_AF36
    {GPIO_P105, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P106_AF36
    {GPIO_P106, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P107_AF36
    {GPIO_P107, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P200_AF36
    {GPIO_P200, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P201_AF36
    {GPIO_P201, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P202_AF36
    {GPIO_P202, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P203_AF36
    {GPIO_P203, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P204_AF36
    {GPIO_P204, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P205_AF36
    {GPIO_P205, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C2_SCL_P206_AF36
    {GPIO_P206, hal_ll_i2c_module_num( I2C_MODULE_2 ), 36U},
    #endif
    #ifdef I2C3_SCL_P000_AF38
    {GPIO_P000, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P001_AF38
    {GPIO_P001, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P002_AF38
    {GPIO_P002, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P003_AF38
    {GPIO_P003, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P004_AF38
    {GPIO_P004, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P005_AF38
    {GPIO_P005, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P006_AF38
    {GPIO_P006, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P007_AF38
    {GPIO_P007, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P008_AF38
    {GPIO_P008, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P009_AF38
    {GPIO_P009, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P010_AF38
    {GPIO_P010, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P011_AF38
    {GPIO_P011, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P012_AF38
    {GPIO_P012, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P013_AF38
    {GPIO_P013, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P014_AF38
    {GPIO_P014, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P015_AF38
    {GPIO_P015, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P016_AF38
    {GPIO_P016, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P017_AF38
    {GPIO_P017, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P018_AF38
    {GPIO_P018, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P019_AF38
    {GPIO_P019, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P020_AF38
    {GPIO_P020, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P021_AF38
    {GPIO_P021, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P022_AF38
    {GPIO_P022, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P023_AF38
    {GPIO_P023, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P024_AF38
    {GPIO_P024, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P025_AF38
    {GPIO_P025, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P026_AF38
    {GPIO_P026, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P027_AF38
    {GPIO_P027, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P028_AF38
    {GPIO_P028, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P029_AF38
    {GPIO_P029, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P030_AF38
    {GPIO_P030, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P031_AF38
    {GPIO_P031, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P100_AF38
    {GPIO_P100, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P101_AF38
    {GPIO_P101, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P102_AF38
    {GPIO_P102, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P103_AF38
    {GPIO_P103, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P104_AF38
    {GPIO_P104, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P105_AF38
    {GPIO_P105, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P106_AF38
    {GPIO_P106, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P107_AF38
    {GPIO_P107, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P200_AF38
    {GPIO_P200, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P201_AF38
    {GPIO_P201, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P202_AF38
    {GPIO_P202, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P203_AF38
    {GPIO_P203, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P204_AF38
    {GPIO_P204, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P205_AF38
    {GPIO_P205, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
    #ifdef I2C3_SCL_P206_AF38
    {GPIO_P206, hal_ll_i2c_module_num( I2C_MODULE_3 ), 38U},
    #endif
};

/*!< I2C SDA pins, af is the pin function (PID) number. */
static const hal_ll_i2c_pin_map_t hal_ll_i2c_sda_map[] = {
    #ifdef I2C1_SDA_P000_AF35
    {GPIO_P000, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P001_AF35
    {GPIO_P001, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P002_AF35
    {GPIO_P002, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P003_AF35
    {GPIO_P003, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P004_AF35
    {GPIO_P004, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P005_AF35
    {GPIO_P005, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P006_AF35
    {GPIO_P006, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P007_AF35
    {GPIO_P007, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P008_AF35
    {GPIO_P008, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P009_AF35
    {GPIO_P009, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P010_AF35
    {GPIO_P010, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P011_AF35
    {GPIO_P011, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P012_AF35
    {GPIO_P012, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P013_AF35
    {GPIO_P013, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P014_AF35
    {GPIO_P014, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P015_AF35
    {GPIO_P015, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P016_AF35
    {GPIO_P016, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P017_AF35
    {GPIO_P017, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P018_AF35
    {GPIO_P018, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P019_AF35
    {GPIO_P019, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P020_AF35
    {GPIO_P020, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P021_AF35
    {GPIO_P021, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P022_AF35
    {GPIO_P022, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P023_AF35
    {GPIO_P023, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P024_AF35
    {GPIO_P024, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P025_AF35
    {GPIO_P025, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P026_AF35
    {GPIO_P026, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P027_AF35
    {GPIO_P027, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P028_AF35
    {GPIO_P028, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P029_AF35
    {GPIO_P029, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P030_AF35
    {GPIO_P030, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P031_AF35
    {GPIO_P031, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P100_AF35
    {GPIO_P100, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P101_AF35
    {GPIO_P101, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P102_AF35
    {GPIO_P102, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P103_AF35
    {GPIO_P103, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P104_AF35
    {GPIO_P104, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P105_AF35
    {GPIO_P105, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P106_AF35
    {GPIO_P106, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P107_AF35
    {GPIO_P107, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P200_AF35
    {GPIO_P200, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P201_AF35
    {GPIO_P201, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P202_AF35
    {GPIO_P202, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P203_AF35
    {GPIO_P203, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P204_AF35
    {GPIO_P204, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P205_AF35
    {GPIO_P205, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C1_SDA_P206_AF35
    {GPIO_P206, hal_ll_i2c_module_num( I2C_MODULE_1 ), 35U},
    #endif
    #ifdef I2C2_SDA_P000_AF37
    {GPIO_P000, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P001_AF37
    {GPIO_P001, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P002_AF37
    {GPIO_P002, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P003_AF37
    {GPIO_P003, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P004_AF37
    {GPIO_P004, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P005_AF37
    {GPIO_P005, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P006_AF37
    {GPIO_P006, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P007_AF37
    {GPIO_P007, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P008_AF37
    {GPIO_P008, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P009_AF37
    {GPIO_P009, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P010_AF37
    {GPIO_P010, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P011_AF37
    {GPIO_P011, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P012_AF37
    {GPIO_P012, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P013_AF37
    {GPIO_P013, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P014_AF37
    {GPIO_P014, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P015_AF37
    {GPIO_P015, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P016_AF37
    {GPIO_P016, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P017_AF37
    {GPIO_P017, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P018_AF37
    {GPIO_P018, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P019_AF37
    {GPIO_P019, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P020_AF37
    {GPIO_P020, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P021_AF37
    {GPIO_P021, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P022_AF37
    {GPIO_P022, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P023_AF37
    {GPIO_P023, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P024_AF37
    {GPIO_P024, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P025_AF37
    {GPIO_P025, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P026_AF37
    {GPIO_P026, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P027_AF37
    {GPIO_P027, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P028_AF37
    {GPIO_P028, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P029_AF37
    {GPIO_P029, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P030_AF37
    {GPIO_P030, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P031_AF37
    {GPIO_P031, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P100_AF37
    {GPIO_P100, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P101_AF37
    {GPIO_P101, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P102_AF37
    {GPIO_P102, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P103_AF37
    {GPIO_P103, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P104_AF37
    {GPIO_P104, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P105_AF37
    {GPIO_P105, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P106_AF37
    {GPIO_P106, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P107_AF37
    {GPIO_P107, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P200_AF37
    {GPIO_P200, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P201_AF37
    {GPIO_P201, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P202_AF37
    {GPIO_P202, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P203_AF37
    {GPIO_P203, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P204_AF37
    {GPIO_P204, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P205_AF37
    {GPIO_P205, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C2_SDA_P206_AF37
    {GPIO_P206, hal_ll_i2c_module_num( I2C_MODULE_2 ), 37U},
    #endif
    #ifdef I2C3_SDA_P000_AF39
    {GPIO_P000, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P001_AF39
    {GPIO_P001, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P002_AF39
    {GPIO_P002, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P003_AF39
    {GPIO_P003, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P004_AF39
    {GPIO_P004, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P005_AF39
    {GPIO_P005, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P006_AF39
    {GPIO_P006, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P007_AF39
    {GPIO_P007, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P008_AF39
    {GPIO_P008, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P009_AF39
    {GPIO_P009, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P010_AF39
    {GPIO_P010, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P011_AF39
    {GPIO_P011, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P012_AF39
    {GPIO_P012, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P013_AF39
    {GPIO_P013, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P014_AF39
    {GPIO_P014, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P015_AF39
    {GPIO_P015, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P016_AF39
    {GPIO_P016, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P017_AF39
    {GPIO_P017, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P018_AF39
    {GPIO_P018, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P019_AF39
    {GPIO_P019, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P020_AF39
    {GPIO_P020, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P021_AF39
    {GPIO_P021, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P022_AF39
    {GPIO_P022, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P023_AF39
    {GPIO_P023, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P024_AF39
    {GPIO_P024, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P025_AF39
    {GPIO_P025, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P026_AF39
    {GPIO_P026, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P027_AF39
    {GPIO_P027, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P028_AF39
    {GPIO_P028, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P029_AF39
    {GPIO_P029, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P030_AF39
    {GPIO_P030, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P031_AF39
    {GPIO_P031, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P100_AF39
    {GPIO_P100, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P101_AF39
    {GPIO_P101, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P102_AF39
    {GPIO_P102, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P103_AF39
    {GPIO_P103, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P104_AF39
    {GPIO_P104, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P105_AF39
    {GPIO_P105, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P106_AF39
    {GPIO_P106, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P107_AF39
    {GPIO_P107, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P200_AF39
    {GPIO_P200, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P201_AF39
    {GPIO_P201, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P202_AF39
    {GPIO_P202, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P203_AF39
    {GPIO_P203, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P204_AF39
    {GPIO_P204, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P205_AF39
    {GPIO_P205, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
    #ifdef I2C3_SDA_P206_AF39
    {GPIO_P206, hal_ll_i2c_module_num( I2C_MODULE_3 ), 39U},
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_I2C_PIN_MAP_H_
// ------------------------------------------------------------------------- END
