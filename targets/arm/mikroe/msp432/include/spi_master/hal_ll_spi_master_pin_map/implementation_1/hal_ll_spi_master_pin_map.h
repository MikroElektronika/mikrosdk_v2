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
    #ifdef SPI0_SCK_P11_AF1
    { GPIO_P11, hal_ll_spi_master_module_num( SPI_MODULE_0 ), 1 },
    #endif
    #ifdef SPI1_SCK_P21_AF1
    { GPIO_P21, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 1 },
    #endif
    #ifdef SPI2_SCK_P31_AF1
    { GPIO_P31, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 1 },
    #endif
    #ifdef SPI3_SCK_P95_AF1
    { GPIO_P95, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 1 },
    #endif
    #ifdef SPI4_SCK_P15_AF1
    { GPIO_P15, hal_ll_spi_master_module_num( SPI_MODULE_4 ), 1 },
    #endif
    #ifdef SPI5_SCK_P63_AF1
    { GPIO_P63, hal_ll_spi_master_module_num( SPI_MODULE_5 ), 1 },
    #endif
    #ifdef SPI6_SCK_P35_AF1
    { GPIO_P35, hal_ll_spi_master_module_num( SPI_MODULE_6 ), 1 },
    #endif
    #ifdef SPI7_SCK_P81_AF1
    { GPIO_P81, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
    #ifdef SPI7_SCK_P101_AF1
    { GPIO_P101, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
};

static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_miso_map[] =
{
    #ifdef SPI0_MISO_P12_AF1
    { GPIO_P12, hal_ll_spi_master_module_num( SPI_MODULE_0 ), 1 },
    #endif
    #ifdef SPI1_MISO_P22_AF1
    { GPIO_P22, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 1 },
    #endif
    #ifdef SPI2_MISO_P32_AF1
    { GPIO_P32, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 1 },
    #endif
    #ifdef SPI3_MISO_P96_AF1
    { GPIO_P96, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 1 },
    #endif
    #ifdef SPI4_MISO_P17_AF1
    { GPIO_P17, hal_ll_spi_master_module_num( SPI_MODULE_4 ), 1 },
    #endif
    #ifdef SPI5_MISO_P65_AF1
    { GPIO_P65, hal_ll_spi_master_module_num( SPI_MODULE_5 ), 1 },
    #endif
    #ifdef SPI6_MISO_P37_AF1
    { GPIO_P37, hal_ll_spi_master_module_num( SPI_MODULE_6 ), 1 },
    #endif
    #ifdef SPI7_MISO_P67_AF2
    { GPIO_P67, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 2 },
    #endif
    #ifdef SPI7_MISO_P103_AF1
    { GPIO_P103, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
};

static const hal_ll_spi_master_pin_map_t hal_ll_spi_master_mosi_map[] =
{
    #ifdef SPI0_MOSI_P13_AF1
    { GPIO_P13, hal_ll_spi_master_module_num( SPI_MODULE_0 ), 1 },
    #endif
    #ifdef SPI1_MOSI_P23_AF1
    { GPIO_P23, hal_ll_spi_master_module_num( SPI_MODULE_1 ), 1 },
    #endif
    #ifdef SPI2_MOSI_P33_AF1
    { GPIO_P33, hal_ll_spi_master_module_num( SPI_MODULE_2 ), 1 },
    #endif
    #ifdef SPI3_MOSI_P97_AF1
    { GPIO_P97, hal_ll_spi_master_module_num( SPI_MODULE_3 ), 1 },
    #endif
    #ifdef SPI4_MOSI_P16_AF1
    { GPIO_P16, hal_ll_spi_master_module_num( SPI_MODULE_4 ), 1 },
    #endif
    #ifdef SPI5_MOSI_P64_AF1
    { GPIO_P64, hal_ll_spi_master_module_num( SPI_MODULE_5 ), 1 },
    #endif
    #ifdef SPI6_MOSI_P36_AF1
    { GPIO_P36, hal_ll_spi_master_module_num( SPI_MODULE_6 ), 1 },
    #endif
    #ifdef SPI7_MOSI_P66_AF2
    { GPIO_P66, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 2 },
    #endif
    #ifdef SPI7_MOSI_P102_AF1
    { GPIO_P102, hal_ll_spi_master_module_num( SPI_MODULE_7 ), 1 },
    #endif
};

#ifdef __cplusplus
}
#endif

#endif // _HAL_LL_SPI_MASTER_PIN_MAP_H_
// ------------------------------------------------------------------------- END
