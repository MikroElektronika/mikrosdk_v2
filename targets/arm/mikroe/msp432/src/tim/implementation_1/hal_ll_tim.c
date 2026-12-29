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
 * @file  hal_ll_tim.c
 * @brief TIM HAL LOW LEVEL layer implementation for Timer_A of the MSP432P4 family.
 */

#include "hal_ll_rcc.h"
#include "hal_ll_gpio.h"
#include "hal_ll_core.h"
#include "hal_ll_core_defines.h"
#include "hal_ll_tim.h"
#include "hal_ll_tim_pin_map.h"

// ------------------------------------------------------------- PRIVATE MACROS
static volatile hal_ll_tim_handle_register_t hal_ll_module_state[ TIM_MODULE_COUNT ];

#define hal_ll_tim_get_module_state_address ( ( hal_ll_tim_handle_register_t * )*handle )
#define hal_ll_tim_get_handle ( hal_ll_tim_handle_register_t * )hal_ll_tim_get_module_state_address->hal_ll_tim_handle
#define hal_ll_tim_get_base_from_hal_handle ( ( hal_ll_tim_hw_specifics_map_t * )( ( hal_ll_tim_handle_register_t * )\
    ( ( ( hal_ll_tim_handle_register_t * )( handle ) )->hal_ll_tim_handle ) )->hal_ll_tim_handle )->base

#define HAL_LL_TIM_TIMER_COUNT            (4)
#define HAL_LL_TIM_SOFTWARE_TIMER         (3)
#define HAL_LL_TIM_SOFTWARE_COMPARE       (4)

#define HAL_LL_TIM_CTL_CLR                (0x0004U)
#define HAL_LL_TIM_CTL_MC_UP              (0x0010U)
#define HAL_LL_TIM_CTL_SSEL_SMCLK         (0x0200U)
#define HAL_LL_TIM_CTL_ID_OFFSET          (6)

#define HAL_LL_TIM_CCTL_CCIFG             (0x0001U)
#define HAL_LL_TIM_CCTL_OUT               (0x0004U)
#define HAL_LL_TIM_CCTL_CCIE              (0x0010U)
#define HAL_LL_TIM_CCTL_OUTMOD_OUT        (0x0000U)
#define HAL_LL_TIM_CCTL_OUTMOD_RESET_SET  (0x00E0U)

#define HAL_LL_TIM_MAX_COUNTS             (65536UL)
#define HAL_LL_TIM_MIN_COUNTS             (2UL)
#define HAL_LL_TIM_MAX_INPUT_DIVIDER      (3)
#define HAL_LL_TIM_MAX_EXPANSION_DIVIDER  (8)
#define HAL_LL_TIM_DEFAULT_FREQ_HZ        (5000UL)
// Output made by interrupts takes the whole processor time above this frequency.
#define HAL_LL_TIM_SOFTWARE_MAX_FREQ_HZ   (260000UL)

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief Timer_A register structure. */
typedef struct {
    volatile uint16_t ctl;
    volatile uint16_t cctl[ 7 ];
    volatile uint16_t r;
    volatile uint16_t ccr[ 7 ];
    volatile uint16_t ex0;
    uint16_t __unused0[ 6 ];
    volatile uint16_t vector;
} hal_ll_tim_base_handle_t;

/*!< @brief TIM specific error values. */
typedef enum {
    HAL_LL_TIM_SUCCESS = 0,
    HAL_LL_TIM_MODULE_ERROR,
    HAL_LL_TIM_WRONG_PIN,

    HAL_LL_TIM_ERROR = (-1)
} hal_ll_tim_err_t;

/*!< @brief TIM hw specific structure, one for every channel. */
typedef struct {
    hal_ll_base_addr_t base;
    uint8_t module_index;
    uint8_t timer;
    uint8_t compare;
    hal_ll_pin_name_t pin;
    uint8_t af;
    bool software;
    bool running;
    float duty_ratio;
} hal_ll_tim_hw_specifics_map_t;

/*!< @brief State which is shared by all channels of one timer. */
typedef struct {
    uint32_t counts;
    uint32_t freq_hz;
} hal_ll_tim_period_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief TIM hardware specific info. */
static hal_ll_tim_hw_specifics_map_t hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT + 1 ] = {
    { TIMER_A0_BASE_ADDRESS, 0, 0, 1, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A0_BASE_ADDRESS, 1, 0, 2, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A0_BASE_ADDRESS, 2, 0, 3, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A0_BASE_ADDRESS, 3, 0, 4, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A1_BASE_ADDRESS, 4, 1, 1, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A1_BASE_ADDRESS, 5, 1, 2, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A1_BASE_ADDRESS, 6, 1, 3, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A1_BASE_ADDRESS, 7, 1, 4, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A2_BASE_ADDRESS, 8, 2, 1, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A2_BASE_ADDRESS, 9, 2, 2, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A2_BASE_ADDRESS, 10, 2, 3, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A2_BASE_ADDRESS, 11, 2, 4, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A3_BASE_ADDRESS, 12, 3, 1, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A3_BASE_ADDRESS, 13, 3, 2, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A3_BASE_ADDRESS, 14, 3, 3, HAL_LL_PIN_NC, 0, false, false, 0 },
    { TIMER_A3_BASE_ADDRESS, 15, 3, 4, HAL_LL_PIN_NC, 0, false, false, 0 },
    { HAL_LL_MODULE_ERROR, 0xFF, 0, 0, HAL_LL_PIN_NC, 0, false, false, 0 }
};

static hal_ll_tim_period_t hal_ll_tim_period[ HAL_LL_TIM_TIMER_COUNT ];

static volatile hal_ll_tim_handle_register_t *low_level_handle;
static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_get_specifics( handle_t *handle );
static void hal_ll_tim_set_pin_state( hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );
static void hal_ll_tim_set_period( uint8_t timer, uint32_t freq_hz );
static void hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_t *map );
static void hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map );
static void hal_ll_tim_release_timer( uint8_t timer );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_tim_register_handle( hal_ll_pin_name_t pin, hal_ll_tim_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    static const uint8_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );
    hal_ll_tim_hw_specifics_map_t *map;
    uint8_t module_index;
    uint8_t index;

    for ( index = 0; index < map_size; index++ ) {
        if ( hal_ll_tim_pin_map[ index ].pin == pin ) {
            break;
        }
    }
    if ( ( HAL_LL_PIN_NC == pin ) || ( map_size == index ) ) {
        return HAL_LL_TIM_WRONG_PIN;
    }

    module_index = hal_ll_tim_pin_map[ index ].module_index;
    map = &hal_ll_tim_hw_specifics_map[ module_index ];

    if ( map->pin != pin ) {
        map->running = false;
        hal_ll_tim_apply_output( map );
        hal_ll_tim_set_pin_state( map, false );
        map->pin = pin;
        map->af = hal_ll_tim_pin_map[ index ].af;
        map->software = hal_ll_tim_pin_map[ index ].software;
        map->duty_ratio = 0;
        handle_map[ module_index ].init_ll_state = false;
        hal_ll_module_state[ module_index ].init_ll_state = false;
    }

    *hal_module_id = module_index;
    hal_ll_module_state[ module_index ].hal_ll_tim_handle = ( handle_t * )&map->base;
    handle_map[ module_index ].hal_ll_tim_handle = ( handle_t * )&hal_ll_module_state[ module_index ].hal_ll_tim_handle;

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_tim( handle_t *handle ) {
    hal_ll_tim_handle_register_t *hal_handle = ( hal_ll_tim_handle_register_t * )*handle;

    hal_ll_tim_hw_specifics_map_local = hal_ll_tim_get_specifics( handle );
    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    hal_ll_module_state[ hal_ll_tim_hw_specifics_map_local->module_index ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_TIM_SUCCESS;
}

uint32_t hal_ll_tim_set_freq( handle_t *handle, uint32_t freq_hz ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_tim_get_specifics( handle );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) || !freq_hz ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }
    if ( hal_ll_tim_hw_specifics_map_local->software && ( freq_hz > HAL_LL_TIM_SOFTWARE_MAX_FREQ_HZ ) ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_tim_set_period( hal_ll_tim_hw_specifics_map_local->timer, freq_hz );
    hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return hal_ll_tim_period[ hal_ll_tim_hw_specifics_map_local->timer ].freq_hz;
}

hal_ll_err_t hal_ll_tim_set_duty( handle_t *handle, float duty_ratio ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_tim_get_specifics( handle );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->duty_ratio = duty_ratio;
    hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_start( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_tim_get_specifics( handle );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->running = true;
    hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_stop( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_tim_get_specifics( handle );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    // Only this channel is stopped, others on the same timer keep working.
    hal_ll_tim_hw_specifics_map_local->running = false;
    hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

void hal_ll_tim_close( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_tim_get_specifics( handle );

    if ( ( NULL != low_level_handle->hal_ll_tim_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_tim_hw_specifics_map_local->base ) ) {
        hal_ll_tim_hw_specifics_map_local->running = false;
        hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );
        hal_ll_tim_set_pin_state( hal_ll_tim_hw_specifics_map_local, false );
        hal_ll_tim_hw_specifics_map_local->pin = HAL_LL_PIN_NC;
        hal_ll_tim_hw_specifics_map_local->af = 0;
        hal_ll_tim_hw_specifics_map_local->software = false;
        hal_ll_tim_hw_specifics_map_local->duty_ratio = 0;
        hal_ll_tim_release_timer( hal_ll_tim_hw_specifics_map_local->timer );

        low_level_handle->hal_ll_tim_handle = NULL;
        low_level_handle->hal_drv_tim_handle = NULL;
        low_level_handle->init_ll_state = false;
    }
}

// ------------------------------------------------------------- INTERRUPT HANDLERS
/*
 * Output bit of CCTL0 is used instead of the port register, because port
 * registers are also changed by the application with read-modify-write.
 */
void MARK_AS_IRQ_HANDLER TA3_0_IRQHandler( void ) MIKROC_IV( TIM3_CCR0_NVIC ) {
    hal_ll_tim_base_handle_t *hal_ll_hw_reg = ( hal_ll_tim_base_handle_t * )TIMER_A3_BASE_ADDRESS;

    hal_ll_hw_reg->cctl[ 0 ] = HAL_LL_TIM_CCTL_CCIE | HAL_LL_TIM_CCTL_OUT;
}

void MARK_AS_IRQ_HANDLER TA3_N_IRQHandler( void ) MIKROC_IV( TIM3_CCRN_NVIC ) {
    hal_ll_tim_base_handle_t *hal_ll_hw_reg = ( hal_ll_tim_base_handle_t * )TIMER_A3_BASE_ADDRESS;

    hal_ll_hw_reg->cctl[ HAL_LL_TIM_SOFTWARE_COMPARE ] = HAL_LL_TIM_CCTL_CCIE;
    hal_ll_hw_reg->cctl[ 0 ] &= ~( uint32_t )HAL_LL_TIM_CCTL_OUT;
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_get_specifics( handle_t *handle ) {
    hal_ll_tim_handle_register_t *state = ( hal_ll_tim_handle_register_t * )hal_ll_tim_get_module_state_address->hal_ll_tim_handle;
    uint8_t index;

    // Channels of one timer have the same base, so the entry address is compared.
    if ( state ) {
        for ( index = 0; index < TIM_MODULE_COUNT; index++ ) {
            if ( ( handle_t )state->hal_ll_tim_handle == ( handle_t )&hal_ll_tim_hw_specifics_map[ index ].base ) {
                return &hal_ll_tim_hw_specifics_map[ index ];
            }
        }
    }

    return &hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT ];
}

static void hal_ll_tim_set_pin_state( hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( HAL_LL_PIN_NC != map->pin ) {
        module.pins[ 0 ] = VALUE( map->pin, map->af );
        module.pins[ 1 ] = GPIO_MODULE_STRUCT_END;
        module.configs[ 0 ] = GPIO_CFG_MODE_OUTPUT;
        module.configs[ 1 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static void hal_ll_tim_release_timer( uint8_t timer ) {
    uint8_t first = timer * 4;
    uint8_t index;

    for ( index = first; index < ( first + 4 ); index++ ) {
        if ( HAL_LL_PIN_NC != hal_ll_tim_hw_specifics_map[ index ].pin ) {
            return;
        }
    }

    ( ( hal_ll_tim_base_handle_t * )hal_ll_tim_hw_specifics_map[ first ].base )->ctl = 0;
    hal_ll_tim_period[ timer ].counts = 0;
    hal_ll_tim_period[ timer ].freq_hz = 0;
}

/**
 * @brief  Sets the period of a timer.
 *
 * The period is common for all channels of one timer, so duty of the channels
 * which are already in use is calculated again, to keep their duty ratio.
 */
static void hal_ll_tim_set_period( uint8_t timer, uint32_t freq_hz ) {
    hal_ll_tim_base_handle_t *hal_ll_hw_reg = ( hal_ll_tim_base_handle_t * )hal_ll_tim_hw_specifics_map[ timer * 4 ].base;
    uint32_t clock = hal_ll_rcc_get_smclk();
    uint32_t ticks = ( clock + ( freq_hz / 2 ) ) / freq_hz;
    uint32_t divider;
    uint8_t input_divider = 0;
    uint8_t expansion_divider;
    uint8_t index;

    // The smallest total divider with which the period fits into 16 bits.
    divider = ( ticks + HAL_LL_TIM_MAX_COUNTS - 1 ) / HAL_LL_TIM_MAX_COUNTS;
    while ( ( divider > ( ( uint32_t )HAL_LL_TIM_MAX_EXPANSION_DIVIDER << input_divider ) ) && ( input_divider < HAL_LL_TIM_MAX_INPUT_DIVIDER ) ) {
        input_divider++;
    }
    expansion_divider = HAL_LL_TIM_MAX_EXPANSION_DIVIDER;
    if ( divider <= ( ( uint32_t )HAL_LL_TIM_MAX_EXPANSION_DIVIDER << input_divider ) ) {
        expansion_divider = ( divider + ( 1UL << input_divider ) - 1 ) >> input_divider;
        if ( !expansion_divider ) {
            expansion_divider = 1;
        }
    }

    divider = ( uint32_t )expansion_divider << input_divider;
    ticks = ( ticks + ( divider / 2 ) ) / divider;
    if ( ticks > HAL_LL_TIM_MAX_COUNTS ) {
        ticks = HAL_LL_TIM_MAX_COUNTS;
    } else if ( ticks < HAL_LL_TIM_MIN_COUNTS ) {
        ticks = HAL_LL_TIM_MIN_COUNTS;
    }

    hal_ll_tim_period[ timer ].counts = ticks;
    hal_ll_tim_period[ timer ].freq_hz = clock / ( divider * ticks );

    hal_ll_hw_reg->ctl = 0;
    hal_ll_hw_reg->ex0 = expansion_divider - 1;
    hal_ll_hw_reg->ccr[ 0 ] = ( uint16_t )( ticks - 1 );
    // Clear is required for the new divider to take effect.
    hal_ll_hw_reg->ctl = HAL_LL_TIM_CTL_SSEL_SMCLK | ( ( uint16_t )input_divider << HAL_LL_TIM_CTL_ID_OFFSET ) | HAL_LL_TIM_CTL_CLR;
    hal_ll_hw_reg->ctl = HAL_LL_TIM_CTL_SSEL_SMCLK | ( ( uint16_t )input_divider << HAL_LL_TIM_CTL_ID_OFFSET ) | HAL_LL_TIM_CTL_MC_UP;

    for ( index = timer * 4; index < ( ( timer + 1 ) * 4 ); index++ ) {
        if ( hal_ll_tim_hw_specifics_map[ index ].running ) {
            hal_ll_tim_apply_output( &hal_ll_tim_hw_specifics_map[ index ] );
        }
    }
}

static void hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_t *map ) {
    hal_ll_tim_base_handle_t *hal_ll_hw_reg = ( hal_ll_tim_base_handle_t * )map->base;
    uint32_t counts = hal_ll_tim_period[ map->timer ].counts;
    uint32_t high = ( uint32_t )( ( float )counts * map->duty_ratio + 0.5f );
    uint8_t output = map->software ? 0 : map->compare;

    if ( HAL_LL_PIN_NC == map->pin ) {
        return;
    }

    if ( map->software ) {
        hal_ll_core_disable_irq( TIM3_CCR0_NVIC );
        hal_ll_core_disable_irq( TIM3_CCRN_NVIC );
        hal_ll_hw_reg->cctl[ map->compare ] = 0;
    }

    // The other pins of this timer may have selected a frequency which is too high for interrupts.
    if ( map->software && ( hal_ll_tim_period[ map->timer ].freq_hz > HAL_LL_TIM_SOFTWARE_MAX_FREQ_HZ ) ) {
        high = 0;
    }

    if ( !map->running || !high ) {
        hal_ll_hw_reg->cctl[ output ] = HAL_LL_TIM_CCTL_OUTMOD_OUT;
    } else if ( high >= counts ) {
        hal_ll_hw_reg->cctl[ output ] = HAL_LL_TIM_CCTL_OUTMOD_OUT | HAL_LL_TIM_CCTL_OUT;
    } else if ( map->software ) {
        hal_ll_hw_reg->ccr[ map->compare ] = ( uint16_t )( high - 1 );
        hal_ll_hw_reg->cctl[ map->compare ] = HAL_LL_TIM_CCTL_CCIE;
        hal_ll_hw_reg->cctl[ 0 ] = HAL_LL_TIM_CCTL_CCIE;
        hal_ll_core_enable_irq( TIM3_CCR0_NVIC );
        hal_ll_core_enable_irq( TIM3_CCRN_NVIC );
        hal_ll_core_enable_interrupts();
    } else {
        // Set when the period starts, reset on compare.
        hal_ll_hw_reg->ccr[ map->compare ] = ( uint16_t )high;
        hal_ll_hw_reg->cctl[ map->compare ] = HAL_LL_TIM_CCTL_OUTMOD_RESET_SET;
    }
}

static void hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map ) {
    if ( !hal_ll_tim_period[ map->timer ].counts ) {
        hal_ll_tim_set_period( map->timer, HAL_LL_TIM_DEFAULT_FREQ_HZ );
    }
    hal_ll_tim_apply_output( map );
    hal_ll_tim_set_pin_state( map, true );
}
// ------------------------------------------------------------------------- END
