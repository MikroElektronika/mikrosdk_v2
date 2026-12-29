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

    {HAL_LL_PIN_NC, HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC}
};

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SPI_MASTER_PIN_MAP_H_
// ------------------------------------------------------------------------- END
