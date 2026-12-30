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
 * @file  hal_ll_spi_master_hw_specifics.h
 * @brief SPI Master module data shared by the SPI Master driver and its SAU part.
 */

#ifndef HAL_LL_SPI_MASTER_HW_SPECIFICS_H_
#define HAL_LL_SPI_MASTER_HW_SPECIFICS_H_

#include "hal_ll_spi_master.h"

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief SPI Master hardware specific structure. */
typedef struct {
    hal_ll_base_addr_t base;          /*!< SDRmn (SIOp), identifies the module. */
    hal_ll_base_addr_t unit_addr;     /*!< SAU unit register block. */
    hal_ll_base_addr_t if_reg;        /*!< Interrupt request flag register holding CSIIFp. */
    uint8_t if_bit;                   /*!< CSIIFp bit position. */
    uint8_t pior_reg;                 /*!< PIORn routing SCKp, SIp and SOp. */
    uint8_t pior_mask;                /*!< PIORn bits routing SCKp, SIp and SOp. */
    uint8_t module_index;
    uint8_t sau_channel;              /*!< Channel of the SAU unit. */
    hal_ll_spi_master_pins_t pins;
    uint8_t dummy_data;
    uint32_t speed;
    uint32_t hw_actual_speed;
    hal_ll_spi_master_mode_t mode;
} hal_ll_spi_master_hw_specifics_map_t;

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SPI_MASTER_HW_SPECIFICS_H_
// ------------------------------------------------------------------------- END
