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
 * @file  hal_ll_sau_uart.h
 * @brief API for SAU sub-implementation of UART module.
 */

#ifndef HAL_LL_SAU_UART_H_
#define HAL_LL_SAU_UART_H_

#include "hal_ll_sau.h"
#include "hal_ll_gpio.h"
#include "hal_ll_uart_hw_specifics.h"

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief RX channel is right after the TX channel. */
#define hal_ll_sau_uart_rx_channel(_tx_channel) ( ( uint8_t )( ( _tx_channel ) + 1U ) )

/*!< @brief SSRmn buffer flag, a byte waits for transmission or for reading. */
#define HAL_LL_SAU_UART_SSR_BFF         ( 5U )

/**
  * @brief  Check if a byte still waits in the transmit buffer.
  *
  * @param[in]  map - Object specific context handler.
  * @return bool True if writing would overwrite a pending byte.
  */
static inline bool hal_ll_sau_uart_is_tx_full( const hal_ll_uart_hw_specifics_map_t *map ) {
    return ( 0U != check_reg_bit( &hal_ll_sau_get_base_struct( map->unit_addr )->ssr[ map->sau_channel ], HAL_LL_SAU_UART_SSR_BFF ) );
}

/**
  * @brief  Write a byte into the transmit buffer.
  *
  * While the channel runs, only SDRmn[8:0] is written.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  wr_data - Byte to send.
  * @return None
  */
static inline void hal_ll_sau_uart_write( const hal_ll_uart_hw_specifics_map_t *map, uint8_t wr_data ) {
    write_reg( hal_ll_sau_reg16( map->base ), wr_data );
}

/**
  * @brief  Read the receive buffer.
  *
  * @param[in]  map - Object specific context handler.
  * @return uint8_t Received byte.
  */
static inline uint8_t hal_ll_sau_uart_read( const hal_ll_uart_hw_specifics_map_t *map ) {
    return ( uint8_t )read_reg( hal_ll_sau_reg16( map->rx_data ) );
}

/**
  * @brief  Clear the reception error flags which are set.
  *
  * @param[in]  unit_addr  - SAU unit register block.
  * @param[in]  tx_channel - TX channel of the UART.
  * @return None
  */
static inline void hal_ll_sau_uart_clear_errors( hal_ll_base_addr_t unit_addr, uint8_t tx_channel ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( unit_addr );
    uint8_t rx_channel = hal_ll_sau_uart_rx_channel( tx_channel );
    uint16_t errors = read_reg_bits( &hal_ll_hw_reg->ssr[ rx_channel ], HAL_LL_SAU_SSR_ERR_MASK );

    if ( 0U != errors ) {
        write_reg( &hal_ll_hw_reg->sir[ rx_channel ], errors );
    }
}

/**
  * @brief  Wait for a received byte and read it.
  *
  * @param[in]  map - Object specific context handler.
  * @return uint8_t Received byte.
  */
static inline uint8_t hal_ll_sau_uart_read_polling( const hal_ll_uart_hw_specifics_map_t *map ) {
    const volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->unit_addr );
    uint8_t read_data;

    // BFFmn is set on reception and on a reception error.
    while ( 0U == check_reg_bit( &hal_ll_hw_reg->ssr[ hal_ll_sau_uart_rx_channel( map->sau_channel ) ], HAL_LL_SAU_UART_SSR_BFF ) ) {
        // Wait for a received byte.
    }

    // Read SDRmn first so the next frame can't overrun while the error is handled.
    read_data = hal_ll_sau_uart_read( map );
    hal_ll_sau_uart_clear_errors( map->unit_addr, map->sau_channel );

    return read_data;
}

/**
  * @brief  Clears UART registers.
  *
  * Stops both UART channels and returns their
  * configuration registers to reset values.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return void None.
  */
void hal_ll_sau_uart_clear_regs( hal_ll_uart_hw_specifics_map_t *map );

/**
 * @brief  Initialize UART module on the hardware level.
 *
 * Performs UART module initialization on
 * the hardware level.
 *
 * Procedure:
 * 1. Stops both channels
 * 2. Sets prescaler and baud rate divider
 * 3. Sets mode, data bits, parity and stop bits
 * 4. Enables RX noise filter
 * 5. Sets TX idle level and enables serial output
 * 6. Starts both channels
 *
 * @param[in]  map - Object specific context handler.
 *
 * @return void None.
 */
void hal_ll_sau_uart_hw_init( hal_ll_uart_hw_specifics_map_t *map );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_SAU_UART_H_
// ------------------------------------------------------------------------- END
