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
 * @brief SPI Master pin map.
 */

#ifndef _HAL_LL_SPI_MASTER_PIN_MAP_H_
#define _HAL_LL_SPI_MASTER_PIN_MAP_H_

#ifdef __cplusplus
extern "C"{
#endif

#include "hal_ll_pin_names.h"

#define hal_ll_spi_master_module_num(_module_num) (_module_num - 1)

typedef struct
{
    hal_ll_pin_name_t pin;
    uint8_t module_index;
    uint8_t af;
} hal_ll_spi_master_pin_map_t;

static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_sck_map[] =
{
    #ifdef SPI0_SCK_P1_1_AF1
    { GPIO_P1_1, hal_ll_spi_master_module_num( SPI_MODULE_0 ), 1 },
    #endif
    #ifdef SPI1_SCK_P2_1_AF1
    { GPIO_P2_1, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 1 },
    #endif
    #ifdef SPI2_SCK_P3_1_AF1
    { GPIO_P3_1, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 1 },
    #endif
    #ifdef SPI3_SCK_P9_5_AF1
    { GPIO_P9_5, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 1 },
    #endif
    #ifdef SPI4_SCK_P1_5_AF1
    { GPIO_P1_5, hal_ll_spi_master_module_num( SPI_MODULE_4 ), 1 },
    #endif
    #ifdef SPI5_SCK_P6_3_AF1
    { GPIO_P6_3, hal_ll_spi_master_module_num( SPI_MODULE_5 ), 1 },
    #endif
    #ifdef SPI6_SCK_P3_5_AF1
    { GPIO_P3_5, hal_ll_spi_master_module_num( SPI_MODULE_6 ), 1 },
    #endif
    #ifdef SPI7_SCK_P8_1_AF1
    { GPIO_P8_1, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
    #ifdef SPI7_SCK_P10_1_AF1
    { GPIO_P10_1, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
};

static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_miso_map[] =
{
    #ifdef SPI0_MISO_P1_2_AF1
    { GPIO_P1_2, hal_ll_spi_master_module_num( SPI_MODULE_0 ), 1 },
    #endif
    #ifdef SPI1_MISO_P2_2_AF1
    { GPIO_P2_2, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 1 },
    #endif
    #ifdef SPI2_MISO_P3_2_AF1
    { GPIO_P3_2, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 1 },
    #endif
    #ifdef SPI3_MISO_P9_6_AF1
    { GPIO_P9_6, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 1 },
    #endif
    #ifdef SPI4_MISO_P1_7_AF1
    { GPIO_P1_7, hal_ll_spi_master_module_num( SPI_MODULE_4 ), 1 },
    #endif
    #ifdef SPI5_MISO_P6_5_AF1
    { GPIO_P6_5, hal_ll_spi_master_module_num( SPI_MODULE_5 ), 1 },
    #endif
    #ifdef SPI6_MISO_P3_7_AF1
    { GPIO_P3_7, hal_ll_spi_master_module_num( SPI_MODULE_6 ), 1 },
    #endif
    #ifdef SPI7_MISO_P6_7_AF2
    { GPIO_P6_7, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 2 },
    #endif
    #ifdef SPI7_MISO_P10_3_AF1
    { GPIO_P10_3, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
};

static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_mosi_map[] =
{
    #ifdef SPI0_MOSI_P1_3_AF1
    { GPIO_P1_3, hal_ll_spi_master_module_num( SPI_MODULE_0 ), 1 },
    #endif
    #ifdef SPI1_MOSI_P2_3_AF1
    { GPIO_P2_3, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 1 },
    #endif
    #ifdef SPI2_MOSI_P3_3_AF1
    { GPIO_P3_3, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 1 },
    #endif
    #ifdef SPI3_MOSI_P9_7_AF1
    { GPIO_P9_7, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 1 },
    #endif
    #ifdef SPI4_MOSI_P1_6_AF1
    { GPIO_P1_6, hal_ll_spi_master_module_num( SPI_MODULE_4 ), 1 },
    #endif
    #ifdef SPI5_MOSI_P6_4_AF1
    { GPIO_P6_4, hal_ll_spi_master_module_num( SPI_MODULE_5 ), 1 },
    #endif
    #ifdef SPI6_MOSI_P3_6_AF1
    { GPIO_P3_6, hal_ll_spi_master_module_num( SPI_MODULE_6 ), 1 },
    #endif
    #ifdef SPI7_MOSI_P6_6_AF2
    { GPIO_P6_6, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 2 },
    #endif
    #ifdef SPI7_MOSI_P10_2_AF1
    { GPIO_P10_2, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_SPI_MASTER_PIN_MAP_H_
// ------------------------------------------------------------------------- END
