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
 * @file  hal_ll_sau_i2c.h
 * @brief API for SAU sub-implementation of I2C module.
 */

#ifndef HAL_LL_SAU_I2C_H_
#define HAL_LL_SAU_I2C_H_

#include "hal_ll_sau.h"
#include "hal_ll_i2c_hw_specifics.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
  * @brief  Set the channel to simplified I2C mode.
  *
  * Pins stay inputs until the first transfer.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
void hal_ll_sau_i2c_init( hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Stop the channel and restore its reset values.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
void hal_ll_sau_i2c_clear_regs( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Perform a write with simplified I2C.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *write_data_buf - Pointer to data buffer.
  * @param[in]  len_write_data - Number of data to be written.
  * @param[in]  mode - HAL_LL_I2C_MASTER_WRITE_THEN_READ keeps the bus.
  * @return hal_ll_err_t Module specific values.
  */
hal_ll_err_t hal_ll_sau_i2c_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, const uint8_t *write_data_buf,
                                              size_t len_write_data, hal_ll_i2c_master_end_mode_t mode );

/**
  * @brief  Perform a read with simplified I2C.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *read_data_buf - Pointer to data buffer.
  * @param[in]  len_read_data - Number of data to be read.
  * @param[in]  mode - HAL_LL_I2C_MASTER_WRITE_THEN_READ issues a restart.
  * @return hal_ll_err_t Module specific values.
  */
hal_ll_err_t hal_ll_sau_i2c_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *read_data_buf,
                                             size_t len_read_data, hal_ll_i2c_master_end_mode_t mode );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SAU_I2C_H_
// ------------------------------------------------------------------------- END
