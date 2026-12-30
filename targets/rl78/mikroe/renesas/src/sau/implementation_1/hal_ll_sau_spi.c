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
 * @file  hal_ll_sau_spi.c
 * @brief SAU sub-implementation of the SPI Master module (CSI).
 */

#include "hal_ll_sau_spi.h"
#include "hal_ll_gpio.h"
#include "hal_ll_core_port.h"
#include "mcu.h"
#include <stdbool.h>

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief SCRmn bits. */
#define HAL_LL_SAU_SPI_SCR_DAP          ( 0x2000U )
#define HAL_LL_SAU_SPI_SCR_CKP          ( 0x1000U )
#define HAL_LL_SAU_SPI_SCR_DLS_8_BITS   ( 0x0003U )

/*!< @brief SIRmn overrun flag clear bit. */
#define HAL_LL_SAU_SPI_SIR_OVCT         ( 0x0001U )

/*!< @brief Only CSI00 may run at fCLK/2, the others are limited to fCLK/4. */
#define HAL_LL_SAU_SPI_FULL_SPEED_INDEX ( 0U )

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Calculate SPI Master bit rate.
  *
  * Calculates the SPSm prescaler and the SDRmn[15:9] divider giving
  * the highest bit rate not above the requested speed.
  * fSCK = fCLK / 2^prs / (SDRmn[15:9] + 1) / 2.
  * If another channel sharing the prescaler is running, its
  * prescaler is kept and only the divider is calculated.
  *
  * @param[in]  *map Object-specific context handler.
  * @param[out] *prs Prescaler value for SPSm.
  * @return uint16_t SDRmn[15:9] divider value.
  */
static uint16_t hal_ll_sau_spi_set_bit_rate( hal_ll_spi_master_hw_specifics_map_t *map, uint8_t *prs );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_sau_spi_clear_regs( hal_ll_spi_master_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->unit_addr );
    uint8_t channel = map->sau_channel;

    // STm is a trigger register, other channels are unaffected by zero bits.
    write_reg( &hal_ll_hw_reg->st, ( uint16_t )1U << channel );
    clear_reg_bit( &hal_ll_hw_reg->soe, channel );

    write_reg( &hal_ll_hw_reg->smr[ channel ], HAL_LL_SAU_SMR_RESET );
    write_reg( &hal_ll_hw_reg->scr[ channel ], HAL_LL_SAU_SCR_RESET );
    write_reg( hal_ll_sau_reg16( map->base ), 0 );
    write_reg( &hal_ll_hw_reg->sir[ channel ], HAL_LL_SAU_SPI_SIR_OVCT );
    hal_ll_core_port_write_bit( hal_ll_sau_reg8( map->if_reg ), map->if_bit, false );
}

void hal_ll_sau_spi_hw_init( hal_ll_spi_master_hw_specifics_map_t *map ) {
    volatile hal_ll_sau_base_handle_t *hal_ll_hw_reg = hal_ll_sau_get_base_struct( map->unit_addr );
    uint8_t channel = map->sau_channel;
    uint8_t cko_bit = hal_ll_sau_cko( channel );
    // CPOL = 1 means non-reversed clock (CKPmn = 0), CPHA = 0 means data half a clock early (DAPmn = 1).
    uint8_t mode = ( uint8_t )map->mode;
    bool cpol = ( 0U != ( ( mode >> 1U ) & 1U ) );
    bool cpha = ( 0U != ( mode & 1U ) );
    uint16_t format;
    uint16_t sdr;
    uint8_t prs;

    // SPSm, SMRmn, SCRmn and SDRmn[15:9] may only be written while SEmn = 0.
    hal_ll_sau_spi_clear_regs( map );

    sdr = hal_ll_sau_spi_set_bit_rate( map, &prs );

    hal_ll_sau_set_prescaler( map->unit_addr, channel, prs );

    // MDmn2-0 = 000: CSI, transfer end interrupt.
    write_reg( &hal_ll_hw_reg->smr[ channel ], ( ( uint16_t )hal_ll_sau_cks( channel ) << HAL_LL_SAU_SMR_CKS ) | HAL_LL_SAU_SMR_FIXED );

    // Transmission/reception, MSB first, 8-bit data, no stop bit.
    format = HAL_LL_SAU_SCR_TXE | HAL_LL_SAU_SCR_RXE |
             HAL_LL_SAU_SCR_FIXED | HAL_LL_SAU_SPI_SCR_DLS_8_BITS;
    if ( !cpol ) {
        format |= HAL_LL_SAU_SPI_SCR_CKP;
    }
    if ( !cpha ) {
        format |= HAL_LL_SAU_SPI_SCR_DAP;
    }
    write_reg( &hal_ll_hw_reg->scr[ channel ], format );

    // 16-bit write while stopped, an 8-bit write would clear SDRmn[15:9].
    write_reg( hal_ll_sau_reg16( map->base ), sdr << HAL_LL_SAU_SDR_DIV_SHIFT );

    // Clock idles at the CPOL level, data line idles high.
    if ( cpol ) {
        set_reg_bit( &hal_ll_hw_reg->so, cko_bit );
    } else {
        clear_reg_bit( &hal_ll_hw_reg->so, cko_bit );
    }
    set_reg_bit( &hal_ll_hw_reg->so, channel );
    clear_reg_bit( &hal_ll_hw_reg->sol, channel );
    set_reg_bit( &hal_ll_hw_reg->soe, channel );

    write_reg( &hal_ll_hw_reg->ss, ( uint16_t )1U << channel );
}

uint8_t hal_ll_sau_spi_transfer_byte( hal_ll_spi_master_hw_specifics_map_t *map, uint8_t data ) {
    volatile uint8_t *if_reg = hal_ll_sau_reg8( map->if_reg );

    // CSIIFp is set on transfer end even while masked (MKxx = 1 after reset).
    hal_ll_core_port_write_bit( if_reg, map->if_bit, false );

    // While the channel runs, only SDRmn[7:0] (SIOp) is written.
    write_reg( hal_ll_sau_reg8( map->base ), data );

    while ( 0U == check_reg_bit( if_reg, map->if_bit ) ) {
        // Wait for the end of transfer.
    }

    hal_ll_core_port_write_bit( if_reg, map->if_bit, false );

    return read_reg( hal_ll_sau_reg8( map->base ) );
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint16_t hal_ll_sau_spi_set_bit_rate( hal_ll_spi_master_hw_specifics_map_t *map, uint8_t *prs ) {
    uint32_t speed = ( 0U != map->speed ) ? map->speed : 1U;
    bool prs_locked;
    uint32_t fmck = HAL_LL_SAU_FCLK_HZ;
    uint32_t div = 1;

    // SPSm must not change while the other channel on the same prescaler runs, use its setting then.
    prs_locked = hal_ll_sau_is_prescaler_locked( map->unit_addr, map->sau_channel );
    *prs = prs_locked ? hal_ll_sau_get_prescaler( map->unit_addr, map->sau_channel ) : 0U;

    // The lowest prescaler that fits keeps the most resolution.
    while ( *prs <= HAL_LL_SAU_PRS_MAX ) {
        fmck = HAL_LL_SAU_FCLK_HZ >> *prs;
        // Round the divider up, so the actual speed is never above the requested one.
        div = ( fmck + ( 2U * speed ) - 1U ) / ( 2U * speed );
        // Master transfer clock is limited to fCLK/4, except CSI00 (fCLK/2).
        uint8_t div_min = ( ( 0U == *prs ) && ( HAL_LL_SAU_SPI_FULL_SPEED_INDEX != map->module_index ) ) ? 2U : 1U;
        if ( div < div_min ) {
            div = div_min;
        }

        if ( ( ( div - 1U ) <= HAL_LL_SAU_SDR_DIV_MAX ) || prs_locked ) {
            break;
        }
        ( *prs )++;
    }

    // Requested speed is below the slowest setting, use the slowest one.
    if ( *prs > HAL_LL_SAU_PRS_MAX ) {
        *prs = HAL_LL_SAU_PRS_MAX;
        fmck = HAL_LL_SAU_FCLK_HZ >> *prs;
    }
    if ( ( div - 1U ) > HAL_LL_SAU_SDR_DIV_MAX ) {
        div = HAL_LL_SAU_SDR_DIV_MAX + 1U;
    }

    map->hw_actual_speed = fmck / ( 2U * div );

    return ( uint16_t )( div - 1U );
}

// ------------------------------------------------------------------------- END
