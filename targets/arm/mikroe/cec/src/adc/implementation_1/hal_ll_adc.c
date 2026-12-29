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
 * @file  hal_ll_adc.c
 * @brief ADC HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_adc.h"
#include "hal_ll_gpio.h"
#include "hal_ll_rcc.h"
#include "hal_ll_adc_pin_map.h"

// ------------------------------------------------------------- PRIVATE MACROS
static volatile hal_ll_adc_handle_register_t hal_ll_module_state[ ADC_MODULE_COUNT ];

#define hal_ll_adc_get_module_state_address ( ( hal_ll_adc_handle_register_t * )*handle )
#define hal_ll_adc_get_handle ( hal_ll_adc_handle_register_t * )hal_ll_adc_get_module_state_address->hal_ll_adc_handle
#define hal_ll_adc_get_base_from_hal_handle ( ( hal_ll_adc_hw_specifics_map_t * )( ( hal_ll_adc_handle_register_t * )\
    ( ( ( hal_ll_adc_handle_register_t * )( handle ) )->hal_ll_adc_handle ) )->hal_ll_adc_handle )->base

#define HAL_LL_ADC_CONTROL_ACTIVATE      (0x00000001UL)
#define HAL_LL_ADC_CONTROL_START_SINGLE  (0x00000002UL)
#define HAL_LL_ADC_CONTROL_SINGLE_DONE   (0x00000080UL)

// The converter has only one resolution.
#define HAL_LL_ADC_RESOLUTION_BITS       (10UL)
#define HAL_LL_ADC_READING_MASK          (0x03FFU)

// The reference is always the internal one ( 3.0 V ). It is turned off with bit 0.
#define HAL_LL_ADC_VREF_POWER_DOWN       ( *( volatile uint32_t * )( EC_REG_BANK_BASE_ADDRESS + 0x38UL ) )

#define HAL_LL_ADC_NO_CHANNEL            (0xFF)

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief ADC register structure. */
typedef struct {
    volatile uint32_t control;
    volatile uint32_t delay;
    volatile uint32_t status;
    volatile uint32_t single;
    volatile uint32_t repeat;
    volatile uint32_t reading[ 5 ];
} hal_ll_adc_base_handle_t;

/*!< @brief ADC specific error values. */
typedef enum {
    HAL_LL_ADC_SUCCESS = 0,
    HAL_LL_ADC_WRONG_PIN,
    HAL_LL_ADC_MODULE_ERROR,

    HAL_LL_ADC_UNSUPPORTED_RESOLUTION = 1100,
    HAL_LL_ADC_UNSUPPORTED_VREF,

    HAL_LL_ADC_ERROR = (-1)
} hal_ll_adc_err_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief ADC hardware specific info. */
static hal_ll_adc_hw_specifics_map_t hal_ll_adc_hw_specifics_map[ ADC_MODULE_COUNT + 1 ] = {
    { ADC0_BASE_ADDRESS, hal_ll_adc_module_num( ADC_MODULE_0 ), HAL_LL_PIN_NC, HAL_LL_ADC_VREF_DEFAULT, 0, HAL_LL_ADC_RESOLUTION_BITS, HAL_LL_ADC_NO_CHANNEL },
    { HAL_LL_MODULE_ERROR, 0xFF, HAL_LL_PIN_NC, HAL_LL_ADC_VREF_DEFAULT, 0, HAL_LL_ADC_RESOLUTION_BITS, HAL_LL_ADC_NO_CHANNEL }
};

static volatile hal_ll_adc_handle_register_t *low_level_handle;
static hal_ll_adc_hw_specifics_map_t *hal_ll_adc_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static hal_ll_adc_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );
static hal_ll_err_t hal_ll_adc_get_resolution( hal_ll_adc_resolution_t resolution, uint32_t *value );
static void hal_ll_adc_set_pin_state( hal_ll_pin_name_t pin, bool analog );
static void hal_ll_adc_init( hal_ll_adc_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_adc_register_handle( hal_ll_pin_name_t pin, hal_ll_adc_voltage_reference_t vref_input, hal_ll_adc_resolution_t resolution, hal_ll_adc_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    static const uint8_t map_size = ( sizeof( hal_ll_adc_pin_map ) / sizeof( hal_ll_adc_pin_map_t ) );
    hal_ll_adc_hw_specifics_map_t *map;
    uint32_t resolution_value;
    uint8_t module_index;
    uint8_t index;

    for ( index = 0; index < map_size; index++ ) {
        if ( hal_ll_adc_pin_map[ index ].pin == pin ) {
            break;
        }
    }
    if ( ( HAL_LL_PIN_NC == pin ) || ( map_size == index ) ) {
        return HAL_LL_ADC_WRONG_PIN;
    }
    if ( HAL_LL_ADC_SUCCESS != hal_ll_adc_get_resolution( resolution, &resolution_value ) ) {
        return HAL_LL_ADC_UNSUPPORTED_RESOLUTION;
    }
    if ( ( HAL_LL_ADC_VREF_INTERNAL != vref_input ) && ( HAL_LL_ADC_VREF_EXTERNAL != vref_input ) ) {
        return HAL_LL_ADC_UNSUPPORTED_VREF;
    }

    module_index = hal_ll_adc_pin_map[ index ].module_index;
    map = &hal_ll_adc_hw_specifics_map[ module_index ];
    map->resolution = resolution_value;
    map->vref_input = vref_input;

    if ( map->pin != pin ) {
        map->pin = pin;
        map->channel = hal_ll_adc_pin_map[ index ].channel;
    }
    // One converter serves all pins, so it is configured again for every new owner.
    handle_map[ module_index ].init_ll_state = false;

    *hal_module_id = module_index;
    hal_ll_module_state[ module_index ].hal_ll_adc_handle = ( handle_t * )&map->base;
    handle_map[ module_index ].hal_ll_adc_handle = ( handle_t * )&hal_ll_module_state[ module_index ].hal_ll_adc_handle;

    return HAL_LL_ADC_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_adc( handle_t *handle ) {
    hal_ll_adc_handle_register_t *hal_handle = ( hal_ll_adc_handle_register_t * )*handle;
    uint8_t module_index;

    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_MODULE_ERROR;
    }
    module_index = hal_ll_adc_hw_specifics_map_local->module_index;

    hal_ll_adc_init( hal_ll_adc_hw_specifics_map_local );

    hal_ll_module_state[ module_index ].hal_ll_adc_handle = ( handle_t * )&hal_ll_adc_hw_specifics_map[ module_index ].base;
    hal_ll_module_state[ module_index ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_ADC_SUCCESS;
}

hal_ll_err_t hal_ll_adc_set_resolution( handle_t *handle, hal_ll_adc_resolution_t resolution ) {
    uint32_t resolution_value;

    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_MODULE_ERROR;
    }
    if ( HAL_LL_ADC_SUCCESS != hal_ll_adc_get_resolution( resolution, &resolution_value ) ) {
        return HAL_LL_ADC_UNSUPPORTED_RESOLUTION;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_adc_hw_specifics_map_local->resolution = resolution_value;
    hal_ll_adc_init( hal_ll_adc_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return HAL_LL_ADC_SUCCESS;
}

hal_ll_err_t hal_ll_adc_set_vref_input( handle_t *handle, hal_ll_adc_voltage_reference_t vref_input ) {
    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_MODULE_ERROR;
    }
    if ( ( HAL_LL_ADC_VREF_INTERNAL != vref_input ) && ( HAL_LL_ADC_VREF_EXTERNAL != vref_input ) ) {
        return HAL_LL_ADC_UNSUPPORTED_VREF;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_adc_hw_specifics_map_local->vref_input = vref_input;
    hal_ll_adc_init( hal_ll_adc_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return HAL_LL_ADC_SUCCESS;
}

void hal_ll_adc_set_vref_value( handle_t *handle, float vref_value ) {
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_adc_hw_specifics_map_local->base ) {
        hal_ll_adc_hw_specifics_map_local->vref_value = vref_value;
    }
}

hal_ll_err_t hal_ll_adc_read( handle_t *handle, uint16_t *readDatabuf ) {
    hal_ll_adc_base_handle_t *hal_ll_hw_reg;
    uint32_t channel_mask;

    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_MODULE_ERROR;
    }
    hal_ll_hw_reg = ( hal_ll_adc_base_handle_t * )hal_ll_adc_hw_specifics_map_local->base;

    channel_mask = 1UL << hal_ll_adc_hw_specifics_map_local->channel;

    // Status bits are cleared by writing ones.
    hal_ll_hw_reg->status = channel_mask;
    hal_ll_hw_reg->single = channel_mask;
    hal_ll_hw_reg->control = HAL_LL_ADC_CONTROL_ACTIVATE | HAL_LL_ADC_CONTROL_SINGLE_DONE;
    hal_ll_hw_reg->control = HAL_LL_ADC_CONTROL_ACTIVATE | HAL_LL_ADC_CONTROL_START_SINGLE;
    while ( !( hal_ll_hw_reg->status & channel_mask ) ) {
        // Conversion is clocked internally, so it always ends.
    }
    *readDatabuf = ( uint16_t )hal_ll_hw_reg->reading[ hal_ll_adc_hw_specifics_map_local->channel ] & HAL_LL_ADC_READING_MASK;

    return HAL_LL_ADC_SUCCESS;
}

void hal_ll_adc_close( handle_t *handle ) {
    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( ( NULL != low_level_handle->hal_ll_adc_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_adc_hw_specifics_map_local->base ) ) {
        ( ( hal_ll_adc_base_handle_t * )hal_ll_adc_hw_specifics_map_local->base )->control = 0;
        HAL_LL_ADC_VREF_POWER_DOWN = 1;
        hal_ll_rcc_disable_clock( HAL_LL_RCC_EC_SLP_EN2, HAL_LL_RCC_SLP2_ADC0 );
        hal_ll_adc_set_pin_state( hal_ll_adc_hw_specifics_map_local->pin, false );

        hal_ll_adc_hw_specifics_map_local->pin = HAL_LL_PIN_NC;
        hal_ll_adc_hw_specifics_map_local->channel = HAL_LL_ADC_NO_CHANNEL;
        hal_ll_adc_hw_specifics_map_local->vref_input = HAL_LL_ADC_VREF_DEFAULT;
        hal_ll_adc_hw_specifics_map_local->vref_value = 0;
        hal_ll_adc_hw_specifics_map_local->resolution = HAL_LL_ADC_RESOLUTION_BITS;

        low_level_handle->hal_ll_adc_handle = NULL;
        low_level_handle->hal_drv_adc_handle = NULL;
        low_level_handle->init_ll_state = false;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_adc_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t module_count = ADC_MODULE_COUNT;

    while ( module_count-- ) {
        if ( hal_ll_adc_get_base_from_hal_handle == hal_ll_adc_hw_specifics_map[ module_count ].base ) {
            return &hal_ll_adc_hw_specifics_map[ module_count ];
        }
    }

    return &hal_ll_adc_hw_specifics_map[ ADC_MODULE_COUNT ];
}

static hal_ll_err_t hal_ll_adc_get_resolution( hal_ll_adc_resolution_t resolution, uint32_t *value ) {
    if ( HAL_LL_ADC_RESOLUTION_10_BIT != resolution ) {
        return HAL_LL_ADC_UNSUPPORTED_RESOLUTION;
    }
    *value = HAL_LL_ADC_RESOLUTION_BITS;

    return HAL_LL_ADC_SUCCESS;
}

static void hal_ll_adc_set_pin_state( hal_ll_pin_name_t pin, bool analog ) {
    uint32_t port;

    if ( HAL_LL_PIN_NC != pin ) {
        port = hal_ll_gpio_port_base( hal_ll_gpio_port_index( pin ) );
        if ( analog ) {
            hal_ll_gpio_analog_input( &port, hal_ll_gpio_pin_mask( pin ) );
        } else {
            hal_ll_gpio_digital_input( &port, hal_ll_gpio_pin_mask( pin ) );
        }
    }
}

static void hal_ll_adc_init( hal_ll_adc_hw_specifics_map_t *map ) {
    hal_ll_adc_base_handle_t *hal_ll_hw_reg = ( hal_ll_adc_base_handle_t * )map->base;

    hal_ll_adc_set_pin_state( map->pin, true );

    hal_ll_rcc_enable_clock( HAL_LL_RCC_EC_SLP_EN2, HAL_LL_RCC_SLP2_ADC0 );
    HAL_LL_ADC_VREF_POWER_DOWN = 0;
    hal_ll_hw_reg->repeat = 0;
    hal_ll_hw_reg->control = HAL_LL_ADC_CONTROL_ACTIVATE;
}
// ------------------------------------------------------------------------- END
