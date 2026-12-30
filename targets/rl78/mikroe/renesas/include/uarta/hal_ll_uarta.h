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
 * @file  hal_ll_uarta.h
 * @brief API for UARTA sub-implementation of UART module.
 */

#ifndef HAL_LL_UARTA_H_
#define HAL_LL_UARTA_H_

#include "hal_ll_per.h"
#include "hal_ll_gpio.h"
#include "hal_ll_uart_hw_specifics.h"

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief Helper macro for getting the register structure of a unit. */
#define hal_ll_uarta_get_base_struct(_unit) ( ( volatile hal_ll_uarta_base_handle_t * )( _unit ) )

/*!< @brief Volatile register accessor, the bit control macros don't add volatile themselves. */
#define hal_ll_uarta_reg8(_addr)        ( ( volatile uint8_t * )( _addr ) )

/*!< @brief ASISAn bits. */
#define HAL_LL_UARTA_ASIS_TXBF          ( 5U )
#define HAL_LL_UARTA_ASIS_ERR_MASK      ( 0x07U ) // PEA, FEA, OVEA; ASCTAn uses the same positions.

/**
  * @brief  Check if a byte still waits in the transmit buffer.
  *
  * @param[in]  map - Object specific context handler.
  * @return bool True if writing would overwrite a pending byte.
  */
static inline bool hal_ll_uarta_is_tx_full( const hal_ll_uart_hw_specifics_map_t *map ) {
    return ( 0U != check_reg_bit( &hal_ll_uarta_get_base_struct( map->unit_addr )->asis, HAL_LL_UARTA_ASIS_TXBF ) );
}

/**
  * @brief  Write a byte into the transmit buffer.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  wr_data - Byte to send.
  * @return None
  */
static inline void hal_ll_uarta_write( const hal_ll_uart_hw_specifics_map_t *map, uint8_t wr_data ) {
    write_reg( hal_ll_uarta_reg8( map->base ), wr_data );
}

/**
  * @brief  Read the receive buffer.
  *
  * @param[in]  map - Object specific context handler.
  * @return uint8_t Received byte.
  */
static inline uint8_t hal_ll_uarta_read( const hal_ll_uart_hw_specifics_map_t *map ) {
    return read_reg( hal_ll_uarta_reg8( map->rx_data ) );
}

/**
  * @brief  Clear the reception error flags which are set.
  *
  * @param[in]  unit_addr - UARTA unit register block.
  * @return None
  */
static inline void hal_ll_uarta_clear_errors( hal_ll_base_addr_t unit_addr ) {
    volatile hal_ll_uarta_base_handle_t *hal_ll_hw_reg = hal_ll_uarta_get_base_struct( unit_addr );
    uint8_t errors = read_reg_bits( &hal_ll_hw_reg->asis, HAL_LL_UARTA_ASIS_ERR_MASK );

    if ( 0U != errors ) {
        write_reg( &hal_ll_hw_reg->asct, errors );
    }
}

/**
  * @brief  Enable or disable the clock of a UARTA unit.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  hal_ll_state - True(enable clock)/False(disable clock).
  *
  * @return void None.
  */
void hal_ll_uarta_set_clock( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Stop a UARTA unit and restore its reset values.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return void None.
  */
void hal_ll_uarta_clear_regs( const hal_ll_uart_hw_specifics_map_t *map );

/**
  * @brief  Initialize a UARTA unit on the hardware level.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return void None.
  */
void hal_ll_uarta_hw_init( hal_ll_uart_hw_specifics_map_t *map );

/**
  * @brief  Wait for a received byte and read it.
  *
  * UARTA has no status flag for a received byte, so the interrupt
  * request flag of INTURn is used.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return uint8_t Received byte.
  */
uint8_t hal_ll_uarta_read_polling( const hal_ll_uart_hw_specifics_map_t *map );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_UARTA_H_
// ------------------------------------------------------------------------- END
