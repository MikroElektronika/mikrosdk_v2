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
 * @brief SPI master HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_spi_master.h"
#include "hal_ll_mstpcr.h"
#include "hal_ll_spi_master_pin_map.h"

/*!< @brief Local handle list */
static volatile hal_ll_spi_master_handle_register_t hal_ll_module_state[ SPI_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_spi_master_get_module_state_address ((hal_ll_spi_master_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific register base address */
#define hal_ll_spi_master_get_handle (hal_ll_spi_master_handle_register_t *)(void *)hal_ll_spi_master_get_module_state_address->hal_ll_spi_master_handle
/*!< @brief Helper macro for accessing a register of the module */
#define hal_ll_spi_master_get_reg(_base,_offset) ((volatile uint32_t *)((_base) + (_offset)))
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_spi_master_get_base_from_hal_handle ((hal_ll_spi_master_hw_specifics_map_t *)(void *)((hal_ll_spi_master_handle_register_t *)(void *)\
                                                   (((hal_ll_spi_master_handle_register_t *)(handle))->hal_ll_spi_master_handle))->hal_ll_spi_master_handle)->base
/*!< @brief Helper macro for accessing registers which are not a part of the SPI. */
#define hal_ll_spi_master_reg32(_addr) ((volatile uint32_t *)(_addr))

/*!< @brief SPI_CTRL_REG bit values */
#define HAL_LL_SPI_MASTER_CTRL_ENABLE       (0x07U) // SPI, transmit and receive path.
#define HAL_LL_SPI_MASTER_CTRL_FIFO_RESET   (0x20U)
/*!< @brief SPI_CONFIG_REG values, SPI mode is in bits 0 and 1 */
#define HAL_LL_SPI_MASTER_CONFIG_8_BITS     (0x1CU)
/*!< @brief SPI_CS_CONFIG_REG value, slave is selected with a GPIO pin. Clock doesn't run if no slave is selected */
#define HAL_LL_SPI_MASTER_CS_GPIO           (0x04U)
/*!< @brief SPI_FIFO_STATUS_REG bits */
#define HAL_LL_SPI_MASTER_STATUS_RX_EMPTY   (12U)
#define HAL_LL_SPI_MASTER_STATUS_TX_FULL    (13U)
/*!< @brief Depth of FIFOs, number of bytes which are sent ahead of the received ones */
#define HAL_LL_SPI_MASTER_FIFO_DEPTH        (32U)
/*!< @brief SPI clock is DIVN clock / (2 * (divider + 1)), or DIVN clock without the divider */
#define HAL_LL_SPI_MASTER_DIVIDER_MAX       (0x7EU)
#define HAL_LL_SPI_MASTER_DIVIDER_BYPASS    (0x7FU)
/*!< @brief Limit of the wait for the idle clock, longer than half a period of the slowest clock */
#define HAL_LL_SPI_MASTER_IDLE_TIMEOUT      (1000U)
/*!< @brief Default SPI Master bit-rate if no speed is set */
#define HAL_LL_SPI_MASTER_SPEED_100K        (100000U)

/*!< @brief Register offsets. */
#define HAL_LL_SPI_MASTER_REG_CTRL        (0x00U) // Control.
#define HAL_LL_SPI_MASTER_REG_CONFIG      (0x04U) // Mode and word length.
#define HAL_LL_SPI_MASTER_REG_CLOCK       (0x08U) // Clock divider.
#define HAL_LL_SPI_MASTER_REG_FIFO_CONFIG (0x0CU) // FIFO interrupt levels.
#define HAL_LL_SPI_MASTER_REG_IRQ_MASK    (0x10U) // Interrupt mask.
#define HAL_LL_SPI_MASTER_REG_FIFO_STATUS (0x18U) // FIFO levels and flags.
#define HAL_LL_SPI_MASTER_REG_FIFO_READ   (0x1CU) // Received data.
#define HAL_LL_SPI_MASTER_REG_FIFO_WRITE  (0x20U) // Data to be sent.
#define HAL_LL_SPI_MASTER_REG_CS_CONFIG   (0x24U) // Hardware chip select.

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief SPI Master hw specific error values. */
typedef enum {
    HAL_LL_SPI_MASTER_SUCCESS = 0,
    HAL_LL_SPI_MASTER_WRONG_PINS,
    HAL_LL_SPI_MASTER_MODULE_ERROR,

    HAL_LL_SPI_MASTER_ERROR = (-1)
} hal_ll_spi_master_err_t;

/*!< @brief SPI Master hardware specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    hal_ll_pin_name_t module_index;
    uint8_t clock_enable_bit;
    hal_ll_spi_master_pins_t pins;
    uint8_t dummy_data;
    uint32_t speed;
    uint32_t hw_actual_speed;
    hal_ll_spi_master_mode_t mode;
} hal_ll_spi_master_hw_specifics_map_t;

/*!< @brief SPI Master hardware specific module values. */
typedef struct {
    uint16_t pin_miso;
    uint16_t pin_mosi;
    uint16_t pin_sck;
} hal_ll_spi_pin_id;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief Global handle variables used in functions. */
static volatile hal_ll_spi_master_handle_register_t *low_level_handle;
static hal_ll_spi_master_hw_specifics_map_t *hal_ll_spi_master_hw_specifics_map_local;

/*!< @brief SPI Master hardware specific info. */
static hal_ll_spi_master_hw_specifics_map_t hal_ll_spi_master_hw_specifics_map[ SPI_MODULE_COUNT + 1 ] = {
    #ifdef SPI_MODULE_1
    {HAL_LL_SPI1_MASTER_BASE_ADDR, hal_ll_spi_master_module_num( SPI_MODULE_1 ), HAL_LL_SPI1_CLK_ENABLE_BIT,
     {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, 0,
     HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT},
    #endif
    #ifdef SPI_MODULE_2
    {HAL_LL_SPI2_MASTER_BASE_ADDR, hal_ll_spi_master_module_num( SPI_MODULE_2 ), HAL_LL_SPI2_CLK_ENABLE_BIT,
     {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, 0,
     HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT},
    #endif
    #ifdef SPI_MODULE_3
    {HAL_LL_SPI3_MASTER_BASE_ADDR, hal_ll_spi_master_module_num( SPI_MODULE_3 ), HAL_LL_SPI3_CLK_ENABLE_BIT,
     {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, 0,
     HAL_LL_SPI_MASTER_SPEED_100K, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, 0, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}},
     0, 0, 0, HAL_LL_SPI_MASTER_MODE_DEFAULT}
};

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Check if pins are adequate.
  *
  * Every pin can be connected to every SPI. Pins which are already
  * mapped keep their module, otherwise the first free module is used.
  *
  * @param[in]  sck_pin  - SCK pre-defined pin name.
  * @param[in]  miso_pin - MISO pre-defined pin name.
  * @param[in]  mosi_pin - MOSI pre-defined pin name.
  * @param[in]  *index_list - Index list address.
  * @param[in]  *handle_map - HAL layer handle list.
  * @return hal_ll_pin_name_t Module index based on pins.
  */
static hal_ll_pin_name_t hal_ll_spi_master_check_pins( hal_ll_pin_name_t sck_pin,
                                                       hal_ll_pin_name_t miso_pin,
                                                       hal_ll_pin_name_t mosi_pin,
                                                       hal_ll_spi_pin_id *index_list,
                                                       const hal_ll_spi_master_handle_register_t *handle_map );

/**
  * @brief  Get local hardware specific map.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_spi_master_hw_specifics_map_t Map address.
  */
static hal_ll_spi_master_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Full SPI Master module initialization procedure.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_t *map );

/**
  * @brief  Calculate clock divider.
  *
  * Uses the highest clock which isn't above the requested one. The lowest
  * possible clock is used if the requested one is lower.
  *
  * @param[in]  *map - Object specific context handler.
  * @return uint32_t Clock register value.
  */
static uint32_t hal_ll_spi_master_calculate_speed( hal_ll_spi_master_hw_specifics_map_t *map );

/**
  * @brief  Wait until the clock is idle.
  *
  * In modes 0 and 2 the last bit is received half a period before the last
  * edge of the clock, and there is no flag for that edge, so the level of
  * the clock pin is checked. Chip select may change only after that.
  *
  * @param  map - Object specific context handler.
  * @return none
  */
static void hal_ll_spi_master_wait_idle_clock( const hal_ll_spi_master_hw_specifics_map_t *map );

/**
  * @brief  Perform a simultaneous write and read on the SPI Master bus.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *write_data_buffer - Data to be sent, dummy data is used if NULL.
  * @param[out] *read_data_buffer - Received data, discarded if NULL.
  * @param[in]  data_length - Number of bytes to be transferred.
  * @return None.
  */
static void hal_ll_spi_master_transfer_bare_metal( const hal_ll_spi_master_hw_specifics_map_t *map,
                                                   const uint8_t *write_data_buffer,
                                                   uint8_t *read_data_buffer,
                                                   size_t data_length );

/**
  * @brief  Sets SPI Master pin alternate function state.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  hal_ll_state - Init/De-init
  * @return None.
  */
static void hal_ll_spi_master_alternate_functions_set_state( const hal_ll_spi_master_hw_specifics_map_t *map,
                                                             bool hal_ll_state );

/**
 * @brief  Maps new-found module specific values.
 *
 * @param[in]  module_index SPI HW module index -- 0,1,2...
 * @param[in]  *index_list  Array with SCK, MISO and MOSI map index values
 * @return  None
 */
static void hal_ll_spi_master_map_pins( uint8_t module_index, const hal_ll_spi_pin_id *index_list );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_spi_master_register_handle( hal_ll_pin_name_t sck, hal_ll_pin_name_t miso, hal_ll_pin_name_t mosi,
                                                hal_ll_spi_master_handle_register_t *handle_map,
                                                uint8_t *hal_module_id ) {
    hal_ll_spi_pin_id index_list[ SPI_MODULE_COUNT ] = { 0 };
    hal_ll_pin_name_t pin_check_result = hal_ll_spi_master_check_pins( sck, miso, mosi, index_list, handle_map );

    // Check user-defined pins.
    if ( HAL_LL_PIN_NC == pin_check_result ) {
        return HAL_LL_SPI_MASTER_WRONG_PINS;
    }

    if ( ( hal_ll_spi_master_hw_specifics_map[ pin_check_result ].pins.sck.pin_name != sck ) ||
         ( hal_ll_spi_master_hw_specifics_map[ pin_check_result ].pins.miso.pin_name != miso ) ||
         ( hal_ll_spi_master_hw_specifics_map[ pin_check_result ].pins.mosi.pin_name != mosi ) ) {
        hal_ll_spi_master_alternate_functions_set_state( &hal_ll_spi_master_hw_specifics_map[ pin_check_result ], false );

        hal_ll_spi_master_map_pins( pin_check_result, index_list );

        hal_ll_spi_master_alternate_functions_set_state( &hal_ll_spi_master_hw_specifics_map[ pin_check_result ], true );

        handle_map[ pin_check_result ].init_ll_state = false;
    }

    // Return id of the SPI module that is going to be used.
    *hal_module_id = pin_check_result;

    // Insert current module into hal_ll_module_state map.
    hal_ll_module_state[ pin_check_result ].hal_ll_spi_master_handle =
            ( handle_t * )( void * )&hal_ll_spi_master_hw_specifics_map[ pin_check_result ].base;

    // Return the same info about module one level up ( into the HAL level ).
    handle_map[ pin_check_result ].hal_ll_spi_master_handle =
            ( handle_t * )( void * )&hal_ll_module_state[ pin_check_result ].hal_ll_spi_master_handle;

    return HAL_LL_SPI_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_spi( handle_t *handle ) {
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );
    hal_ll_spi_master_handle_register_t *hal_handle = ( hal_ll_spi_master_handle_register_t * )*handle;
    uint8_t pin_check_result = hal_ll_spi_master_hw_specifics_map_local->module_index;

    if ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) {
        return HAL_LL_SPI_MASTER_MODULE_ERROR;
    }

    hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_local );

    hal_ll_module_state[ pin_check_result ].hal_ll_spi_master_handle =
            ( handle_t * )( void * )&hal_ll_spi_master_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_SPI_MASTER_SUCCESS;
}

void hal_ll_spi_master_set_default_write_data( const handle_t *handle, uint8_t dummy_data ) {
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_spi_master_hw_specifics_map_local->base ) {
        hal_ll_spi_master_hw_specifics_map_local->dummy_data = dummy_data;
    }
}

hal_ll_err_t hal_ll_spi_master_write( const handle_t *handle, const uint8_t *write_data_buffer, size_t length_data ) {
    return hal_ll_spi_master_transfer( handle, write_data_buffer, NULL, length_data );
}

hal_ll_err_t hal_ll_spi_master_read( const handle_t *handle, uint8_t *read_data_buffer, size_t length_data ) {
    return hal_ll_spi_master_transfer( handle, NULL, read_data_buffer, length_data );
}

hal_ll_err_t hal_ll_spi_master_write_then_read( const handle_t *handle,
                                                const uint8_t *write_data_buffer,
                                                size_t length_write_data,
                                                uint8_t *read_data_buffer,
                                                size_t length_read_data ) {
    hal_ll_err_t status = hal_ll_spi_master_transfer( handle, write_data_buffer, NULL, length_write_data );

    if ( ( hal_ll_err_t )HAL_LL_SPI_MASTER_SUCCESS != status ) {
        return status;
    }

    return hal_ll_spi_master_transfer( handle, NULL, read_data_buffer, length_read_data );
}

hal_ll_err_t hal_ll_spi_master_transfer( const handle_t *handle,
                                         const uint8_t *write_data_buffer,
                                         uint8_t *read_data_buffer,
                                         size_t data_length ) {
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) || ( 0U == data_length ) ) {
        return HAL_LL_SPI_MASTER_MODULE_ERROR;
    }

    hal_ll_spi_master_transfer_bare_metal( hal_ll_spi_master_hw_specifics_map_local,
                                           write_data_buffer, read_data_buffer, data_length );

    return HAL_LL_SPI_MASTER_SUCCESS;
}

uint32_t hal_ll_spi_master_set_speed( handle_t *handle, uint32_t speed ) {
    low_level_handle = hal_ll_spi_master_get_handle;
    hal_ll_spi_master_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_spi_master_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) || ( 0U == speed ) ) {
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

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_spi_master_hw_specifics_map_local->base ) || ( mode > HAL_LL_SPI_MASTER_MODE_3 ) ) {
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

    if ( HAL_LL_MODULE_ERROR != hal_ll_spi_master_hw_specifics_map_local->base ) {
        hal_ll_spi_master_hw_specifics_map_t *map = hal_ll_spi_master_hw_specifics_map_local;

        low_level_handle->hal_ll_spi_master_handle = NULL;
        low_level_handle->hal_drv_spi_master_handle = NULL;
        low_level_handle->init_ll_state = false;

        write_reg( hal_ll_spi_master_reg32( HAL_LL_CRG_COM_SET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );
        write_reg( hal_ll_spi_master_get_reg( map->base, HAL_LL_SPI_MASTER_REG_CTRL ), HAL_LL_SPI_MASTER_CTRL_FIFO_RESET );
        hal_ll_spi_master_alternate_functions_set_state( map, false );
        write_reg( hal_ll_spi_master_reg32( HAL_LL_CRG_COM_RESET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );

        map->mode = HAL_LL_SPI_MASTER_MODE_DEFAULT;
        map->speed = HAL_LL_SPI_MASTER_SPEED_100K;
        map->dummy_data = 0;
        map->hw_actual_speed = 0;
        map->pins.sck.pin_name = HAL_LL_PIN_NC;
        map->pins.miso.pin_name = HAL_LL_PIN_NC;
        map->pins.mosi.pin_name = HAL_LL_PIN_NC;
        map->pins.sck.pin_af = 0;
        map->pins.miso.pin_af = 0;
        map->pins.mosi.pin_af = 0;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static void hal_ll_spi_master_wait_idle_clock( const hal_ll_spi_master_hw_specifics_map_t *map ) {
    const volatile uint32_t *port_input = hal_ll_spi_master_reg32( hal_ll_gpio_port_base( hal_ll_gpio_port_index( map->pins.sck.pin_name ) ) );
    uint32_t clock_mask = hal_ll_gpio_pin_mask( map->pins.sck.pin_name );
    uint32_t idle_level = ( map->mode >= HAL_LL_SPI_MASTER_MODE_2 ) ? clock_mask : 0U;
    uint32_t time_counter = HAL_LL_SPI_MASTER_IDLE_TIMEOUT;

    while ( ( idle_level != ( read_reg( port_input ) & clock_mask ) ) && ( 0U != time_counter ) ) {
        time_counter--;
    }
}

static void hal_ll_spi_master_transfer_bare_metal( const hal_ll_spi_master_hw_specifics_map_t *map,
                                                   const uint8_t *write_data_buffer,
                                                   uint8_t *read_data_buffer,
                                                   size_t data_length ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    size_t written = 0;
    size_t received = 0;

    // Every sent byte is received too, so the transfer is over once all of them are received.
    while ( received < data_length ) {
        uint32_t status = read_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_FIFO_STATUS ) );

        if ( 0U == ( status & ( 1UL << HAL_LL_SPI_MASTER_STATUS_RX_EMPTY ) ) ) {
            uint8_t read_data = ( uint8_t )read_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_FIFO_READ ) );

            if ( NULL != read_data_buffer ) {
                read_data_buffer[ received ] = read_data;
            }
            received++;
        }

        if ( ( written < data_length ) && ( ( written - received ) < HAL_LL_SPI_MASTER_FIFO_DEPTH ) &&
             ( 0U == ( status & ( 1UL << HAL_LL_SPI_MASTER_STATUS_TX_FULL ) ) ) ) {
            write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_FIFO_WRITE ), ( NULL != write_data_buffer ) ? write_data_buffer[ written ] : map->dummy_data );
            written++;
        }
    }

    hal_ll_spi_master_wait_idle_clock( map );
}

static hal_ll_pin_name_t hal_ll_spi_master_check_pins( hal_ll_pin_name_t sck_pin,
                                                       hal_ll_pin_name_t miso_pin,
                                                       hal_ll_pin_name_t mosi_pin,
                                                       hal_ll_spi_pin_id *index_list,
                                                       const hal_ll_spi_master_handle_register_t *handle_map ) {
    static const uint16_t sck_map_size = ( sizeof( hal_ll_spi_master_sck_map ) / sizeof( hal_ll_spi_master_pin_map_t ) );
    static const uint16_t miso_map_size = ( sizeof( hal_ll_spi_master_miso_map ) / sizeof( hal_ll_spi_master_pin_map_t ) );
    static const uint16_t mosi_map_size = ( sizeof( hal_ll_spi_master_mosi_map ) / sizeof( hal_ll_spi_master_pin_map_t ) );
    hal_ll_pin_name_t hal_ll_module_id = HAL_LL_PIN_NC;

    if ( ( HAL_LL_PIN_NC == sck_pin ) || ( HAL_LL_PIN_NC == miso_pin ) || ( HAL_LL_PIN_NC == mosi_pin ) ||
         ( sck_pin == miso_pin ) || ( sck_pin == mosi_pin ) || ( miso_pin == mosi_pin ) ) {
        return HAL_LL_PIN_NC;
    }

    // Pins which are opened again keep their module, otherwise they would be taken away from it.
    for ( uint8_t i = 0; i < ( uint8_t )SPI_MODULE_COUNT; i++ ) {
        if ( ( hal_ll_spi_master_hw_specifics_map[ i ].pins.sck.pin_name == sck_pin ) &&
             ( hal_ll_spi_master_hw_specifics_map[ i ].pins.miso.pin_name == miso_pin ) &&
             ( hal_ll_spi_master_hw_specifics_map[ i ].pins.mosi.pin_name == mosi_pin ) ) {
            return i;
        }
    }

    for ( uint16_t sck_index = 0; sck_index < sck_map_size; sck_index++ ) {
        uint8_t module_index = hal_ll_spi_master_sck_map[ sck_index ].module_index;

        if ( hal_ll_spi_master_sck_map[ sck_index ].pin == sck_pin ) {
            bool is_miso_found = false;
            bool is_mosi_found = false;

            for ( uint16_t miso_index = 0; miso_index < miso_map_size; miso_index++ ) {
                if ( ( hal_ll_spi_master_miso_map[ miso_index ].pin == miso_pin ) &&
                     ( hal_ll_spi_master_miso_map[ miso_index ].module_index == module_index ) ) {
                    index_list[ module_index ].pin_miso = miso_index;
                    is_miso_found = true;
                }
            }

            for ( uint16_t mosi_index = 0; mosi_index < mosi_map_size; mosi_index++ ) {
                if ( ( hal_ll_spi_master_mosi_map[ mosi_index ].pin == mosi_pin ) &&
                     ( hal_ll_spi_master_mosi_map[ mosi_index ].module_index == module_index ) ) {
                    index_list[ module_index ].pin_mosi = mosi_index;
                    is_mosi_found = true;
                }
            }

            if ( is_miso_found && is_mosi_found ) {
                index_list[ module_index ].pin_sck = sck_index;
                hal_ll_module_id = module_index;

                // Check if module is taken.
                if ( NULL == handle_map[ module_index ].hal_drv_spi_master_handle ) {
                    return hal_ll_module_id;
                }
            }
        }
    }

    // All modules are taken, the last one is used again.
    return hal_ll_module_id;
}

static hal_ll_spi_master_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = SPI_MODULE_COUNT;
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_spi_master_get_base_from_hal_handle;

    while ( 0U != hal_ll_module_count ) {
        hal_ll_module_count--;
        if ( base == hal_ll_spi_master_hw_specifics_map[ hal_ll_module_count ].base ) {
            return &hal_ll_spi_master_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_spi_master_hw_specifics_map[ SPI_MODULE_COUNT ];
}

static void hal_ll_spi_master_map_pins( uint8_t module_index, const hal_ll_spi_pin_id *index_list ) {
    hal_ll_spi_master_pins_t *pins = &hal_ll_spi_master_hw_specifics_map[ module_index ].pins;

    pins->sck.pin_name = hal_ll_spi_master_sck_map[ index_list[ module_index ].pin_sck ].pin;
    pins->miso.pin_name = hal_ll_spi_master_miso_map[ index_list[ module_index ].pin_miso ].pin;
    pins->mosi.pin_name = hal_ll_spi_master_mosi_map[ index_list[ module_index ].pin_mosi ].pin;
    pins->sck.pin_af = hal_ll_spi_master_sck_map[ index_list[ module_index ].pin_sck ].af;
    pins->miso.pin_af = hal_ll_spi_master_miso_map[ index_list[ module_index ].pin_miso ].af;
    pins->mosi.pin_af = hal_ll_spi_master_mosi_map[ index_list[ module_index ].pin_mosi ].af;
}

static void hal_ll_spi_master_alternate_functions_set_state( const hal_ll_spi_master_hw_specifics_map_t *map,
                                                             bool hal_ll_state ) {
    module_struct module;

    if ( ( HAL_LL_PIN_NC != map->pins.sck.pin_name ) &&
         ( HAL_LL_PIN_NC != map->pins.miso.pin_name ) &&
         ( HAL_LL_PIN_NC != map->pins.mosi.pin_name ) ) {
        module.pins[ 0 ] = VALUE( map->pins.sck.pin_name, map->pins.sck.pin_af );
        module.pins[ 1 ] = VALUE( map->pins.miso.pin_name, map->pins.miso.pin_af );
        module.pins[ 2 ] = VALUE( map->pins.mosi.pin_name, map->pins.mosi.pin_af );
        module.pins[ 3 ] = GPIO_MODULE_STRUCT_END;

        // Direction of the MOSI pin is controlled by the SPI, it must not be configured as an output.
        module.configs[ 0 ] = GPIO_CFG_DIGITAL_OUTPUT;
        module.configs[ 1 ] = GPIO_CFG_DIGITAL_INPUT;
        module.configs[ 2 ] = GPIO_CFG_DIGITAL_INPUT;
        module.configs[ 3 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static uint32_t hal_ll_spi_master_calculate_speed( hal_ll_spi_master_hw_specifics_map_t *map ) {
    uint32_t divider;

    if ( map->speed >= HAL_LL_DIVN_CLOCK_HZ ) {
        // Divider is bypassed.
        map->hw_actual_speed = HAL_LL_DIVN_CLOCK_HZ;
        return HAL_LL_SPI_MASTER_DIVIDER_BYPASS;
    }

    // Rounded up, so the clock isn't faster than requested.
    divider = ( ( HAL_LL_DIVN_CLOCK_HZ + ( ( 2U * map->speed ) - 1U ) ) / ( 2U * map->speed ) ) - 1U;
    if ( divider > HAL_LL_SPI_MASTER_DIVIDER_MAX ) {
        divider = HAL_LL_SPI_MASTER_DIVIDER_MAX;
    }

    map->hw_actual_speed = HAL_LL_DIVN_CLOCK_HZ / ( 2U * ( divider + 1U ) );

    return divider;
}

static void hal_ll_spi_master_init( hal_ll_spi_master_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;

    write_reg( hal_ll_spi_master_reg32( HAL_LL_CRG_COM_SET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );

    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_CTRL ), HAL_LL_SPI_MASTER_CTRL_FIFO_RESET );
    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_CONFIG ), HAL_LL_SPI_MASTER_CONFIG_8_BITS | ( uint32_t )map->mode );
    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_CLOCK ), hal_ll_spi_master_calculate_speed( map ) );
    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_FIFO_CONFIG ), 0 );
    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_IRQ_MASK ), 0 );
    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_CS_CONFIG ), HAL_LL_SPI_MASTER_CS_GPIO );
    write_reg( hal_ll_spi_master_get_reg( hal_ll_hw_reg, HAL_LL_SPI_MASTER_REG_CTRL ), HAL_LL_SPI_MASTER_CTRL_ENABLE );

    hal_ll_spi_master_alternate_functions_set_state( map, true );
}

// ------------------------------------------------------------------------- END
