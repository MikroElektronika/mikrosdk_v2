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
 *
 * @note Full scale of the converter is its 1.5V reference and analog input pins have
 *       no attenuator, so voltages above the reference are read as the maximum value.
 */

#include "hal_ll_adc.h"
#include "hal_ll_gpio.h"
#include "hal_ll_adc_pin_map.h"

/*!< @brief Local handle list */
static volatile hal_ll_adc_handle_register_t hal_ll_module_state[ ADC_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_adc_get_module_state_address ((hal_ll_adc_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific register base address, first register address */
#define hal_ll_adc_get_handle (hal_ll_adc_handle_register_t *)(void *)hal_ll_adc_get_module_state_address->hal_ll_adc_handle
/*!< @brief Helper macro for accessing a register of the module */
#define hal_ll_adc_get_reg(_base,_offset) ((volatile uint32_t *)((_base) + (_offset)))
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_adc_get_base_from_hal_handle ((hal_ll_adc_hw_specifics_map_t *)(void *)((hal_ll_adc_handle_register_t *)(void *)\
                                            (((hal_ll_adc_handle_register_t *)(handle))->hal_ll_adc_handle))->hal_ll_adc_handle)->base

/*!< @brief ADC_CTRL_REG bits and fields */
#define HAL_LL_ADC_CTRL_EN                  (0U)
#define HAL_LL_ADC_CTRL_START               (1U)
#define HAL_LL_ADC_CTRL_SE                  (5U)
#define HAL_LL_ADC_CTRL_LDO_OK              (6U)
#define HAL_LL_ADC_CTRL_RESULT_MODE         (7U)
#define HAL_LL_ADC_CTRL_STARTUP_DELAY       (9U)
#define HAL_LL_ADC_CTRL_CONV_NRS            (18U)
#define HAL_LL_ADC_CTRL_SAMPLE_TIME         (21U)
/*!< @brief ADC_CTRL2_REG fields */
#define HAL_LL_ADC_CTRL2_REF_EXT            (10U)
/*!< @brief ADC_CTRL3_REG bits and fields */
#define HAL_LL_ADC_CTRL3_MUTE               (0U)
#define HAL_LL_ADC_CTRL3_SIGN               (1U)
#define HAL_LL_ADC_CTRL3_CHOP               (2U)
#define HAL_LL_ADC_CTRL3_DEM                (9U)
/*!< @brief ADC_TRIM_REG fields */
#define HAL_LL_ADC_TRIM_OFFN                (12U)
#define HAL_LL_ADC_TRIM_LDO_LEVEL           (24U)
#define HAL_LL_ADC_TRIM_OFFSET_MASK         (0x00FFFFFFU)
#define HAL_LL_ADC_TRIM_LDO_LEVEL_MASK      (0x0F000000U)

/*!< @brief Normal result mode, start-up delay, single ended input */
#define HAL_LL_ADC_CTRL_COMMON              ((1UL << HAL_LL_ADC_CTRL_SE) | (2UL << HAL_LL_ADC_CTRL_RESULT_MODE) | (0xFFUL << HAL_LL_ADC_CTRL_STARTUP_DELAY))
/*!< @brief Sample time is 8 * N converter clocks */
#define HAL_LL_ADC_SAMPLE_TIME              (15UL)
#define HAL_LL_ADC_CALIBRATION_SAMPLE_TIME  (2UL)
#define HAL_LL_ADC_CALIBRATION_CONV_NRS     (3UL)
#define HAL_LL_ADC_CALIBRATION_LDO_LEVEL    (6UL)
#define HAL_LL_ADC_CALIBRATION_DEVIATION    (0x60)
/*!< @brief Muted input gives the middle of the scale, 0x800 is an offset of zero */
#define HAL_LL_ADC_MID_SCALE                (0x8000)
#define HAL_LL_ADC_OFFSET_ZERO              (0x800)
#define HAL_LL_ADC_OFFSET_MASK              (0xFFFU)
/*!< @brief Result is aligned to 16 bits */
#define HAL_LL_ADC_RESULT_SHIFT_10BIT       (6U)
#define HAL_LL_ADC_RESULT_SHIFT_12BIT       (4U)
#define HAL_LL_ADC_RESULT_SHIFT_14BIT       (2U)
/*!< @brief Number of samples of one conversion is 2^N, converter itself has 11 bits */
#define HAL_LL_ADC_CONV_NRS_10BIT           (0U)
#define HAL_LL_ADC_CONV_NRS_12BIT           (3U)
#define HAL_LL_ADC_CONV_NRS_14BIT           (5U)
#define HAL_LL_ADC_CONV_NRS_16BIT           (7U)

#define HAL_LL_ADC_TIMEOUT                  (1000000U)

/*!< @brief Register offsets. */
#define HAL_LL_ADC_REG_CTRL     (0x00U) // Control.
#define HAL_LL_ADC_REG_CTRL2    (0x04U) // Input and reference.
#define HAL_LL_ADC_REG_CTRL3    (0x08U) // Offset cancellation.
#define HAL_LL_ADC_REG_INTERVAL (0x0CU) // Sample interval.
#define HAL_LL_ADC_REG_TRIM     (0x10U) // Offset trim.
#define HAL_LL_ADC_REG_RESULT   (0x18U) // Conversion result.

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief ADC hw specific error values */
typedef enum {
    HAL_LL_ADC_SUCCESS = 0,
    HAL_LL_ADC_WRONG_PIN,
    HAL_LL_ADC_UNSUPPORTED_RESOLUTION = 1100,
    HAL_LL_ADC_UNSUPPORTED_VREF,
    HAL_LL_ADC_WRONG_CHANNEL,
    HAL_LL_ADC_TIMEOUT_ERROR,

    HAL_LL_ADC_ERROR = (-1)
} hal_ll_adc_err_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief ADC hardware specific info */
static hal_ll_adc_hw_specifics_map_t hal_ll_adc_hw_specifics_map[ ADC_MODULE_COUNT + 1 ] = {
    {HAL_LL_ADC0_BASE_ADDR, hal_ll_adc_module_num( ADC_MODULE_0 ), HAL_LL_PIN_NC,
     HAL_LL_ADC_VREF_DEFAULT, 0, HAL_LL_ADC_RESOLUTION_DEFAULT, 0xFF},
    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, HAL_LL_PIN_NC, HAL_LL_ADC_VREF_DEFAULT, 0, HAL_LL_ADC_RESOLUTION_NOT_SET, 0xFF}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_adc_handle_register_t *low_level_handle;
static hal_ll_adc_hw_specifics_map_t *hal_ll_adc_hw_specifics_map_local;

/*!< @brief Offset calibration is done once, trim register keeps its value */
static bool is_calibrated = false;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Check if pin is adequate.
  *
  * @param[in]  pin - Pre-defined pin name.
  * @return uint16_t Pin map index, HAL_LL_PIN_NC if it isn't an analog pin.
  */
static uint16_t hal_ll_adc_check_pin( hal_ll_pin_name_t pin );

/**
  * @brief  Check if resolution is supported.
  *
  * @param[in]  resolution - Resolution.
  * @return bool True for 10, 12, 14 and 16 bits.
  */
static bool hal_ll_adc_is_resolution_supported( hal_ll_adc_resolution_t resolution );

/**
  * @brief  Check if reference voltage is supported.
  *
  * @param[in]  pin        - Analog input pin.
  * @param[in]  vref_input - Reference voltage source.
  * @return bool True if it can be used with the pin.
  */
static bool hal_ll_adc_is_vref_supported( hal_ll_pin_name_t pin, hal_ll_adc_voltage_reference_t vref_input );

/**
  * @brief  Get local hardware specific map.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_adc_hw_specifics_map_t Map address.
  */
static hal_ll_adc_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Wait until a control register bit has the given value.
  *
  * @param[in]  hal_ll_hw_reg - ADC registers.
  * @param[in]  bit_position - Bit position.
  * @param[in]  state - Expected bit state.
  * @return bool False if the timeout has expired.
  */
static bool hal_ll_adc_wait_for_bit( hal_ll_base_addr_t hal_ll_hw_reg, uint8_t bit_position, bool state );

/**
  * @brief  Do one conversion.
  *
  * @param[in]  hal_ll_hw_reg - ADC registers.
  * @param[out] *result - 16-bit result.
  * @return bool False if the conversion hasn't finished in time.
  */
static bool hal_ll_adc_convert( hal_ll_base_addr_t hal_ll_hw_reg, uint16_t *result );

/**
  * @brief  Measure and compensate the offset of the converter.
  *
  * @param[in]  hal_ll_hw_reg - ADC registers.
  * @return None
  */
static void hal_ll_adc_calibrate( hal_ll_base_addr_t hal_ll_hw_reg );

/**
  * @brief  Full ADC module initialization procedure.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_adc_init( const hal_ll_adc_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_adc_register_handle( hal_ll_pin_name_t pin, hal_ll_adc_voltage_reference_t vref_input,
                                         hal_ll_adc_resolution_t resolution, hal_ll_adc_handle_register_t *handle_map,
                                         uint8_t *hal_module_id ) {
    uint16_t map_index = hal_ll_adc_check_pin( pin );
    hal_ll_adc_hw_specifics_map_t *map;
    uint8_t module_index;

    if ( HAL_LL_PIN_NC == map_index ) {
        return HAL_LL_ADC_WRONG_PIN;
    }

    if ( !hal_ll_adc_is_resolution_supported( resolution ) ) {
        return HAL_LL_ADC_UNSUPPORTED_RESOLUTION;
    }

    if ( !hal_ll_adc_is_vref_supported( pin, vref_input ) ) {
        return HAL_LL_ADC_UNSUPPORTED_VREF;
    }

    module_index = hal_ll_analog_in_register_list[ map_index ].module_index;
    map = &hal_ll_adc_hw_specifics_map[ module_index ];

    if ( ( map->pin != pin ) || ( map->vref_input != vref_input ) || ( map->resolution != ( uint32_t )resolution ) ) {
        map->pin = pin;
        map->channel = hal_ll_analog_in_register_list[ map_index ].channel;
        map->vref_input = vref_input;
        map->resolution = ( uint32_t )resolution;

        handle_map[ module_index ].init_ll_state = false;
    }

    *hal_module_id = module_index;

    hal_ll_module_state[ module_index ].hal_ll_adc_handle = ( handle_t * )( void * )&map->base;

    handle_map[ module_index ].hal_ll_adc_handle =
            ( handle_t * )( void * )&hal_ll_module_state[ module_index ].hal_ll_adc_handle;

    return HAL_LL_ADC_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_adc( handle_t *handle ) {
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );
    hal_ll_adc_handle_register_t *hal_handle = ( hal_ll_adc_handle_register_t * )*handle;
    uint8_t pin_check_result = hal_ll_adc_hw_specifics_map_local->module_index;

    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_ERROR;
    }

    hal_ll_adc_init( hal_ll_adc_hw_specifics_map_local );

    hal_ll_module_state[ pin_check_result ].hal_ll_adc_handle =
            ( handle_t * )( void * )&hal_ll_adc_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_ADC_SUCCESS;
}

hal_ll_err_t hal_ll_adc_set_resolution( handle_t *handle, hal_ll_adc_resolution_t resolution ) {
    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_ERROR;
    }

    if ( !hal_ll_adc_is_resolution_supported( resolution ) ) {
        return HAL_LL_ADC_UNSUPPORTED_RESOLUTION;
    }

    low_level_handle->init_ll_state = false;

    hal_ll_adc_hw_specifics_map_local->resolution = ( uint32_t )resolution;

    hal_ll_adc_init( hal_ll_adc_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return HAL_LL_ADC_SUCCESS;
}

hal_ll_err_t hal_ll_adc_set_vref_input( handle_t *handle, hal_ll_adc_voltage_reference_t vref_input ) {
    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_ERROR;
    }

    if ( !hal_ll_adc_is_vref_supported( hal_ll_adc_hw_specifics_map_local->pin, vref_input ) ) {
        return HAL_LL_ADC_UNSUPPORTED_VREF;
    }

    low_level_handle->init_ll_state = false;

    hal_ll_adc_hw_specifics_map_local->vref_input = vref_input;

    hal_ll_adc_init( hal_ll_adc_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return HAL_LL_ADC_SUCCESS;
}

void hal_ll_adc_set_vref_value( const handle_t *handle, float vref_value ) {
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_adc_hw_specifics_map_local->base ) {
        hal_ll_adc_hw_specifics_map_local->vref_value = vref_value;
    }
}

hal_ll_err_t hal_ll_adc_read( const handle_t *handle, uint16_t *readDatabuf ) {
    uint16_t result = 0;

    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_adc_hw_specifics_map_local->base ) {
        return HAL_LL_ADC_ERROR;
    }

    if ( !hal_ll_adc_convert( hal_ll_adc_hw_specifics_map_local->base, &result ) ) {
        return HAL_LL_ADC_TIMEOUT_ERROR;
    }

    switch ( hal_ll_adc_hw_specifics_map_local->resolution ) {
        case HAL_LL_ADC_RESOLUTION_10_BIT:
            *readDatabuf = result >> HAL_LL_ADC_RESULT_SHIFT_10BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_12_BIT:
            *readDatabuf = result >> HAL_LL_ADC_RESULT_SHIFT_12BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_14_BIT:
            *readDatabuf = result >> HAL_LL_ADC_RESULT_SHIFT_14BIT;
            break;
        default:
            *readDatabuf = result;
            break;
    }

    return HAL_LL_ADC_SUCCESS;
}

void hal_ll_adc_close( handle_t *handle ) {
    low_level_handle = hal_ll_adc_get_handle;
    hal_ll_adc_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_adc_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_adc_hw_specifics_map_local->base ) {
        hal_ll_adc_hw_specifics_map_t *map = hal_ll_adc_hw_specifics_map_local;

        low_level_handle->hal_ll_adc_handle = NULL;
        low_level_handle->hal_drv_adc_handle = NULL;
        low_level_handle->init_ll_state = false;

        clear_reg_bit( hal_ll_adc_get_reg( map->base, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_EN );

        map->pin = HAL_LL_PIN_NC;
        map->channel = 0xFF;
        map->vref_input = HAL_LL_ADC_VREF_DEFAULT;
        map->vref_value = 0;
        map->resolution = HAL_LL_ADC_RESOLUTION_DEFAULT;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint16_t hal_ll_adc_check_pin( hal_ll_pin_name_t pin ) {
    const uint16_t map_size = ( sizeof( hal_ll_analog_in_register_list ) / sizeof( hal_ll_pin_channel_list_t ) );

    if ( HAL_LL_PIN_NC != pin ) {
        for ( uint16_t i = 0; i < map_size; i++ ) {
            if ( hal_ll_analog_in_register_list[ i ].pin == pin ) {
                return i;
            }
        }
    }

    return HAL_LL_PIN_NC;
}

static bool hal_ll_adc_is_resolution_supported( hal_ll_adc_resolution_t resolution ) {
    return ( ( HAL_LL_ADC_RESOLUTION_10_BIT == resolution ) || ( HAL_LL_ADC_RESOLUTION_12_BIT == resolution ) ||
             ( HAL_LL_ADC_RESOLUTION_14_BIT == resolution ) || ( HAL_LL_ADC_RESOLUTION_16_BIT == resolution ) );
}

static bool hal_ll_adc_is_vref_supported( hal_ll_pin_name_t pin, hal_ll_adc_voltage_reference_t vref_input ) {
    // External reference is connected to its own pin.
    return ( ( HAL_LL_ADC_VREF_INTERNAL == vref_input ) ||
             ( ( HAL_LL_ADC_VREF_EXTERNAL == vref_input ) && ( HAL_LL_ADC_VREF_PIN != pin ) ) );
}

static hal_ll_adc_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = ADC_MODULE_COUNT;
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_adc_get_base_from_hal_handle;

    while ( 0U != hal_ll_module_count ) {
        hal_ll_module_count--;
        if ( base == hal_ll_adc_hw_specifics_map[ hal_ll_module_count ].base ) {
            return &hal_ll_adc_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_adc_hw_specifics_map[ ADC_MODULE_COUNT ];
}

static bool hal_ll_adc_wait_for_bit( hal_ll_base_addr_t hal_ll_hw_reg, uint8_t bit_position, bool state ) {
    uint32_t time_counter = HAL_LL_ADC_TIMEOUT;

    while ( 0U != time_counter ) {
        bool bit_state = ( 0U != check_reg_bit( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), bit_position ) );

        if ( state == bit_state ) {
            return true;
        }
        time_counter--;
    }

    return false;
}

static bool hal_ll_adc_convert( hal_ll_base_addr_t hal_ll_hw_reg, uint16_t *result ) {
    set_reg_bit( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_START );

    if ( !hal_ll_adc_wait_for_bit( hal_ll_hw_reg, HAL_LL_ADC_CTRL_START, false ) ) {
        return false;
    }

    *result = ( uint16_t )read_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_RESULT ) );

    return true;
}

static void hal_ll_adc_calibrate( hal_ll_base_addr_t hal_ll_hw_reg ) {
    uint32_t trim_default = read_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_TRIM ) );
    uint32_t ctrl3 = 3UL << HAL_LL_ADC_CTRL3_DEM;
    int32_t offset_p;
    int32_t offset_n;
    int32_t deviation;
    uint16_t result = 0;
    bool is_converted;

    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_COMMON |
                                     ( HAL_LL_ADC_CALIBRATION_CONV_NRS << HAL_LL_ADC_CTRL_CONV_NRS ) |
                                     ( HAL_LL_ADC_CALIBRATION_SAMPLE_TIME << HAL_LL_ADC_CTRL_SAMPLE_TIME ) );
    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_TRIM ), ( HAL_LL_ADC_CALIBRATION_LDO_LEVEL << HAL_LL_ADC_TRIM_LDO_LEVEL ) |
                                     ( ( uint32_t )HAL_LL_ADC_OFFSET_ZERO << HAL_LL_ADC_TRIM_OFFN ) |
                                     ( uint32_t )HAL_LL_ADC_OFFSET_ZERO );

    // A step of OFFP lowers the result by a half of the 12-bit LSB and a step of OFFN raises it by the same value.
    // With the opposite polarity it is the other way around, so each offset corrects a half of the deviation.
    // Input is muted, both polarities of the converter are measured.
    ctrl3 |= 1UL << HAL_LL_ADC_CTRL3_MUTE;
    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL3 ), ctrl3 );
    set_reg_bit( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_EN );
    is_converted = hal_ll_adc_wait_for_bit( hal_ll_hw_reg, HAL_LL_ADC_CTRL_LDO_OK, true );
    is_converted = is_converted && hal_ll_adc_convert( hal_ll_hw_reg, &result );
    offset_p = HAL_LL_ADC_OFFSET_ZERO + ( ( ( int32_t )result - HAL_LL_ADC_MID_SCALE ) / 16 );

    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL3 ), ctrl3 | ( 1UL << HAL_LL_ADC_CTRL3_SIGN ) );
    is_converted = is_converted && hal_ll_adc_convert( hal_ll_hw_reg, &result );
    offset_n = HAL_LL_ADC_OFFSET_ZERO + ( ( ( int32_t )result - HAL_LL_ADC_MID_SCALE ) / 16 );

    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_TRIM ), ( HAL_LL_ADC_CALIBRATION_LDO_LEVEL << HAL_LL_ADC_TRIM_LDO_LEVEL ) |
               ( ( ( uint32_t )offset_n & HAL_LL_ADC_OFFSET_MASK ) << HAL_LL_ADC_TRIM_OFFN ) |
               ( ( uint32_t )offset_p & HAL_LL_ADC_OFFSET_MASK ) );

    // Check the result with the new offset.
    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL3 ), ctrl3 );
    is_converted = is_converted && hal_ll_adc_convert( hal_ll_hw_reg, &result );
    deviation = ( int32_t )result - HAL_LL_ADC_MID_SCALE;
    is_calibrated = is_converted && ( deviation <= HAL_LL_ADC_CALIBRATION_DEVIATION ) &&
                    ( deviation >= -HAL_LL_ADC_CALIBRATION_DEVIATION );

    clear_reg_bit( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_EN );

    if ( is_calibrated ) {
        write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_TRIM ), ( trim_default & HAL_LL_ADC_TRIM_LDO_LEVEL_MASK ) |
                                         ( read_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_TRIM ) ) & HAL_LL_ADC_TRIM_OFFSET_MASK ) );
    } else {
        write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_TRIM ), trim_default );
    }
}

static void hal_ll_adc_init( const hal_ll_adc_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    uint32_t base = hal_ll_gpio_port_base( hal_ll_gpio_port_index( map->pin ) );
    uint32_t conversions;

    switch ( map->resolution ) {
        case HAL_LL_ADC_RESOLUTION_10_BIT:
            conversions = HAL_LL_ADC_CONV_NRS_10BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_12_BIT:
            conversions = HAL_LL_ADC_CONV_NRS_12BIT;
            break;
        case HAL_LL_ADC_RESOLUTION_14_BIT:
            conversions = HAL_LL_ADC_CONV_NRS_14BIT;
            break;
        default:
            conversions = HAL_LL_ADC_CONV_NRS_16BIT;
            break;
    }

    hal_ll_gpio_analog_input( &base, hal_ll_gpio_pin_mask( map->pin ) );

    clear_reg_bit( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_EN );
    ( void )hal_ll_adc_wait_for_bit( hal_ll_hw_reg, HAL_LL_ADC_CTRL_EN, false );
    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_INTERVAL ), 0 );

    if ( !is_calibrated ) {
        write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL2 ), 0 );
        hal_ll_adc_calibrate( hal_ll_hw_reg );
    }

    if ( HAL_LL_ADC_VREF_EXTERNAL == map->vref_input ) {
        base = hal_ll_gpio_port_base( hal_ll_gpio_port_index( HAL_LL_ADC_VREF_PIN ) );
        hal_ll_gpio_analog_input( &base, hal_ll_gpio_pin_mask( HAL_LL_ADC_VREF_PIN ) );
        write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL2 ), ( 1UL << HAL_LL_ADC_CTRL2_REF_EXT ) | map->channel );
    } else {
        write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL2 ), map->channel );
    }

    // Chopping removes the remaining offset, it needs an even number of samples.
    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL3 ), ( 3UL << HAL_LL_ADC_CTRL3_DEM ) |
                                      ( ( 0U != conversions ) ? ( 1UL << HAL_LL_ADC_CTRL3_CHOP ) : 0UL ) );
    write_reg( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_COMMON | ( conversions << HAL_LL_ADC_CTRL_CONV_NRS ) |
                                     ( HAL_LL_ADC_SAMPLE_TIME << HAL_LL_ADC_CTRL_SAMPLE_TIME ) );
    set_reg_bit( hal_ll_adc_get_reg( hal_ll_hw_reg, HAL_LL_ADC_REG_CTRL ), HAL_LL_ADC_CTRL_EN );
    ( void )hal_ll_adc_wait_for_bit( hal_ll_hw_reg, HAL_LL_ADC_CTRL_LDO_OK, true );
}

// ------------------------------------------------------------------------- END
