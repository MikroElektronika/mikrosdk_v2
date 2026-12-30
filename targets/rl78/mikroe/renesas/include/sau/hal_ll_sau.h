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
 * @file  hal_ll_sau.h
 * @brief API for the parts of the serial array unit common to UART, SPI and I2C.
 */

#ifndef HAL_LL_SAU_H_
#define HAL_LL_SAU_H_

#include "hal_ll_target.h"
#include "hal_ll_per.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief Helper macro for getting the register structure of a unit. */
#define hal_ll_sau_get_base_struct(_unit)   ( ( volatile hal_ll_sau_base_handle_t * )( _unit ) )

/*!< @brief Volatile register accessors, the bit control macros don't add volatile themselves. */
#define hal_ll_sau_reg8(_addr)          ( ( volatile uint8_t * )( _addr ) )
#define hal_ll_sau_reg16(_addr)         ( ( volatile uint16_t * )( _addr ) )

/*!< @brief CPU/peripheral clock (fCLK) feeding the prescalers. */
#define HAL_LL_SAU_FCLK_HZ              ( ( uint32_t )Get_Fosc_kHz() * 1000U )

/*!< @brief Channels 0 and 1 use CKm0, channels 2 and 3 use CKm1. The same split is used for UART, SPI and I2C. */
#define hal_ll_sau_cks(_channel)        ( ( uint8_t )( ( _channel ) >> 1U ) )

/*!< @brief SMRmn bits. */
#define HAL_LL_SAU_SMR_CKS              ( 15U )
#define HAL_LL_SAU_SMR_FIXED            ( 0x0020U ) // Bit 5 must be 1.
#define HAL_LL_SAU_SMR_RESET            ( 0x0020U )

/*!< @brief SCRmn bits. */
#define HAL_LL_SAU_SCR_TXE              ( 0x8000U )
#define HAL_LL_SAU_SCR_RXE              ( 0x4000U )
#define HAL_LL_SAU_SCR_FIXED            ( 0x0004U ) // Bit 2 must be 1.
#define HAL_LL_SAU_SCR_RESET            ( 0x0087U )

/*!< @brief SSRmn error flags, SIRmn uses the same positions. */
#define HAL_LL_SAU_SSR_ERR_MASK         ( 0x0007U )

/*!< @brief SOm bit of the clock output CKOmn, SOmn is at the position of the channel. */
#define hal_ll_sau_cko(_channel)        ( ( uint8_t )( ( _channel ) + 8U ) )

/*!< @brief SDRmn[15:9] transfer clock divider and SPSm prescaler. */
#define HAL_LL_SAU_SDR_DIV_SHIFT        ( 9U )
#define HAL_LL_SAU_SDR_DIV_MAX          ( 127U )
#define HAL_LL_SAU_PRS_MAX              ( 15U )
#define HAL_LL_SAU_PRS_MASK             ( 0x0FU )

/**
  * @brief  Enable or disable the clock of a unit.
  *
  * Releases the unit from reset and supplies its clock. The clock is
  * only stopped if no channel of the unit is running, since UART, SPI
  * and I2C share it.
  *
  * @param[in]  unit_addr    - Unit register block.
  * @param[in]  hal_ll_state - True(enable clock)/False(disable clock).
  * @return None
  */
void hal_ll_sau_set_clock( hal_ll_base_addr_t unit_addr, bool hal_ll_state );

/**
  * @brief  Get the prescaler used by a channel.
  *
  * @param[in]  unit_addr - Unit register block.
  * @param[in]  channel   - Channel of the unit.
  * @return uint8_t SPSm prescaler value, fMCK = fCLK / 2^value.
  */
uint8_t hal_ll_sau_get_prescaler( hal_ll_base_addr_t unit_addr, uint8_t channel );

/**
  * @brief  Set the prescaler used by a channel.
  *
  * Only the CKm0 or CKm1 field of the channel is written, and it is
  * left alone if it already has the value.
  *
  * @param[in]  unit_addr - Unit register block.
  * @param[in]  channel   - Channel of the unit.
  * @param[in]  prs       - SPSm prescaler value.
  * @return None
  */
void hal_ll_sau_set_prescaler( hal_ll_base_addr_t unit_addr, uint8_t channel, uint8_t prs );

/**
  * @brief  Check if the prescaler of a channel must be kept.
  *
  * Two channels share a prescaler, which must not be
  * changed while the other one is running.
  *
  * @param[in]  unit_addr - Unit register block.
  * @param[in]  channel   - Channel of the unit.
  * @return bool True if the other channel is running.
  */
bool hal_ll_sau_is_prescaler_locked( hal_ll_base_addr_t unit_addr, uint8_t channel );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SAU_H_
// ------------------------------------------------------------------------- END
