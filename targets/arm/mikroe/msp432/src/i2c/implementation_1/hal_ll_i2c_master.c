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
 * @brief I2C master HAL LOW LEVEL layer implementation for eUSCI_B modules of the MSP432P4 family.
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

#define HAL_LL_I2C_CTLW0_SWRST            (0x0001U)
#define HAL_LL_I2C_CTLW0_TXSTT            (0x0002U)
#define HAL_LL_I2C_CTLW0_TXSTP            (0x0004U)
#define HAL_LL_I2C_CTLW0_TR               (0x0010U)
#define HAL_LL_I2C_CTLW0_SSEL_SMCLK       (0x0080U)
#define HAL_LL_I2C_CTLW0_SYNC             (0x0100U)
#define HAL_LL_I2C_CTLW0_MODE_I2C         (0x0600U)
#define HAL_LL_I2C_CTLW0_MST              (0x0800U)
#define HAL_LL_I2C_CTLW0_MASTER           ( HAL_LL_I2C_CTLW0_MST | HAL_LL_I2C_CTLW0_MODE_I2C | \
                                            HAL_LL_I2C_CTLW0_SYNC | HAL_LL_I2C_CTLW0_SSEL_SMCLK )

#define HAL_LL_I2C_STATW_BBUSY            (0x0010U)

#define HAL_LL_I2C_IFG_RX                 (0x0001U)
#define HAL_LL_I2C_IFG_TX                 (0x0002U)
#define HAL_LL_I2C_IFG_AL                 (0x0010U)
#define HAL_LL_I2C_IFG_NACK               (0x0020U)

#define HAL_LL_I2C_RELEASE_CLOCKS         (9)
#define HAL_LL_I2C_STUCK_SAMPLES          (20)

#define HAL_LL_I2C_AF_CONFIG              ( GPIO_CFG_MODE_INPUT | GPIO_CFG_PULL_UP )

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief eUSCI_B register structure. */
typedef struct {
    volatile uint16_t ctlw0;
    volatile uint16_t ctlw1;
    uint16_t __unused0;
    volatile uint16_t brw;
    volatile uint16_t statw;
    volatile uint16_t tbcnt;
    volatile uint16_t rxbuf;
    volatile uint16_t txbuf;
    uint16_t __unused1[ 2 ];
    volatile uint16_t i2coa[ 4 ];
    volatile uint16_t addrx;
    volatile uint16_t addmask;
    volatile uint16_t i2csa;
    uint16_t __unused2[ 4 ];
    volatile uint16_t ie;
    volatile uint16_t ifg;
    volatile uint16_t vector;
} hal_ll_i2c_base_handle_t;

/*!< @brief I2C hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    uint8_t module_index;
    hal_ll_i2c_pins_t pins;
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
/*!< @brief I2C hardware specific info. */
static hal_ll_i2c_hw_specifics_map_t hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT + 1 ] = {
    { EUSCI_B0_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_0 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { EUSCI_B1_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_1 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { EUSCI_B2_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_2 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { EUSCI_B3_BASE_ADDRESS, hal_ll_i2c_module_num( I2C_MODULE_3 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT },
    { HAL_LL_MODULE_ERROR, 0xFF, { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, 0, 0 }
};

static volatile hal_ll_i2c_master_handle_register_t *low_level_handle;
static hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static uint8_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl, hal_ll_pin_name_t sda, uint8_t *scl_index, uint8_t *sda_index, hal_ll_i2c_master_handle_register_t *handle_map );
static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );
static void hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state );
static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate );
static hal_ll_err_t hal_ll_i2c_master_wait_flag( hal_ll_i2c_hw_specifics_map_t *map, uint16_t flag, hal_ll_err_t timeout_error );
static hal_ll_err_t hal_ll_i2c_master_wait_control( hal_ll_i2c_hw_specifics_map_t *map, uint16_t control_mask, hal_ll_err_t timeout_error );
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
        ( ( hal_ll_i2c_base_handle_t * )hal_ll_i2c_hw_specifics_map_local->base )->ctlw0 = HAL_LL_I2C_CTLW0_SWRST;
        hal_ll_i2c_master_alternate_functions_set_state( hal_ll_i2c_hw_specifics_map_local, false );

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
                 ( hal_ll_i2c_scl_map[ scl_counter ].module_index == hal_ll_i2c_sda_map[ sda_counter ].module_index ) ) {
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

// Open drain output in GPIO mode: low is driven, high is left to the pull up resistors.
static void hal_ll_i2c_master_line_set( hal_ll_pin_name_t pin, bool level ) {
    hal_ll_gpio_base_handle_t *port = ( hal_ll_gpio_base_handle_t * )hal_ll_gpio_port_base( hal_ll_gpio_port_index( pin ) );
    uint8_t mask = hal_ll_gpio_pin_mask( pin );

    if ( level ) {
        port->dir &= ( uint8_t )~mask;
        port->out |= mask;
        port->ren |= mask;
    } else {
        port->out &= ( uint8_t )~mask;
        port->dir |= mask;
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
    uint8_t counter;

    for ( counter = 0; counter < HAL_LL_I2C_STUCK_SAMPLES; counter++ ) {
        if ( hal_ll_i2c_master_line_get( sda ) || !hal_ll_i2c_master_line_get( scl ) ) {
            return;
        }
        Delay_10us();
    }

    ( ( hal_ll_i2c_base_handle_t * )map->base )->ctlw0 = HAL_LL_I2C_CTLW0_SWRST;
    hal_ll_i2c_master_alternate_functions_set_state( map, false );
    hal_ll_i2c_master_line_set( sda, true );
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
 * @brief  Stops the transfer after an error.
 *
 * Tries to release the bus with a stop condition. If the bus does not become
 * free, the module is reset, so the next transfer starts from a known state.
 */
static hal_ll_err_t hal_ll_i2c_master_abort( hal_ll_i2c_hw_specifics_map_t *map, hal_ll_err_t error ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint16_t time_counter = HAL_LL_I2C_DEFAULT_PASS_COUNT;

    if ( HAL_LL_I2C_MASTER_ARBITRATION_LOST != error ) {
        hal_ll_hw_reg->ctlw0 |= HAL_LL_I2C_CTLW0_TXSTP;
        while ( ( hal_ll_hw_reg->ctlw0 & HAL_LL_I2C_CTLW0_TXSTP ) && time_counter ) {
            time_counter--;
        }
    }
    hal_ll_i2c_init( map );
    hal_ll_i2c_master_release_bus( map );

    return error;
}

static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint16_t time_counter = map->timeout;

    hal_ll_i2c_master_release_bus( map );
    while ( hal_ll_hw_reg->statw & HAL_LL_I2C_STATW_BBUSY ) {
        if ( map->timeout ) {
            if ( !time_counter-- ) {
                hal_ll_i2c_init( map );
                return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
            }
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_wait_flag( hal_ll_i2c_hw_specifics_map_t *map, uint16_t flag, hal_ll_err_t timeout_error ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint16_t time_counter = map->timeout;
    uint16_t flags;

    do {
        flags = hal_ll_hw_reg->ifg;
        if ( flags & HAL_LL_I2C_IFG_AL ) {
            return HAL_LL_I2C_MASTER_ARBITRATION_LOST;
        }
        if ( flags & HAL_LL_I2C_IFG_NACK ) {
            return HAL_LL_I2C_MASTER_ERROR;
        }
        if ( flags & flag ) {
            return HAL_LL_I2C_MASTER_SUCCESS;
        }
    } while ( !map->timeout || time_counter-- );

    return timeout_error;
}

static hal_ll_err_t hal_ll_i2c_master_wait_control( hal_ll_i2c_hw_specifics_map_t *map, uint16_t control_mask, hal_ll_err_t timeout_error ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    uint16_t time_counter = map->timeout;

    while ( hal_ll_hw_reg->ctlw0 & control_mask ) {
        if ( hal_ll_hw_reg->ifg & HAL_LL_I2C_IFG_AL ) {
            return HAL_LL_I2C_MASTER_ARBITRATION_LOST;
        }
        if ( map->timeout ) {
            if ( !time_counter-- ) {
                return timeout_error;
            }
        }
    }

    return ( hal_ll_hw_reg->ifg & HAL_LL_I2C_IFG_NACK ) ? HAL_LL_I2C_MASTER_ERROR : HAL_LL_I2C_MASTER_SUCCESS;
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

    hal_ll_hw_reg->i2csa = map->address;
    hal_ll_hw_reg->ifg = 0;
    hal_ll_hw_reg->ctlw0 |= HAL_LL_I2C_CTLW0_TR | HAL_LL_I2C_CTLW0_TXSTT;

    for ( index = 0; index < len_write_data; index++ ) {
        status = hal_ll_i2c_master_wait_flag( map, HAL_LL_I2C_IFG_TX, HAL_LL_I2C_MASTER_TIMEOUT_WRITE );
        if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
            return hal_ll_i2c_master_abort( map, status );
        }
        hal_ll_hw_reg->txbuf = write_data_buf[ index ];
    }

    // The last byte is moved to the shift register only if the previous one was acknowledged.
    status = hal_ll_i2c_master_wait_flag( map, HAL_LL_I2C_IFG_TX, HAL_LL_I2C_MASTER_TIMEOUT_WRITE );
    if ( ( HAL_LL_I2C_MASTER_SUCCESS == status ) && stop ) {
        hal_ll_hw_reg->ctlw0 |= HAL_LL_I2C_CTLW0_TXSTP;
        status = hal_ll_i2c_master_wait_control( map, HAL_LL_I2C_CTLW0_TXSTP, HAL_LL_I2C_MASTER_TIMEOUT_STOP );
    }
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return hal_ll_i2c_master_abort( map, status );
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_read_bare_metal( hal_ll_i2c_hw_specifics_map_t *map, uint8_t *read_data_buf, size_t len_read_data, bool restart ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;
    hal_ll_err_t status;
    size_t index;

    if ( ( HAL_LL_MODULE_ERROR == map->base ) || !len_read_data ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }

    if ( !restart ) {
        status = hal_ll_i2c_master_wait_for_idle( map );
        if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
            return status;
        }
        hal_ll_hw_reg->ifg = 0;
    }

    hal_ll_hw_reg->i2csa = map->address;
    // mikroC inverts a small constant as 8 bits, which would clear the mode bits in the upper byte.
    hal_ll_hw_reg->ctlw0 &= ~( uint32_t )HAL_LL_I2C_CTLW0_TR;
    hal_ll_hw_reg->ctlw0 |= HAL_LL_I2C_CTLW0_TXSTT;

    status = hal_ll_i2c_master_wait_control( map, HAL_LL_I2C_CTLW0_TXSTT, HAL_LL_I2C_MASTER_TIMEOUT_START );
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return hal_ll_i2c_master_abort( map, status );
    }

    for ( index = 0; index < len_read_data; index++ ) {
        // Stop has to be requested while the last byte is being received.
        if ( index == ( len_read_data - 1 ) ) {
            hal_ll_hw_reg->ctlw0 |= HAL_LL_I2C_CTLW0_TXSTP;
        }
        status = hal_ll_i2c_master_wait_flag( map, HAL_LL_I2C_IFG_RX, HAL_LL_I2C_MASTER_TIMEOUT_READ );
        if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
            return hal_ll_i2c_master_abort( map, status );
        }
        read_data_buf[ index ] = ( uint8_t )hal_ll_hw_reg->rxbuf;
    }

    status = hal_ll_i2c_master_wait_control( map, HAL_LL_I2C_CTLW0_TXSTP, HAL_LL_I2C_MASTER_TIMEOUT_STOP );
    if ( HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return hal_ll_i2c_master_abort( map, status );
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_i2c_base_handle_t *hal_ll_hw_reg = ( hal_ll_i2c_base_handle_t * )map->base;

    hal_ll_hw_reg->ctlw0 = HAL_LL_I2C_CTLW0_SWRST;
    hal_ll_i2c_master_alternate_functions_set_state( map, true );
    hal_ll_hw_reg->ctlw0 = HAL_LL_I2C_CTLW0_MASTER | HAL_LL_I2C_CTLW0_SWRST;
    hal_ll_hw_reg->ctlw1 = 0;
    // Rounded up, so the bus is never faster than selected.
    hal_ll_hw_reg->brw = ( hal_ll_rcc_get_smclk() + map->speed - 1 ) / map->speed;
    hal_ll_hw_reg->ctlw0 = HAL_LL_I2C_CTLW0_MASTER;
}
// ------------------------------------------------------------------------- END
