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
 * @file  hal_ll_sau_spi.h
 * @brief API for SAU sub-implementation of SPI Master module.
 */

#ifndef HAL_LL_SAU_SPI_H_
#define HAL_LL_SAU_SPI_H_

#include "hal_ll_sau.h"
#include "hal_ll_spi_master_hw_specifics.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
  * @brief  Stop SPI channel and restore its registers.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
void hal_ll_sau_spi_clear_regs( hal_ll_spi_master_hw_specifics_map_t *map );

/**
  * @brief  Initialize hardware SPI module.
  *
  * Master transmission/reception procedure.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
void hal_ll_sau_spi_hw_init( hal_ll_spi_master_hw_specifics_map_t *map );

/**
  * @brief  Transfer a single byte.
  *
  * Writes SIOp and polls the transfer end interrupt
  * request flag (CSIIFp), then reads received data.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  data - Byte to be sent.
  * @return uint8_t Received byte.
  */
uint8_t hal_ll_sau_spi_transfer_byte( hal_ll_spi_master_hw_specifics_map_t *map, uint8_t data );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SAU_SPI_H_
// ------------------------------------------------------------------------- END
