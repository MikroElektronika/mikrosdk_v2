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
 * @file  hal_ll_tau.c
 * @brief TAU sub-implementation of the TIM module.
 */

#include "hal_ll_tau.h"
#include "hal_ll_gpio.h"
#include "hal_ll_per.h"
#include "mcu.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting the register structure of a unit. */
#define hal_ll_tau_get_base_struct(_unit) ( ( volatile hal_ll_tau_base_handle_t * )( _unit ) )

/*!< @brief Register addresses outside of the TAU register block. */
#define HAL_LL_TAU_PER0_ADDR            ( 0xF00F0UL )
#define HAL_LL_TAU_PRR0_ADDR            ( 0xF00F1UL )

/*!< @brief Number of TAU channels. */
#define HAL_LL_TAU_CHANNEL_COUNT        ( 8U )

/*!< @brief Masters 0 and 4 use CK00, masters 2 and 6 use CK01, slaves always use the clock of their master. */
#define hal_ll_tau_cks(_master)         ( ( uint8_t )( ( ( _master ) >> 1U ) & 1U ) )

/*!< @brief TDR00 of the master channels is not next to TDR02-TDR07. */
#define HAL_LL_TAU_TDR00_ADDR           ( 0xFFF18U )
#define HAL_LL_TAU_TDR02_ADDR           ( 0xFFF64U )
#define hal_ll_tau_tdr(_master)         ( ( 0U == ( _master ) ) ? HAL_LL_TAU_TDR00_ADDR : \
                                          ( HAL_LL_TAU_TDR02_ADDR + ( ( ( hal_ll_base_addr_t )( _master ) - 2U ) * 2U ) ) )

/*!< @brief TMRmn bits. */
#define HAL_LL_TAU_TMR_CKS_CK1          ( 0x8000U ) // CKSmn1:0 = 10, CKm1. 00 selects CKm0.
#define HAL_LL_TAU_TMR_CKS_MASK         ( 0xC000U )
#define HAL_LL_TAU_TMR_MASTER           ( 0x0800U ) // Only on channels 2, 4 and 6, channel 0 is always a master.
#define HAL_LL_TAU_TMR_STS_MASTER_INT   ( 0x0400U ) // Start on INTTMmn of the master channel.
#define HAL_LL_TAU_TMR_MD_INTERVAL_INT  ( 0x0001U ) // Interval timer, INTTMmn generated at count start.
#define HAL_LL_TAU_TMR_MD_ONE_COUNT_RT  ( 0x0009U ) // One-count, start trigger valid during counting.

/*!< @brief TPSm prescaler fields. */
#define HAL_LL_TAU_PRS_MAX              ( 15U )
#define HAL_LL_TAU_PRS_MASK             ( 0x0FU )

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Check if a module is a TAU output which is in use.
  *
  * @param[in]  map - Object specific context handler.
  * @return bool True for a TAU output with a pin.
  */
static bool hal_ll_tau_is_output( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Select the master channel for an output.
  *
  * It is the nearest even channel before the output which is not used
  * as an output itself. That way there is never another
  * master between an output and its master, which is not allowed.
  *
  * @param  channel - Output channel.
  * @return uint8_t - Master channel.
  */
static uint8_t hal_ll_tau_find_master( uint8_t channel );

/**
  * @brief  Get a master channel and all outputs which use it.
  *
  * @param  master - Master channel.
  * @return uint16_t - Channel mask.
  */
static uint16_t hal_ll_tau_group_channels( uint8_t master );

/**
  * @brief  Get all channels which use the given prescaler.
  *
  * @param  cks - 0 for CK00, 1 for CK01.
  * @return uint16_t - Channel mask.
  */
static uint16_t hal_ll_tau_clock_channels( uint8_t cks );

/**
  * @brief  Calculate TIM period.
  *
  * Calculates the TPS0 prescaler and the number of counts per
  * PWM period. If a channel of another master sharing the prescaler is running,
  * its prescaler is kept and only the period is calculated.
  *
  * @param[in]  map - Object specific context handler.
  * @param[out] prs - Prescaler value for TPS0.
  * @return uint32_t - Counts per PWM period.
  */
static uint32_t hal_ll_tau_set_freq( const hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs );

/**
  * @brief  Set the registers of a master channel and all outputs which use it.
  *
  * Outputs which are active stay active, but they start a new period.
  *
  * @param  map - Any of the modules, its frequency is used for all of them.
  * @return none
  */
static void hal_ll_tau_group_hw_init( const hal_ll_tim_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
void hal_ll_tau_set_clock( bool hal_ll_state ) {
    const volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );

    if ( hal_ll_state ) {
        // TAU0RES shares the PER0 bit position in PRR0.
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TAU_PRR0_ADDR ), PER0_TAU0EN_POS );
        set_reg_bit( hal_ll_tim_reg8( HAL_LL_TAU_PER0_ADDR ), PER0_TAU0EN_POS );
    } else if ( !read_reg( &hal_ll_hw_reg->te ) ) {
        // All TAU outputs share the unit, keep the clock while any channel runs.
        clear_reg_bit( hal_ll_tim_reg8( HAL_LL_TAU_PER0_ADDR ), PER0_TAU0EN_POS );
    } else {
        // Another channel is still running.
    }
}

uint32_t hal_ll_tau_hw_init( hal_ll_tim_hw_specifics_map_t *map ) {
    const volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    const hal_ll_tim_hw_specifics_map_t *partner = NULL;
    uint16_t changed = 0;

    // This output may be a master for other outputs so far, or a closed one may be a better master now.
    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        hal_ll_tim_hw_specifics_map_t *output = &hal_ll_tim_hw_specifics_map[ i ];

        if ( hal_ll_tau_is_output( output ) ) {
            uint8_t master = hal_ll_tau_find_master( output->channel );

            if ( master != output->master ) {
                output->master = master;
                changed |= ( uint16_t )1U << master;
            }
        }
    }

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const hal_ll_tim_hw_specifics_map_t *output = &hal_ll_tim_hw_specifics_map[ i ];

        if ( ( output != map ) && hal_ll_tau_is_output( output ) && ( output->master == map->master ) ) {
            partner = output;
        }
    }

    // Without a selected frequency, the period of the other outputs is not touched.
    if ( ( NULL != partner ) && ( 0U == map->freq_hz ) ) {
        map->freq_hz = partner->freq_hz;
    }

    // Other outputs run undisturbed if nothing changes for them.
    if ( ( NULL != partner ) && ( 0U == ( changed & ( ( uint16_t )1U << map->master ) ) ) &&
         ( map->freq_hz == partner->freq_hz ) &&
         ( hal_ll_tau_group_channels( map->master ) == ( read_reg( &hal_ll_hw_reg->te ) & hal_ll_tau_group_channels( map->master ) ) ) ) {
        map->max_period = partner->max_period;
        hal_ll_tau_write_duty( map );
    } else {
        hal_ll_tau_group_hw_init( map );
    }

    // Outputs which got another master and don't share it with this one.
    changed &= ( uint16_t )~( ( uint16_t )1U << map->master );
    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const hal_ll_tim_hw_specifics_map_t *output = &hal_ll_tim_hw_specifics_map[ i ];

        if ( hal_ll_tau_is_output( output ) && ( 0U != ( changed & ( ( uint16_t )1U << output->master ) ) ) ) {
            hal_ll_tau_group_hw_init( output );
            changed &= ( uint16_t )~( ( uint16_t )1U << output->master );
        }
    }

    return map->max_period;
}

void hal_ll_tau_write_duty( const hal_ll_tim_hw_specifics_map_t *map ) {
    // TDR0p may be changed at any time, it is loaded on the next INTTM0n of the master channel.
    write_reg( hal_ll_tim_reg16( map->base ), hal_ll_tim_duty_count( map ) );
}

void hal_ll_tau_start( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint16_t channels = hal_ll_tau_group_channels( map->master );

    set_reg_bit( &hal_ll_hw_reg->toe, map->channel );

    // The channels already count if another output with the same master is active.
    if ( channels != ( read_reg( &hal_ll_hw_reg->te ) & channels ) ) {
        // Master and slaves must be started at the same time.
        write_reg( &hal_ll_hw_reg->ts, channels );
    }
}

void hal_ll_tau_stop( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint16_t channels = hal_ll_tau_group_channels( map->master );

    // TO0p keeps its last level after stopping, force it inactive.
    clear_reg_bit( &hal_ll_hw_reg->toe, map->channel );
    clear_reg_bit( &hal_ll_hw_reg->to, map->channel );

    // The channels keep counting for other active outputs with the same master.
    if ( 0U == ( read_reg( &hal_ll_hw_reg->toe ) & channels ) ) {
        // Master and slaves must be stopped at the same time, TT0 is a trigger register.
        write_reg( &hal_ll_hw_reg->tt, channels );
    }
}

void hal_ll_tau_release( const hal_ll_tim_hw_specifics_map_t *map ) {
    hal_ll_tau_stop( map );

    // The channel still counts if another output with the same master is active.
    write_reg( &hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR )->tt, ( uint16_t )1U << map->channel );
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static bool hal_ll_tau_is_output( const hal_ll_tim_hw_specifics_map_t *map ) {
    return ( !map->is_tkb_module && hal_ll_tim_in_use( map ) );
}

static uint8_t hal_ll_tau_find_master( uint8_t channel ) {
    uint8_t master = ( uint8_t )( ( channel - 1U ) & 0xFEU );
    uint8_t i = 0;

    // Channel 0 is never an output of a module, so there always is a master.
    while ( ( i < ( uint8_t )TIM_MODULE_COUNT ) && ( 0U != master ) ) {
        const hal_ll_tim_hw_specifics_map_t *output = &hal_ll_tim_hw_specifics_map[ i ];

        if ( hal_ll_tau_is_output( output ) && ( master == output->channel ) ) {
            master -= 2U;
            i = 0;
        } else {
            i++;
        }
    }

    return master;
}

static uint16_t hal_ll_tau_group_channels( uint8_t master ) {
    uint16_t channels = ( uint16_t )1U << master;

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        const hal_ll_tim_hw_specifics_map_t *output = &hal_ll_tim_hw_specifics_map[ i ];

        if ( hal_ll_tau_is_output( output ) && ( master == output->master ) ) {
            channels |= ( uint16_t )1U << output->channel;
        }
    }

    return channels;
}

static uint16_t hal_ll_tau_clock_channels( uint8_t cks ) {
    const volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint16_t selection = ( 0U != cks ) ? HAL_LL_TAU_TMR_CKS_CK1 : 0U;
    uint16_t channels = 0;

    // Channels 1 and 3 can also use CK02 and CK03, which have their own prescalers.
    for ( uint8_t i = 0; i < HAL_LL_TAU_CHANNEL_COUNT; i++ ) {
        if ( selection == ( read_reg( &hal_ll_hw_reg->tmr[ i ] ) & HAL_LL_TAU_TMR_CKS_MASK ) ) {
            channels |= ( uint16_t )1U << i;
        }
    }

    return channels;
}

static uint32_t hal_ll_tau_set_freq( const hal_ll_tim_hw_specifics_map_t *map, uint8_t *prs ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t cks_shift = hal_ll_tau_cks( map->master ) << 2U;
    uint32_t freq_hz = ( 0U != map->freq_hz ) ? map->freq_hz : 1U;
    uint32_t period = 1;
    uint16_t other_channels;
    bool prs_locked;

    // TPS0 CK0k bits must not change while a channel using CK0k runs, use its setting then.
    other_channels = hal_ll_tau_clock_channels( hal_ll_tau_cks( map->master ) );
    other_channels &= ( uint16_t )~hal_ll_tau_group_channels( map->master );
    prs_locked = ( 0U != ( read_reg( &hal_ll_hw_reg->te ) & other_channels ) );
    *prs = prs_locked ? ( ( read_reg( &hal_ll_hw_reg->tps ) >> cks_shift ) & HAL_LL_TAU_PRS_MASK ) : 0U;

    // The lowest prescaler that fits keeps the most duty resolution.
    while ( *prs <= HAL_LL_TAU_PRS_MAX ) {
        period = ( ( HAL_LL_TIM_FCLK_HZ >> *prs ) + ( freq_hz / 2U ) ) / freq_hz;

        if ( ( period <= HAL_LL_TIM_PERIOD_MAX ) || prs_locked ) {
            break;
        }
        ( *prs )++;
    }

    // Requested frequency is below the slowest setting, use the slowest one.
    if ( *prs > HAL_LL_TAU_PRS_MAX ) {
        *prs = HAL_LL_TAU_PRS_MAX;
    }
    if ( period > HAL_LL_TIM_PERIOD_MAX ) {
        period = HAL_LL_TIM_PERIOD_MAX;
    } else if ( 0U == period ) {
        period = 1;
    } else {
        // Period is within the counter range.
    }

    return period;
}

static void hal_ll_tau_group_hw_init( const hal_ll_tim_hw_specifics_map_t *map ) {
    volatile hal_ll_tau_base_handle_t *hal_ll_hw_reg = hal_ll_tau_get_base_struct( HAL_LL_TAU0_BASE_ADDR );
    uint8_t master = map->master;
    uint8_t cks_shift = hal_ll_tau_cks( map->master ) << 2U;
    uint16_t cks = ( 0U != cks_shift ) ? HAL_LL_TAU_TMR_CKS_CK1 : 0U;
    uint16_t channels = hal_ll_tau_group_channels( map->master );
    uint16_t active = read_reg( &hal_ll_hw_reg->toe ) & channels;
    uint32_t freq_hz = map->freq_hz;
    uint32_t period;
    uint8_t prs;

    // TMR0n may only be written while TE0n = 0. Outputs are low while the channels are stopped.
    write_reg( &hal_ll_hw_reg->tt, channels );
    clear_reg_bits( &hal_ll_hw_reg->toe, channels );
    clear_reg_bits( &hal_ll_hw_reg->to, channels );

    period = hal_ll_tau_set_freq( map, &prs );

    // Only the CK00/CK01 nibble of this master, left alone if it is already set.
    if ( ( ( read_reg( &hal_ll_hw_reg->tps ) >> cks_shift ) & HAL_LL_TAU_PRS_MASK ) != prs ) {
        clear_reg_bits( &hal_ll_hw_reg->tps, ( uint16_t )( ( uint16_t )HAL_LL_TAU_PRS_MASK << cks_shift ) );
        set_reg_bits( &hal_ll_hw_reg->tps, ( uint16_t )( ( uint16_t )prs << cks_shift ) );
    }

    // Channel 0 has no MASTER bit, it is always a master. Period = (TDR0n + 1) counts.
    write_reg( &hal_ll_hw_reg->tmr[ master ],
               cks | HAL_LL_TAU_TMR_MD_INTERVAL_INT | ( ( 0U != master ) ? HAL_LL_TAU_TMR_MASTER : 0U ) );
    write_reg( hal_ll_tim_reg16( hal_ll_tau_tdr( master ) ), ( uint16_t )( period - 1U ) );

    // Master output unused, slaves in slave channel output mode, active high.
    clear_reg_bits( &hal_ll_hw_reg->tol, channels );
    set_reg_bits( &hal_ll_hw_reg->tom, channels );
    clear_reg_bit( &hal_ll_hw_reg->tom, master );

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        hal_ll_tim_hw_specifics_map_t *slave = &hal_ll_tim_hw_specifics_map[ i ];

        if ( hal_ll_tau_is_output( slave ) && ( master == slave->master ) ) {
            slave->freq_hz = freq_hz;
            slave->max_period = period;

            // The same clock as the master, started by its interrupt, duty = TDR0p counts.
            write_reg( &hal_ll_hw_reg->tmr[ slave->channel ],
                       cks | HAL_LL_TAU_TMR_STS_MASTER_INT | HAL_LL_TAU_TMR_MD_ONE_COUNT_RT );
            write_reg( hal_ll_tim_reg16( slave->base ), hal_ll_tim_duty_count( slave ) );
        }
    }

    if ( 0U != active ) {
        set_reg_bits( &hal_ll_hw_reg->toe, active );
        write_reg( &hal_ll_hw_reg->ts, channels );
    }
}

// ------------------------------------------------------------------------- END
