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

#include "hal_ll_gpio.h"
#include "hal_ll_tim.h"
#include "hal_ll_tim_pin_map.h"

/*!< @brief Local handle list */
static volatile hal_ll_tim_handle_register_t hal_ll_module_state[ TIM_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_tim_get_module_state_address ((hal_ll_tim_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific register base address, first register address */
#define hal_ll_tim_get_handle (hal_ll_tim_handle_register_t *)(void *)hal_ll_tim_get_module_state_address->hal_ll_tim_handle
/*!< @brief Helper macro for accessing a register of the module */
#define hal_ll_tim_get_reg(_base,_offset) ((volatile uint32_t *)((_base) + (_offset)))
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_tim_get_base_from_hal_handle ((hal_ll_tim_hw_specifics_map_t *)(void *)((hal_ll_tim_handle_register_t *)(void *)\
                                            (((hal_ll_tim_handle_register_t *)(handle))->hal_ll_tim_handle))->hal_ll_tim_handle)->base

/*!< @brief TIMER_CTRL_REG bits */
#define HAL_LL_TIM_CTRL_EN              (0U)
#define HAL_LL_TIM_CTRL_SYS_CLK_EN      (7U) // DIVN clock instead of the low power clock.
#define HAL_LL_TIM_CTRL_CLK_EN          (8U)
/*!< @brief TIMER_STATUS_REG bits */
#define HAL_LL_TIM_STATUS_PWM_BUSY      (6U)
/*!< @brief TIMER_PWM_CTRL_REG fields, duty cycle is DC / (FREQ + 1) */
#define HAL_LL_TIM_PWM_CTRL_DC          (16U)
/*!< @brief Clock is divided by 2^N, N is up to 8 */
#define HAL_LL_TIM_PRESCALER_MAX        (8U)
/*!< @brief Longest period in timer clocks, duty cycle value of the same length has to fit 16 bits */
#define HAL_LL_TIM_PERIOD_MAX           (0xFFFFU)
#define HAL_LL_TIM_PERIOD_MIN           (2U)
/*!< @brief Default frequency */
#define HAL_LL_TIM_DEFAULT_FREQ         (5000UL)
#define HAL_LL_TIM_BUSY_TIMEOUT         (10000U)

/*!< @brief Register offsets. */
#define HAL_LL_TIM_REG_CTRL     (0x00U) // Control.
#define HAL_LL_TIM_REG_SETTINGS (0x04U) // Prescaler.
#define HAL_LL_TIM_REG_PWM_CTRL (0x10U) // PWM period and duty.
#define HAL_LL_TIM_REG_RELOAD   (0x24U) // Reload value.
#define HAL_LL_TIM_REG_STATUS   (0x3CU) // Status.

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief TIM hw specific structure */
typedef struct {
    hal_ll_base_addr_t base;
    hal_ll_pin_name_t module_index;
    hal_ll_pin_af_t config;
    uint32_t max_period;
    uint32_t freq_hz;
    float duty_ratio;
} hal_ll_tim_hw_specifics_map_t;

/*!< @brief TIM hw specific error values */
typedef enum {
    HAL_LL_TIM_SUCCESS = 0,
    HAL_LL_TIM_WRONG_PIN,
    HAL_LL_TIM_MODULE_ERROR,

    HAL_LL_TIM_ERROR = (-1)
} hal_ll_tim_err_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief TIM hardware specific info */
static hal_ll_tim_hw_specifics_map_t hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT + 1 ] = {
    #ifdef TIM_MODULE_1
    {HAL_LL_TIM1_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_1 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_2
    {HAL_LL_TIM2_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_2 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_3
    {HAL_LL_TIM3_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_3 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_4
    {HAL_LL_TIM4_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_4 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_5
    {HAL_LL_TIM5_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_5 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_6
    {HAL_LL_TIM6_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_6 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_7
    {HAL_LL_TIM7_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_7 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif
    #ifdef TIM_MODULE_8
    {HAL_LL_TIM8_BASE_ADDR, hal_ll_tim_module_num( TIM_MODULE_8 ), {HAL_LL_PIN_NC, 0}, 0, HAL_LL_TIM_DEFAULT_FREQ, 0},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, {HAL_LL_PIN_NC, 0}, 0, 0, 0}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_tim_handle_register_t *low_level_handle;
static hal_ll_tim_hw_specifics_map_t *hal_ll_tim_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Full TIM module initialization procedure.
  *
  * Timer which was started stays started.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Write PWM period and duty cycle.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_tim_write_pwm( const hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Get local hardware specific map.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_tim_hw_specifics_map_t Map address.
  */
static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Check if pin is adequate.
  *
  * Every timer has one fixed output pin.
  *
  * @param[in]  pin - Pre-defined pin name.
  * @return uint16_t Pin map index, HAL_LL_PIN_NC if the pin isn't a timer output.
  */
static uint16_t hal_ll_tim_check_pin( hal_ll_pin_name_t pin );

/**
  * @brief  Sets TIM pin alternate function state.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  hal_ll_state - Init/De-init
  * @return None
  */
static void hal_ll_tim_alternate_functions_set_state( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_tim_register_handle( hal_ll_pin_name_t pin, hal_ll_tim_handle_register_t *handle_map,
                                         uint8_t *hal_module_id ) {
    uint16_t map_index = hal_ll_tim_check_pin( pin );
    uint8_t module_index;

    if ( HAL_LL_PIN_NC == map_index ) {
        return HAL_LL_TIM_WRONG_PIN;
    }

    module_index = hal_ll_tim_pin_map[ map_index ].module_index;

    if ( hal_ll_tim_hw_specifics_map[ module_index ].config.pin_name != pin ) {
        hal_ll_tim_hw_specifics_map[ module_index ].config.pin_name = pin;
        hal_ll_tim_hw_specifics_map[ module_index ].config.pin_af = hal_ll_tim_pin_map[ map_index ].af;

        handle_map[ module_index ].init_ll_state = false;
    }

    *hal_module_id = module_index;

    hal_ll_module_state[ module_index ].hal_ll_tim_handle =
            ( handle_t * )( void * )&hal_ll_tim_hw_specifics_map[ module_index ].base;

    handle_map[ module_index ].hal_ll_tim_handle =
            ( handle_t * )( void * )&hal_ll_module_state[ module_index ].hal_ll_tim_handle;

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_tim( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );
    hal_ll_tim_handle_register_t *hal_handle = ( hal_ll_tim_handle_register_t * )*handle;
    uint8_t pin_check_result = hal_ll_tim_hw_specifics_map_local->module_index;

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle =
            ( handle_t * )( void * )&hal_ll_tim_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_TIM_SUCCESS;
}

uint32_t hal_ll_tim_set_freq( handle_t *handle, uint32_t freq_hz ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) || ( 0U == freq_hz ) ) {
        return 0;
    }

    low_level_handle->init_ll_state = false;

    hal_ll_tim_hw_specifics_map_local->freq_hz = freq_hz;

    hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return hal_ll_tim_hw_specifics_map_local->max_period;
}

hal_ll_err_t hal_ll_tim_set_duty( const handle_t *handle, float duty_ratio ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->duty_ratio = duty_ratio;

    hal_ll_tim_write_pwm( hal_ll_tim_hw_specifics_map_local );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_start( const handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_local, true );
    set_reg_bit( hal_ll_tim_get_reg( hal_ll_tim_hw_specifics_map_local->base, HAL_LL_TIM_REG_CTRL ), HAL_LL_TIM_CTRL_EN );

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_stop( const handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    clear_reg_bit( hal_ll_tim_get_reg( hal_ll_tim_hw_specifics_map_local->base, HAL_LL_TIM_REG_CTRL ), HAL_LL_TIM_CTRL_EN );

    return HAL_LL_TIM_SUCCESS;
}

void hal_ll_tim_close( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_tim_hw_specifics_map_local->base ) {
        hal_ll_tim_hw_specifics_map_t *map = hal_ll_tim_hw_specifics_map_local;

        low_level_handle->hal_ll_tim_handle = NULL;
        low_level_handle->hal_drv_tim_handle = NULL;
        low_level_handle->init_ll_state = false;

        clear_reg_bit( hal_ll_tim_get_reg( map->base, HAL_LL_TIM_REG_CTRL ), HAL_LL_TIM_CTRL_EN );
        hal_ll_tim_alternate_functions_set_state( map, false );
        write_reg( hal_ll_tim_get_reg( map->base, HAL_LL_TIM_REG_CTRL ), 0 );

        map->max_period = 0;
        map->freq_hz = HAL_LL_TIM_DEFAULT_FREQ;
        map->duty_ratio = 0;
        map->config.pin_name = HAL_LL_PIN_NC;
        map->config.pin_af = 0;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint16_t hal_ll_tim_check_pin( hal_ll_pin_name_t pin ) {
    const uint16_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );

    if ( HAL_LL_PIN_NC != pin ) {
        for ( uint16_t i = 0; i < map_size; i++ ) {
            if ( hal_ll_tim_pin_map[ i ].pin == pin ) {
                return i;
            }
        }
    }

    return HAL_LL_PIN_NC;
}

static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = TIM_MODULE_COUNT;
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_tim_get_base_from_hal_handle;

    while ( 0U != hal_ll_module_count ) {
        hal_ll_module_count--;
        if ( base == hal_ll_tim_hw_specifics_map[ hal_ll_module_count ].base ) {
            return &hal_ll_tim_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT ];
}

static void hal_ll_tim_alternate_functions_set_state( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( HAL_LL_PIN_NC != map->config.pin_name ) {
        module.pins[ 0 ] = VALUE( map->config.pin_name, map->config.pin_af );
        module.pins[ 1 ] = GPIO_MODULE_STRUCT_END;

        module.configs[ 0 ] = GPIO_CFG_DIGITAL_OUTPUT;
        module.configs[ 1 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static void hal_ll_tim_write_pwm( const hal_ll_tim_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    uint32_t time_counter = HAL_LL_TIM_BUSY_TIMEOUT;
    float duty_ratio = map->duty_ratio;
    float duty_counts;
    uint32_t duty;

    if ( duty_ratio < 0.0f ) {
        duty_ratio = 0.0f;
    } else if ( duty_ratio > 1.0f ) {
        duty_ratio = 1.0f;
    } else {
        // Duty ratio is in range.
    }
    duty_counts = ( duty_ratio * ( float )map->max_period ) + 0.5f;
    duty = ( uint32_t )duty_counts;

    // Previous value is still being moved to the timer clock domain.
    while ( ( 0U != check_reg_bit( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_STATUS ), HAL_LL_TIM_STATUS_PWM_BUSY ) ) && ( 0U != time_counter ) ) {
        time_counter--;
    }

    write_reg( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_PWM_CTRL ), ( duty << HAL_LL_TIM_PWM_CTRL_DC ) | ( map->max_period - 1U ) );
}

static void hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    bool is_started = ( 0U != check_reg_bit( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_CTRL ), HAL_LL_TIM_CTRL_EN ) );
    uint32_t prescaler = 0;
    uint32_t period = ( HAL_LL_DIVN_CLOCK_HZ + ( map->freq_hz / 2U ) ) / map->freq_hz;

    // Smallest prescaler gives the best resolution.
    while ( ( period > HAL_LL_TIM_PERIOD_MAX ) && ( prescaler < HAL_LL_TIM_PRESCALER_MAX ) ) {
        prescaler++;
        period = ( ( HAL_LL_DIVN_CLOCK_HZ >> prescaler ) + ( map->freq_hz / 2U ) ) / map->freq_hz;
    }
    if ( period > HAL_LL_TIM_PERIOD_MAX ) {
        period = HAL_LL_TIM_PERIOD_MAX;
    }
    if ( period < HAL_LL_TIM_PERIOD_MIN ) {
        period = HAL_LL_TIM_PERIOD_MIN;
    }
    map->max_period = period;

    // Clock source and prescaler are changed while the timer is stopped.
    write_reg( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_CTRL ), 0 );
    write_reg( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_CTRL ), 1UL << HAL_LL_TIM_CTRL_SYS_CLK_EN );
    write_reg( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_SETTINGS ), prescaler );
    set_reg_bit( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_CTRL ), HAL_LL_TIM_CTRL_CLK_EN );
    write_reg( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_RELOAD ), period - 1U );

    hal_ll_tim_write_pwm( map );

    if ( is_started ) {
        hal_ll_tim_alternate_functions_set_state( map, true );
        set_reg_bit( hal_ll_tim_get_reg( hal_ll_hw_reg, HAL_LL_TIM_REG_CTRL ), HAL_LL_TIM_CTRL_EN );
    }
}

// ------------------------------------------------------------------------- END
