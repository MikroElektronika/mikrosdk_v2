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
 * @file  hal_ll_sau_uart.c
 * @brief SAU sub-implementation of the UART module.
 */

#include "hal_ll_sau_uart.h"
#include "hal_ll_gpio.h"
#include "mcu.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief RxDq noise filter, SNFENq0 is at bit 2 * q. */
#define HAL_LL_SAU_UART_NFEN0_ADDR      ( 0xF0070UL )
#define hal_ll_sau_uart_nfen_bit(_index) ( ( _index ) << 1U )

/*!< @brief SMRmn bits. */
#define HAL_LL_SAU_UART_SMR_STS         ( 0x0100U )
#define HAL_LL_SAU_UART_SMR_MD_UART     ( 0x0002U )
#define HAL_LL_SAU_UART_SMR_MD_BUF_EMPTY ( 0x0001U ) // INTSTq on buffer empty, allows continuous transmission.

/*!< @brief SCRmn bits. */
#define HAL_LL_SAU_UART_SCR_PTC_SHIFT   ( 8U )
#define HAL_LL_SAU_UART_SCR_DIR_LSB     ( 0x0080U )
#define HAL_LL_SAU_UART_SCR_SLC_SHIFT   ( 4U )

#define HAL_LL_SAU_UART_PTC_NONE        ( 0U )
#define HAL_LL_SAU_UART_PTC_EVEN        ( 2U )
#define HAL_LL_SAU_UART_PTC_ODD         ( 3U )
#define HAL_LL_SAU_UART_SLC_1_BIT       ( 1U )
#define HAL_LL_SAU_UART_SLC_2_BITS      ( 2U )
#define HAL_LL_SAU_UART_DLS_9_BITS      ( 1U )
#define HAL_LL_SAU_UART_DLS_7_BITS      ( 2U )
#define HAL_LL_SAU_UART_DLS_8_BITS      ( 3U )

/*!< @brief SDRmn[15:9] transfer clock divider, UART needs at least 2. */
#define HAL_LL_SAU_UART_SDR_DIV_MIN     ( 2U )

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
 * @brief  Calculates prescaler and divider for desired baud rate.
 *
 * Picks the lowest SPSm prescaler for which SDRmn[15:9]
 * fits, which gives the finest divider resolution.
 * Stores the achieved baud rate in the map.
 *
 * @param[in]  map - Object specific context handler.
 * @param[out] prs - SPSm prescaler value (fMCK = fCLK / 2^prs).
 *
 * @return uint16_t SDRmn[15:9] value, 0 if baud rate can't be reached.
 */
static uint16_t hal_ll_sau_uart_set_baud( hal_ll_uart_hw_specifics_map_t *map, uint8_t *prs );

/**
 * @brief  Gets stop bit setting.
 *
 * @param[in]  map - Object specific context handler.
 *
 * @return uint16_t SLCmn field value for the TX channel.
 */
static uint16_t hal_ll_sau_uart_get_stop_bits( const hal_ll_uart_hw_specifics_map_t *map );

/**
 * @brief  Gets data bit setting.
 *
 * @param[in]  map - Object specific context handler.
 *
 * @return uint16_t DLSmn field value.
 */
static uint16_t hal_ll_sau_uart_get_data_bits( const hal_ll_uart_hw_specifics_map_t *map );

/**
 * @brief  Gets parity setting.
 *
 * @param[in]  map - Object specific context handler.
 *
 * @return uint16_t PTCmn field value.
 */
static uint16_t hal_ll_sau_uart_get_parity( const hal_ll_uart_hw_specifics_map_t *map );

/**
 * @brief  Starts or stops both UART channels.
 *
 * @param[in]  map - Object specific context handler.
 * @param[in]  hal_ll_state - True(start)/False(stop).
 *
 * @return void None.
 */
static void hal_ll_sau_uart_set_state( hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_sau_uart_clear_regs( hal_ll_uart_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->unit_addr );
    uint8_t tx_channel = map->sau_channel;
    uint8_t rx_channel = hal_ll_sau_uart_rx_channel( map->sau_channel );

    hal_ll_sau_uart_set_state( map, false );

    clear_reg_bit( &hal_ll_hw_reg->soe, tx_channel );
    clear_reg_bit( &hal_ll_hw_reg->sol, tx_channel );
    clear_reg_bit( hal_ll_sau_reg8( HAL_LL_SAU_UART_NFEN0_ADDR ), hal_ll_sau_uart_nfen_bit( map->module_index ) );

    write_reg( &hal_ll_hw_reg->smr[ tx_channel ], HAL_LL_SAU_SMR_RESET );
    write_reg( &hal_ll_hw_reg->smr[ rx_channel ], HAL_LL_SAU_SMR_RESET );
    write_reg( &hal_ll_hw_reg->scr[ tx_channel ], HAL_LL_SAU_SCR_RESET );
    write_reg( &hal_ll_hw_reg->scr[ rx_channel ], HAL_LL_SAU_SCR_RESET );
    write_reg( hal_ll_sau_reg16( map->base ), 0 );
    write_reg( hal_ll_sau_reg16( map->rx_data ), 0 );
    write_reg( &hal_ll_hw_reg->sir[ rx_channel ], HAL_LL_SAU_SSR_ERR_MASK );
}

void hal_ll_sau_uart_hw_init( hal_ll_uart_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->unit_addr );
    uint8_t tx_channel = map->sau_channel;
    uint8_t rx_channel = hal_ll_sau_uart_rx_channel( map->sau_channel );
    uint8_t cks = hal_ll_sau_cks( tx_channel );
    uint16_t format;
    uint16_t sdr;
    uint8_t prs;

    // SPSm, SMRmn, SCRmn, SOLm and SDRmn[15:9] may only be written while SEmn = 0.
    hal_ll_sau_uart_set_state( map, false );
    clear_reg_bit( &hal_ll_hw_reg->soe, tx_channel );

    sdr = hal_ll_sau_uart_set_baud( map, &prs );
    if ( !sdr ) {
        return;
    }

    hal_ll_sau_set_prescaler( map->unit_addr, tx_channel, prs );

    // The RX channel's SMR must be set too, with the TX channel in UART transmission mode.
    write_reg( &hal_ll_hw_reg->smr[ tx_channel ], ( ( uint16_t )cks << HAL_LL_SAU_SMR_CKS ) | HAL_LL_SAU_SMR_FIXED |
                                                  HAL_LL_SAU_UART_SMR_MD_UART | HAL_LL_SAU_UART_SMR_MD_BUF_EMPTY );
    write_reg( &hal_ll_hw_reg->smr[ rx_channel ], ( ( uint16_t )cks << HAL_LL_SAU_SMR_CKS ) | HAL_LL_SAU_UART_SMR_STS |
                                                  HAL_LL_SAU_SMR_FIXED | HAL_LL_SAU_UART_SMR_MD_UART );

    // LSB first, EOCmn = 0: no INTSREq, reception errors are reported through INTSRq and SSRmn.
    format = ( hal_ll_sau_uart_get_parity( map ) << HAL_LL_SAU_UART_SCR_PTC_SHIFT ) |
             HAL_LL_SAU_UART_SCR_DIR_LSB | HAL_LL_SAU_SCR_FIXED |
             hal_ll_sau_uart_get_data_bits( map );
    write_reg( &hal_ll_hw_reg->scr[ tx_channel ], HAL_LL_SAU_SCR_TXE | format |
               ( hal_ll_sau_uart_get_stop_bits( map ) << HAL_LL_SAU_UART_SCR_SLC_SHIFT ) );
    // Reception always checks a single stop bit.
    write_reg( &hal_ll_hw_reg->scr[ rx_channel ], HAL_LL_SAU_SCR_RXE | format |
               ( HAL_LL_SAU_UART_SLC_1_BIT << HAL_LL_SAU_UART_SCR_SLC_SHIFT ) );

    // 16-bit writes while stopped, an 8-bit write would clear SDRmn[15:9].
    write_reg( hal_ll_sau_reg16( map->base ), sdr << HAL_LL_SAU_SDR_DIV_SHIFT );
    write_reg( hal_ll_sau_reg16( map->rx_data ), sdr << HAL_LL_SAU_SDR_DIV_SHIFT );

    set_reg_bit( hal_ll_sau_reg8( HAL_LL_SAU_UART_NFEN0_ADDR ), hal_ll_sau_uart_nfen_bit( map->module_index ) );

    // Non-inverted output, idle high before output is handed to the SAU.
    clear_reg_bit( &hal_ll_hw_reg->sol, tx_channel );
    set_reg_bit( &hal_ll_hw_reg->so, tx_channel );
    set_reg_bit( &hal_ll_hw_reg->soe, tx_channel );

    write_reg( &hal_ll_hw_reg->sir[ rx_channel ], HAL_LL_SAU_SSR_ERR_MASK );

    // At least 4 fMCK cycles between RXEmn = 1 and SSmn = 1.
    for ( volatile uint32_t wait = ( ( uint32_t )4U << prs ); wait > 0U; wait-- ) {
        // Busy wait.
    }

    hal_ll_sau_uart_set_state( map, true );
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint16_t hal_ll_sau_uart_set_baud( hal_ll_uart_hw_specifics_map_t *map, uint8_t *prs ) {
    uint32_t baud = map->baud_rate.baud;
    uint32_t fmck;
    uint32_t div;

    map->baud_rate.real_baud = 0;

    if ( !baud ) {
        return 0;
    }

    // Baud = fMCK / (SDRmn[15:9] + 1) / 2, the lowest prescaler that fits keeps the most resolution.
    *prs = 0;
    while ( *prs <= HAL_LL_SAU_PRS_MAX ) {
        fmck = HAL_LL_SAU_FCLK_HZ >> *prs;
        div = ( fmck + baud ) / ( 2U * baud ); // Rounded fMCK / (2 * baud).

        if ( ( div - 1U ) <= HAL_LL_SAU_SDR_DIV_MAX ) {
            break;
        }
        ( *prs )++;
    }

    if ( ( *prs > HAL_LL_SAU_PRS_MAX ) || ( div < ( HAL_LL_SAU_UART_SDR_DIV_MIN + 1U ) ) ) {
        return 0;
    }

    map->baud_rate.real_baud = fmck / ( 2U * div );

    return ( uint16_t )( div - 1U );
}

static uint16_t hal_ll_sau_uart_get_stop_bits( const hal_ll_uart_hw_specifics_map_t *map ) {
    if ( HAL_LL_UART_STOP_BITS_TWO == map->stop_bit ) {
        return HAL_LL_SAU_UART_SLC_2_BITS;
    }

    return HAL_LL_SAU_UART_SLC_1_BIT;
}

static uint16_t hal_ll_sau_uart_get_data_bits( const hal_ll_uart_hw_specifics_map_t *map ) {
    switch ( map->data_bit ) {
        case HAL_LL_UART_DATA_BITS_7:
            return HAL_LL_SAU_UART_DLS_7_BITS;
        case HAL_LL_UART_DATA_BITS_9:
            return HAL_LL_SAU_UART_DLS_9_BITS;
        default:
            return HAL_LL_SAU_UART_DLS_8_BITS;
    }
}

static uint16_t hal_ll_sau_uart_get_parity( const hal_ll_uart_hw_specifics_map_t *map ) {
    switch ( map->parity ) {
        case HAL_LL_UART_PARITY_EVEN:
            return HAL_LL_SAU_UART_PTC_EVEN;
        case HAL_LL_UART_PARITY_ODD:
            return HAL_LL_SAU_UART_PTC_ODD;
        default:
            return HAL_LL_SAU_UART_PTC_NONE;
    }
}

static void hal_ll_sau_uart_set_state( hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->unit_addr );
    uint16_t channels = ( ( uint16_t )1U << map->sau_channel ) |
                        ( ( uint16_t )1U << hal_ll_sau_uart_rx_channel( map->sau_channel ) );

    // SSm/STm are trigger registers, other channels are unaffected by zero bits.
    if ( hal_ll_state ) {
        write_reg( &hal_ll_hw_reg->ss, channels );
    } else {
        write_reg( &hal_ll_hw_reg->st, channels );
    }
}

// ------------------------------------------------------------------------- END
