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
#include "delays.h"

/*!< @brief Local handle list */
static volatile hal_ll_i2c_master_handle_register_t hal_ll_module_state[ I2C_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address */
#define hal_ll_i2c_get_module_state_address ((hal_ll_i2c_master_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific register base address, first register address */
#define hal_ll_i2c_get_handle (hal_ll_i2c_master_handle_register_t *)(void *)hal_ll_i2c_get_module_state_address->hal_ll_i2c_master_handle
/*!< @brief Helper macro for accessing a register of the module */
#define hal_ll_i2c_get_reg(_base,_offset) ((volatile uint32_t *)((_base) + (_offset)))
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle */
#define hal_ll_i2c_get_base_from_hal_handle ((hal_ll_i2c_hw_specifics_map_t *)(void *)((hal_ll_i2c_master_handle_register_t *)(void *)\
                                            (((hal_ll_i2c_master_handle_register_t *)(handle))->hal_ll_i2c_master_handle))->hal_ll_i2c_master_handle)->base
/*!< @brief Helper macro for accessing registers which are not a part of the I2C. */
#define hal_ll_i2c_reg32(_addr) ((volatile uint32_t *)(_addr))

/*!< @brief Bit rates */
#define HAL_LL_I2C_MASTER_SPEED_100K        (100000U)
#define HAL_LL_I2C_MASTER_SPEED_400K        (400000U)
#define HAL_LL_I2C_MASTER_SPEED_1M          (1000000U)

/*!< @brief I2C_CON_REG values: master, restart enabled, slave disabled, bus is held while the receive FIFO is full. */
#define HAL_LL_I2C_CON_MASTER               (0x261U)
#define HAL_LL_I2C_CON_SPEED_STANDARD       (0x002U)
#define HAL_LL_I2C_CON_SPEED_FAST           (0x004U)
/*!< @brief I2C_DATA_CMD_REG bits */
#define HAL_LL_I2C_DATA_CMD_READ            (0x100U)
#define HAL_LL_I2C_DATA_CMD_STOP            (0x200U)
#define HAL_LL_I2C_DATA_CMD_RESTART         (0x400U)
/*!< @brief I2C_RAW_INTR_STAT_REG bits */
#define HAL_LL_I2C_RAW_INTR_TX_ABRT         (6U)
/*!< @brief I2C_ENABLE_REG and I2C_ENABLE_STATUS_REG bits */
#define HAL_LL_I2C_ENABLE_EN                (0U)
#define HAL_LL_I2C_ENABLE_ABORT             (1U)
/*!< @brief I2C_STATUS_REG bits */
#define HAL_LL_I2C_STATUS_TFNF              (1U)
#define HAL_LL_I2C_STATUS_TFE               (2U)
#define HAL_LL_I2C_STATUS_RFNE              (3U)
#define HAL_LL_I2C_STATUS_MST_ACTIVITY      (5U)
/*!< @brief I2C_TX_ABRT_SOURCE_REG bits */
#define HAL_LL_I2C_ABRT_NACK_MASK           (0x000FU) // Address or data wasn't acknowledged.
#define HAL_LL_I2C_ABRT_ARB_LOST            (12U)

/*!< @brief Number of read commands which are sent ahead of the received data */
#define HAL_LL_I2C_READ_AHEAD_MAX           (16U)
/*!< @brief Clocks needed by a slave to finish a byte and release SDA */
#define HAL_LL_I2C_RECOVERY_CLOCKS          (9U)
#define HAL_LL_I2C_DEFAULT_PASS_COUNT       (10000U)

/**
 * @brief I2C clock is the 32 MHz DIVN clock, whatever the system clock is.
 * SCL is high for ( HCNT + SPKLEN + 7 ) and low for ( LCNT + 1 ) clocks. Rise and
 * fall time of the bus are added to it, count values leave place for them.
 */
#define HAL_LL_I2C_100K_HCNT                (141U) // 4.7us high, 5.0us low
#define HAL_LL_I2C_100K_LCNT                (159U)
#define HAL_LL_I2C_400K_HCNT                (21U)  // 0.94us high, 1.38us low
#define HAL_LL_I2C_400K_LCNT                (43U)
#define HAL_LL_I2C_1M_HCNT                  (7U)   // 0.47us high, 0.50us low
#define HAL_LL_I2C_1M_LCNT                  (15U)
#define HAL_LL_I2C_SPIKE_LENGTH             (2U)   // 62.5ns spikes are filtered up to 400 kHz
#define HAL_LL_I2C_1M_SPIKE_LENGTH          (1U)
#define HAL_LL_I2C_SDA_HOLD                 (10U)  // 0.3us
#define HAL_LL_I2C_1M_SDA_HOLD              (3U)   // 0.1us

/*!< @brief Register offsets. */
#define HAL_LL_I2C_REG_CON            (0x00U) // Control.
#define HAL_LL_I2C_REG_TAR            (0x04U) // Target address.
#define HAL_LL_I2C_REG_DATA_CMD       (0x10U) // Data and command.
#define HAL_LL_I2C_REG_SS_SCL_HCNT    (0x14U) // Standard mode high count.
#define HAL_LL_I2C_REG_SS_SCL_LCNT    (0x18U) // Standard mode low count.
#define HAL_LL_I2C_REG_FS_SCL_HCNT    (0x1CU) // Fast mode high count.
#define HAL_LL_I2C_REG_FS_SCL_LCNT    (0x20U) // Fast mode low count.
#define HAL_LL_I2C_REG_INTR_MASK      (0x30U) // Interrupt mask.
#define HAL_LL_I2C_REG_RAW_INTR_STAT  (0x34U) // Raw interrupt status.
#define HAL_LL_I2C_REG_RX_TL          (0x38U) // Receive FIFO threshold.
#define HAL_LL_I2C_REG_TX_TL          (0x3CU) // Transmit FIFO threshold.
#define HAL_LL_I2C_REG_CLR_INTR       (0x40U) // Clear all interrupts.
#define HAL_LL_I2C_REG_CLR_TX_ABRT    (0x54U) // Clear abort.
#define HAL_LL_I2C_REG_ENABLE         (0x6CU) // Enable.
#define HAL_LL_I2C_REG_STATUS         (0x70U) // Status.
#define HAL_LL_I2C_REG_SDA_HOLD       (0x7CU) // SDA hold time.
#define HAL_LL_I2C_REG_TX_ABRT_SOURCE (0x80U) // Abort source.
#define HAL_LL_I2C_REG_ENABLE_STATUS  (0x9CU) // Enable status.
#define HAL_LL_I2C_REG_FS_SPKLEN      (0xA0U) // Spike suppression limit.

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief I2C Master hw specific error values */
typedef enum {
    HAL_LL_I2C_MASTER_SUCCESS = 0,
    HAL_LL_I2C_MASTER_WRONG_PINS,
    HAL_LL_I2C_MASTER_MODULE_ERROR,

    HAL_LL_I2C_MASTER_ERROR = (-1)
} hal_ll_i2c_master_err_t;

/*!< @brief I2C Master hw specific timeout and bus error values */
typedef enum {
    HAL_LL_I2C_MASTER_TIMEOUT_START = 1300,
    HAL_LL_I2C_MASTER_TIMEOUT_STOP,
    HAL_LL_I2C_MASTER_TIMEOUT_WRITE,
    HAL_LL_I2C_MASTER_TIMEOUT_READ,
    HAL_LL_I2C_MASTER_ARBITRATION_LOST,
    HAL_LL_I2C_MASTER_TIMEOUT_INIT,
    HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE,
    HAL_LL_I2C_MASTER_NACK
} hal_ll_i2c_master_timeout_t;

/*!< @brief Enum containing predefined module standard speed values */
typedef enum {
    HAL_LL_I2C_MASTER_SPEED_STANDARD = 0,
    HAL_LL_I2C_MASTER_SPEED_FULL,
    HAL_LL_I2C_MASTER_SPEED_FAST
} hal_ll_i2c_master_speed_t;

/*!< @brief I2C hw specific structure */
typedef struct {
    hal_ll_base_addr_t base;
    hal_ll_pin_name_t module_index;
    uint8_t clock_enable_bit;
    uint8_t clock_select_bit;
    hal_ll_i2c_pins_t pins;
    uint32_t speed;
    uint8_t address;
    uint16_t timeout;
} hal_ll_i2c_hw_specifics_map_t;

/*!< @brief I2C hw specific module values */
typedef struct {
    uint16_t pin_scl;
    uint16_t pin_sda;
} hal_ll_i2c_pin_id;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief I2C hardware specific info */
static hal_ll_i2c_hw_specifics_map_t hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT + 1 ] = {
    #ifdef I2C_MODULE_1
    {HAL_LL_I2C1_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_1 ), HAL_LL_I2C1_CLK_ENABLE_BIT, HAL_LL_I2C1_CLK_SEL_BIT,
     {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT},
    #endif
    #ifdef I2C_MODULE_2
    {HAL_LL_I2C2_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_2 ), HAL_LL_I2C2_CLK_ENABLE_BIT, HAL_LL_I2C2_CLK_SEL_BIT,
     {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT},
    #endif
    #ifdef I2C_MODULE_3
    {HAL_LL_I2C3_BASE_ADDR, hal_ll_i2c_module_num( I2C_MODULE_3 ), HAL_LL_I2C3_CLK_ENABLE_BIT, HAL_LL_I2C3_CLK_SEL_BIT,
     {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, HAL_LL_I2C_MASTER_SPEED_100K, 0, HAL_LL_I2C_DEFAULT_PASS_COUNT},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, 0, 0, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, 0, 0, 0}
};

/*!< @brief Global handle variables used in functions */
static volatile hal_ll_i2c_master_handle_register_t *low_level_handle;
static hal_ll_i2c_hw_specifics_map_t *hal_ll_i2c_hw_specifics_map_local;

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Full I2C module initialization procedure.
  *
  * @param[in]  *map - Object specific context handler.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_i2c_init( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Sets I2C pin alternate function state.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  hal_ll_state - Init/De-init
  * @return  None
  */
static void hal_ll_i2c_master_alternate_functions_set_state( const hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Get local hardware specific map.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_i2c_hw_specifics_map_t Map address.
  */
static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Check if pins are adequate.
  *
  * Every pin can be connected to every I2C. Pins which are already
  * mapped keep their module, otherwise the first free module is used.
  *
  * @param[in]  scl - SCL pre-defined pin name.
  * @param[in]  sda - SDA pre-defined pin name.
  * @param[in]  *index_list - Index list address
  * @param[in]  *handle_map - HAL layer handle list.
  * @return hal_ll_pin_name_t Module index based on pins.
  */
static hal_ll_pin_name_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl,
                                                       hal_ll_pin_name_t sda,
                                                       hal_ll_i2c_pin_id *index_list,
                                                       const hal_ll_i2c_master_handle_register_t *handle_map );

/**
 * @brief  Maps new-found module specific values.
 *
 * @param[in]  module_index I2C HW module index -- 0,1,2...
 * @param[in]  *index_list  Array with SCL and SDA map index values
 * @return  None
 */
static void hal_ll_i2c_master_map_pins( uint8_t module_index, const hal_ll_i2c_pin_id *index_list );

/**
  * @brief  Get adequate I2C bit-rate value.
  *
  * @param[in]  bit_rate - One of hal_ll_i2c_master_speed_t values or bit rate in Hz.
  * @return uint32_t 100000, 400000 or 1000000.
  */
static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate );

/**
  * @brief  Disable I2C and wait until it is inactive.
  *
  * Settings and target address can only be changed while it is disabled.
  *
  * @param[in]  *map - Object specific context handler.
  * @return bool True if I2C is disabled.
  */
static bool hal_ll_i2c_master_disable( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Check if both bus lines are high.
  *
  * @param[in]  *map - Object specific context handler.
  * @return bool True if the bus is free.
  */
static bool hal_ll_i2c_master_is_bus_free( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Wait until the bus is free.
  *
  * Bus is recovered if a line is still held low after the timeout.
  *
  * @param[in]  *map - Object specific context handler.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Release a bus which is held by a slave.
  *
  * Slave which was interrupted in the middle of a byte holds SDA low until
  * it gets the remaining clocks, so they are generated followed by a stop.
  *
  * @param[in]  *map - Object specific context handler.
  * @return None
  */
static void hal_ll_i2c_master_bus_recovery( const hal_ll_i2c_hw_specifics_map_t *map );

/**
  * @brief  Perform a write, a read or a write followed by a read.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *write_data_buf - Data to be written.
  * @param[in]  len_write_data - Number of data to be written.
  * @param[in]  *read_data_buf - Pointer to data buffer.
  * @param[in]  len_read_data - Number of data to be read.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_i2c_master_transfer( const hal_ll_i2c_hw_specifics_map_t *map,
                                                const uint8_t *write_data_buf, size_t len_write_data,
                                                uint8_t *read_data_buf, size_t len_read_data );

/**
  * @brief  Move data between buffers and FIFOs until all of it is transferred.
  *
  * @param[in]  *map - Object specific context handler.
  * @param[in]  *write_data_buf - Data to be written.
  * @param[in]  len_write_data - Number of data to be written.
  * @param[in]  *read_data_buf - Pointer to data buffer.
  * @param[in]  len_read_data - Number of data to be read.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_i2c_master_exchange( const hal_ll_i2c_hw_specifics_map_t *map,
                                                const uint8_t *write_data_buf, size_t len_write_data,
                                                uint8_t *read_data_buf, size_t len_read_data );

/**
  * @brief  Wait until the stop condition is finished.
  *
  * @param[in]  *map - Object specific context handler.
  * @return hal_ll_err_t Module specific values.
  */
static hal_ll_err_t hal_ll_i2c_master_wait_for_stop( const hal_ll_i2c_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_i2c_master_register_handle( hal_ll_pin_name_t scl,
                                                hal_ll_pin_name_t sda,
                                                hal_ll_i2c_master_handle_register_t *handle_map,
                                                uint8_t *hal_module_id ) {
    hal_ll_i2c_pin_id index_list[ I2C_MODULE_COUNT ] = { 0 };
    hal_ll_pin_name_t pin_check_result = hal_ll_i2c_master_check_pins( scl, sda, index_list, handle_map );

    // Check if pins are valid
    if ( HAL_LL_PIN_NC == pin_check_result ) {
        return HAL_LL_I2C_MASTER_WRONG_PINS;
    }

    if ( ( hal_ll_i2c_hw_specifics_map[ pin_check_result ].pins.pin_scl.pin_name != scl ) ||
         ( hal_ll_i2c_hw_specifics_map[ pin_check_result ].pins.pin_sda.pin_name != sda ) ) {
        hal_ll_i2c_master_alternate_functions_set_state( &hal_ll_i2c_hw_specifics_map[ pin_check_result ], false );

        hal_ll_i2c_master_map_pins( pin_check_result, index_list );

        hal_ll_i2c_master_alternate_functions_set_state( &hal_ll_i2c_hw_specifics_map[ pin_check_result ], true );

        handle_map[ pin_check_result ].init_ll_state = false;
    }

    *hal_module_id = pin_check_result;

    hal_ll_module_state[ pin_check_result ].hal_ll_i2c_master_handle =
            ( handle_t * )( void * )&hal_ll_i2c_hw_specifics_map[ pin_check_result ].base;

    handle_map[ pin_check_result ].hal_ll_i2c_master_handle =
            ( handle_t * )( void * )&hal_ll_module_state[ pin_check_result ].hal_ll_i2c_master_handle;

    return HAL_LL_I2C_MASTER_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_i2c( handle_t *handle ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );
    hal_ll_i2c_master_handle_register_t *hal_handle = ( hal_ll_i2c_master_handle_register_t * )*handle;
    uint8_t pin_check_result = hal_ll_i2c_hw_specifics_map_local->module_index;
    hal_ll_err_t status;

    if ( HAL_LL_MODULE_ERROR == hal_ll_i2c_hw_specifics_map_local->base ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }

    status = hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local );
    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return status;
    }

    hal_ll_module_state[ pin_check_result ].hal_ll_i2c_master_handle =
            ( handle_t * )( void * )&hal_ll_i2c_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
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

    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != hal_ll_i2c_init( hal_ll_i2c_hw_specifics_map_local ) ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_INIT;
    }

    low_level_handle->init_ll_state = true;

    return ( hal_ll_err_t )hal_ll_i2c_hw_specifics_map_local->speed;
}

void hal_ll_i2c_master_set_timeout( const handle_t *handle, uint16_t timeout ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_local->timeout = timeout;
    }
}

void hal_ll_i2c_master_set_slave_address( const handle_t *handle, uint8_t addr ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_local->address = addr;
    }
}

hal_ll_err_t hal_ll_i2c_master_read( const handle_t *handle, uint8_t *read_data_buf, size_t len_read_data ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    return hal_ll_i2c_master_transfer( hal_ll_i2c_hw_specifics_map_local, NULL, 0, read_data_buf, len_read_data );
}

hal_ll_err_t hal_ll_i2c_master_write( const handle_t *handle, const uint8_t *write_data_buf, size_t len_write_data ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    return hal_ll_i2c_master_transfer( hal_ll_i2c_hw_specifics_map_local, write_data_buf, len_write_data, NULL, 0 );
}

hal_ll_err_t hal_ll_i2c_master_write_then_read( const handle_t *handle,
                                                const uint8_t *write_data_buf,
                                                size_t len_write_data,
                                                uint8_t *read_data_buf,
                                                size_t len_read_data ) {
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    return hal_ll_i2c_master_transfer( hal_ll_i2c_hw_specifics_map_local,
                                       write_data_buf, len_write_data, read_data_buf, len_read_data );
}

void hal_ll_i2c_master_close( handle_t *handle ) {
    low_level_handle = hal_ll_i2c_get_handle;
    hal_ll_i2c_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_i2c_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_i2c_hw_specifics_map_local->base ) {
        hal_ll_i2c_hw_specifics_map_t *map = hal_ll_i2c_hw_specifics_map_local;

        low_level_handle->hal_ll_i2c_master_handle = NULL;
        low_level_handle->hal_drv_i2c_master_handle = NULL;
        low_level_handle->init_ll_state = false;

        write_reg( hal_ll_i2c_reg32( HAL_LL_CRG_COM_SET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );
        ( void )hal_ll_i2c_master_disable( map );
        hal_ll_i2c_master_alternate_functions_set_state( map, false );
        write_reg( hal_ll_i2c_reg32( HAL_LL_CRG_COM_RESET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );

        map->address = 0;
        map->timeout = HAL_LL_I2C_DEFAULT_PASS_COUNT;
        map->speed = HAL_LL_I2C_MASTER_SPEED_100K;
        map->pins.pin_scl.pin_name = HAL_LL_PIN_NC;
        map->pins.pin_sda.pin_name = HAL_LL_PIN_NC;
        map->pins.pin_scl.pin_af = 0;
        map->pins.pin_sda.pin_af = 0;
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_err_t hal_ll_i2c_master_transfer( const hal_ll_i2c_hw_specifics_map_t *map,
                                                const uint8_t *write_data_buf, size_t len_write_data,
                                                uint8_t *read_data_buf, size_t len_read_data ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    hal_ll_err_t status;

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return HAL_LL_I2C_MASTER_MODULE_ERROR;
    }

    // Every transfer starts with empty FIFOs and without old errors.
    if ( !hal_ll_i2c_master_disable( map ) ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
    }

    status = hal_ll_i2c_master_wait_for_idle( map );
    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != status ) {
        return status;
    }

    write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_TAR ), map->address );
    write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_ENABLE ), 1UL << HAL_LL_I2C_ENABLE_EN );
    ( void )read_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_CLR_INTR ) );

    status = hal_ll_i2c_master_exchange( map, write_data_buf, len_write_data, read_data_buf, len_read_data );
    if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS == status ) {
        status = hal_ll_i2c_master_wait_for_stop( map );
    }

    // Reason of an abort replaces the timeout which it may have caused.
    if ( 0U != check_reg_bit( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_RAW_INTR_STAT ), HAL_LL_I2C_RAW_INTR_TX_ABRT ) ) {
        uint32_t source = read_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_TX_ABRT_SOURCE ) );

        ( void )read_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_CLR_TX_ABRT ) );
        ( void )hal_ll_i2c_master_wait_for_stop( map );

        if ( 0U != ( source & HAL_LL_I2C_ABRT_NACK_MASK ) ) {
            status = HAL_LL_I2C_MASTER_NACK;
        } else if ( 0U != ( source & ( 1UL << HAL_LL_I2C_ABRT_ARB_LOST ) ) ) {
            status = HAL_LL_I2C_MASTER_ARBITRATION_LOST;
        } else {
            status = HAL_LL_I2C_MASTER_ERROR;
        }
    } else if ( ( hal_ll_err_t )HAL_LL_I2C_MASTER_SUCCESS != status ) {
        // Generates a stop condition if the bus isn't held by a slave.
        set_reg_bit( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_ENABLE ), HAL_LL_I2C_ENABLE_ABORT );
        ( void )hal_ll_i2c_master_wait_for_stop( map );
    } else {
        // Transfer is successful.
    }

    return status;
}

static hal_ll_err_t hal_ll_i2c_master_exchange( const hal_ll_i2c_hw_specifics_map_t *map,
                                                const uint8_t *write_data_buf, size_t len_write_data,
                                                uint8_t *read_data_buf, size_t len_read_data ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    size_t len_commands = len_write_data + len_read_data;
    size_t commands = 0;
    size_t received = 0;
    uint16_t time_counter = map->timeout;

    while ( ( commands < len_commands ) || ( received < len_read_data ) ) {
        uint32_t status = read_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_STATUS ) );
        size_t requested = ( commands > len_write_data ) ? ( commands - len_write_data ) : 0U;
        bool is_active = false;

        if ( 0U != check_reg_bit( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_RAW_INTR_STAT ), HAL_LL_I2C_RAW_INTR_TX_ABRT ) ) {
            return HAL_LL_I2C_MASTER_ERROR;
        }

        if ( 0U != ( status & ( 1UL << HAL_LL_I2C_STATUS_RFNE ) ) ) {
            uint8_t read_data = ( uint8_t )read_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_DATA_CMD ) );

            if ( received < len_read_data ) {
                read_data_buf[ received ] = read_data;
                received++;
            }
            is_active = true;
        }

        if ( ( commands < len_commands ) && ( ( requested - received ) < HAL_LL_I2C_READ_AHEAD_MAX ) &&
             ( 0U != ( status & ( 1UL << HAL_LL_I2C_STATUS_TFNF ) ) ) ) {
            uint32_t command;

            if ( commands < len_write_data ) {
                command = write_data_buf[ commands ];
            } else {
                command = HAL_LL_I2C_DATA_CMD_READ;
                if ( ( 0U != len_write_data ) && ( commands == len_write_data ) ) {
                    command |= HAL_LL_I2C_DATA_CMD_RESTART;
                }
            }

            commands++;
            if ( commands == len_commands ) {
                command |= HAL_LL_I2C_DATA_CMD_STOP;
            }

            write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_DATA_CMD ), command );
            is_active = true;
        }

        // Timeout is counted from the last transferred byte.
        if ( is_active ) {
            time_counter = map->timeout;
        } else if ( 0U != map->timeout ) {
            time_counter--;
            if ( 0U == time_counter ) {
                return ( commands <= len_write_data ) ? HAL_LL_I2C_MASTER_TIMEOUT_WRITE : HAL_LL_I2C_MASTER_TIMEOUT_READ;
            }
        } else {
            // Waits forever.
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static hal_ll_err_t hal_ll_i2c_master_wait_for_stop( const hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    uint32_t fifo_level = HAL_LL_I2C_READ_AHEAD_MAX;
    uint32_t time_counter = map->timeout;

    // Data which is still in the FIFO is sent first, it holds up to 32 bytes.
    time_counter *= 2U * fifo_level;

    do {
        uint32_t status = read_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_STATUS ) );
        status &= ( 1UL << HAL_LL_I2C_STATUS_TFE ) | ( 1UL << HAL_LL_I2C_STATUS_MST_ACTIVITY );

        if ( ( 1UL << HAL_LL_I2C_STATUS_TFE ) == status ) {
            return HAL_LL_I2C_MASTER_SUCCESS;
        }

        if ( 0U != map->timeout ) {
            time_counter--;
        }
    } while ( ( 0U == map->timeout ) || ( 0U != time_counter ) );

    return HAL_LL_I2C_MASTER_TIMEOUT_STOP;
}

static bool hal_ll_i2c_master_disable( const hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    uint32_t time_counter = HAL_LL_I2C_DEFAULT_PASS_COUNT;

    write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_ENABLE ), 0 );

    while ( 0U != time_counter ) {
        if ( 0U == check_reg_bit( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_ENABLE_STATUS ), HAL_LL_I2C_ENABLE_EN ) ) {
            return true;
        }
        time_counter--;
    }

    return false;
}

static bool hal_ll_i2c_master_is_bus_free( const hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_gpio_pin_t scl;
    hal_ll_gpio_pin_t sda;

    scl.base = hal_ll_gpio_port_base( hal_ll_gpio_port_index( map->pins.pin_scl.pin_name ) );
    scl.mask = hal_ll_gpio_pin_mask( map->pins.pin_scl.pin_name );
    sda.base = hal_ll_gpio_port_base( hal_ll_gpio_port_index( map->pins.pin_sda.pin_name ) );
    sda.mask = hal_ll_gpio_pin_mask( map->pins.pin_sda.pin_name );

    return ( ( 0U != ( ( ( hal_ll_gpio_base_handle_t * )scl.base )->pidr & scl.mask ) ) &&
             ( 0U != ( ( ( hal_ll_gpio_base_handle_t * )sda.base )->pidr & sda.mask ) ) );
}

static hal_ll_err_t hal_ll_i2c_master_wait_for_idle( const hal_ll_i2c_hw_specifics_map_t *map ) {
    uint16_t time_counter = ( 0U != map->timeout ) ? map->timeout : HAL_LL_I2C_DEFAULT_PASS_COUNT;

    while ( !hal_ll_i2c_master_is_bus_free( map ) ) {
        time_counter--;

        if ( 0U == time_counter ) {
            hal_ll_i2c_master_bus_recovery( map );

            if ( !hal_ll_i2c_master_is_bus_free( map ) ) {
                return HAL_LL_I2C_MASTER_TIMEOUT_WAIT_IDLE;
            }
            break;
        }
    }

    return HAL_LL_I2C_MASTER_SUCCESS;
}

static void hal_ll_i2c_master_bus_recovery( const hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_gpio_base_handle_t *scl_port = ( hal_ll_gpio_base_handle_t * )hal_ll_gpio_port_base( hal_ll_gpio_port_index( map->pins.pin_scl.pin_name ) );
    hal_ll_gpio_base_handle_t *sda_port = ( hal_ll_gpio_base_handle_t * )hal_ll_gpio_port_base( hal_ll_gpio_port_index( map->pins.pin_sda.pin_name ) );
    hal_ll_gpio_mask_t scl_mask = hal_ll_gpio_pin_mask( map->pins.pin_scl.pin_name );
    hal_ll_gpio_mask_t sda_mask = hal_ll_gpio_pin_mask( map->pins.pin_sda.pin_name );
    module_struct module;

    module.pins[ 0 ] = map->pins.pin_scl.pin_name;
    module.pins[ 1 ] = map->pins.pin_sda.pin_name;
    module.pins[ 2 ] = GPIO_MODULE_STRUCT_END;
    module.configs[ 0 ] = GPIO_CFG_DIGITAL_OUTPUT | GPIO_CFG_NMOS_OPEN_DRAIN_ENABLE;
    module.configs[ 1 ] = GPIO_CFG_DIGITAL_OUTPUT | GPIO_CFG_NMOS_OPEN_DRAIN_ENABLE;
    module.configs[ 2 ] = GPIO_MODULE_STRUCT_END;

    // Both lines are released before they become plain open drain outputs.
    hal_ll_gpio_port_set_bits( scl_port, scl_mask );
    hal_ll_gpio_port_set_bits( sda_port, sda_mask );
    hal_ll_gpio_module_struct_init( &module, true );
    Delay_5us();

    for ( uint8_t i = 0; ( i < HAL_LL_I2C_RECOVERY_CLOCKS ) && ( 0U == ( sda_port->pidr & sda_mask ) ); i++ ) {
        hal_ll_gpio_port_clear_bits( scl_port, scl_mask );
        Delay_5us();
        hal_ll_gpio_port_set_bits( scl_port, scl_mask );
        Delay_5us();
    }

    // Stop condition, SDA goes high while SCL is high.
    hal_ll_gpio_port_clear_bits( scl_port, scl_mask );
    Delay_5us();
    hal_ll_gpio_port_clear_bits( sda_port, sda_mask );
    Delay_5us();
    hal_ll_gpio_port_set_bits( scl_port, scl_mask );
    Delay_5us();
    hal_ll_gpio_port_set_bits( sda_port, sda_mask );
    Delay_5us();

    hal_ll_i2c_master_alternate_functions_set_state( map, true );
}

static void hal_ll_i2c_master_alternate_functions_set_state( const hal_ll_i2c_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( ( HAL_LL_PIN_NC != map->pins.pin_scl.pin_name ) && ( HAL_LL_PIN_NC != map->pins.pin_sda.pin_name ) ) {
        module.pins[ 0 ] = VALUE( map->pins.pin_scl.pin_name, map->pins.pin_scl.pin_af );
        module.pins[ 1 ] = VALUE( map->pins.pin_sda.pin_name, map->pins.pin_sda.pin_af );
        module.pins[ 2 ] = GPIO_MODULE_STRUCT_END;

        // Direction of both pins is controlled by the I2C.
        module.configs[ 0 ] = GPIO_CFG_DIGITAL_INPUT | GPIO_CFG_PORT_PULL_UP_ENABLE | GPIO_CFG_NMOS_OPEN_DRAIN_ENABLE;
        module.configs[ 1 ] = GPIO_CFG_DIGITAL_INPUT | GPIO_CFG_PORT_PULL_UP_ENABLE | GPIO_CFG_NMOS_OPEN_DRAIN_ENABLE;
        module.configs[ 2 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static void hal_ll_i2c_master_map_pins( uint8_t module_index, const hal_ll_i2c_pin_id *index_list ) {
    hal_ll_i2c_pins_t *pins = &hal_ll_i2c_hw_specifics_map[ module_index ].pins;

    pins->pin_scl.pin_name = hal_ll_i2c_scl_map[ index_list[ module_index ].pin_scl ].pin;
    pins->pin_sda.pin_name = hal_ll_i2c_sda_map[ index_list[ module_index ].pin_sda ].pin;
    pins->pin_scl.pin_af = hal_ll_i2c_scl_map[ index_list[ module_index ].pin_scl ].af;
    pins->pin_sda.pin_af = hal_ll_i2c_sda_map[ index_list[ module_index ].pin_sda ].af;
}

static uint32_t hal_ll_i2c_get_speed( uint32_t bit_rate ) {
    uint32_t speed;

    if ( ( ( uint32_t )HAL_LL_I2C_MASTER_SPEED_STANDARD == bit_rate ) ||
         ( ( bit_rate > ( uint32_t )HAL_LL_I2C_MASTER_SPEED_FAST ) && ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_100K ) ) ) {
        speed = HAL_LL_I2C_MASTER_SPEED_100K;
    } else if ( ( ( uint32_t )HAL_LL_I2C_MASTER_SPEED_FULL == bit_rate ) ||
                ( ( bit_rate > HAL_LL_I2C_MASTER_SPEED_100K ) && ( bit_rate <= HAL_LL_I2C_MASTER_SPEED_400K ) ) ) {
        speed = HAL_LL_I2C_MASTER_SPEED_400K;
    } else {
        speed = HAL_LL_I2C_MASTER_SPEED_1M;
    }

    return speed;
}

static hal_ll_i2c_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = I2C_MODULE_COUNT;
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_i2c_get_base_from_hal_handle;

    while ( 0U != hal_ll_module_count ) {
        hal_ll_module_count--;
        if ( base == hal_ll_i2c_hw_specifics_map[ hal_ll_module_count ].base ) {
            return &hal_ll_i2c_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_i2c_hw_specifics_map[ I2C_MODULE_COUNT ];
}

static hal_ll_pin_name_t hal_ll_i2c_master_check_pins( hal_ll_pin_name_t scl,
                                                       hal_ll_pin_name_t sda,
                                                       hal_ll_i2c_pin_id *index_list,
                                                       const hal_ll_i2c_master_handle_register_t *handle_map ) {
    static const uint16_t scl_map_size = ( sizeof( hal_ll_i2c_scl_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    static const uint16_t sda_map_size = ( sizeof( hal_ll_i2c_sda_map ) / sizeof( hal_ll_i2c_pin_map_t ) );
    hal_ll_pin_name_t hal_ll_module_id = HAL_LL_PIN_NC;

    if ( ( HAL_LL_PIN_NC == scl ) || ( HAL_LL_PIN_NC == sda ) || ( scl == sda ) ) {
        return HAL_LL_PIN_NC;
    }

    // Pins which are opened again keep their module, otherwise they would be taken away from it.
    for ( uint8_t i = 0; i < ( uint8_t )I2C_MODULE_COUNT; i++ ) {
        if ( ( hal_ll_i2c_hw_specifics_map[ i ].pins.pin_scl.pin_name == scl ) &&
             ( hal_ll_i2c_hw_specifics_map[ i ].pins.pin_sda.pin_name == sda ) ) {
            return i;
        }
    }

    for ( uint16_t scl_index = 0; scl_index < scl_map_size; scl_index++ ) {
        if ( hal_ll_i2c_scl_map[ scl_index ].pin == scl ) {
            for ( uint16_t sda_index = 0; sda_index < sda_map_size; sda_index++ ) {
                if ( ( hal_ll_i2c_sda_map[ sda_index ].pin == sda ) &&
                     ( hal_ll_i2c_sda_map[ sda_index ].module_index == hal_ll_i2c_scl_map[ scl_index ].module_index ) ) {
                    // Get module number
                    hal_ll_module_id = hal_ll_i2c_scl_map[ scl_index ].module_index;

                    // Map pin names
                    index_list[ hal_ll_module_id ].pin_scl = scl_index;
                    index_list[ hal_ll_module_id ].pin_sda = sda_index;

                    // Check if module is taken
                    if ( NULL == handle_map[ hal_ll_module_id ].hal_drv_i2c_master_handle ) {
                        return hal_ll_module_id;
                    }
                }
            }
        }
    }

    // All modules are taken, the last one is used again.
    return hal_ll_module_id;
}

static hal_ll_err_t hal_ll_i2c_init( const hal_ll_i2c_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;

    // DIVN clock is selected before the I2C clock is enabled.
    write_reg( hal_ll_i2c_reg32( HAL_LL_CRG_COM_RESET_CLK_REG_ADDR ), 1UL << map->clock_select_bit );
    write_reg( hal_ll_i2c_reg32( HAL_LL_CRG_COM_SET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );

    if ( !hal_ll_i2c_master_disable( map ) ) {
        return HAL_LL_I2C_MASTER_TIMEOUT_INIT;
    }

    if ( HAL_LL_I2C_MASTER_SPEED_100K == map->speed ) {
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_CON ), HAL_LL_I2C_CON_MASTER | HAL_LL_I2C_CON_SPEED_STANDARD );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_SS_SCL_HCNT ), HAL_LL_I2C_100K_HCNT );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_SS_SCL_LCNT ), HAL_LL_I2C_100K_LCNT );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SPKLEN ), HAL_LL_I2C_SPIKE_LENGTH );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_SDA_HOLD ), HAL_LL_I2C_SDA_HOLD );
    } else if ( HAL_LL_I2C_MASTER_SPEED_400K == map->speed ) {
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_CON ), HAL_LL_I2C_CON_MASTER | HAL_LL_I2C_CON_SPEED_FAST );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SCL_HCNT ), HAL_LL_I2C_400K_HCNT );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SCL_LCNT ), HAL_LL_I2C_400K_LCNT );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SPKLEN ), HAL_LL_I2C_SPIKE_LENGTH );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_SDA_HOLD ), HAL_LL_I2C_SDA_HOLD );
    } else {
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_CON ), HAL_LL_I2C_CON_MASTER | HAL_LL_I2C_CON_SPEED_FAST );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SPKLEN ), HAL_LL_I2C_1M_SPIKE_LENGTH );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SCL_HCNT ), HAL_LL_I2C_1M_HCNT );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_FS_SCL_LCNT ), HAL_LL_I2C_1M_LCNT );
        write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_SDA_HOLD ), HAL_LL_I2C_1M_SDA_HOLD );
    }

    // Transfers are polled.
    write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_INTR_MASK ), 0 );
    write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_RX_TL ), 0 );
    write_reg( hal_ll_i2c_get_reg( hal_ll_hw_reg, HAL_LL_I2C_REG_TX_TL ), 0 );

    hal_ll_i2c_master_alternate_functions_set_state( map, true );

    return HAL_LL_I2C_MASTER_SUCCESS;
}

// ------------------------------------------------------------------------- END
