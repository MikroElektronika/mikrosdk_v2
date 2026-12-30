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
 * @file  hal_ll_i2c_hw_specifics.h
 * @brief I2C module data shared by the I2C driver and its SAU part.
 */

#ifndef HAL_LL_I2C_HW_SPECIFICS_H_
#define HAL_LL_I2C_HW_SPECIFICS_H_

#include "hal_ll_i2c_master.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief Supported bit-rates */
#define HAL_LL_I2C_MASTER_SPEED_100K    (100000UL)
#define HAL_LL_I2C_MASTER_SPEED_400K    (400000UL)
#define HAL_LL_I2C_MASTER_SPEED_1M      (1000000UL)

/*!< @brief Address byte R/W bit */
#define HAL_LL_I2C_DIRECTION_WRITE      (0U)
#define HAL_LL_I2C_DIRECTION_READ       (1U)

/*!< @brief I2C hw specific structure */
typedef struct {
    hal_ll_base_addr_t base;      /*!< Must stay first, see hal_ll_get_specifics(). */
    hal_ll_base_addr_t ctrl_base; /*!< 2nd SFR area, SAU unit register block for simplified I2C. */
    hal_ll_base_addr_t if_reg;    /*!< IFxx register holding the request flag */
    hal_ll_base_addr_t mk_reg;    /*!< MKxx register holding the mask flag */
    uint8_t int_bit;
    uint8_t pior_reg;             /*!< PIORn routing SCLAn and SDAAn */
    uint8_t pior_mask;            /*!< PIORn bits routing SCLAn and SDAAn */
    hal_ll_pin_name_t module_index;
    hal_ll_i2c_pins_t pins;
    uint32_t speed;
    uint8_t address;
    uint16_t timeout;
    uint8_t sau_channel;          /*!< Channel of the SAU unit. Not used for IICA. */
    bool is_sau_module;           /*!< True for simplified I2C of a SAU channel, false for IICA. */
} hal_ll_i2c_hw_specifics_map_t;

/*!< @brief I2C end mode selection values */
typedef enum {
    HAL_LL_I2C_MASTER_END_MODE_RESTART = 0,
    HAL_LL_I2C_MASTER_END_MODE_STOP,
    HAL_LL_I2C_MASTER_WRITE_THEN_READ
} hal_ll_i2c_master_end_mode_t;

/*!< @brief I2C hw specific error values */
typedef enum {
    HAL_LL_I2C_MASTER_SUCCESS = 0,
    HAL_LL_I2C_MASTER_WRONG_PINS,
    HAL_LL_I2C_MASTER_MODULE_ERROR,

    HAL_LL_I2C_MASTER_ERROR = (-1)
} hal_ll_i2c_master_err_t;

/*!< @brief I2C timeout error values */
typedef enum {
    HAL_LL_I2C_MASTER_TIMEOUT_START = 1300,
    HAL_LL_I2C_MASTER_TIMEOUT_STOP,
    HAL_LL_I2C_MASTER_TIMEOUT_WRITE,
    HAL_LL_I2C_MASTER_TIMEOUT_READ,
    HAL_LL_I2C_MASTER_ARBITRATION_LOST,
    HAL_LL_I2C_MASTER_TIMEOUT_INIT,
    HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE,
    HAL_LL_I2C_MASTER_NACK
} hal_ll_i2c_master_timeout_t;

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_I2C_HW_SPECIFICS_H_
// ------------------------------------------------------------------------- END
