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
#include "hal_ll_tim_hw_specifics.h"
#include "hal_ll_tim_pin_map.h"
#include "hal_ll_tau.h"
#include "hal_ll_tkb.h"
#include "hal_ll_per.h"
#include "hal_ll_pior_defines.h"

/*!< @brief Local handle list */
static volatile hal_ll_tim_handle_register_t hal_ll_module_state[ TIM_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS

/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_tim_get_module_state_address ((hal_ll_tim_handle_register_t *)*handle)

/*!< @brief Helper macro for getting module specific control register structure base address, first register address */
#define hal_ll_tim_get_handle ( hal_ll_tim_handle_register_t * )( void * )hal_ll_tim_get_module_state_address->hal_ll_tim_handle

/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_tim_get_base_from_hal_handle ((hal_ll_tim_hw_specifics_map_t *)(void *)((hal_ll_tim_handle_register_t *)(void *)\
                                            (((hal_ll_tim_handle_register_t *)(handle))->hal_ll_tim_handle))->hal_ll_tim_handle)->base

/*!< @brief Not all MCUs have timer KB, it is only built for those which do. */
#ifdef HAL_LL_TKB_TPS2_ADDR
#define hal_ll_tim_is_tkb(_map)         ( ( _map )->is_tkb_module )
#else
#define hal_ll_tim_is_tkb(_map)         ( false )
#endif

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief TIM hw specific error values */
typedef enum
{
    HAL_LL_TIM_SUCCESS = 0,
    HAL_LL_TIM_MODULE_ERROR,
    HAL_LL_TIM_WRONG_PIN,

    HAL_LL_TIM_ERROR = (-1)
} hal_ll_tim_err_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief TIM hardware specific info, also used by the TAU and timer KB parts. */
hal_ll_tim_hw_specifics_map_t hal_ll_tim_hw_specifics_map[ TIM_MODULE_COUNT + 1 ] =
{
    #ifdef TIM_MODULE_0
    {HAL_LL_TIM0_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_0),
     HAL_LL_TIM0_PIOR_REG, HAL_LL_TIM0_PIOR_MASK, 0, HAL_LL_TIM0_CHANNEL, HAL_LL_TIM0_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_1
    {HAL_LL_TIM1_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_1),
     HAL_LL_TIM1_PIOR_REG, HAL_LL_TIM1_PIOR_MASK, 0, HAL_LL_TIM1_CHANNEL, HAL_LL_TIM1_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_2
    {HAL_LL_TIM2_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_2),
     HAL_LL_TIM2_PIOR_REG, HAL_LL_TIM2_PIOR_MASK, 0, HAL_LL_TIM2_CHANNEL, HAL_LL_TIM2_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_3
    {HAL_LL_TIM3_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_3),
     HAL_LL_TIM3_PIOR_REG, HAL_LL_TIM3_PIOR_MASK, 0, HAL_LL_TIM3_CHANNEL, HAL_LL_TIM3_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_4
    {HAL_LL_TIM4_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_4),
     HAL_LL_TIM4_PIOR_REG, HAL_LL_TIM4_PIOR_MASK, 0, HAL_LL_TIM4_CHANNEL, HAL_LL_TIM4_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_5
    {HAL_LL_TIM5_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_5),
     HAL_LL_TIM5_PIOR_REG, HAL_LL_TIM5_PIOR_MASK, 0, HAL_LL_TIM5_CHANNEL, HAL_LL_TIM5_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_6
    {HAL_LL_TIM6_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_6),
     HAL_LL_TIM6_PIOR_REG, HAL_LL_TIM6_PIOR_MASK, 0, HAL_LL_TIM6_CHANNEL, HAL_LL_TIM6_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_7
    {HAL_LL_TIM7_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_7),
     HAL_LL_TIM7_PIOR_REG, HAL_LL_TIM7_PIOR_MASK, 0, HAL_LL_TIM7_CHANNEL, HAL_LL_TIM7_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_8
    {HAL_LL_TIM8_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_8),
     HAL_LL_TIM8_PIOR_REG, HAL_LL_TIM8_PIOR_MASK, 0, HAL_LL_TIM8_CHANNEL, HAL_LL_TIM8_IS_TKB, 0},
    #endif
    #ifdef TIM_MODULE_9
    {HAL_LL_TIM9_BASE_ADDR, {HAL_LL_PIN_NC, 0}, 0, 0, hal_ll_tim_module_num(TIM_MODULE_9),
     HAL_LL_TIM9_PIOR_REG, HAL_LL_TIM9_PIOR_MASK, 0, HAL_LL_TIM9_CHANNEL, HAL_LL_TIM9_IS_TKB, 0},
    #endif

    {HAL_LL_MODULE_ERROR, {HAL_LL_PIN_NC, 0}, 0, 0, HAL_LL_PIN_NC, 0, 0, 0, 0, false, 0}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_tim_handle_register_t  *low_level_handle;
static volatile hal_ll_tim_hw_specifics_map_t *hal_ll_tim_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Initializes a TIM module at the hardware level.
  *
  * Configures the selected module according to its previously set configuration.
  * Enables the module in the MCU, sets appropriate pin alternate functions,
  * and initializes the module clock and period.
  *
  * @param  map: Pointer to the hardware-specific module configuration structure.
  * @return uint32_t: Counts per PWM period.
  */
static uint32_t hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map );

/**
  * @brief  Enable TAU0 or timer KB clock.
  *
  * The clock is only stopped if no other module needs it,
  * since the modules share the peripherals.
  *
  * @param  map - Object specific context handler.
  * @param  hal_ll_state - True(enable clock)/False(disable clock).
  * @return None
  */
static void hal_ll_tim_module_enable( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Get local hardware specific map.
  *
  * Checks handle value and returns address of adequate
  * hal_ll_tim_hw_specifics_map array index.
  *
  * @param  handle - Object specific context handler.
  * @return hal_ll_tim_hw_specifics_map_t Map address.
  *
  * Returns pre-defined map index address based on handle value,
  * if handle is adequate.
  */
static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Check if pin is adequate.
  *
  * Checks tim pin the user has passed with pre-defined
  * pin in tim map.
  *
  * @param  pin - TIM pre-defined pin name.
  * @return hal_ll_pin_name_t Module index based on pin.
  *
  * Returns pre-defined module index from pin maps, if pin
  * is adequate.
  */
static hal_ll_pin_name_t hal_ll_tim_check_pin( hal_ll_pin_name_t pin, const hal_ll_tim_handle_register_t *handle_map );

/**
  * @brief  Find a routing value which suits all modules in use.
  *
  * One PIOR field can route several outputs. Their pins can only be
  * used together if there is a value which routes each of them.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  pin - Pin for this module.
  * @param[out] af - Routing value, only written if there is one.
  * @return bool False if the pin can't be used with the pins of the other modules.
  */
static bool hal_ll_tim_find_routing( const hal_ll_tim_hw_specifics_map_t *map, hal_ll_pin_name_t pin, uint8_t *af );

/**
  * @brief  Check if two modules are routed by the same PIOR field.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  other - Another module.
  * @return bool True if they are, the routing value is common then.
  */
static bool hal_ll_tim_share_routing( const hal_ll_tim_hw_specifics_map_t *map, const hal_ll_tim_hw_specifics_map_t *other );

/**
  * @brief  Check if a routing value connects a module to a pin.
  *
  * @param[in]  module_index - Module number.
  * @param[in]  pin - Pin name.
  * @param[in]  af - Routing value.
  * @return bool True if it does.
  */
static bool hal_ll_tim_is_routed( hal_ll_pin_name_t module_index, hal_ll_pin_name_t pin, uint8_t af );

/**
 * @brief  Maps new-found module specific values.
 *
 * Maps pin name and PIOR value for TIM pin. Modules routed by
 * the same PIOR field get the same value.
 *
 * @param[in]  map  Module to map.
 * @param[in]  pin  Pin name.
 * @param[in]  af   Routing value.
 *
 * @return  None
 */
static void hal_ll_tim_map_pin( hal_ll_tim_hw_specifics_map_t *map, hal_ll_pin_name_t pin, uint8_t af );

/**
  * @brief  Sets TIM pin alternate function state.
  *
  * Routes TO0p through the module's PIOR bits and sets the pin
  * as an output with a low latch, since the pin outputs
  * the latch ORed with the timer output.
  *
  * @param  map - Object specific context handler.
  * @param  hal_ll_state - Init/De-init
  * @return none
  */
static void hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_t *map,
                                                      bool hal_ll_state );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_tim_register_handle( hal_ll_pin_name_t pin, hal_ll_tim_handle_register_t *handle_map,
                                                                uint8_t *hal_module_id ) {

    uint16_t pin_check_result;
    uint8_t af;

    if ( ( pin_check_result = hal_ll_tim_check_pin( pin, handle_map ) ) == HAL_LL_PIN_NC ) {
        return HAL_LL_TIM_WRONG_PIN;
    }

    if ( !hal_ll_tim_find_routing( &hal_ll_tim_hw_specifics_map[ pin_check_result ], pin, &af ) ) {
        return HAL_LL_TIM_WRONG_PIN;
    }

    if ( hal_ll_tim_hw_specifics_map[ pin_check_result].config.pin != pin ) {
        hal_ll_tim_alternate_functions_set_state( &hal_ll_tim_hw_specifics_map[ pin_check_result ], false );

        hal_ll_tim_map_pin( &hal_ll_tim_hw_specifics_map[ pin_check_result ], pin, af );

        hal_ll_tim_alternate_functions_set_state( &hal_ll_tim_hw_specifics_map[ pin_check_result ], true );

        handle_map[ pin_check_result ].init_ll_state = false;

        hal_ll_module_state[ pin_check_result ].init_ll_state = false;
    }

    *hal_module_id = pin_check_result;

    hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle =
                        ( handle_t * )( void * )&hal_ll_tim_hw_specifics_map[ pin_check_result ].base;

    handle_map[ pin_check_result ].hal_ll_tim_handle =
                        ( handle_t * )( void * )&hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle;

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_tim( handle_t *handle ) {
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );
    hal_ll_tim_handle_register_t *hal_handle = (hal_ll_tim_handle_register_t *)*handle;
    uint8_t pin_check_result = hal_ll_tim_hw_specifics_map_local->module_index;

    ( void )hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    hal_ll_module_state[ pin_check_result ].hal_ll_tim_handle =
                         (handle_t *)(void *)&hal_ll_tim_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_TIM_SUCCESS;
}

uint32_t hal_ll_tim_set_freq( handle_t *handle, uint32_t freq_hz ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    low_level_handle->init_ll_state = false;

    hal_ll_tim_hw_specifics_map_local->freq_hz = freq_hz;

    // Outputs which are active stay active.
    ( void )hal_ll_tim_init( hal_ll_tim_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return hal_ll_tim_hw_specifics_map_local->max_period;
}

hal_ll_err_t hal_ll_tim_set_duty( handle_t *handle, float duty_ratio ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    hal_ll_tim_hw_specifics_map_local->duty_ratio = duty_ratio;

    if ( hal_ll_tim_is_tkb( hal_ll_tim_hw_specifics_map_local ) ) {
        hal_ll_tkb_write_duty( hal_ll_tim_hw_specifics_map_local );
    } else {
        hal_ll_tau_write_duty( hal_ll_tim_hw_specifics_map_local );
    }

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_start( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    if ( hal_ll_tim_is_tkb( hal_ll_tim_hw_specifics_map_local ) ) {
        hal_ll_tkb_start( hal_ll_tim_hw_specifics_map_local );
    } else {
        hal_ll_tau_start( hal_ll_tim_hw_specifics_map_local );
    }

    return HAL_LL_TIM_SUCCESS;
}

hal_ll_err_t hal_ll_tim_stop( handle_t *handle ) {
    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_tim_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_tim_hw_specifics_map_local->base ) {
        return HAL_LL_TIM_MODULE_ERROR;
    }

    if ( hal_ll_tim_is_tkb( hal_ll_tim_hw_specifics_map_local ) ) {
        hal_ll_tkb_stop( hal_ll_tim_hw_specifics_map_local );
    } else {
        hal_ll_tau_stop( hal_ll_tim_hw_specifics_map_local );
    }

    return HAL_LL_TIM_SUCCESS;
}

void hal_ll_tim_close( handle_t *handle ) {

    low_level_handle = hal_ll_tim_get_handle;
    hal_ll_tim_hw_specifics_map_local = hal_ll_get_specifics(hal_ll_tim_get_module_state_address);

    if( low_level_handle->hal_ll_tim_handle != NULL ) {
        low_level_handle->hal_ll_tim_handle = NULL;
        low_level_handle->hal_drv_tim_handle = NULL;

        low_level_handle->init_ll_state = false;

        hal_ll_tim_hw_specifics_map_local->max_period = 0;
        hal_ll_tim_hw_specifics_map_local->freq_hz = 0;
        hal_ll_tim_hw_specifics_map_local->duty_ratio = 0;

        hal_ll_tim_module_enable( hal_ll_tim_hw_specifics_map_local, true );
        if ( hal_ll_tim_is_tkb( hal_ll_tim_hw_specifics_map_local ) ) {
            hal_ll_tkb_stop( hal_ll_tim_hw_specifics_map_local );
        } else {
            hal_ll_tau_release( hal_ll_tim_hw_specifics_map_local );
        }
        hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_local, false );
        hal_ll_tim_module_enable( hal_ll_tim_hw_specifics_map_local, false );

        hal_ll_tim_hw_specifics_map_local->config.pin = HAL_LL_PIN_NC;
        hal_ll_tim_hw_specifics_map_local->config.af = 0;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_pin_name_t hal_ll_tim_check_pin( hal_ll_pin_name_t pin, const hal_ll_tim_handle_register_t *handle_map ) {
    hal_ll_pin_name_t pin_num;
    uint8_t index_counter = 0;
    uint8_t hal_ll_module_id = 0;
    uint16_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );

    if ( HAL_LL_PIN_NC == pin ) {
        return HAL_LL_PIN_NC;
    }

    for ( pin_num = 0; pin_num < map_size; pin_num++ ) {
        if ( hal_ll_tim_pin_map[ pin_num ].pin == pin ) {
            hal_ll_module_id = hal_ll_tim_pin_map[ pin_num ].module_index;

            for ( uint8_t map_member = 0; map_member <= ( uint8_t )TIM_MODULE_COUNT; map_member++ ) {
                if ( hal_ll_tim_hw_specifics_map[map_member].module_index ==  hal_ll_module_id ) {
                    hal_ll_module_id = map_member;
                    break;
                }
            }

            // A pin which is opened again keeps its module, some pins are outputs of two modules.
            if ( ( NULL == handle_map[hal_ll_module_id].hal_drv_tim_handle ) ||
                 ( pin == hal_ll_tim_hw_specifics_map[hal_ll_module_id].config.pin ) ) {
                return hal_ll_module_id;
            } else if ( TIM_MODULE_COUNT == ++index_counter ) {
                return --index_counter;
            } else {
                // Module is taken, keep looking for another one with these pins.
            }
        }
    }
    if ( 0U != index_counter ) {
        return hal_ll_module_id;
    } else {
        return HAL_LL_PIN_NC;
    }
}

static hal_ll_tim_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {

    uint8_t hal_ll_module_count = sizeof( hal_ll_module_state ) / ( sizeof( hal_ll_tim_handle_register_t ) );
    static uint8_t hal_ll_module_error = sizeof( hal_ll_module_state ) / ( sizeof( hal_ll_tim_handle_register_t ) );
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_tim_get_base_from_hal_handle;

    while( 0U != hal_ll_module_count-- ) {
        if ( base == hal_ll_tim_hw_specifics_map [ hal_ll_module_count ].base ) {
            return &hal_ll_tim_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_tim_hw_specifics_map[ hal_ll_module_error ];
}

static void hal_ll_tim_module_enable( const hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    if ( hal_ll_tim_is_tkb( map ) ) {
        hal_ll_tkb_set_clock( map, hal_ll_state );
    } else {
        hal_ll_tau_set_clock( hal_ll_state );
    }
}

static bool hal_ll_tim_share_routing( const hal_ll_tim_hw_specifics_map_t *map, const hal_ll_tim_hw_specifics_map_t *other ) {
    return ( ( other != map ) && hal_ll_tim_in_use( other ) && ( other->pior_reg == map->pior_reg ) &&
             ( 0U != ( other->pior_mask & map->pior_mask ) ) );
}

static bool hal_ll_tim_is_routed( hal_ll_pin_name_t module_index, hal_ll_pin_name_t pin, uint8_t af ) {
    const uint16_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );

    for ( uint16_t i = 0; i < map_size; i++ ) {
        if ( ( hal_ll_tim_pin_map[ i ].module_index == module_index ) && ( hal_ll_tim_pin_map[ i ].pin == pin ) &&
             ( hal_ll_tim_pin_map[ i ].af == af ) ) {
            return true;
        }
    }

    return false;
}

static bool hal_ll_tim_find_routing( const hal_ll_tim_hw_specifics_map_t *map, hal_ll_pin_name_t pin, uint8_t *af ) {
    const uint16_t map_size = ( sizeof( hal_ll_tim_pin_map ) / sizeof( hal_ll_tim_pin_map_t ) );

    for ( uint16_t i = 0; i < map_size; i++ ) {
        if ( ( hal_ll_tim_pin_map[ i ].module_index == map->module_index ) && ( hal_ll_tim_pin_map[ i ].pin == pin ) ) {
            bool suitable = true;

            for ( uint8_t j = 0; j < ( uint8_t )TIM_MODULE_COUNT; j++ ) {
                const hal_ll_tim_hw_specifics_map_t *other = &hal_ll_tim_hw_specifics_map[ j ];

                if ( hal_ll_tim_share_routing( map, other ) &&
                     !hal_ll_tim_is_routed( other->module_index, other->config.pin, hal_ll_tim_pin_map[ i ].af ) ) {
                    suitable = false;
                }
            }

            if ( suitable ) {
                *af = hal_ll_tim_pin_map[ i ].af;

                return true;
            }
        }
    }

    return false;
}

static void hal_ll_tim_map_pin( hal_ll_tim_hw_specifics_map_t *map, hal_ll_pin_name_t pin, uint8_t af ) {
    // Map new pin.
    map->config.pin = pin;
    map->config.af = af;

    for ( uint8_t i = 0; i < ( uint8_t )TIM_MODULE_COUNT; i++ ) {
        if ( hal_ll_tim_share_routing( map, &hal_ll_tim_hw_specifics_map[ i ] ) ) {
            hal_ll_tim_hw_specifics_map[ i ].config.af = af;
        }
    }
}

static void hal_ll_tim_alternate_functions_set_state( hal_ll_tim_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( map->config.pin != HAL_LL_PIN_NC ) {
        if ( hal_ll_state ) {
            hal_ll_pior_route( map->pior_reg, map->pior_mask, map->config.af );
        }

        module.pins[0] = map->config.pin;
        module.pins[1] = GPIO_MODULE_STRUCT_END;

        // Digital output configuration clears the port latch, TO0p needs it low.
        module.configs[0] = GPIO_CFG_DIGITAL_OUTPUT;
        module.configs[1] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static uint32_t hal_ll_tim_init( hal_ll_tim_hw_specifics_map_t *map ) {

    hal_ll_tim_module_enable( map, true );
    hal_ll_tim_alternate_functions_set_state( map, true );

    if ( hal_ll_tim_is_tkb( map ) ) {
        return hal_ll_tkb_hw_init( map );
    }

    return hal_ll_tau_hw_init( map );
}

// ------------------------------------------------------------------------- END
