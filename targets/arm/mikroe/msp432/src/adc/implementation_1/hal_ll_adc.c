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
 * @brief ADC HAL LOW LEVEL layer implementation for ADC14 of the MSP432P4 family.
 */

#include "hal_ll_adc.h"
#include "hal_ll_gpio.h"
#include "hal_ll_adc_pin_map.h"

// ------------------------------------------------------------- PRIVATE MACROS
static volatile hal_ll_adc_handle_register_t hal_ll_module_state[ ADC_MODULE_COUNT ];

#define hal_ll_adc_get_module_state_address ( ( hal_ll_adc_handle_register_t * )*handle )
#define hal_ll_adc_get_handle ( hal_ll_adc_handle_register_t * )hal_ll_adc_get_module_state_address->hal_ll_adc_handle
#define hal_ll_adc_get_base_from_hal_handle ( ( hal_ll_adc_hw_specifics_map_t * )( ( hal_ll_adc_handle_register_t * )\
    ( ( ( hal_ll_adc_handle_register_t * )( handle ) )->hal_ll_adc_handle ) )->hal_ll_adc_handle )->base

#define HAL_LL_ADC_CTL0_SC               (0x00000001UL)
#define HAL_LL_ADC_CTL0_ENC              (0x00000002UL)
#define HAL_LL_ADC_CTL0_ON               (0x00000010UL)
// 96 clocks for sampling, enough for high impedance sources.
#define HAL_LL_ADC_CTL0_SHT0_96          (0x00000500UL)
#define HAL_LL_ADC_CTL0_SHP              (0x04000000UL)
// MODOSC (25 MHz) / 4, so conversion time does not depend on the system clock.
#define HAL_LL_ADC_CTL0_PDIV_4           (0x40000000UL)
#define HAL_LL_ADC_CTL0_CONFIG           ( HAL_LL_ADC_CTL0_PDIV_4 | HAL_LL_ADC_CTL0_SHP | \
                                           HAL_LL_ADC_CTL0_SHT0_96 | HAL_LL_ADC_CTL0_ON )

#define HAL_LL_ADC_CTL1_RES_OFFSET       (4)
#define HAL_LL_ADC_CTL1_RES_8BIT         (0UL)
#define HAL_LL_ADC_CTL1_RES_10BIT        (1UL)
#define HAL_LL_ADC_CTL1_RES_12BIT        (2UL)
#define HAL_LL_ADC_CTL1_RES_14BIT        (3UL)

// AVCC is used for both reference selections. The external one is the default of the upper
// layers, but VeREF+ and VeREF- are shared with GPIO pins P5.6 and P5.7, which boards use
// for other signals, so the converter would work with a floating reference.
#define HAL_LL_ADC_MCTL_VRSEL_AVCC       (0x00000000UL)

#define HAL_LL_ADC_IFG0                  (0x00000001UL)
#define HAL_LL_ADC_NO_CHANNEL            (0xFF)

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief ADC14 register structure. */
typedef struct {
    volatile uint32_t ctl0;
    volatile uint32_t ctl1;
    volatile uint32_t lo0;
    volatile uint32_t hi0;
    volatile uint32_t lo1;
    volatile uint32_t hi1;
    volatile uint32_t mctl[ 32 ];
    volatile uint32_t mem[ 32 ];
    uint32_t __unused0[ 9 ];
    volatile uint32_t ier0;
    volatile uint32_t ier1;
    volatile uint32_t ifgr0;
    volatile uint32_t ifgr1;
    volatile uint32_t clrifgr0;
    volatile uint32_t clrifgr1;
    volatile uint32_t vector;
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
    { ADC14_BASE_ADDRESS, hal_ll_adc_module_num( ADC_MODULE_0 ), HAL_LL_PIN_NC, HAL_LL_ADC_VREF_DEFAULT, 0, HAL_LL_ADC_CTL1_RES_12BIT, HAL_LL_ADC_NO_CHANNEL },
    { HAL_LL_MODULE_ERROR, 0xFF, HAL_LL_PIN_NC, HAL_LL_ADC_VREF_DEFAULT, 0, HAL_LL_ADC_CTL1_RES_12BIT, HAL_LL_ADC_NO_CHANNEL }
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

    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_MODULE_ERROR;
    }
    hal_ll_hw_reg = ( hal_ll_adc_base_handle_t * )hal_ll_adc_hw_specifics_map_local->base;

    hal_ll_hw_reg->clrifgr0 = HAL_LL_ADC_IFG0;
    hal_ll_hw_reg->ctl0 |= HAL_LL_ADC_CTL0_ENC | HAL_LL_ADC_CTL0_SC;
    while ( !( hal_ll_hw_reg->ifgr0 & HAL_LL_ADC_IFG0 ) ) {
        // Conversion is clocked internally, so it always ends.
    }
    *readDatabuf = ( uint16_t )hal_ll_hw_reg->mem[ 0 ];
    hal_ll_hw_reg->ctl0 &= ~HAL_LL_ADC_CTL0_ENC;

    return HAL_LL_ADC_SUCCESS;
}

void hal_ll_adc_close( handle_t *handle ) {
    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( ( NULL != low_level_handle->hal_ll_adc_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_adc_hw_specifics_map_local->base ) ) {
        ( ( hal_ll_adc_base_handle_t * )hal_ll_adc_hw_specifics_map_local->base )->ctl0 = 0;
        hal_ll_adc_set_pin_state( hal_ll_adc_hw_specifics_map_local->pin, false );

        hal_ll_adc_hw_specifics_map_local->pin = HAL_LL_PIN_NC;
        hal_ll_adc_hw_specifics_map_local->channel = HAL_LL_ADC_NO_CHANNEL;
        hal_ll_adc_hw_specifics_map_local->vref_input = HAL_LL_ADC_VREF_DEFAULT;
        hal_ll_adc_hw_specifics_map_local->vref_value = 0;
        hal_ll_adc_hw_specifics_map_local->resolution = HAL_LL_ADC_CTL1_RES_12BIT;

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
    switch ( resolution ) {
        case HAL_LL_ADC_RESOLUTION_8_BIT:
            *value = HAL_LL_ADC_CTL1_RES_8BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_10_BIT:
            *value = HAL_LL_ADC_CTL1_RES_10BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_12_BIT:
            *value = HAL_LL_ADC_CTL1_RES_12BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_14_BIT:
            *value = HAL_LL_ADC_CTL1_RES_14BIT;
            break;
        default:
            return HAL_LL_ADC_UNSUPPORTED_RESOLUTION;
    }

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

    // Configuration is locked while conversion is enabled.
    hal_ll_hw_reg->ctl0 &= ~HAL_LL_ADC_CTL0_ENC;
    hal_ll_hw_reg->ctl0 = HAL_LL_ADC_CTL0_CONFIG;
    hal_ll_hw_reg->ctl1 = map->resolution << HAL_LL_ADC_CTL1_RES_OFFSET;
    hal_ll_hw_reg->mctl[ 0 ] = map->channel | HAL_LL_ADC_MCTL_VRSEL_AVCC;
}
// ------------------------------------------------------------------------- END
