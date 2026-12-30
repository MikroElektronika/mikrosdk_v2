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
 * @file  hal_ll_spi_master_pin_map.h
 * @brief SPI HAL LOW LEVEL MASTER PIN MAP.
 */

#ifndef HAL_LL_SPI_MASTER_PIN_MAP_H_
#define HAL_LL_SPI_MASTER_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

/*!< @brief Helper macro for getting adequate module index number */
#define hal_ll_spi_master_module_num(_module_num) ((_module_num) - 1)

/*!< @brief SPI pin structure. */
typedef struct {
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t af;
} hal_ll_spi_master_pin_map_t;

/*!< SPI SCK pins, af is the pin function (PID) number. */
static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_sck_map[] = {
    #ifdef SPI1_SCK_P000_AF21
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P001_AF21
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P002_AF21
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P003_AF21
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P004_AF21
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P005_AF21
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P006_AF21
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P007_AF21
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P008_AF21
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P009_AF21
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P010_AF21
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P011_AF21
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P012_AF21
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P013_AF21
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P014_AF21
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P015_AF21
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P016_AF21
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P017_AF21
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P018_AF21
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P019_AF21
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P020_AF21
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P021_AF21
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P022_AF21
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P023_AF21
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P024_AF21
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P025_AF21
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P026_AF21
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P027_AF21
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P028_AF21
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P029_AF21
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P030_AF21
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P031_AF21
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P100_AF21
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P101_AF21
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P102_AF21
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P103_AF21
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P104_AF21
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P105_AF21
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P106_AF21
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P107_AF21
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P200_AF21
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P201_AF21
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P202_AF21
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P203_AF21
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P204_AF21
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P205_AF21
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI1_SCK_P206_AF21
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 21U},
    #endif
    #ifdef SPI2_SCK_P000_AF26
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P001_AF26
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P002_AF26
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P003_AF26
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P004_AF26
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P005_AF26
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P006_AF26
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P007_AF26
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P008_AF26
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P009_AF26
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P010_AF26
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P011_AF26
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P012_AF26
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P013_AF26
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P014_AF26
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P015_AF26
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P016_AF26
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P017_AF26
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P018_AF26
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P019_AF26
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P020_AF26
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P021_AF26
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P022_AF26
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P023_AF26
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P024_AF26
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P025_AF26
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P026_AF26
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P027_AF26
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P028_AF26
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P029_AF26
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P030_AF26
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P031_AF26
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P100_AF26
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P101_AF26
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P102_AF26
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P103_AF26
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P104_AF26
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P105_AF26
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P106_AF26
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P107_AF26
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P200_AF26
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P201_AF26
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P202_AF26
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P203_AF26
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P204_AF26
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P205_AF26
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI2_SCK_P206_AF26
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 26U},
    #endif
    #ifdef SPI3_SCK_P000_AF31
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P001_AF31
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P002_AF31
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P003_AF31
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P004_AF31
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P005_AF31
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P006_AF31
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P007_AF31
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P008_AF31
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P009_AF31
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P010_AF31
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P011_AF31
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P012_AF31
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P013_AF31
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P014_AF31
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P015_AF31
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P016_AF31
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P017_AF31
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P018_AF31
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P019_AF31
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P020_AF31
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P021_AF31
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P022_AF31
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P023_AF31
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P024_AF31
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P025_AF31
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P026_AF31
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P027_AF31
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P028_AF31
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P029_AF31
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P030_AF31
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P031_AF31
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P100_AF31
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P101_AF31
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P102_AF31
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P103_AF31
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P104_AF31
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P105_AF31
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P106_AF31
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P107_AF31
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P200_AF31
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P201_AF31
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P202_AF31
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P203_AF31
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P204_AF31
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P205_AF31
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
    #ifdef SPI3_SCK_P206_AF31
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 31U},
    #endif
};

/*!< SPI MISO pins, af is the pin function (PID) number. */
static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_miso_map[] = {
    #ifdef SPI1_MISO_P000_AF19
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P001_AF19
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P002_AF19
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P003_AF19
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P004_AF19
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P005_AF19
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P006_AF19
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P007_AF19
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P008_AF19
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P009_AF19
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P010_AF19
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P011_AF19
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P012_AF19
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P013_AF19
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P014_AF19
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P015_AF19
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P016_AF19
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P017_AF19
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P018_AF19
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P019_AF19
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P020_AF19
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P021_AF19
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P022_AF19
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P023_AF19
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P024_AF19
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P025_AF19
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P026_AF19
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P027_AF19
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P028_AF19
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P029_AF19
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P030_AF19
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P031_AF19
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P100_AF19
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P101_AF19
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P102_AF19
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P103_AF19
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P104_AF19
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P105_AF19
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P106_AF19
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P107_AF19
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P200_AF19
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P201_AF19
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P202_AF19
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P203_AF19
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P204_AF19
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P205_AF19
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI1_MISO_P206_AF19
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 19U},
    #endif
    #ifdef SPI2_MISO_P000_AF24
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P001_AF24
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P002_AF24
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P003_AF24
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P004_AF24
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P005_AF24
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P006_AF24
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P007_AF24
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P008_AF24
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P009_AF24
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P010_AF24
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P011_AF24
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P012_AF24
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P013_AF24
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P014_AF24
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P015_AF24
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P016_AF24
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P017_AF24
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P018_AF24
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P019_AF24
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P020_AF24
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P021_AF24
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P022_AF24
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P023_AF24
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P024_AF24
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P025_AF24
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P026_AF24
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P027_AF24
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P028_AF24
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P029_AF24
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P030_AF24
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P031_AF24
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P100_AF24
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P101_AF24
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P102_AF24
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P103_AF24
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P104_AF24
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P105_AF24
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P106_AF24
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P107_AF24
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P200_AF24
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P201_AF24
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P202_AF24
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P203_AF24
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P204_AF24
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P205_AF24
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI2_MISO_P206_AF24
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 24U},
    #endif
    #ifdef SPI3_MISO_P000_AF29
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P001_AF29
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P002_AF29
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P003_AF29
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P004_AF29
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P005_AF29
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P006_AF29
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P007_AF29
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P008_AF29
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P009_AF29
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P010_AF29
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P011_AF29
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P012_AF29
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P013_AF29
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P014_AF29
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P015_AF29
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P016_AF29
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P017_AF29
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P018_AF29
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P019_AF29
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P020_AF29
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P021_AF29
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P022_AF29
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P023_AF29
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P024_AF29
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P025_AF29
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P026_AF29
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P027_AF29
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P028_AF29
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P029_AF29
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P030_AF29
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P031_AF29
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P100_AF29
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P101_AF29
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P102_AF29
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P103_AF29
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P104_AF29
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P105_AF29
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P106_AF29
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P107_AF29
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P200_AF29
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P201_AF29
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P202_AF29
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P203_AF29
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P204_AF29
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P205_AF29
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
    #ifdef SPI3_MISO_P206_AF29
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 29U},
    #endif
};

/*!< SPI MOSI pins, af is the pin function (PID) number. */
static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_mosi_map[] = {
    #ifdef SPI1_MOSI_P000_AF20
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P001_AF20
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P002_AF20
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P003_AF20
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P004_AF20
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P005_AF20
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P006_AF20
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P007_AF20
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P008_AF20
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P009_AF20
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P010_AF20
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P011_AF20
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P012_AF20
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P013_AF20
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P014_AF20
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P015_AF20
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P016_AF20
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P017_AF20
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P018_AF20
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P019_AF20
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P020_AF20
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P021_AF20
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P022_AF20
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P023_AF20
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P024_AF20
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P025_AF20
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P026_AF20
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P027_AF20
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P028_AF20
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P029_AF20
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P030_AF20
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P031_AF20
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P100_AF20
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P101_AF20
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P102_AF20
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P103_AF20
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P104_AF20
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P105_AF20
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P106_AF20
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P107_AF20
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P200_AF20
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P201_AF20
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P202_AF20
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P203_AF20
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P204_AF20
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P205_AF20
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI1_MOSI_P206_AF20
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 20U},
    #endif
    #ifdef SPI2_MOSI_P000_AF25
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P001_AF25
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P002_AF25
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P003_AF25
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P004_AF25
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P005_AF25
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P006_AF25
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P007_AF25
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P008_AF25
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P009_AF25
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P010_AF25
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P011_AF25
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P012_AF25
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P013_AF25
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P014_AF25
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P015_AF25
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P016_AF25
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P017_AF25
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P018_AF25
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P019_AF25
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P020_AF25
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P021_AF25
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P022_AF25
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P023_AF25
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P024_AF25
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P025_AF25
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P026_AF25
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P027_AF25
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P028_AF25
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P029_AF25
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P030_AF25
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P031_AF25
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P100_AF25
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P101_AF25
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P102_AF25
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P103_AF25
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P104_AF25
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P105_AF25
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P106_AF25
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P107_AF25
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P200_AF25
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P201_AF25
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P202_AF25
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P203_AF25
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P204_AF25
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P205_AF25
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI2_MOSI_P206_AF25
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 25U},
    #endif
    #ifdef SPI3_MOSI_P000_AF30
    {GPIO_P000, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P001_AF30
    {GPIO_P001, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P002_AF30
    {GPIO_P002, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P003_AF30
    {GPIO_P003, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P004_AF30
    {GPIO_P004, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P005_AF30
    {GPIO_P005, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P006_AF30
    {GPIO_P006, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P007_AF30
    {GPIO_P007, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P008_AF30
    {GPIO_P008, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P009_AF30
    {GPIO_P009, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P010_AF30
    {GPIO_P010, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P011_AF30
    {GPIO_P011, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P012_AF30
    {GPIO_P012, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P013_AF30
    {GPIO_P013, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P014_AF30
    {GPIO_P014, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P015_AF30
    {GPIO_P015, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P016_AF30
    {GPIO_P016, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P017_AF30
    {GPIO_P017, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P018_AF30
    {GPIO_P018, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P019_AF30
    {GPIO_P019, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P020_AF30
    {GPIO_P020, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P021_AF30
    {GPIO_P021, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P022_AF30
    {GPIO_P022, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P023_AF30
    {GPIO_P023, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P024_AF30
    {GPIO_P024, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P025_AF30
    {GPIO_P025, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P026_AF30
    {GPIO_P026, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P027_AF30
    {GPIO_P027, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P028_AF30
    {GPIO_P028, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P029_AF30
    {GPIO_P029, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P030_AF30
    {GPIO_P030, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P031_AF30
    {GPIO_P031, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P100_AF30
    {GPIO_P100, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P101_AF30
    {GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P102_AF30
    {GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P103_AF30
    {GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P104_AF30
    {GPIO_P104, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P105_AF30
    {GPIO_P105, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P106_AF30
    {GPIO_P106, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P107_AF30
    {GPIO_P107, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P200_AF30
    {GPIO_P200, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P201_AF30
    {GPIO_P201, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P202_AF30
    {GPIO_P202, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P203_AF30
    {GPIO_P203, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P204_AF30
    {GPIO_P204, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P205_AF30
    {GPIO_P205, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
    #ifdef SPI3_MOSI_P206_AF30
    {GPIO_P206, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 30U},
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SPI_MASTER_PIN_MAP_H_
// ------------------------------------------------------------------------- END
