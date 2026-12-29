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
 * @brief TIM HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_rcc.h"
#include "hal_ll_gpio.h"
#include "hal_ll_tim.h"
#include "hal_ll_tim_pin_map.h"

// ------------------------------------------------------------- PRIVATE MACROS
static volatile hal_ll_tim_handle_register_t hal_ll_module_state[ TIM_MODULE_COUNT ];

#define hal_ll_tim_get_module_state_address ( ( hal_ll_tim_handle_register_t * )*handle )
#define hal_ll_tim_get_handle ( hal_ll_tim_handle_register_t * )hal_ll_tim_get_module_state_address->hal_ll_tim_handle
#define hal_ll_tim_get_base_from_hal_handle ( ( hal_ll_tim_hw_specifics_map_t * )( ( hal_ll_tim_handle_register_t * )\
    ( ( ( hal_ll_tim_handle_register_t * )( handle ) )->hal_ll_tim_handle ) )->hal_ll_tim_handle )->base

#define HAL_LL_TIM_CONFIG_ENABLE          (0x00000001UL)
#define HAL_LL_TIM_CONFIG_CLOCK_SLOW      (0x00000002UL)
#define HAL_LL_TIM_CONFIG_DIVIDER_OFFSET  (3)

#define HAL_LL_TIM_MAX_DIVIDER            (16UL)
#define HAL_LL_TIM_MAX_COUNTS             (65535UL)
// Both levels last one count more than the value in the register, and zero in the register
// is a constant level, so the shortest pulse has two counts.
#define HAL_LL_TIM_MIN_PULSE              (2UL)
#define HAL_LL_TIM_MIN_COUNTS             (2 * HAL_LL_TIM_MIN_PULSE)
#define HAL_LL_TIM_DEFAULT_FREQ_HZ        (5000UL)

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief PWM register structure. */
typedef struct {
    volatile uint32_t on_time;
    volatile uint32_t off_time;
    volatile uint32_t config;
} hal_ll_tim_base_handle_t;

/*!< @brief TIM specific error values. */
typedef enum {
    HAL_LL_TIM_SUCCESS = 0,
    HAL_LL_TIM_MODULE_ERROR,
    HAL_LL_TIM_WRONG_PIN,

    HAL_LL_TIM_ERROR = (-1)
} hal_ll_tim_err_t;

/*!< @brief TIM hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    uint8_t module_index;
    uint8_t clock_bit;
    hal_ll_pin_name_t pin;
    uint8_t af;
    bool running;
    float duty_ratio;
    uint32_t counts;
    uint32_t freq_hz;
    uint32_t config;
} hal_ll_tim_hw_specifics_map_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief TIM hardware specific info. */
static hal_ll_tim_hw_specifics_map_t hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT + 1 ] = {
    { PWM0_BASE_ADDRESS, hal_ll_tim_module_num( TIM_MODULE_0 ), HAL_LL_RCC_SLP_PWM0, HAL_LL_PIN_NC, 0, false, 0, 0, 0, 0 },
    { PWM1_BASE_ADDRESS, hal_ll_tim_module_num( TIM_MODULE_1 ), HAL_LL_RCC_SLP_PWM1, HAL_LL_PIN_NC, 0, false, 0, 0, 0, 0 },
    { PWM2_BASE_ADDRESS, hal_ll_tim_module_num( TIM_MODULE_2 ), HAL_LL_RCC_SLP_PWM2, HAL_LL_PIN_NC, 0, false, 0, 0, 0, 0 },
    { PWM3_BASE_ADDRESS, hal_ll_tim_module_num( TIM_MODULE_3 ), HAL_LL_RCC_SLP_PWM3, HAL_LL_PIN_NC, 0, false, 0, 0, 0, 0 },
    { HAL_LL_MODULE_ERROR, 0xFF, 0, HAL_LL_PIN_NC, 0, false, 0, 0, 0, 0 }
};

static volatile hal_ll_tim_handle_register_t *low_level_handle;
static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );
static void hal_ll_tim_set_pin_state( hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );
static void hal_ll_tim_set_period( hal_ll_tim_hw_specifics_map_t *map, uint32_t freq_hz );
static void hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_t *map );
static void hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map );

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
        map->pin = pin;
        map->af = hal_ll_tim_pin_map[ index ].af;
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

    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );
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
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) || !freq_hz ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_tim_set_period( hal_ll_tim_hw_specifics_map_local, freq_hz );
    hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return hal_ll_tim_hw_specifics_map_local->freq_hz;
}

hal_ll_err_t hal_ll_tim_set_duty( handle_t *handle, float duty_ratio ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->duty_ratio = duty_ratio;
    hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_start( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->running = true;
    hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_stop( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->running = false;
    hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

void hal_ll_tim_close( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( ( NULL != low_level_handle->hal_ll_tim_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_tim_hw_specifics_map_local->base ) ) {
        hal_ll_tim_hw_specifics_map_local->running = false;
        hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_local );
        hal_ll_tim_set_pin_state( hal_ll_tim_hw_specifics_map_local, false );
        hal_ll_tim_hw_specifics_map_local->pin = HAL_LL_PIN_NC;
        hal_ll_tim_hw_specifics_map_local->af = 0;
        hal_ll_tim_hw_specifics_map_local->duty_ratio = 0;
        hal_ll_tim_hw_specifics_map_local->counts = 0;
        hal_ll_tim_hw_specifics_map_local->freq_hz = 0;
        hal_ll_tim_hw_specifics_map_local->config = 0;
        hal_ll_rcc_disable_clock( HAL_LL_RCC_EC_SLP_EN, hal_ll_tim_hw_specifics_map_local->clock_bit );

        low_level_handle->hal_ll_tim_handle = NULL;
        low_level_handle->hal_drv_tim_handle = NULL;
        low_level_handle->init_ll_state = false;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t module_count = TIM_MODULE_COUNT;

    while ( module_count-- ) {
        if ( hal_ll_tim_get_base_from_hal_handle == hal_ll_tim_hw_specifics_map[ module_count ].base ) {
            return &hal_ll_tim_hw_specifics_map[ module_count ];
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

/**
 * @brief  Calculates the period.
 *
 * The smallest clock divider with which the period fits into 16 bits is used.
 * Frequencies which are too low for the fast clock are made with the slow one.
 */
static void hal_ll_tim_set_period( hal_ll_tim_hw_specifics_map_t *map, uint32_t freq_hz ) {
    uint32_t clock = HAL_LL_RCC_PERIPHERAL_CLOCK_HZ;
    uint32_t ticks = ( clock + ( freq_hz / 2 ) ) / freq_hz;
    uint32_t divider;

    map->config = 0;
    if ( ticks > ( HAL_LL_TIM_MAX_COUNTS * HAL_LL_TIM_MAX_DIVIDER ) ) {
        clock = HAL_LL_RCC_SLOW_CLOCK_HZ;
        ticks = ( clock + ( freq_hz / 2 ) ) / freq_hz;
        map->config = HAL_LL_TIM_CONFIG_CLOCK_SLOW;
    }

    divider = ( ticks + HAL_LL_TIM_MAX_COUNTS - 1 ) / HAL_LL_TIM_MAX_COUNTS;
    ticks = ( ticks + ( divider / 2 ) ) / divider;
    if ( ticks < HAL_LL_TIM_MIN_COUNTS ) {
        ticks = HAL_LL_TIM_MIN_COUNTS;
    }

    map->config |= ( divider - 1 ) << HAL_LL_TIM_CONFIG_DIVIDER_OFFSET;
    map->counts = ticks;
    map->freq_hz = clock / ( divider * ticks );
}

static void hal_ll_tim_apply_output( hal_ll_tim_hw_specifics_map_t *map ) {
    hal_ll_tim_base_handle_t *hal_ll_hw_reg = ( hal_ll_tim_base_handle_t * )map->base;
    uint32_t high = ( uint32_t )( ( float )map->counts * map->duty_ratio + 0.5f );

    if ( high > map->counts ) {
        high = map->counts;
    }

    // Output is low while the module is disabled.
    if ( !map->running ) {
        hal_ll_hw_reg->config = 0;
        return;
    }

    // The datasheet gives the period as the sum of these registers, but the period
    // measured on the MCU is longer by two counts, one for each level.
    if ( !high ) {
        hal_ll_hw_reg->on_time = 0;
        hal_ll_hw_reg->off_time = map->counts - 1;
    } else if ( map->counts == high ) {
        hal_ll_hw_reg->on_time = map->counts - 1;
        hal_ll_hw_reg->off_time = 0;
    } else {
        if ( high < HAL_LL_TIM_MIN_PULSE ) {
            high = HAL_LL_TIM_MIN_PULSE;
        } else if ( high > ( map->counts - HAL_LL_TIM_MIN_PULSE ) ) {
            high = map->counts - HAL_LL_TIM_MIN_PULSE;
        }
        hal_ll_hw_reg->on_time = high - 1;
        hal_ll_hw_reg->off_time = map->counts - high - 1;
    }
    hal_ll_hw_reg->config = map->config | HAL_LL_TIM_CONFIG_ENABLE;
}

static void hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map ) {
    hal_ll_rcc_enable_clock( HAL_LL_RCC_EC_SLP_EN, map->clock_bit );
    if ( !map->counts ) {
        hal_ll_tim_set_period( map, HAL_LL_TIM_DEFAULT_FREQ_HZ );
    }
    hal_ll_tim_apply_output( map );
    hal_ll_tim_set_pin_state( map, true );
}
// ------------------------------------------------------------------------- END
