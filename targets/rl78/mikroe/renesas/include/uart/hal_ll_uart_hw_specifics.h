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
 * @file  hal_ll_uart_hw_specifics.h
 * @brief UART module data shared by the UART driver and its SAU and UARTA parts.
 */

#ifndef HAL_LL_UART_HW_SPECIFICS_H_
#define HAL_LL_UART_HW_SPECIFICS_H_

#include "hal_ll_uart.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"{
#endif

/*!< @brief UART baud rate structure. */
typedef struct {
    uint32_t baud;
    uint32_t real_baud;
} hal_ll_uart_baud_t;

/*!< @brief UART hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;          /*!< TX data register (SDRm0/SDRm2 or TXBAn), identifies the module. */
    hal_ll_base_addr_t rx_data;       /*!< RX data register (SDRm1/SDRm3 or RXBAn). */
    hal_ll_base_addr_t unit_addr;     /*!< SAU unit or UARTA unit register block. */
    hal_ll_pin_name_t module_index;
    uint8_t sau_channel;              /*!< TX channel of the SAU unit, RX is the next one. Not used for UARTA. */
    bool is_sau_module;               /*!< True for a SAU channel pair, false for a UARTA unit. */
    uint8_t irq_tx;                   /*!< TX interrupt vector. */
    uint8_t irq_rx;                   /*!< RX interrupt vector. */
    hal_ll_uart_pins_t pins;
    uint8_t pior_reg;                 /*!< PIORn routing the TxDq/RxDq pair. */
    uint8_t pior_mask;                /*!< PIORn bits routing the TxDq/RxDq pair. */
    uint8_t pior_value;               /*!< Pin map AF value of the mapped pins. */
    hal_ll_uart_baud_t baud_rate;
    hal_ll_uart_parity_t parity;
    hal_ll_uart_stop_bits_t stop_bit;
    hal_ll_uart_data_bits_t data_bit;
    uint32_t timeout_polling_write;
} hal_ll_uart_hw_specifics_map_t;

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_UART_HW_SPECIFICS_H_
// ------------------------------------------------------------------------- END
