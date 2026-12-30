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
 * @file  hal_ll_tkb.c
 * @brief Timer KB sub-implementation of the TIM module.
 */

#include "hal_ll_tkb.h"
#include "hal_ll_gpio.h"
#include "hal_ll_per.h"
#include "mcu.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief TKBCRn1 identifies output TKBOn0 and TKBCRn3 identifies output TKBOn1. */
#define hal_ll_tkb_get_base_struct(_base) ( ( volatile hal_ll_tkb_base_handle_t * )( ( _base ) & 0xFFFE0UL ) )

/*!< @brief Each timer has two outputs with a common period. */
#define hal_ll_tkb_timer(_channel)      ( ( uint8_t )( ( _channel ) >> 1U ) )
#define hal_ll_tkb_output(_channel)     ( ( uint8_t )( ( _channel ) & 1U ) )

/*!< @brief The first and the third timer use CK20, the second one uses CK21. */
#define hal_ll_tkb_cks(_channel)        ( ( uint8_t )( hal_ll_tkb_timer( _channel ) & 1U ) )

/*!< @brief Register addresses outside of the timer KB register blocks. */
#define HAL_LL_TKB_PER2_ADDR            ( 0xF00FCUL )
#define HAL_LL_TKB_PRR2_ADDR            ( 0xF00FDUL )

#define HAL_LL_TKB_CTL1_CE_BIT          ( 7U )
#define HAL_LL_TKB_CTL1_CKS_BIT         ( 4U )
#define HAL_LL_TKB_FLG_RSF_BIT          ( 0U )
#define HAL_LL_TKB_TRG_RDT              ( 0x01U )
#define HAL_LL_TKB_PRS_MASK             ( 0x07U )
#define HAL_LL_TKB_PRS_MAX              ( 5U )

#ifdef HAL_LL_TKB_MCKC_ADDR
#define HAL_LL_TKB_MCKC_CKSELR_BIT      ( 0U ) // PLL is the main system clock.
#define HAL_LL_TKB_MCKC_RDIV0_BIT       ( 1U ) // fPLL is divided by 4 instead of 2.
#endif

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Get the module which uses the other output of the same timer.
  *
  * @param  map - Object specific context handler.
  * @return hal_ll_tim_hw_specifics_map_t Map address, NULL if the other output is not in use.
  */
static hal_ll_tim_hw_specifics_map_t *hal_ll_tkb_get_partner( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Get timer KB source clock.
  *
  * @param[out] prs_max - Highest prescaler allowed with this clock.
  * @return uint32_t - Clock in Hz.
  */
static uint32_t hal_ll_tkb_get_clock( uint8_t *prs_max );

/**
  * @brief  Calculate timer KB period.
  *
  * The prescaler is kept if another timer which uses it is running.
  *
  * @param[in]  map - Object specific context handler.
  * @param[out] prs - Prescaler value for TPS2.
  * @return uint32_t - Counts per PWM period.
  */
static uint32_t hal_ll_tkb_set_freq( const hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_tkb_set_clock( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    bool in_use = false;

    if ( hal_ll_state ) {
        // TKBRES shares the PER2 bit position in PRR2.
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TKB_PRR2_ADDR ), PER2_TKBEN_POS );
        set_reg_bit( hal_ll_tim_reg8( HAL_LL_TKB_PER2_ADDR ), PER2_TKBEN_POS );

        return;
    }

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const hal_ll_tim_hw_specifics_map_t *other = &hal_ll_tim_hw_specifics_map[ i ];

        if ( ( other != map ) && other->is_tkb_module && hal_ll_tim_in_use( other ) ) {
            in_use = true;
        }
    }

    if ( !in_use ) {
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TKB_PER2_ADDR ), PER2_TKBEN_POS );
    }
}

uint32_t hal_ll_tkb_hw_init( hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tkb_get_base_struct( map->base );
    hal_ll_tim_hw_specifics_map_t *partner = hal_ll_tkb_get_partner( map );
    uint8_t cks = hal_ll_tkb_cks( map->channel );
    uint8_t cks_shift = cks << 2U;
    bool running = ( 0U != check_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT ) );
    uint8_t prs;

    // Without a selected frequency, the period of the other output is not touched.
    if ( ( NULL != partner ) && ( 0U == map->freq_hz ) ) {
        map->freq_hz = partner->freq_hz;
    }

    if ( running && ( NULL != partner ) && ( map->freq_hz == partner->freq_hz ) ) {
        map->max_period = partner->max_period;
        hal_ll_tkb_write_duty( map );

        return map->max_period;
    }

    // TKBCTLn0, TKBCTLn1, TKBIOCn0 and TPS2 may only be written while the timer is stopped.
    clear_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT );

    map->max_period = hal_ll_tkb_set_freq( map, &prs );

    // Only this timer's own CK20/CK21 field, left alone if it is already set.
    if ( ( ( read_reg( hal_ll_tim_reg8( HAL_LL_TKB_TPS2_ADDR ) ) >> cks_shift ) & HAL_LL_TKB_PRS_MASK ) != prs ) {
        write_reg( hal_ll_tim_reg8( HAL_LL_TKB_TPS2_ADDR ),
                   ( uint8_t )( ( read_reg( hal_ll_tim_reg8( HAL_LL_TKB_TPS2_ADDR ) ) & ( HAL_LL_TKB_PRS_MASK << ( 4U - cks_shift ) ) ) |
                                ( ( uint8_t )( prs << cks_shift ) ) ) );
    }

    // Standalone mode without additional functions, active high, low while stopped.
    write_reg( &hal_ll_hw_reg->ctl0, 0U );
    write_reg( &hal_ll_hw_reg->ctl1, ( uint8_t )( cks << HAL_LL_TKB_CTL1_CKS_BIT ) );
    write_reg( &hal_ll_hw_reg->ioc0, 0U );

    write_reg( &hal_ll_hw_reg->cr[ 0 ], ( uint16_t )( map->max_period - 1U ) );
    write_reg( &hal_ll_hw_reg->cr[ 2 ], 0U );
    hal_ll_tkb_write_duty( map );

    if ( NULL != partner ) {
        partner->freq_hz = map->freq_hz;
        partner->max_period = map->max_period;
        hal_ll_tkb_write_duty( partner );
    }

    if ( running ) {
        set_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT );
    }

    return map->max_period;
}

void hal_ll_tkb_write_duty( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tkb_get_base_struct( map->base );

    // Values of the previous change are taken over at the end of the period.
    while ( ( 0U != check_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT ) ) &&
            ( 0U != check_reg_bit( &hal_ll_hw_reg->flg, HAL_LL_TKB_FLG_RSF_BIT ) ) ) {
        // Wait for the end of the period.
    }

    // TKBOn0 is active from 0 to TKBCRn1, TKBOn1 from TKBCRn2 = 0 to TKBCRn3.
    write_reg( hal_ll_tim_reg16( map->base ), hal_ll_tim_duty_count( map ) );

    if ( 0U != check_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT ) ) {
        write_reg( &hal_ll_hw_reg->trg, HAL_LL_TKB_TRG_RDT );
    }
}

void hal_ll_tkb_start( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tkb_get_base_struct( map->base );

    set_reg_bit( &hal_ll_hw_reg->ioc1, hal_ll_tkb_output( map->channel ) );
    set_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT );
}

void hal_ll_tkb_stop( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tkb_base_handle_t *hal_ll_hw_reg = hal_ll_tkb_get_base_struct( map->base );

    clear_reg_bit( &hal_ll_hw_reg->ioc1, hal_ll_tkb_output( map->channel ) );

    if ( 0U == read_reg( &hal_ll_hw_reg->ioc1 ) ) {
        clear_reg_bit( &hal_ll_hw_reg->ctl1, HAL_LL_TKB_CTL1_CE_BIT );
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_tim_hw_specifics_map_t *hal_ll_tkb_get_partner( const hal_ll_tim_hw_specifics_map_t *map ) {
    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        hal_ll_tim_hw_specifics_map_t *other = &hal_ll_tim_hw_specifics_map[ i ];

        if ( ( other != map ) && other->is_tkb_module && hal_ll_tim_in_use( other ) &&
             ( hal_ll_tkb_timer( other->channel ) == hal_ll_tkb_timer( map->channel ) ) ) {
            return other;
        }
    }

    return NULL;
}

static uint32_t hal_ll_tkb_get_clock( uint8_t *prs_max ) {
    *prs_max = HAL_LL_TKB_PRS_MAX;

    #ifdef HAL_LL_TKB_MCKC_ADDR
    // Timer KB gets fPLL, before it is divided for the CPU.
    if ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TKB_MCKC_ADDR ), HAL_LL_TKB_MCKC_CKSELR_BIT ) ) {
        return HAL_LL_TIM_FCLK_HZ *
               ( ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TKB_MCKC_ADDR ), HAL_LL_TKB_MCKC_RDIV0_BIT ) ) ? 4U : 2U );
    }
    #endif

    // Timer KB gets fHOCO, which can't be divided when it is faster than the CPU clock.
    if ( 0U != check_reg_bit( hal_ll_tim_reg8( HAL_LL_TKB_FIHST_ADDR ), HAL_LL_TKB_FIHST_BIT ) ) {
        *prs_max = 0U;

        return HAL_LL_TIM_FCLK_HZ * 2U;
    }

    return HAL_LL_TIM_FCLK_HZ;
}

static uint32_t hal_ll_tkb_set_freq( const hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs ) {
    uint8_t cks = hal_ll_tkb_cks( map->channel );
    uint32_t freq_hz = ( 0U != map->freq_hz ) ? map->freq_hz : 1U;
    uint32_t period = 1;
    uint32_t clock_hz;
    uint8_t prs_max;
    bool prs_locked = false;

    clock_hz = hal_ll_tkb_get_clock( &prs_max );

    // TPS2 bits must not change while another timer which uses them runs, use their setting then.
    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const hal_ll_tim_hw_specifics_map_t *other = &hal_ll_tim_hw_specifics_map[ i ];

        if ( other->is_tkb_module && ( cks == hal_ll_tkb_cks( other->channel ) ) &&
             ( hal_ll_tkb_timer( other->channel ) != hal_ll_tkb_timer( map->channel ) ) &&
             ( 0U != check_reg_bit( &hal_ll_tkb_get_base_struct( other->base )->ctl1, HAL_LL_TKB_CTL1_CE_BIT ) ) ) {
            prs_locked = true;
        }
    }
    *prs = prs_locked ? ( ( read_reg( hal_ll_tim_reg8( HAL_LL_TKB_TPS2_ADDR ) ) >> ( cks << 2U ) ) & HAL_LL_TKB_PRS_MASK ) : 0U;

    // The lowest prescaler that fits keeps the most duty resolution.
    period = ( ( clock_hz >> *prs ) + ( freq_hz / 2U ) ) / freq_hz;
    while ( ( period > HAL_LL_TIM_PERIOD_MAX ) && !prs_locked && ( *prs < prs_max ) ) {
        ( *prs )++;
        period = ( ( clock_hz >> *prs ) + ( freq_hz / 2U ) ) / freq_hz;
    }

    // Requested frequency is outside of the range, use the nearest setting.
    if ( period > HAL_LL_TIM_PERIOD_MAX ) {
        period = HAL_LL_TIM_PERIOD_MAX;
    } else if ( 0U == period ) {
        period = 1;
    } else {
        // Period is within the counter range.
    }

    return period;
}

// ------------------------------------------------------------------------- END
