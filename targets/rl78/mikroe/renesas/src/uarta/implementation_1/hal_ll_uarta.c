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
 * @file  hal_ll_uarta.c
 * @brief UARTA sub-implementation of the UART module.
 */

#include "hal_ll_uarta.h"
#include "hal_ll_gpio.h"
#include "hal_ll_core_defines.h"
#include "hal_ll_core_port.h"
#include "mcu.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief CPU/peripheral clock (fCLK). */
#define HAL_LL_UARTA_FCLK_HZ            ( ( uint32_t )Get_Fosc_kHz() * 1000U )

/*!< @brief Register blocks of the units, UARTA1 and up follow each other. */
#define HAL_LL_UARTA_0_ADDR             ( 0xF0300UL )
#define HAL_LL_UARTA_1_ADDR             ( 0xF0610UL )
#define HAL_LL_UARTA_UNIT_SIZE          ( 0x20U )

/*!< @brief UARTA0 is enabled in PER1, the other units have neighbouring bits in PER2. */
#define HAL_LL_UARTA_PER1_ADDR          ( 0xF00FAUL )
#define HAL_LL_UARTA_PER2_ADDR          ( 0xF00FCUL )

/*!< @brief System clock control register and the option byte with FRQSEL4. */
#define HAL_LL_UARTA_CKC_ADDR           ( 0xFFFA4UL )
#define HAL_LL_UARTA_CKC_MCS_BIT        ( 5U ) // fCLK is the X1 oscillator or the external clock.
#define HAL_LL_UARTA_OPTION_ADDR        ( 0x000C2UL )
#define HAL_LL_UARTA_OPTION_FRQSEL4_BIT ( 4U ) // fIHP is twice as fast as fCLK.

/*!< @brief ASIMAn0 bits. */
#define HAL_LL_UARTA_ASIM0_EN           ( 0x80U )
#define HAL_LL_UARTA_ASIM0_TXE          ( 0x40U )
#define HAL_LL_UARTA_ASIM0_RXE          ( 0x20U )
#define HAL_LL_UARTA_ASIM0_ISSM         ( 0x02U ) // INTUTn on buffer empty, allows continuous transmission.
#define HAL_LL_UARTA_ASIM0_ISRM         ( 0x01U ) // INTURn is raised on a reception error too.
#define HAL_LL_UARTA_ASIM0_RESET        ( 0x01U )

/*!< @brief ASIMAn1 bits. */
#define HAL_LL_UARTA_ASIM1_PS_ODD       ( 0x40U )
#define HAL_LL_UARTA_ASIM1_PS_EVEN      ( 0x60U )
#define HAL_LL_UARTA_ASIM1_CL_7_BITS    ( 0x10U )
#define HAL_LL_UARTA_ASIM1_CL_8_BITS    ( 0x18U )
#define HAL_LL_UARTA_ASIM1_SL_2_BITS    ( 0x04U )
#define HAL_LL_UARTA_ASIM1_DIR_LSB      ( 0x02U )
#define HAL_LL_UARTA_ASIM1_RESET        ( 0x1AU )

/*!< @brief UTAnCK clock source, fUTAn = fSEL / 2^n. */
#define HAL_LL_UARTA_CK_FMXP            ( 0x10U )
#define HAL_LL_UARTA_CK_FIHP            ( 0x20U )
#define HAL_LL_UARTA_CK_RESET           ( 0x00U )
#define HAL_LL_UARTA_PRS_MAX            ( 6U )

/*!< @brief BRGCAn allows 2..255. */
#define HAL_LL_UARTA_BRGC_MIN           ( 2U )
#define HAL_LL_UARTA_BRGC_MAX           ( 255U )
#define HAL_LL_UARTA_BRGC_RESET         ( 0xFFU )

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Calculate the UARTA clock and baud rate settings.
  *
  * Baud rate which is really set is stored in the map, 0 if
  * the requested one can't be reached.
  *
  * @param[in]  map - Object specific context handler.
  * @param[out] clock - UTAnCK value.
  *
  * @return uint8_t BRGCAn value, 0 if the baud rate can't be reached.
  */
static uint8_t hal_ll_uarta_set_baud( hal_ll_uart_hw_specifics_map_t *map, uint8_t *clock );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_uarta_set_clock( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    volatile uint8_t *per_reg = hal_ll_uarta_reg8( HAL_LL_UARTA_PER2_ADDR );
    uint8_t per_bit;

    if ( HAL_LL_UARTA_0_ADDR == map->unit_addr ) {
        per_reg = hal_ll_uarta_reg8( HAL_LL_UARTA_PER1_ADDR );
        per_bit = PER1_UTA0EN_POS;
    } else {
        per_bit = PER2_UTA1EN_POS + ( uint8_t )( ( map->unit_addr - HAL_LL_UARTA_1_ADDR ) / HAL_LL_UARTA_UNIT_SIZE );
    }

    if ( hal_ll_state ) {
        set_reg_bit( per_reg, per_bit );
    } else {
        clear_reg_bit( per_reg, per_bit );
    }
}

void hal_ll_uarta_clear_regs( const hal_ll_uart_hw_specifics_map_t *map ) {
    volatile hal_ll_uarta_base_handle_t *hal_ll_hw_reg = hal_ll_uarta_get_base_struct( map->unit_addr );

    // Transmission and reception are stopped before the unit itself.
    clear_reg_bits( &hal_ll_hw_reg->asim0, HAL_LL_UARTA_ASIM0_TXE | HAL_LL_UARTA_ASIM0_RXE );
    write_reg( &hal_ll_hw_reg->asim0, HAL_LL_UARTA_ASIM0_RESET );

    write_reg( &hal_ll_hw_reg->asim1, HAL_LL_UARTA_ASIM1_RESET );
    write_reg( &hal_ll_hw_reg->brgc, HAL_LL_UARTA_BRGC_RESET );
    write_reg( &hal_ll_hw_reg->utack, HAL_LL_UARTA_CK_RESET );
}

void hal_ll_uarta_hw_init( hal_ll_uart_hw_specifics_map_t *map ) {
    volatile hal_ll_uarta_base_handle_t *hal_ll_hw_reg = hal_ll_uarta_get_base_struct( map->unit_addr );
    uint8_t format = HAL_LL_UARTA_ASIM1_DIR_LSB;
    uint8_t clock = HAL_LL_UARTA_CK_RESET;
    uint8_t brgc;

    // UTAnCK, ASIMAn1 and BRGCAn may only be written while TXEAn = RXEAn = 0.
    hal_ll_uarta_clear_regs( map );

    brgc = hal_ll_uarta_set_baud( map, &clock );
    if ( !brgc ) {
        return;
    }

    format |= ( HAL_LL_UART_DATA_BITS_7 == map->data_bit ) ? HAL_LL_UARTA_ASIM1_CL_7_BITS : HAL_LL_UARTA_ASIM1_CL_8_BITS;
    if ( HAL_LL_UART_STOP_BITS_TWO == map->stop_bit ) {
        format |= HAL_LL_UARTA_ASIM1_SL_2_BITS;
    }
    if ( HAL_LL_UART_PARITY_EVEN == map->parity ) {
        format |= HAL_LL_UARTA_ASIM1_PS_EVEN;
    } else if ( HAL_LL_UART_PARITY_ODD == map->parity ) {
        format |= HAL_LL_UARTA_ASIM1_PS_ODD;
    } else {
        // No parity.
    }

    write_reg( &hal_ll_hw_reg->utack, clock );
    write_reg( &hal_ll_hw_reg->brgc, brgc );
    write_reg( &hal_ll_hw_reg->asim1, format );

    write_reg( &hal_ll_hw_reg->asim0, HAL_LL_UARTA_ASIM0_EN | HAL_LL_UARTA_ASIM0_ISSM | HAL_LL_UARTA_ASIM0_ISRM );
    set_reg_bits( &hal_ll_hw_reg->asim0, HAL_LL_UARTA_ASIM0_TXE | HAL_LL_UARTA_ASIM0_RXE );

    write_reg( &hal_ll_hw_reg->asct, HAL_LL_UARTA_ASIS_ERR_MASK );
    hal_ll_core_port_irq_flag( map->irq_rx, false );

    // At least 1 fUTA cycle between TXEAn = 1 and the first write to TXBAn.
    for ( volatile uint32_t wait = ( ( uint32_t )2U << ( clock & 0x0FU ) ); wait > 0U; wait-- ) {
        // Busy wait.
    }
}

uint8_t hal_ll_uarta_read_polling( const hal_ll_uart_hw_specifics_map_t *map ) {
    const volatile hal_ll_uarta_base_handle_t *hal_ll_hw_reg = hal_ll_uarta_get_base_struct( map->unit_addr );
    uint8_t irq = map->irq_rx;
    uint8_t read_data;

    while ( 0U == check_reg_bit( hal_ll_core_irq_reg( irq, 0U ), hal_ll_core_irq_bit( irq ) ) ) {
        // Wait for a received byte.
    }

    // The request is cleared first, so the one of the next byte can't get lost.
    hal_ll_core_port_irq_flag( irq, false );
    read_data = read_reg( &hal_ll_hw_reg->rxb );

    hal_ll_uarta_clear_errors( map->unit_addr );

    return read_data;
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint8_t hal_ll_uarta_set_baud( hal_ll_uart_hw_specifics_map_t *map, uint8_t *clock ) {
    uint32_t baud = map->baud_rate.baud;
    uint32_t fsel = HAL_LL_UARTA_FCLK_HZ;
    uint32_t futa;
    uint32_t div;
    uint8_t source = HAL_LL_UARTA_CK_FIHP;
    uint8_t prs = 0;

    map->baud_rate.real_baud = 0;

    if ( !baud ) {
        return 0;
    }

    if ( 0U != check_reg_bit( hal_ll_uarta_reg8( HAL_LL_UARTA_CKC_ADDR ), HAL_LL_UARTA_CKC_MCS_BIT ) ) {
        source = HAL_LL_UARTA_CK_FMXP;
    } else if ( 0U != check_reg_bit( hal_ll_uarta_reg8( HAL_LL_UARTA_OPTION_ADDR ), HAL_LL_UARTA_OPTION_FRQSEL4_BIT ) ) {
        // fIHP can't be used undivided when it is faster than the CPU clock.
        fsel *= 2U;
        prs = 1;
    } else {
        // fIHP is the same clock as the CPU has.
    }

    // Baud = fUTA / BRGCAn / 2, the lowest prescaler that fits keeps the most resolution.
    futa = fsel >> prs;
    div = ( futa + baud ) / ( 2U * baud ); // Rounded fUTA / (2 * baud).
    while ( ( div > HAL_LL_UARTA_BRGC_MAX ) && ( prs < HAL_LL_UARTA_PRS_MAX ) ) {
        prs++;
        futa = fsel >> prs;
        div = ( futa + baud ) / ( 2U * baud );
    }

    if ( ( div > HAL_LL_UARTA_BRGC_MAX ) || ( div < HAL_LL_UARTA_BRGC_MIN ) ) {
        return 0;
    }

    *clock = source | prs;
    map->baud_rate.real_baud = futa / ( 2U * div );

    return ( uint8_t )div;
}

// ------------------------------------------------------------------------- END
