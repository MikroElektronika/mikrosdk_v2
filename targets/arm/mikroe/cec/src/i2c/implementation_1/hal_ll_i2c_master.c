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
 * @file  hal_ll_i2c_master.c
 * @brief I2C master HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_gpio.h"
#include "hal_ll_i2c_master.h"
#include "hal_ll_i2c_pin_map.h"
#include "hal_ll_rcc.h"
#include "delays.h"

// ------------------------------------------------------------- PRIVATE MACROS
static volatile hal_ll_i2c_master_handle_register_t hal_ll_module_state[ I2C_MODULE_COUNT ];

#define hal_ll_i2c_get_module_state_address ( ( hal_ll_i2c_master_handle_register_t * )*handle )
#define hal_ll_i2c_get_handle ( hal_ll_i2c_master_handle_register_t * )hal_ll_i2c_get_module_state_address->hal_ll_i2c_master_handle
#define hal_ll_i2c_get_base_from_hal_handle ( ( hal_ll_i2c_hw_specifics_map_t * )( ( hal_ll_i2c_master_handle_register_t * )\
    ( ( ( hal_ll_i2c_master_handle_register_t * )( handle ) )->hal_ll_i2c_master_handle ) )->hal_ll_i2c_master_handle )->base

#define HAL_LL_I2C_MASTER_SPEED_100K      (100000UL)
#define HAL_LL_I2C_MASTER_SPEED_400K      (400000UL)
#define HAL_LL_I2C_MASTER_SPEED_1M        (1000000UL)
#define HAL_LL_I2C_DEFAULT_PASS_COUNT     (10000)

// Control register, write only.
#define HAL_LL_I2C_CONTROL_ACK            (0x01U)
#define HAL_LL_I2C_CONTROL_STOP           (0x02U)
#define HAL_LL_I2C_CONTROL_START          (0x04U)
#define HAL_LL_I2C_CONTROL_ENABLE         (0x40U)
#define HAL_LL_I2C_CONTROL_PIN            (0x80U)
#define HAL_LL_I2C_CONTROL_IDLE           ( HAL_LL_I2C_CONTROL_PIN | HAL_LL_I2C_CONTROL_ENABLE | HAL_LL_I2C_CONTROL_ACK )

// Status register, on the same address. PIN is cleared when a byte is finished.
#define HAL_LL_I2C_STATUS_BUS_FREE        (0x01U)
#define HAL_LL_I2C_STATUS_AL              (0x02U)
#define HAL_LL_I2C_STATUS_NACK            (0x08U)
#define HAL_LL_I2C_STATUS_BUS_ERROR       (0x10U)
#define HAL_LL_I2C_STATUS_PIN             (0x80U)

#define HAL_LL_I2C_CONFIG_FILTER          (0x00000100UL)
#define HAL_LL_I2C_CONFIG_RESET           (0x00000200UL)
#define HAL_LL_I2C_CONFIG_ENABLE          (0x00000400UL)

#define HAL_LL_I2C_RELEASE_CLOCKS         (9)
#define HAL_LL_I2C_STUCK_SAMPLES          (20)

#define HAL_LL_I2C_AF_CONFIG              ( GPIO_CFG_MODE_OUTPUT | GPIO_CFG_OPEN_DRAIN | GPIO_CFG_PULL_UP )
#define HAL_LL_I2C_LINE_CONFIG            ( HAL_LL_I2C_AF_CONFIG )

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief I2C / SMBus controller register structure. */
typedef struct {
    volatile uint8_t control; // Status register when it is read.
    uint8_t __unused0[ 3 ];
    volatile uint32_t own_address;
    volatile uint8_t data_reg;
    uint8_t __unused1[ 15 ];
    volatile uint32_t start_hold;
    uint32_t __unused2;
    volatile uint32_t completion;
    volatile uint32_t idle_scaling;
    volatile uint32_t config;
    volatile uint32_t bus_clock;
    uint32_t __unused3[ 4 ];
    volatile uint32_t data_timing;
    volatile uint32_t timeout_scaling;
} hal_ll_i2c_base_handle_t;

/*!< @brief Timing registers for one speed, for the 16 MHz clock of the controller. */
typedef struct {
    uint32_t speed;
    uint32_t bus_clock;
    uint32_t data_timing;
    uint32_t start_hold;
    uint32_t timeout_scaling;
} hal_ll_i2c_timing_t;

/*!< @brief I2C hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    uint8_t module_index;
    hal_ll_i2c_pins_t pins;
    uint8_t port;
    uint32_t speed;
    uint8_t address;
    uint16_t timeout;
} hal_ll_i2c_hw_specifics_map_t;

/*!< @brief I2C master specific error values. */
typedef enum {
    HAL_LL_I2C_MASTER_SUCCESS = 0,
    HAL_LL_I2C_MASTER_WRONG_PINS,
    HAL_LL_I2C_MASTER_MODULE_ERROR,

    HAL_LL_I2C_MASTER_ERROR = (-1)
} hal_ll_i2c_master_err_t;

/*!< @brief I2C timeout error values. */
typedef enum {
    HAL_LL_I2C_MASTER_TIMEOUT_START = 1300,
    HAL_LL_I2C_MASTER_TIMEOUT_STOP,
    HAL_LL_I2C_MASTER_TIMEOUT_WRITE,
    HAL_LL_I2C_MASTER_TIMEOUT_READ,
    HAL_LL_I2C_MASTER_ARBITRATION_LOST,
    HAL_LL_I2C_MASTER_TIMEOUT_INIT,
    HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE
} hal_ll_i2c_master_timeout_t;

// ------------------------------------------------------------------ VARIABLES
static const hal_ll_i2c_timing_t hal_ll_i2c_timing_map[] = {
    { HAL_LL_I2C_MASTER_SPEED_100K, 0x00004F4FUL, 0x0C4D5006UL, 0x0000004DUL, 0x4B9CC2C7UL },
    { HAL_LL_I2C_MASTER_SPEED_400K, 0x00000F17UL, 0x040A0A06UL, 0x0000000AUL, 0x159CC2C7UL },
    { HAL_LL_I2C_MASTER_SPEED_1M,   0x00000509UL, 0x04060601UL, 0x00000006UL, 0x089CC2C7UL }
};

/*!< @brief I2C hardware specific info. */
static hal_ll_i2c_hw_specifics_map_t hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT + 1 ] = {
    { SMB0_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_0 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { SMB1_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_1 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { SMB2_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_2 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { SMB3_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_3 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { HAL_LL_MODULE_ERROR, 0xFF, { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, 0, 0, 0 }
};

static volatile hal_ll_i2c_master_handle_register_t *low_level_handle;
static hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static uint8_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda, uint8_t *scl_index, uint8_t *sda_index, hal_ll_i2c_master_handle_register_t *handle_map );
static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );
static void hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state );
static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate );
static void hal_ll_i2c_master_set_clock( uint8_t module_index, bool hal_ll_state );
static hal_ll_err_t hal_ll_i2c_master_wait_byte( hal_ll_i2c_hw_specifics_map_t *map, bool check_ack, hal_ll_err_t timeout_error );
static hal_ll_err_t hal_ll_i2c_master_stop( hal_ll_i2c_hw_specifics_map_t *map );
static hal_ll_err_t hal_ll_i2c_master_wait_free( hal_ll_i2c_hw_specifics_map_t *map, uint16_t timeout );
static void hal_ll_i2c_master_line_set( hal_ll_pin_name_t pin, bool level );
static bool hal_ll_i2c_master_line_get( hal_ll_pin_name_t pin );
static void hal_ll_i2c_master_release_bus( hal_ll_i2c_hw_specifics_map_t *map );
static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( hal_ll_i2c_hw_specifics_map_t *map );
static hal_ll_err_t hal_ll_i2c_master_abort( hal_ll_i2c_hw_specifics_map_t *map, hal_ll_err_t error );
static hal_ll_err_t hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *write_data_buf, size_t len_write_data, bool stop );
static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *read_data_buf, size_t len_read_data, bool restart );
static void hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_i2c_master_register_handle( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda, hal_ll_i2c_master_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    uint8_t scl_index;
    uint8_t sda_index;
    uint8_t module_index = hal_ll_i2c_master_check_pins( scl, sda, &scl_index, &sda_index, handle_map );
    hal_ll_i2c_hw_specifics_map_t *map;

    if ( HAL_LL_PIN_NC == module_index ) {
        return HAL_LL_I2C_MASTER_WRONG_PINS;
    }
    map = &hal_ll_i2c_hw_specifics_map[ module_index ];

    if ( ( map->pins.pin_scl.pin_name != scl ) || ( map->pins.pin_sda.pin_name != sda ) ) {
        hal_ll_i2c_master_alternate_functions_set_state( map, false );
        map->pins.pin_scl.pin_name = scl;
        map->pins.pin_scl.pin_af = hal_ll_i2c_scl_map[ scl_index ].af;
        map->pins.pin_sda.pin_name = sda;
        map->pins.pin_sda.pin_af = hal_ll_i2c_sda_map[ sda_index ].af;
        map->port = hal_ll_i2c_scl_map[ scl_index ].port;
        hal_ll_i2c_master_alternate_functions_set_state( map, true );
        handle_map[ module_index ].init_ll_state = false;
    }

    *hal_module_id = module_index;
    hal_ll_module_state[ module_index ].hal_ll_i2c_master_handle = ( handle_t * )&map->base;
    handle_map[ module_index ].hal_ll_i2c_master_handle = ( handle_t * )&hal_ll_module_state[ module_index ].hal_ll_i2c_master_handle;

    return HAL_LL_I2C_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_i2c( handle_t *handle ) {
    hal_ll_i2c_master_handle_register_t *hal_handle = ( hal_ll_i2c_master_handle_register_t * )*handle;
    uint8_t module_index;

    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_i2c_hw_specifics_map_local->base ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }
    module_index = hal_ll_i2c_hw_specifics_map_local->module_index;

    hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );

    hal_ll_module_state[ module_index ].hal_ll_i2c_master_handle = ( handle_t * )&hal_ll_i2c_hw_specifics_map[ module_index ].base;
    hal_ll_module_state[ module_index ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_I2C_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_i2c_master_set_speed( handle_t *handle, uint32_t speed ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_i2c_hw_specifics_map_local->base ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_i2c_hw_specifics_map_local->speed = hal_ll_i2c_get_speed( speed );
    hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return hal_ll_i2c_hw_specifics_map_local->speed;
}

void hal_ll_i2c_master_set_timeout( handle_t *handle, uint16_t timeout ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_local->timeout = timeout;
    }
}

void hal_ll_i2c_master_set_slave_address( handle_t *handle, uint8_t addr ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_local->address = addr;
    }
}

hal_ll_err_t hal_ll_i2c_master_read( handle_t *handle, uint8_t *read_data_buf, size_t len_read_data ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    return hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_local, read_data_buf, len_read_data, false );
}

hal_ll_err_t hal_ll_i2c_master_write( handle_t *handle, uint8_t *write_data_buf, size_t len_write_data ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    return hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_local, write_data_buf, len_write_data, true );
}

hal_ll_err_t hal_ll_i2c_master_write_then_read( handle_t *handle, uint8_t *write_data_buf, size_t len_write_data, uint8_t *read_data_buf, size_t len_read_data ) {
    hal_ll_err_t status;

    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    status = hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_local, write_data_buf, len_write_data, false );
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return status;
    }

    #ifdef __TFT_RESISTIVE_TSC2003__
    Delay_22us();
    #endif

    return hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_local, read_data_buf, len_read_data, true );
}

void hal_ll_i2c_master_close( handle_t *handle ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( ( NULL != low_level_handle->hal_ll_i2c_master_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) ) {
        ( ( hal_ll_i2c_base_handle_t * )hal_ll_i2c_hw_specifics_map_local->base )->config = 0;
        hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_local, false );
        hal_ll_i2c_master_set_clock( hal_ll_i2c_hw_specifics_map_local->module_index, false );

        hal_ll_i2c_hw_specifics_map_local->address = 0;
        hal_ll_i2c_hw_specifics_map_local->timeout = HAL_LL_I2C_DEFAULT_PASS_COUNT;
        hal_ll_i2c_hw_specifics_map_local->speed = HAL_LL_I2C_MASTER_SPEED_100K;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_scl.pin_name = HAL_LL_PIN_NC;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_scl.pin_af = 0;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_sda.pin_name = HAL_LL_PIN_NC;
        hal_ll_i2c_hw_specifics_map_local->pins.pin_sda.pin_af = 0;

        low_level_handle->hal_ll_i2c_master_handle = NULL;
        low_level_handle->hal_drv_i2c_master_handle = NULL;
        low_level_handle->init_ll_state = false;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint8_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda, uint8_t *scl_index, uint8_t *sda_index, hal_ll_i2c_master_handle_register_t *handle_map ) {
    static const uint8_t scl_map_size = ( sizeof( hal_ll_i2c_scl_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    static const uint8_t sda_map_size = ( sizeof( hal_ll_i2c_sda_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    uint8_t scl_counter;
    uint8_t sda_counter;
    uint8_t module_index = HAL_LL_PIN_NC;

    if ( ( HAL_LL_PIN_NC == scl ) || ( HAL_LL_PIN_NC == sda ) ) {
        return HAL_LL_PIN_NC;
    }

    for ( scl_counter = 0; scl_counter < scl_map_size; scl_counter++ ) {
        for ( sda_counter = 0; sda_counter < sda_map_size; sda_counter++ ) {
            if ( ( hal_ll_i2c_scl_map[ scl_counter ].pin == scl ) && ( hal_ll_i2c_sda_map[ sda_counter ].pin == sda ) &&
                 ( hal_ll_i2c_scl_map[ scl_counter ].module_index == hal_ll_i2c_sda_map[ sda_counter ].module_index ) &&
                 ( hal_ll_i2c_scl_map[ scl_counter ].port == hal_ll_i2c_sda_map[ sda_counter ].port ) ) {
                module_index = hal_ll_i2c_scl_map[ scl_counter ].module_index;
                *scl_index = scl_counter;
                *sda_index = sda_counter;
                if ( NULL == handle_map[ module_index ].hal_drv_i2c_master_handle ) {
                    return module_index;
                }
            }
        }
    }

    return module_index;
}

static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t module_count = I2C_MODULE_COUNT;

    while ( module_count-- ) {
        if ( hal_ll_i2c_get_base_from_hal_handle == hal_ll_i2c_hw_specifics_map[ module_count ].base ) {
            return &hal_ll_i2c_hw_specifics_map[ module_count ];
        }
    }

    return &hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT ];
}

static void hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( ( HAL_LL_PIN_NC != map->pins.pin_scl.pin_name ) && ( HAL_LL_PIN_NC != map->pins.pin_sda.pin_name ) ) {
        module.pins[ 0 ] = VALUE( map->pins.pin_scl.pin_name, map->pins.pin_scl.pin_af );
        module.pins[ 1 ] = VALUE( map->pins.pin_sda.pin_name, map->pins.pin_sda.pin_af );
        module.pins[ 2 ] = GPIO_MODULE_STRUCT_END;

        module.configs[ 0 ] = HAL_LL_I2C_AF_CONFIG;
        module.configs[ 1 ] = HAL_LL_I2C_AF_CONFIG;
        module.configs[ 2 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate ) {
    // Values 0, 1 and 2 are speed selections from the upper layers.
    if ( ( 0 == bit_rate ) || ( ( bit_rate > 2 ) && ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_100K ) ) ) {
        return HAL_LL_I2C_MASTER_SPEED_100K;
    } else if ( ( 1 == bit_rate ) || ( ( bit_rate > 2 ) && ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_400K ) ) ) {
        return HAL_LL_I2C_MASTER_SPEED_400K;
    }

    return HAL_LL_I2C_MASTER_SPEED_1M;
}

// The pin is an open drain output: low is driven, high is left to the pull up resistors.
static void hal_ll_i2c_master_line_set( hal_ll_pin_name_t pin, bool level ) {
    hal_ll_gpio_base_handle_t *port = ( hal_ll_gpio_base_handle_t * )hal_ll_gpio_port_base( hal_ll_gpio_port_index( pin ) );
    uint8_t mask = hal_ll_gpio_pin_mask( pin );

    if ( level ) {
        port->out |= mask;
    } else {
        port->out &= ( uint8_t )~mask;
    }
    Delay_10us();
}

static bool hal_ll_i2c_master_line_get( hal_ll_pin_name_t pin ) {
    hal_ll_gpio_base_handle_t *port = ( hal_ll_gpio_base_handle_t * )hal_ll_gpio_port_base( hal_ll_gpio_port_index( pin ) );

    return ( port->in & hal_ll_gpio_pin_mask( pin ) ) ? true : false;
}

/**
 * @brief  Frees the bus when a device holds SDA low.
 *
 * It happens when a transfer is interrupted, for example by a reset of the MCU,
 * while the device sends a zero. Neither start nor stop condition is possible then.
 * Clocks let the device finish the byte, and it gets no acknowledge for it.
 * Nothing is done if SDA is high, if SCL is low, or if there is traffic on the bus.
 */
static void hal_ll_i2c_master_release_bus( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_pin_name_t scl = map->pins.pin_scl.pin_name;
    hal_ll_pin_name_t sda = map->pins.pin_sda.pin_name;
    module_struct module;
    uint8_t counter;

    for ( counter = 0; counter < HAL_LL_I2C_STUCK_SAMPLES; counter++ ) {
        if ( hal_ll_i2c_master_line_get( sda ) || !hal_ll_i2c_master_line_get( scl ) ) {
            return;
        }
        Delay_10us();
    }

    // Both lines are high when they are switched from the controller to the port.
    hal_ll_i2c_master_line_set( scl, true );
    hal_ll_i2c_master_line_set( sda, true );
    module.pins[ 0 ] = VALUE( scl, GPIO_AF_GPIO );
    module.pins[ 1 ] = VALUE( sda, GPIO_AF_GPIO );
    module.pins[ 2 ] = GPIO_MODULE_STRUCT_END;
    module.configs[ 0 ] = HAL_LL_I2C_LINE_CONFIG;
    module.configs[ 1 ] = HAL_LL_I2C_LINE_CONFIG;
    module.configs[ 2 ] = GPIO_MODULE_STRUCT_END;
    hal_ll_gpio_module_struct_init( &module, true );

    for ( counter = 0; counter < HAL_LL_I2C_RELEASE_CLOCKS; counter++ ) {
        hal_ll_i2c_master_line_set( scl, false );
        hal_ll_i2c_master_line_set( scl, true );
    }

    // Stop condition.
    hal_ll_i2c_master_line_set( scl, false );
    hal_ll_i2c_master_line_set( sda, false );
    hal_ll_i2c_master_line_set( scl, true );
    hal_ll_i2c_master_line_set( sda, true );

    hal_ll_i2c_init( map );
}

/**
 * @brief  Waits until the bus is free.
 *
 * The controller sees only start and stop conditions, so the lines are checked too.
 * Without a timeout it waits forever.
 */
static hal_ll_err_t hal_ll_i2c_master_wait_free( hal_ll_i2c_hw_specifics_map_t *map, uint16_t timeout ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint16_t time_counter = timeout;

    while ( !( hal_ll_hw_reg->control & HAL_LL_I2C_STATUS_BUS_FREE ) ||
            !hal_ll_i2c_master_line_get( map->pins.pin_scl.pin_name ) || !hal_ll_i2c_master_line_get( map->pins.pin_sda.pin_name ) ) {
        if ( timeout ) {
            if ( !time_counter-- ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
            }
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_stop( hal_ll_i2c_hw_specifics_map_t *map ) {
    ( ( hal_ll_i2c_base_handle_t * )map->base )->control = HAL_LL_I2C_CONTROL_IDLE | HAL_LL_I2C_CONTROL_STOP;

    return ( HAL_LL_I2C_MASTER_SUCCESS == hal_ll_i2c_master_wait_free( map, HAL_LL_I2C_DEFAULT_PASS_COUNT ) ) ?
           HAL_LL_I2C_MASTER_SUCCESS : HAL_LL_I2C_MASTER_TIMEOUT_STOP;
}

/**
 * @brief  Stops the transfer after an error.
 *
 * A missing acknowledge ends with a stop condition. If the bus does not become
 * free, or after any other error, the module is reset, so the next transfer
 * starts from a known state.
 */
static hal_ll_err_t hal_ll_i2c_master_abort( hal_ll_i2c_hw_specifics_map_t *map, hal_ll_err_t error ) {
    if ( HAL_LL_I2C_MASTER_ARBITRATION_LOST != error ) {
        if ( ( HAL_LL_I2C_MASTER_SUCCESS == hal_ll_i2c_master_stop( map ) ) && ( HAL_LL_I2C_MASTER_ERROR == error ) ) {
            return error;
        }
    }
    hal_ll_i2c_init( map );
    hal_ll_i2c_master_release_bus( map );

    return error;
}

static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_err_t status;

    hal_ll_i2c_master_release_bus( map );
    status = hal_ll_i2c_master_wait_free( map, map->timeout );
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        hal_ll_i2c_init( map );
    }

    return status;
}

// Waits until the current byte and its acknowledge bit are transferred.
static hal_ll_err_t hal_ll_i2c_master_wait_byte( hal_ll_i2c_hw_specifics_map_t *map, bool check_ack, hal_ll_err_t timeout_error ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint16_t time_counter = map->timeout;
    uint8_t status;

    do {
        status = hal_ll_hw_reg->control;
        if ( status & ( HAL_LL_I2C_STATUS_AL | HAL_LL_I2C_STATUS_BUS_ERROR ) ) {
            return HAL_LL_I2C_MASTER_ARBITRATION_LOST;
        }
        if ( !( status & HAL_LL_I2C_STATUS_PIN ) ) {
            return ( check_ack && ( status & HAL_LL_I2C_STATUS_NACK ) ) ? HAL_LL_I2C_MASTER_ERROR : HAL_LL_I2C_MASTER_SUCCESS;
        }
    } while ( !map->timeout || time_counter-- );

    return timeout_error;
}

static hal_ll_err_t hal_ll_i2c_master_write_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *write_data_buf, size_t len_write_data, bool stop ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    hal_ll_err_t status;
    size_t index;

    if ( ( HAL_LL_MODULE_ERROR == map->base ) || !len_write_data ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }

    status = hal_ll_i2c_master_wait_for_idle( map );
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return status;
    }

    hal_ll_hw_reg->data_reg = ( uint8_t )( map->address << 1 );
    hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_IDLE | HAL_LL_I2C_CONTROL_START;
    status = hal_ll_i2c_master_wait_byte( map, true, HAL_LL_I2C_MASTER_TIMEOUT_START );

    for ( index = 0; ( index < len_write_data ) && ( HAL_LL_I2C_MASTER_SUCCESS == status ); index++ ) {
        hal_ll_hw_reg->data_reg = write_data_buf[ index ];
        status = hal_ll_i2c_master_wait_byte( map, true, HAL_LL_I2C_MASTER_TIMEOUT_WRITE );
    }

    if ( ( HAL_LL_I2C_MASTER_SUCCESS == status ) && stop ) {
        status = hal_ll_i2c_master_stop( map );
    }
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return hal_ll_i2c_master_abort( map, status );
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *read_data_buf, size_t len_read_data, bool restart ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint8_t address = ( uint8_t )( ( map->address << 1 ) | 1 );
    volatile uint8_t dummy;
    hal_ll_err_t status;
    size_t index;

    if ( ( HAL_LL_MODULE_ERROR == map->base ) || !len_read_data ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }

    if ( restart ) {
        // Repeated start is requested first, and the address starts it.
        hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_ENABLE | HAL_LL_I2C_CONTROL_START | HAL_LL_I2C_CONTROL_ACK;
        hal_ll_hw_reg->data_reg = address;
    } else {
        status = hal_ll_i2c_master_wait_for_idle( map );
        if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
            return status;
        }
        hal_ll_hw_reg->data_reg = address;
        hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_IDLE | HAL_LL_I2C_CONTROL_START;
    }

    status = hal_ll_i2c_master_wait_byte( map, true, HAL_LL_I2C_MASTER_TIMEOUT_START );
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return hal_ll_i2c_master_abort( map, status );
    }

    // Reading of a byte starts reception of the next one, so its acknowledge has to be selected before.
    if ( 1 == len_read_data ) {
        hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_ENABLE;
    }
    // This is the address, which was received too.
    dummy = hal_ll_hw_reg->data_reg;

    for ( index = 0; index < len_read_data; index++ ) {
        status = hal_ll_i2c_master_wait_byte( map, false, HAL_LL_I2C_MASTER_TIMEOUT_READ );
        if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
            return hal_ll_i2c_master_abort( map, status );
        }
        if ( ( index + 1 ) == len_read_data ) {
            // Without this the last reading would start one more byte.
            hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_IDLE | HAL_LL_I2C_CONTROL_STOP;
        } else if ( ( index + 2 ) == len_read_data ) {
            hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_ENABLE;
        }
        read_data_buf[ index ] = hal_ll_hw_reg->data_reg;
    }

    if ( HAL_LL_I2C_MASTER_SUCCESS != hal_ll_i2c_master_wait_free( map, HAL_LL_I2C_DEFAULT_PASS_COUNT ) ) {
        return hal_ll_i2c_master_abort( map, HAL_LL_I2C_MASTER_TIMEOUT_STOP );
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_i2c_master_set_clock( uint8_t module_index, bool hal_ll_state ) {
    uint32_t sleep_register = HAL_LL_RCC_EC_SLP_EN2;
    uint8_t clock_bit = HAL_LL_RCC_SLP2_SMB1 + module_index - 1;

    if ( hal_ll_i2c_module_num( I2C_MODULE_0 ) == module_index ) {
        sleep_register = HAL_LL_RCC_EC_SLP_EN;
        clock_bit = HAL_LL_RCC_SLP_SMB0;
    }

    if ( hal_ll_state ) {
        hal_ll_rcc_enable_clock( sleep_register, clock_bit );
    } else {
        hal_ll_rcc_disable_clock( sleep_register, clock_bit );
    }
}

static void hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    static const uint8_t timing_map_size = ( sizeof( hal_ll_i2c_timing_map ) / sizeof( hal_ll_i2c_timing_t ) );
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint8_t index = 0;

    while ( ( index < ( timing_map_size - 1 ) ) && ( hal_ll_i2c_timing_map[ index ].speed < map->speed ) ) {
        index++;
    }

    hal_ll_i2c_master_set_clock( map->module_index, true );
    hal_ll_i2c_master_alternate_functions_set_state( map, true );

    hal_ll_hw_reg->config = HAL_LL_I2C_CONFIG_RESET;
    Delay_1us();
    hal_ll_hw_reg->config = 0;

    hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_PIN;
    hal_ll_hw_reg->config = HAL_LL_I2C_CONFIG_ENABLE | HAL_LL_I2C_CONFIG_FILTER | map->port;
    hal_ll_hw_reg->bus_clock = hal_ll_i2c_timing_map[ index ].bus_clock;
    hal_ll_hw_reg->data_timing = hal_ll_i2c_timing_map[ index ].data_timing;
    hal_ll_hw_reg->start_hold = hal_ll_i2c_timing_map[ index ].start_hold;
    hal_ll_hw_reg->timeout_scaling = hal_ll_i2c_timing_map[ index ].timeout_scaling;
    hal_ll_hw_reg->control = HAL_LL_I2C_CONTROL_IDLE;
    // State of the bus is valid after a few clocks.
    Delay_22us();
}
// ------------------------------------------------------------------------- END
