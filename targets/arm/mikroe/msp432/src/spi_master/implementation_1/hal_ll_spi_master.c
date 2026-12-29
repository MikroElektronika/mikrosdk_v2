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
 * @file  hal_ll_spi_master.c
 * @brief SPI master HAL LOW LEVEL layer implementation for eUSCI modules of the MSP432P4 family.
 */

#include "hal_ll_spi_master.h"
#include "hal_ll_spi_master_pin_map.h"
#include "hal_ll_gpio_port.h"
#include "hal_ll_rcc.h"

// ------------------------------------------------------------- PRIVATE MACROS
static volatile hal_ll_spi_master_handle_register_t hal_ll_module_state[ SPI_MODULE_COUNT ];

#define hal_ll_spi_master_get_module_state_address ( ( hal_ll_spi_master_handle_register_t * )*handle )
#define hal_ll_spi_master_get_handle ( hal_ll_spi_master_handle_register_t * )hal_ll_spi_master_get_module_state_address->hal_ll_spi_master_handle
#define hal_ll_spi_master_get_base_from_hal_handle ( ( hal_ll_spi_master_hw_specifics_map_t * )( ( hal_ll_spi_master_handle_register_t * )\
    ( ( ( hal_ll_spi_master_handle_register_t * )( handle ) )->hal_ll_spi_master_handle ) )->hal_ll_spi_master_handle )->base

#define HAL_LL_SPI_MASTER_SPEED_100K         (100000UL)
// Highest clock rate which eUSCI supports in SPI master mode.
#define HAL_LL_SPI_MASTER_SPEED_MAX          (16000000UL)
#define HAL_LL_SPI_MASTER_MAX_DIVIDER        (0xFFFFUL)

#define HAL_LL_SPI_MASTER_CTLW0_SWRST        (0x0001U)
#define HAL_LL_SPI_MASTER_CTLW0_SSEL_SMCLK   (0x0080U)
#define HAL_LL_SPI_MASTER_CTLW0_SYNC         (0x0100U)
#define HAL_LL_SPI_MASTER_CTLW0_MST          (0x0800U)
#define HAL_LL_SPI_MASTER_CTLW0_MSB          (0x2000U)
#define HAL_LL_SPI_MASTER_CTLW0_CKPL         (0x4000U)
#define HAL_LL_SPI_MASTER_CTLW0_CKPH         (0x8000U)

#define HAL_LL_SPI_MASTER_RX_FLAG            (0x0001U)

// eUSCI_A and eUSCI_B have interrupt flags on different offsets.
#define HAL_LL_SPI_MASTER_STATW_BUSY         (0x0001U)
#define HAL_LL_SPI_MASTER_IFG_OFFSET_A       (0x1CUL)
#define HAL_LL_SPI_MASTER_IFG_OFFSET_B       (0x2CUL)

#define HAL_LL_SPI_MASTER_AF_CONFIG          ( GPIO_CFG_MODE_INPUT )

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief SPI master specific error values. */
typedef enum {
    HAL_LL_SPI_MASTER_SUCCESS = 0,
    HAL_LL_SPI_MASTER_WRONG_PINS,
    HAL_LL_SPI_MASTER_MODULE_ERROR,

    HAL_LL_SPI_MASTER_ERROR = (-1)
} hal_ll_spi_master_err_t;

/*!< @brief Registers which are common for eUSCI_A and eUSCI_B in SPI mode. */
typedef struct {
    volatile uint16_t ctlw0;
    uint16_t __unused0[ 2 ];
    volatile uint16_t brw;
    volatile uint16_t mctlw; // This is STATW in eUSCI_B.
    volatile uint16_t statw; // Only in eUSCI_A.
    volatile uint16_t rxbuf;
    volatile uint16_t txbuf;
} hal_ll_spi_master_base_handle_t;

/*!< @brief SPI master pin map indexes. */
typedef struct {
    uint8_t sck;
    uint8_t miso;
    uint8_t mosi;
} hal_ll_spi_master_pin_id_t;

/*!< @brief SPI master hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    uint8_t module_index;
    hal_ll_spi_master_pins_t pins;
    uint8_t dummy_data;
    uint32_t speed;
    uint32_t hw_actual_speed;
    hal_ll_spi_master_mode_t mode;
} hal_ll_spi_master_hw_specifics_map_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief SPI master hardware specific info. */
static hal_ll_spi_master_hw_specifics_map_t hal_ll_spi_master_hw_specifics_map[ SPI_MODULE_COUNT + 1 ] = {
    { EUSCI_A0_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_0 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_A1_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_1 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_A2_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_2 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_A3_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_3 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_B0_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_4 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_B1_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_5 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_B2_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_6 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { EUSCI_B3_BASE_ADDRESS, hal_ll_spi_master_module_num( SPI_MODULE_7 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT },
    { HAL_LL_MODULE_ERROR, 0xFF, { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, 0, 0, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT }
};

static volatile hal_ll_spi_master_handle_register_t *low_level_handle;
static hal_ll_spi_master_hw_specifics_map_t *hal_ll_spi_master_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static uint8_t hal_ll_spi_master_check_pins( hal_ll_pin_name_t sck, hal_ll_pin_name_t miso, hal_ll_pin_name_t mosi, hal_ll_spi_master_pin_id_t *index, hal_ll_spi_master_handle_register_t *handle_map );
static hal_ll_spi_master_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );
static void hal_ll_spi_master_alternate_functions_set_state( hal_ll_spi_master_hw_specifics_map_t *map, bool hal_ll_state );
static void hal_ll_spi_master_transfer_bare_metal( hal_ll_spi_master_hw_specifics_map_t *map, uint8_t *write_data_buffer, uint8_t *read_data_buffer, size_t data_length );
static void hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_spi_master_register_handle( hal_ll_pin_name_t sck, hal_ll_pin_name_t miso, hal_ll_pin_name_t mosi, hal_ll_spi_master_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    hal_ll_spi_master_pin_id_t index;
    uint8_t module_index = hal_ll_spi_master_check_pins( sck, miso, mosi, &index, handle_map );
    hal_ll_spi_master_hw_specifics_map_t *map;

    if ( HAL_LL_PIN_NC == module_index ) {
        return HAL_LL_SPI_MASTER_WRONG_PINS;
    }
    map = &hal_ll_spi_master_hw_specifics_map[ module_index ];

    if ( ( map->pins.sck.pin_name != sck ) || ( map->pins.miso.pin_name != miso ) || ( map->pins.mosi.pin_name != mosi ) ) {
        hal_ll_spi_master_alternate_functions_set_state( map, false );
        map->pins.sck.pin_name = sck;
        map->pins.sck.pin_af = hal_ll_spi_master_sck_map[ index.sck ].af;
        map->pins.mosi.pin_name = mosi;
        map->pins.mosi.pin_af = hal_ll_spi_master_mosi_map[ index.mosi ].af;
        map->pins.miso.pin_name = miso;
        map->pins.miso.pin_af = ( HAL_LL_PIN_NC == miso ) ? 0 : hal_ll_spi_master_miso_map[ index.miso ].af;
        hal_ll_spi_master_alternate_functions_set_state( map, true );
        handle_map[ module_index ].init_ll_state = false;
    }

    *hal_module_id = module_index;
    hal_ll_module_state[ module_index ].hal_ll_spi_master_handle = ( handle_t * )&map->base;
    handle_map[ module_index ].hal_ll_spi_master_handle = ( handle_t * )&hal_ll_module_state[ module_index ].hal_ll_spi_master_handle;

    return HAL_LL_SPI_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_spi( handle_t *handle ) {
    hal_ll_spi_master_handle_register_t *hal_handle = ( hal_ll_spi_master_handle_register_t * )*handle;
    uint8_t module_index;

    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) {
        return HAL_LL_SPI_MASTER_MODULE_ERROR;
    }
    module_index = hal_ll_spi_master_hw_specifics_map_local->module_index;

    hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_local );

    hal_ll_module_state[ module_index ].hal_ll_spi_master_handle = ( handle_t * )&hal_ll_spi_master_hw_specifics_map[ module_index ].base;
    hal_ll_module_state[ module_index ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_SPI_MASTER_SUCCESS;
}

void hal_ll_spi_master_set_default_write_data( handle_t *handle, uint8_t dummy_data ) {
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_spi_master_hw_specifics_map_local->base ) {
        hal_ll_spi_master_hw_specifics_map_local->dummy_data = dummy_data;
    }
}

hal_ll_err_t hal_ll_spi_master_write( handle_t *handle, uint8_t *write_data_buffer, size_t length_data ) {
    return hal_ll_spi_master_transfer( handle, write_data_buffer, NULL, length_data );
}

hal_ll_err_t hal_ll_spi_master_read( handle_t *handle, uint8_t *read_data_buffer, size_t length_data ) {
    return hal_ll_spi_master_transfer( handle, NULL, read_data_buffer, length_data );
}

hal_ll_err_t hal_ll_spi_master_write_then_read( handle_t *handle, uint8_t *write_data_buffer, size_t length_write_data, uint8_t *read_data_buffer, size_t length_read_data ) {
    hal_ll_err_t status = hal_ll_spi_master_transfer( handle, write_data_buffer, NULL, length_write_data );

    if ( HAL_LL_SPI_MASTER_SUCCESS != status ) {
        return status;
    }

    return hal_ll_spi_master_transfer( handle, NULL, read_data_buffer, length_read_data );
}

hal_ll_err_t hal_ll_spi_master_transfer( handle_t *handle, uint8_t *write_data_buffer, uint8_t *read_data_buffer, size_t data_length ) {
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) || !data_length ) {
        return HAL_LL_SPI_MASTER_MODULE_ERROR;
    }

    hal_ll_spi_master_transfer_bare_metal( hal_ll_spi_master_hw_specifics_map_local, write_data_buffer, read_data_buffer, data_length );

    return HAL_LL_SPI_MASTER_SUCCESS;
}

uint32_t hal_ll_spi_master_set_speed( handle_t *handle, uint32_t speed ) {
    low_level_handle = hal_ll_spi_master_get_handle;
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) || !speed ) {
        return 0;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_spi_master_hw_specifics_map_local->speed = speed;
    hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return hal_ll_spi_master_hw_specifics_map_local->hw_actual_speed;
}

hal_ll_err_t hal_ll_spi_master_set_mode( handle_t *handle, hal_ll_spi_master_mode_t mode ) {
    low_level_handle = hal_ll_spi_master_get_handle;
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) {
        return HAL_LL_SPI_MASTER_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_spi_master_hw_specifics_map_local->mode = mode;
    hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return HAL_LL_SPI_MASTER_SUCCESS;
}

void hal_ll_spi_master_close( handle_t *handle ) {
    low_level_handle = hal_ll_spi_master_get_handle;
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( ( NULL != low_level_handle->hal_ll_spi_master_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_spi_master_hw_specifics_map_local->base ) ) {
        ( ( hal_ll_spi_master_base_handle_t * )hal_ll_spi_master_hw_specifics_map_local->base )->ctlw0 = HAL_LL_SPI_MASTER_CTLW0_SWRST;
        hal_ll_spi_master_alternate_functions_set_state( hal_ll_spi_master_hw_specifics_map_local, false );

        hal_ll_spi_master_hw_specifics_map_local->mode = HAL_LL_SPI_MASTER_MODE_DEFAULT;
        hal_ll_spi_master_hw_specifics_map_local->speed = HAL_LL_SPI_MASTER_SPEED_100K;
        hal_ll_spi_master_hw_specifics_map_local->dummy_data = 0;
        hal_ll_spi_master_hw_specifics_map_local->hw_actual_speed = 0;
        hal_ll_spi_master_hw_specifics_map_local->pins.sck.pin_name = HAL_LL_PIN_NC;
        hal_ll_spi_master_hw_specifics_map_local->pins.sck.pin_af = 0;
        hal_ll_spi_master_hw_specifics_map_local->pins.miso.pin_name = HAL_LL_PIN_NC;
        hal_ll_spi_master_hw_specifics_map_local->pins.miso.pin_af = 0;
        hal_ll_spi_master_hw_specifics_map_local->pins.mosi.pin_name = HAL_LL_PIN_NC;
        hal_ll_spi_master_hw_specifics_map_local->pins.mosi.pin_af = 0;

        low_level_handle->hal_ll_spi_master_handle = NULL;
        low_level_handle->hal_drv_spi_master_handle = NULL;
        low_level_handle->init_ll_state = false;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint8_t hal_ll_spi_master_check_pins( hal_ll_pin_name_t sck, hal_ll_pin_name_t miso, hal_ll_pin_name_t mosi, hal_ll_spi_master_pin_id_t *index, hal_ll_spi_master_handle_register_t *handle_map ) {
    static const uint8_t sck_map_size = ( sizeof( hal_ll_spi_master_sck_map ) / sizeof( hal_ll_spi_master_pin_map_t ) );
    static const uint8_t miso_map_size = ( sizeof( hal_ll_spi_master_miso_map ) / sizeof( hal_ll_spi_master_pin_map_t ) );
    static const uint8_t mosi_map_size = ( sizeof( hal_ll_spi_master_mosi_map ) / sizeof( hal_ll_spi_master_pin_map_t ) );
    uint8_t sck_index;
    uint8_t miso_index;
    uint8_t mosi_index;
    uint8_t module;
    uint8_t module_index = HAL_LL_PIN_NC;

    if ( ( HAL_LL_PIN_NC == sck ) || ( HAL_LL_PIN_NC == mosi ) ) {
        return HAL_LL_PIN_NC;
    }

    for ( sck_index = 0; sck_index < sck_map_size; sck_index++ ) {
        if ( hal_ll_spi_master_sck_map[ sck_index ].pin != sck ) {
            continue;
        }
        module = hal_ll_spi_master_sck_map[ sck_index ].module_index;

        for ( mosi_index = 0; mosi_index < mosi_map_size; mosi_index++ ) {
            if ( ( hal_ll_spi_master_mosi_map[ mosi_index ].pin != mosi ) || ( hal_ll_spi_master_mosi_map[ mosi_index ].module_index != module ) ) {
                continue;
            }
            for ( miso_index = 0; miso_index < miso_map_size; miso_index++ ) {
                // MISO is optional.
                if ( ( HAL_LL_PIN_NC == miso ) || ( ( hal_ll_spi_master_miso_map[ miso_index ].pin == miso ) &&
                     ( hal_ll_spi_master_miso_map[ miso_index ].module_index == module ) ) ) {
                    module_index = module;
                    index->sck = sck_index;
                    index->miso = miso_index;
                    index->mosi = mosi_index;
                    if ( NULL == handle_map[ module ].hal_drv_spi_master_handle ) {
                        return module_index;
                    }
                }
            }
        }
    }

    return module_index;
}

static hal_ll_spi_master_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t module_count = SPI_MODULE_COUNT;

    while ( module_count-- ) {
        if ( hal_ll_spi_master_get_base_from_hal_handle == hal_ll_spi_master_hw_specifics_map[ module_count ].base ) {
            return &hal_ll_spi_master_hw_specifics_map[ module_count ];
        }
    }

    return &hal_ll_spi_master_hw_specifics_map[ SPI_MODULE_COUNT ];
}

static void hal_ll_spi_master_alternate_functions_set_state( hal_ll_spi_master_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;
    uint8_t count = 0;

    if ( ( HAL_LL_PIN_NC != map->pins.sck.pin_name ) && ( HAL_LL_PIN_NC != map->pins.mosi.pin_name ) ) {
        module.pins[ count ] = VALUE( map->pins.sck.pin_name, map->pins.sck.pin_af );
        module.configs[ count++ ] = HAL_LL_SPI_MASTER_AF_CONFIG;
        module.pins[ count ] = VALUE( map->pins.mosi.pin_name, map->pins.mosi.pin_af );
        module.configs[ count++ ] = HAL_LL_SPI_MASTER_AF_CONFIG;
        if ( HAL_LL_PIN_NC != map->pins.miso.pin_name ) {
            module.pins[ count ] = VALUE( map->pins.miso.pin_name, map->pins.miso.pin_af );
            module.configs[ count++ ] = HAL_LL_SPI_MASTER_AF_CONFIG;
        }
        module.pins[ count ] = GPIO_MODULE_STRUCT_END;
        module.configs[ count ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static void hal_ll_spi_master_transfer_bare_metal( hal_ll_spi_master_hw_specifics_map_t *map, uint8_t *write_data_buffer, uint8_t *read_data_buffer, size_t data_length ) {
    hal_ll_spi_master_base_handle_t *hal_ll_hw_reg = ( hal_ll_spi_master_base_handle_t * )map->base;
    volatile uint16_t *flags = ( volatile uint16_t * )( map->base + ( ( map->module_index < hal_ll_spi_master_module_num( SPI_MODULE_4 ) ) ?
                               HAL_LL_SPI_MASTER_IFG_OFFSET_A : HAL_LL_SPI_MASTER_IFG_OFFSET_B ) );
    volatile uint16_t *status = ( map->module_index < hal_ll_spi_master_module_num( SPI_MODULE_4 ) ) ? &hal_ll_hw_reg->statw : &hal_ll_hw_reg->mctlw;
    volatile uint8_t received = ( uint8_t )hal_ll_hw_reg->rxbuf;
    size_t index;

    for ( index = 0; index < data_length; index++ ) {
        hal_ll_hw_reg->txbuf = write_data_buffer ? write_data_buffer[ index ] : map->dummy_data;
        while ( !( *flags & HAL_LL_SPI_MASTER_RX_FLAG ) ) {
            // The clock is generated by this module, so the byte always arrives.
        }
        received = ( uint8_t )hal_ll_hw_reg->rxbuf;
        if ( read_data_buffer ) {
            read_data_buffer[ index ] = received;
        }
    }
    while ( *status & HAL_LL_SPI_MASTER_STATW_BUSY ) {
        // Data is received on the sampling edge, chip select may change only after the last clock edge.
    }
}

static void hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_t *map ) {
    hal_ll_spi_master_base_handle_t *hal_ll_hw_reg = ( hal_ll_spi_master_base_handle_t * )map->base;
    uint16_t control = HAL_LL_SPI_MASTER_CTLW0_MST | HAL_LL_SPI_MASTER_CTLW0_SYNC |
                       HAL_LL_SPI_MASTER_CTLW0_MSB | HAL_LL_SPI_MASTER_CTLW0_SSEL_SMCLK;
    uint32_t clock = hal_ll_rcc_get_smclk();
    uint32_t speed = ( map->speed > HAL_LL_SPI_MASTER_SPEED_MAX ) ? HAL_LL_SPI_MASTER_SPEED_MAX : map->speed;
    uint32_t divider = ( clock + speed - 1 ) / speed;

    if ( divider > HAL_LL_SPI_MASTER_MAX_DIVIDER ) {
        divider = HAL_LL_SPI_MASTER_MAX_DIVIDER;
    }

    if ( map->mode >= HAL_LL_SPI_MASTER_MODE_2 ) {
        control |= HAL_LL_SPI_MASTER_CTLW0_CKPL;
    }
    // CKPH is inverted when compared to the usual CPHA definition.
    if ( ( HAL_LL_SPI_MASTER_MODE_0 == map->mode ) || ( HAL_LL_SPI_MASTER_MODE_2 == map->mode ) ) {
        control |= HAL_LL_SPI_MASTER_CTLW0_CKPH;
    }

    hal_ll_hw_reg->ctlw0 = HAL_LL_SPI_MASTER_CTLW0_SWRST;
    hal_ll_hw_reg->ctlw0 = control | HAL_LL_SPI_MASTER_CTLW0_SWRST;
    hal_ll_hw_reg->brw = divider;
    if ( map->module_index < hal_ll_spi_master_module_num( SPI_MODULE_4 ) ) {
        // Modulation is only for UART.
        hal_ll_hw_reg->mctlw = 0;
    }
    hal_ll_hw_reg->ctlw0 = control;
    // Pins are switched when the clock already has its idle level.
    hal_ll_spi_master_alternate_functions_set_state( map, true );

    map->hw_actual_speed = clock / divider;
}
// ------------------------------------------------------------------------- END
