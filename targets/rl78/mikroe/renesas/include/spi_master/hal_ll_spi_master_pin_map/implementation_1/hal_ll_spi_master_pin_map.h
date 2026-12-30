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
    hal_ll_base_addr_t base;
    uint8_t module_index;
    uint8_t af; /*!< PIOR routing value, see hal_ll_pior_af_to_value(). */
} hal_ll_spi_master_pin_map_t;

/*!< SPI SCK pins. */
static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_sck_map[] = {
    #ifdef SPI3_SCK_P10_AF0
    {GPIO_P10, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif
    #ifdef SPI7_SCK_P140_AF0
    {GPIO_P140, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 0},
    #endif
    #ifdef SPI5_SCK_P70_AF0
    {GPIO_P70, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 0},
    #endif
    #ifdef SPI0_SCK_P30_AF0
    {GPIO_P30, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI0_SCK_P55_AF1
    {GPIO_P55, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 1},
    #endif
    #ifdef SPI1_SCK_P75_AF0
    {GPIO_P75, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 0},
    #endif
    #ifdef SPI2_SCK_P04_AF0
    {GPIO_P04, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 0},
    #endif
    #ifdef SPI4_SCK_P15_AF0
    {GPIO_P15, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 0},
    #endif
    #ifdef SPI0_SCK_P16_AF0
    {GPIO_P16, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI0_SCK_P22_AF1
    {GPIO_P22, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 1},
    #endif
    #ifdef SPI0_SCK_P40_AF2
    {GPIO_P40, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 2},
    #endif
    #ifdef SPI1_SCK_P54_AF0
    {GPIO_P54, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 0},
    #endif
    #ifdef SPI1_SCK_P46_AF1
    {GPIO_P46, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 1},
    #endif
    #ifdef SPI1_SCK_P93_AF2
    {GPIO_P93, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 2},
    #endif
    #ifdef SPI1_SCK_P97_AF3
    {GPIO_P97, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 3},
    #endif
    #ifdef SPI2_SCK_P05_AF0
    {GPIO_P05, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 0},
    #endif
    #ifdef SPI2_SCK_P66_AF1
    {GPIO_P66, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 1},
    #endif
    #ifdef SPI2_SCK_P82_AF2
    {GPIO_P82, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 2},
    #endif
    #ifdef SPI2_SCK_P85_AF3
    {GPIO_P85, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 3},
    #endif
    #ifdef SPI3_SCK_P44_AF1
    {GPIO_P44, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 1},
    #endif
    #ifdef SPI4_SCK_P75_AF0
    {GPIO_P75, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 0},
    #endif
    #ifdef SPI4_SCK_P80_AF1
    {GPIO_P80, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 1},
    #endif
    #ifdef SPI4_SCK_P02_AF2
    {GPIO_P02, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 2},
    #endif
    #ifdef SPI5_SCK_P22_AF0
    {GPIO_P22, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 0},
    #endif
    #ifdef SPI5_SCK_P46_AF1
    {GPIO_P46, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 1},
    #endif
    #ifdef SPI6_SCK_P45_AF0
    {GPIO_P45, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 0},
    #endif
    #ifdef SPI6_SCK_P85_AF1
    {GPIO_P85, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 1},
    #endif
    #ifdef SPI6_SCK_P33_AF2
    {GPIO_P33, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 2},
    #endif
    #ifdef SPI7_SCK_P02_AF1
    {GPIO_P02, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 1},
    #endif
    #ifdef SPI7_SCK_P02_AF2
    {GPIO_P02, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 2},
    #endif
    #ifdef SPI0_SCK_P10_AF0
    {GPIO_P10, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI3_SCK_P30_AF0
    {GPIO_P30, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif

    {HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC}
};

/*!< SPI MOSI pins. */
static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_mosi_map[] = {
    #ifdef SPI3_MOSI_P12_AF0
    {GPIO_P12, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif
    #ifdef SPI7_MOSI_P47_AF0
    {GPIO_P47, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 0},
    #endif
    #ifdef SPI5_MOSI_P72_AF0
    {GPIO_P72, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 0},
    #endif
    #ifdef SPI0_MOSI_P51_AF0
    {GPIO_P51, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI0_MOSI_P17_AF1
    {GPIO_P17, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 1},
    #endif
    #ifdef SPI1_MOSI_P73_AF0
    {GPIO_P73, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 0},
    #endif
    #ifdef SPI2_MOSI_P02_AF0
    {GPIO_P02, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 0},
    #endif
    #ifdef SPI4_MOSI_P13_AF0
    {GPIO_P13, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 0},
    #endif
    #ifdef SPI0_MOSI_P00_AF0
    {GPIO_P00, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI0_MOSI_P27_AF1
    {GPIO_P27, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 1},
    #endif
    #ifdef SPI0_MOSI_P41_AF2
    {GPIO_P41, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 2},
    #endif
    #ifdef SPI1_MOSI_P52_AF0
    {GPIO_P52, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 0},
    #endif
    #ifdef SPI1_MOSI_P130_AF1
    {GPIO_P130, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 1},
    #endif
    #ifdef SPI1_MOSI_P95_AF2
    {GPIO_P95, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 2},
    #endif
    #ifdef SPI1_MOSI_P95_AF3
    {GPIO_P95, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 3},
    #endif
    #ifdef SPI2_MOSI_P07_AF0
    {GPIO_P07, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 0},
    #endif
    #ifdef SPI2_MOSI_P42_AF1
    {GPIO_P42, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 1},
    #endif
    #ifdef SPI2_MOSI_P07_AF2
    {GPIO_P07, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 2},
    #endif
    #ifdef SPI2_MOSI_P87_AF3
    {GPIO_P87, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 3},
    #endif
    #ifdef SPI3_MOSI_P42_AF1
    {GPIO_P42, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 1},
    #endif
    #ifdef SPI4_MOSI_P77_AF0
    {GPIO_P77, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 0},
    #endif
    #ifdef SPI4_MOSI_P146_AF1
    {GPIO_P146, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 1},
    #endif
    #ifdef SPI4_MOSI_P04_AF2
    {GPIO_P04, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 2},
    #endif
    #ifdef SPI5_MOSI_P27_AF0
    {GPIO_P27, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 0},
    #endif
    #ifdef SPI5_MOSI_P130_AF1
    {GPIO_P130, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 1},
    #endif
    #ifdef SPI6_MOSI_P43_AF0
    {GPIO_P43, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 0},
    #endif
    #ifdef SPI6_MOSI_P35_AF1
    {GPIO_P35, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 1},
    #endif
    #ifdef SPI6_MOSI_P35_AF2
    {GPIO_P35, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 2},
    #endif
    #ifdef SPI7_MOSI_P146_AF1
    {GPIO_P146, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 1},
    #endif
    #ifdef SPI7_MOSI_P01_AF2
    {GPIO_P01, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 2},
    #endif
    #ifdef SPI0_MOSI_P12_AF0
    {GPIO_P12, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI3_MOSI_P16_AF0
    {GPIO_P16, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif
    #ifdef SPI3_MOSI_P51_AF0
    {GPIO_P51, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif

    {HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC}
};

/*!< SPI MISO pins. */
static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_miso_map[] = {
    #ifdef SPI3_MISO_P11_AF0
    {GPIO_P11, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif
    #ifdef SPI7_MISO_P46_AF0
    {GPIO_P46, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 0},
    #endif
    #ifdef SPI5_MISO_P71_AF0
    {GPIO_P71, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 0},
    #endif
    #ifdef SPI0_MISO_P50_AF0
    {GPIO_P50, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI0_MISO_P16_AF1
    {GPIO_P16, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 1},
    #endif
    #ifdef SPI1_MISO_P74_AF0
    {GPIO_P74, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 0},
    #endif
    #ifdef SPI2_MISO_P03_AF0
    {GPIO_P03, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 0},
    #endif
    #ifdef SPI4_MISO_P14_AF0
    {GPIO_P14, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 0},
    #endif
    #ifdef SPI0_MISO_P17_AF0
    {GPIO_P17, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI0_MISO_P26_AF1
    {GPIO_P26, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 1},
    #endif
    #ifdef SPI0_MISO_P42_AF2
    {GPIO_P42, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 2},
    #endif
    #ifdef SPI1_MISO_P53_AF0
    {GPIO_P53, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 0},
    #endif
    #ifdef SPI1_MISO_P47_AF1
    {GPIO_P47, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 1},
    #endif
    #ifdef SPI1_MISO_P94_AF2
    {GPIO_P94, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 2},
    #endif
    #ifdef SPI1_MISO_P96_AF3
    {GPIO_P96, HAL_LL_SPI1_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_1), 3},
    #endif
    #ifdef SPI2_MISO_P06_AF0
    {GPIO_P06, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 0},
    #endif
    #ifdef SPI2_MISO_P41_AF1
    {GPIO_P41, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 1},
    #endif
    #ifdef SPI2_MISO_P81_AF2
    {GPIO_P81, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 2},
    #endif
    #ifdef SPI2_MISO_P86_AF3
    {GPIO_P86, HAL_LL_SPI2_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_2), 3},
    #endif
    #ifdef SPI3_MISO_P43_AF1
    {GPIO_P43, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 1},
    #endif
    #ifdef SPI4_MISO_P76_AF0
    {GPIO_P76, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 0},
    #endif
    #ifdef SPI4_MISO_P147_AF1
    {GPIO_P147, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 1},
    #endif
    #ifdef SPI4_MISO_P03_AF2
    {GPIO_P03, HAL_LL_SPI4_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_4), 2},
    #endif
    #ifdef SPI5_MISO_P26_AF0
    {GPIO_P26, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 0},
    #endif
    #ifdef SPI5_MISO_P47_AF1
    {GPIO_P47, HAL_LL_SPI5_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_5), 1},
    #endif
    #ifdef SPI6_MISO_P44_AF0
    {GPIO_P44, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 0},
    #endif
    #ifdef SPI6_MISO_P125_AF1
    {GPIO_P125, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 1},
    #endif
    #ifdef SPI6_MISO_P34_AF2
    {GPIO_P34, HAL_LL_SPI6_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_6), 2},
    #endif
    #ifdef SPI7_MISO_P03_AF1
    {GPIO_P03, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 1},
    #endif
    #ifdef SPI7_MISO_P03_AF2
    {GPIO_P03, HAL_LL_SPI7_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_7), 2},
    #endif
    #ifdef SPI0_MISO_P11_AF0
    {GPIO_P11, HAL_LL_SPI0_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_0), 0},
    #endif
    #ifdef SPI3_MISO_P17_AF0
    {GPIO_P17, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif
    #ifdef SPI3_MISO_P50_AF0
    {GPIO_P50, HAL_LL_SPI3_BASE_ADDR, hal_ll_spi_master_module_num(SPI_MODULE_3), 0},
    #endif

    {HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC}
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SPI_MASTER_PIN_MAP_H_
// ------------------------------------------------------------------------- END
