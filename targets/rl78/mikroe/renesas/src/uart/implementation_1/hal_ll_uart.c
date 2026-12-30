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
 * @file  hal_ll_uart.c
 * @brief UART HAL LOW LEVEL layer implementation.
 */

#include "hal_ll_uart.h"
#include "hal_ll_gpio.h"
#include "hal_ll_core.h"
#include "hal_ll_per.h"
#include "hal_ll_core_defines.h"
#include "hal_ll_core_port.h"
#include "hal_ll_uart_hw_specifics.h"
#include "hal_ll_uart_pin_map.h"
#include "hal_ll_sau_uart.h"
#include "hal_ll_uarta.h"
#include "hal_ll_pior_defines.h"

/*!< @brief Local handle list */
static volatile hal_ll_uart_handle_register_t hal_ll_module_state[ UART_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address. */
#define hal_ll_uart_get_module_state_address ((hal_ll_uart_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific control register structure base address. */
#define hal_ll_uart_get_handle (hal_ll_uart_handle_register_t *)(void *)hal_ll_uart_get_module_state_address->hal_ll_uart_handle
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle. */
#define hal_ll_uart_get_base_from_hal_handle ((hal_ll_uart_hw_specifics_map_t *)(void *)((hal_ll_uart_handle_register_t *)(void *)\
                                             (((hal_ll_uart_handle_register_t *)(handle))->hal_ll_uart_handle))->hal_ll_uart_handle)->base

/*!< @brief Volatile register accessor, the bit control macros don't add volatile themselves. */
#define hal_ll_uart_reg8(_addr)         ( ( volatile uint8_t * )( _addr ) )

/*!< @brief UART hw specific error values. */
typedef enum {
    HAL_LL_UART_SUCCESS = 0,
    HAL_LL_UART_WRONG_PINS,
    HAL_LL_UART_MODULE_ERROR,

    HAL_LL_UART_ERROR = (-1)
} hal_ll_uart_err_t;

/*!< @brief UART hw specific module values. */
typedef struct {
    uint16_t pin_tx;
    uint16_t pin_rx;
} hal_ll_uart_pin_id;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief UART hardware specific info. */
static hal_ll_uart_hw_specifics_map_t hal_ll_uart_hw_specifics_map[ UART_MODULE_COUNT + 1 ] = {
    #ifdef UART_MODULE_0
    {HAL_LL_UART0_BASE_ADDR, HAL_LL_UART0_RX_DATA_ADDR, HAL_LL_UART0_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_0 ),
     0, HAL_LL_UART0_IS_SAU, UART0_TX_IVT, UART0_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART0_PIOR_REG, HAL_LL_UART0_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_1
    {HAL_LL_UART1_BASE_ADDR, HAL_LL_UART1_RX_DATA_ADDR, HAL_LL_UART1_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_1 ),
     2, HAL_LL_UART1_IS_SAU, UART1_TX_IVT, UART1_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART1_PIOR_REG, HAL_LL_UART1_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_2
    {HAL_LL_UART2_BASE_ADDR, HAL_LL_UART2_RX_DATA_ADDR, HAL_LL_UART2_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_2 ),
     0, HAL_LL_UART2_IS_SAU, UART2_TX_IVT, UART2_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART2_PIOR_REG, HAL_LL_UART2_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_3
    {HAL_LL_UART3_BASE_ADDR, HAL_LL_UART3_RX_DATA_ADDR, HAL_LL_UART3_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_3 ),
     2, HAL_LL_UART3_IS_SAU, UART3_TX_IVT, UART3_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART3_PIOR_REG, HAL_LL_UART3_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_4
    {HAL_LL_UART4_BASE_ADDR, HAL_LL_UART4_RX_DATA_ADDR, HAL_LL_UART4_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_4 ),
     0, HAL_LL_UART4_IS_SAU, UART4_TX_IVT, UART4_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART4_PIOR_REG, HAL_LL_UART4_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_5
    {HAL_LL_UART5_BASE_ADDR, HAL_LL_UART5_RX_DATA_ADDR, HAL_LL_UART5_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_5 ),
     0, HAL_LL_UART5_IS_SAU, UART5_TX_IVT, UART5_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART5_PIOR_REG, HAL_LL_UART5_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_6
    {HAL_LL_UART6_BASE_ADDR, HAL_LL_UART6_RX_DATA_ADDR, HAL_LL_UART6_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_6 ),
     0, HAL_LL_UART6_IS_SAU, UART6_TX_IVT, UART6_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART6_PIOR_REG, HAL_LL_UART6_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif
    #ifdef UART_MODULE_7
    {HAL_LL_UART7_BASE_ADDR, HAL_LL_UART7_RX_DATA_ADDR, HAL_LL_UART7_UNIT_ADDR, hal_ll_uart_module_num( UART_MODULE_7 ),
     0, HAL_LL_UART7_IS_SAU, UART7_TX_IVT, UART7_RX_IVT, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, HAL_LL_UART7_PIOR_REG, HAL_LL_UART7_PIOR_MASK, 0, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR,
     0, true, 0, 0, {HAL_LL_PIN_NC, HAL_LL_PIN_NC}, 0, 0, 0, {0, 0}, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, HAL_LL_MODULE_ERROR, 10000}
};

/*!< @brief Global handle variables used in functions. */
static volatile hal_ll_uart_handle_register_t *low_level_handle;
static volatile hal_ll_uart_hw_specifics_map_t *hal_ll_uart_hw_specifics_map_local;

/*!< @brief Global interrupt handlers used in functions. */
static hal_ll_uart_isr_t irq_handler;
static handle_t objects[UART_MODULE_COUNT];

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Check if pins are adequate.
  *
  * Checks tx and rx pins the user has passed with pre-defined
  * pins in tx and rx maps. Take into consideration that module
  * index numbers and PIOR values have to be the same for both pins,
  * since one PIOR field routes both TxDq and RxDq.
  *
  * @param[in]  tx_pin - TX pre-defined pin name.
  * @param[in]  rx_pin - RX pre-defined pin name.
  * @param[in]  *index_list - Array containing map index numbers.
  * @return hal_ll_pin_name_t Module index based on pins.
  *
  * Returns pre-defined module index from pin maps, if pins
  * are adequate.
  */
static hal_ll_pin_name_t hal_ll_uart_check_pins( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin, hal_ll_uart_pin_id *index_list, const hal_ll_uart_handle_register_t *handle_map );

/**
 * @brief  Maps new-found module specific values.
 *
 * Maps pin names and PIOR value for
 * TX and RX pins.
 *
 * @param[in]  module_index UART HW module index -- 0,1,2...
 * @param[in]  *index_list  Array with TX and RX map index values
 *                          and module number
 *
 * @return  None
 */
static void hal_ll_uart_map_pins( uint8_t module_index, hal_ll_uart_pin_id *index_list );

/**
  * @brief  Sets UART pin alternate function state.
  *
  * Routes TxDq/RxDq through the module's PIOR bits and configures
  * pin directions. TX output latch is left high, since
  * the pin outputs the latch ANDed with the serial output.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  hal_ll_state - Init/De-init
  *
  * @return void None.
  */
static void hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Get local hardware specific map.
  *
  * Checks handle value and returns address of adequate
  * hal_ll_uart_hw_specifics_map array index.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_uart_hw_specifics_map_t Map address.
  *
  * Returns pre-defined map index address based on handle value,
  * if handle is adequate.
  */
static hal_ll_uart_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Enable clock for UART module on hardware level.
  *
  * Selects the clock of the SAU or UARTA unit, based on
  * the peripheral the module belongs to.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  hal_ll_stat - True(enable clock)/False(disable clock).
  *
  * @return void None.
  */
static void hal_ll_uart_set_clock( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Check if a byte still waits in the transmit buffer.
  *
  * @param[in]  map - Object specific context handler.
  *
  * @return bool True if writing would overwrite a pending byte.
  */
static bool hal_ll_uart_is_tx_full( const hal_ll_uart_hw_specifics_map_t *map );

/**
  * @brief  Finds UART module index.
  *
  * Finds UART index(module number) based on
  * handle value.
  *
  * @param[in]  handle - Object specific context handler.
  *
  * @return uint8_t Module number.
  * Returns values from 0 to 7.
  */
static uint8_t hal_ll_uart_find_index( const handle_t *handle );

/**
 * @brief  Initialize UART module.
 *
 * Enables SAU or UARTA unit clock first.
 * Sets pin alternate function state.
 * Initializes specific UART module.
 *
 * @param[in]  map - Object specific context handler.
 *
 * @return void None.
 */
static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_uart_register_handle( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin, hal_ll_uart_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    hal_ll_uart_pin_id index_list[UART_MODULE_COUNT] = {0};
    uint16_t pin_check_result;

    // Check if pins are valid.
    if ( (pin_check_result = hal_ll_uart_check_pins( tx_pin, rx_pin, index_list, handle_map )) == HAL_LL_PIN_NC ) {
        return HAL_LL_UART_WRONG_PINS;
    };

    if ( (hal_ll_uart_hw_specifics_map[pin_check_result].pins.tx_pin != tx_pin) ||
         (hal_ll_uart_hw_specifics_map[pin_check_result].pins.rx_pin != rx_pin) )
    {
        hal_ll_uart_alternate_functions_set_state( &hal_ll_uart_hw_specifics_map[ pin_check_result ], false );

        hal_ll_uart_map_pins( pin_check_result, index_list );

        hal_ll_uart_alternate_functions_set_state( &hal_ll_uart_hw_specifics_map[ pin_check_result ], true );

        handle_map[pin_check_result].init_ll_state = false;
    }

    *hal_module_id = pin_check_result;

    hal_ll_module_state[pin_check_result].hal_ll_uart_handle = (handle_t *)(void *)&hal_ll_uart_hw_specifics_map[pin_check_result].base;

    handle_map[pin_check_result].hal_ll_uart_handle = (handle_t *)(void *)&hal_ll_module_state[pin_check_result].hal_ll_uart_handle;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_uart( handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    hal_ll_uart_handle_register_t *hal_handle = ( hal_ll_uart_handle_register_t * )*handle;
    uint8_t pin_check_result = hal_ll_uart_hw_specifics_map_local->module_index;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    hal_ll_module_state[pin_check_result].hal_ll_uart_handle = ( handle_t * )( void * )&hal_ll_uart_hw_specifics_map[pin_check_result].base;
    hal_ll_module_state[pin_check_result].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_uart_set_baud( handle_t *handle, uint32_t baud ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    low_level_handle->init_ll_state = false;

    hal_ll_uart_hw_specifics_map_local->baud_rate.baud = baud;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return hal_ll_uart_hw_specifics_map_local->baud_rate.real_baud;
}

hal_ll_err_t hal_ll_uart_set_parity( handle_t *handle, hal_ll_uart_parity_t parity ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    low_level_handle->init_ll_state = false;

    hal_ll_uart_hw_specifics_map_local->parity = parity;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_uart_set_stop_bits( handle_t *handle, hal_ll_uart_stop_bits_t stop_bit ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    // Only 1 or 2 stop bits are supported.
    if ( ( HAL_LL_UART_STOP_BITS_ONE != stop_bit ) && ( HAL_LL_UART_STOP_BITS_TWO != stop_bit ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;

    hal_ll_uart_hw_specifics_map_local->stop_bit = stop_bit;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_uart_set_data_bits( handle_t *handle, hal_ll_uart_data_bits_t data_bit ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    // 7, 8 and 9 bit data are supported, 9 bit only on UART0 and UART2 (channels 0 and 1 of a SAU unit).
    if ( ( data_bit < HAL_LL_UART_DATA_BITS_7 ) || ( data_bit > HAL_LL_UART_DATA_BITS_9 ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

    if ( ( HAL_LL_UART_DATA_BITS_9 == data_bit ) &&
         ( !hal_ll_uart_hw_specifics_map_local->is_sau_module || ( 0U != hal_ll_uart_hw_specifics_map_local->sau_channel ) ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;

    hal_ll_uart_hw_specifics_map_local->data_bit = data_bit;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

void hal_ll_uart_set_polling_write_timeout( const handle_t *handle, uint32_t timeout ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if( hal_ll_uart_hw_specifics_map_local->base != HAL_LL_MODULE_ERROR ) {
        hal_ll_uart_hw_specifics_map_local->timeout_polling_write = timeout;
    }
}

void hal_ll_uart_close( handle_t *handle ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if( low_level_handle->hal_ll_uart_handle != NULL ) {
        hal_ll_uart_set_clock( hal_ll_uart_hw_specifics_map_local, true );
        hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_local, false );

        hal_ll_uart_irq_disable( handle, HAL_LL_UART_IRQ_RX );
        hal_ll_uart_irq_disable( handle, HAL_LL_UART_IRQ_TX );

        if ( hal_ll_uart_hw_specifics_map_local->is_sau_module ) {
            hal_ll_sau_uart_clear_regs( hal_ll_uart_hw_specifics_map_local );
        } else {
            hal_ll_uarta_clear_regs( hal_ll_uart_hw_specifics_map_local );
        }
        hal_ll_uart_set_clock( hal_ll_uart_hw_specifics_map_local, false );

        hal_ll_uart_hw_specifics_map_local->pins.tx_pin = HAL_LL_PIN_NC;
        hal_ll_uart_hw_specifics_map_local->pins.rx_pin = HAL_LL_PIN_NC;
        hal_ll_uart_hw_specifics_map_local->pior_value = 0;

        hal_ll_uart_hw_specifics_map_local->baud_rate.baud = 115200UL;
        hal_ll_uart_hw_specifics_map_local->baud_rate.real_baud = 0;

        irq_handler = NULL;
        objects[ hal_ll_uart_find_index( handle ) ] = NULL;

        low_level_handle->hal_ll_uart_handle = NULL;
        low_level_handle->hal_drv_uart_handle = NULL;

        low_level_handle->init_ll_state = false;
    }
}

void hal_ll_uart_register_irq_handler( const handle_t *handle, hal_ll_uart_isr_t handler, handle_t obj ){
    irq_handler = handler;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    objects[ hal_ll_uart_find_index( handle ) ] = obj;
}

void hal_ll_uart_irq_enable( const handle_t *handle, hal_ll_uart_irq_t irq ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    uint8_t irq_tx = hal_ll_uart_hw_specifics_map_local->irq_tx;

    if ( hal_ll_uart_hw_specifics_map_local->base == HAL_LL_MODULE_ERROR ) {
        return;
    }

    switch ( irq ) {
        case HAL_LL_UART_IRQ_RX:
            // A pending request is kept, the received byte is still in the buffer.
            hal_ll_core_enable_irq( hal_ll_uart_hw_specifics_map_local->irq_rx );
            break;

        case HAL_LL_UART_IRQ_TX:
            // The interrupt is only raised when the buffer empties, so an idle transmitter never requests it.
            // Request it from software if the buffer is already empty. Clearing first drops a
            // stale request that would otherwise overwrite a byte still pending in the buffer.
            hal_ll_core_port_irq_flag( irq_tx, false );
            if ( !hal_ll_uart_is_tx_full( hal_ll_uart_hw_specifics_map_local ) ) {
                hal_ll_core_port_irq_flag( irq_tx, true );
            }
            hal_ll_core_enable_irq( irq_tx );
            break;

        default:
            break;
    }
}

void hal_ll_uart_irq_disable( const handle_t *handle, hal_ll_uart_irq_t irq ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( hal_ll_uart_hw_specifics_map_local->base == HAL_LL_MODULE_ERROR ) {
        return;
    }

    switch ( irq ) {
        case HAL_LL_UART_IRQ_RX:
            hal_ll_core_disable_irq( hal_ll_uart_hw_specifics_map_local->irq_rx );
            break;

        case HAL_LL_UART_IRQ_TX:
            hal_ll_core_disable_irq( hal_ll_uart_hw_specifics_map_local->irq_tx );
            break;

        default:
            break;
    }
}

void hal_ll_uart_write( const handle_t *handle, uint8_t wr_data ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( hal_ll_uart_hw_specifics_map_local->is_sau_module ) {
        hal_ll_sau_uart_write( hal_ll_uart_hw_specifics_map_local, wr_data );
    } else {
        hal_ll_uarta_write( hal_ll_uart_hw_specifics_map_local, wr_data );
    }
}

void hal_ll_uart_write_polling( const handle_t *handle, uint8_t wr_data ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    uint32_t time_counter = hal_ll_uart_hw_specifics_map_local->timeout_polling_write;

    // Writing a full buffer overwrites the pending byte, wait for it to drain.
    while ( hal_ll_uart_is_tx_full( hal_ll_uart_hw_specifics_map_local ) ) {
        // Timeout check.
        if( !time_counter-- ) {
            return;
        }
    }

    if ( hal_ll_uart_hw_specifics_map_local->is_sau_module ) {
        hal_ll_sau_uart_write( hal_ll_uart_hw_specifics_map_local, wr_data );
    } else {
        hal_ll_uarta_write( hal_ll_uart_hw_specifics_map_local, wr_data );
    }
}

uint8_t hal_ll_uart_read( const handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( hal_ll_uart_hw_specifics_map_local->is_sau_module ) {
        return hal_ll_sau_uart_read( hal_ll_uart_hw_specifics_map_local );
    }

    return hal_ll_uarta_read( hal_ll_uart_hw_specifics_map_local );
}

uint8_t hal_ll_uart_read_polling( const handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( hal_ll_uart_hw_specifics_map_local->is_sau_module ) {
        return hal_ll_sau_uart_read_polling( hal_ll_uart_hw_specifics_map_local );
    }

    return hal_ll_uarta_read_polling( hal_ll_uart_hw_specifics_map_local );
}

// ------------------------------------------------------------- DEFAULT EXCEPTION HANDLERS
/*!< @brief Strong definitions replace the weak INT_* handlers of the core vector table, names come from mcu_reg_addresses.h. */
#ifndef NECTO_HOST_SYNTAX_CHECK
#define HAL_LL_UART_ISR __attribute__((interrupt))
#else
#define HAL_LL_UART_ISR
#endif

/**
 * @brief  Common TX interrupt handling.
 *
 * It is only unmasked while the HAL layer has data to send.
 *
 * @param[in]  module_index UART module number.
 *
 * @return void None.
 */
static void hal_ll_uart_tx_isr( uint8_t module_index ) {
    if ( irq_handler && objects[ module_index ] ) {
        irq_handler( objects[ module_index ], HAL_LL_UART_IRQ_TX );
    }
}

/**
 * @brief  Common RX interrupt handling.
 *
 * A reception error also raises it, the error flags are cleared
 * after the HAL layer has read the received byte.
 *
 * @param[in]  module_index UART module number.
 *
 * @return void None.
 */
static void hal_ll_uart_rx_isr( uint8_t module_index ) {
    const hal_ll_uart_hw_specifics_map_t *map = &hal_ll_uart_hw_specifics_map[ module_index ];

    if ( irq_handler && objects[ module_index ] ) {
        irq_handler( objects[ module_index ], HAL_LL_UART_IRQ_RX );
    }

    if ( map->is_sau_module ) {
        hal_ll_sau_uart_clear_errors( map->unit_addr, map->sau_channel );
    } else {
        hal_ll_uarta_clear_errors( map->unit_addr );
    }
}

#ifdef UART_MODULE_0
void HAL_LL_UART0_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART0_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_0 ) );
}

void HAL_LL_UART0_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART0_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_0 ) );
}
#endif

#ifdef UART_MODULE_1
void HAL_LL_UART1_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART1_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_1 ) );
}

void HAL_LL_UART1_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART1_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_1 ) );
}
#endif

#ifdef UART_MODULE_2
void HAL_LL_UART2_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART2_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_2 ) );
}

void HAL_LL_UART2_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART2_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_2 ) );
}
#endif

#ifdef UART_MODULE_3
void HAL_LL_UART3_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART3_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_3 ) );
}

void HAL_LL_UART3_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART3_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_3 ) );
}
#endif

#ifdef UART_MODULE_4
void HAL_LL_UART4_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART4_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_4 ) );
}

void HAL_LL_UART4_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART4_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_4 ) );
}
#endif

#ifdef UART_MODULE_5
void HAL_LL_UART5_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART5_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_5 ) );
}

void HAL_LL_UART5_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART5_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_5 ) );
}
#endif

#ifdef UART_MODULE_6
void HAL_LL_UART6_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART6_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_6 ) );
}

void HAL_LL_UART6_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART6_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_6 ) );
}
#endif

#ifdef UART_MODULE_7
void HAL_LL_UART7_TX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART7_TX_ISR( void ) {
    hal_ll_uart_tx_isr( hal_ll_uart_module_num( UART_MODULE_7 ) );
}

void HAL_LL_UART7_RX_ISR( void ) HAL_LL_UART_ISR;
void HAL_LL_UART7_RX_ISR( void ) {
    hal_ll_uart_rx_isr( hal_ll_uart_module_num( UART_MODULE_7 ) );
}
#endif

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static uint8_t hal_ll_uart_find_index( const handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if( hal_ll_uart_hw_specifics_map_local->base != HAL_LL_MODULE_ERROR ) {
        return hal_ll_uart_hw_specifics_map_local->module_index;
    } else {
        return NULL;
    }
}

static hal_ll_pin_name_t hal_ll_uart_check_pins( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin, hal_ll_uart_pin_id *index_list, const hal_ll_uart_handle_register_t *handle_map ) {
    static const uint16_t tx_map_size = ( sizeof( hal_ll_uart_tx_map ) / sizeof( hal_ll_uart_pin_map_t ) );
    static const uint16_t rx_map_size = ( sizeof( hal_ll_uart_rx_map ) / sizeof( hal_ll_uart_pin_map_t ) );
    uint8_t hal_ll_module_id = 0;
    uint8_t index_counter = 0;
    uint16_t tx_index;
    uint16_t rx_index;

    if (( HAL_LL_PIN_NC == tx_pin ) || ( HAL_LL_PIN_NC == rx_pin )) {
        return HAL_LL_PIN_NC;
    }

    for ( tx_index = 0; tx_index < tx_map_size; tx_index++ ) {
        if ( hal_ll_uart_tx_map[ tx_index ].pin == tx_pin ) {
            for ( rx_index = 0; rx_index < rx_map_size; rx_index++ ) {
                if ( hal_ll_uart_rx_map[ rx_index ].pin == rx_pin ) {
                    // One PIOR field routes both directions, so the pair must share it.
                    if ( ( hal_ll_uart_tx_map[ tx_index ].base == hal_ll_uart_rx_map[ rx_index ].base ) &&
                         ( hal_ll_uart_tx_map[ tx_index ].af == hal_ll_uart_rx_map[ rx_index ].af ) ) {
                        // Get module number.
                        hal_ll_module_id = hal_ll_uart_tx_map[ tx_index ].module_index;

                        // Map module number to map index
                        for ( uint8_t map_member = 0; map_member <= ( uint8_t )UART_MODULE_COUNT; map_member++ ) {
                            if ( hal_ll_uart_hw_specifics_map[map_member].module_index ==  hal_ll_module_id ) {
                                hal_ll_module_id = map_member;
                                break;
                            }
                        }

                        // Map pin names.
                        index_list[hal_ll_module_id].pin_tx = tx_index;
                        index_list[hal_ll_module_id].pin_rx = rx_index;

                        // Check if module is taken.
                        if ( NULL == handle_map[ hal_ll_module_id ].hal_drv_uart_handle ) {
                            return hal_ll_module_id;
                        } else if ( UART_MODULE_COUNT == ++index_counter ) {
                            return --index_counter;
                        } else {
                            // Module is taken, keep looking for another one with these pins.
                        }
                    }
                }
            }
        }
    }

    if ( 0U != index_counter ) {
        return hal_ll_module_id;
    } else {
        return HAL_LL_PIN_NC;
    }
}

static hal_ll_uart_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = sizeof( hal_ll_module_state ) / ( sizeof( hal_ll_uart_handle_register_t ));
    static uint8_t hal_ll_module_error = sizeof( hal_ll_module_state ) / ( sizeof( hal_ll_uart_handle_register_t ));
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_uart_get_base_from_hal_handle;

    while( 0U != hal_ll_module_count-- ) {
        if ( base == hal_ll_uart_hw_specifics_map[hal_ll_module_count].base ) {
            return &hal_ll_uart_hw_specifics_map[hal_ll_module_count];
        }
    }

    return &hal_ll_uart_hw_specifics_map[hal_ll_module_error];
}

static void hal_ll_uart_set_clock( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    if ( map->is_sau_module ) {
        hal_ll_sau_set_clock( map->unit_addr, hal_ll_state );
    } else {
        hal_ll_uarta_set_clock( map, hal_ll_state );
    }
}

static bool hal_ll_uart_is_tx_full( const hal_ll_uart_hw_specifics_map_t *map ) {
    return map->is_sau_module ? hal_ll_sau_uart_is_tx_full( map ) : hal_ll_uarta_is_tx_full( map );
}

static void hal_ll_uart_map_pins( uint8_t module_index, hal_ll_uart_pin_id *index_list ) {
    // Map new pins.
    hal_ll_uart_hw_specifics_map[module_index].pins.tx_pin = hal_ll_uart_tx_map[index_list[module_index].pin_tx].pin;
    hal_ll_uart_hw_specifics_map[module_index].pins.rx_pin = hal_ll_uart_rx_map[index_list[module_index].pin_rx].pin;
    // TX and RX share the PIOR value, checked in hal_ll_uart_check_pins.
    hal_ll_uart_hw_specifics_map[module_index].pior_value = hal_ll_uart_tx_map[index_list[module_index].pin_tx].af;
}

static void hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;
    hal_ll_pin_name_t tx_pin = map->pins.tx_pin;

    if (( map->pins.rx_pin != HAL_LL_PIN_NC ) &&
        ( map->pins.tx_pin != HAL_LL_PIN_NC ))
    {
        if ( hal_ll_state ) {
            // Written directly, hal_ll_pior_map() can match a UARTA row for the same pin and module index.
            hal_ll_pior_route( map->pior_reg, map->pior_mask, map->pior_value );
        }

        module.pins[0] = map->pins.tx_pin;
        module.pins[1] = map->pins.rx_pin;
        module.pins[2] = GPIO_MODULE_STRUCT_END;

        module.configs[0] = GPIO_CFG_DIGITAL_OUTPUT;
        module.configs[1] = GPIO_CFG_DIGITAL_INPUT;
        module.configs[2] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );

        if ( hal_ll_state ) {
            // TxDq is the port latch ANDed with the serial output, so the latch must idle high.
            set_reg_bits( hal_ll_uart_reg8( hal_ll_gpio_port_base( hal_ll_gpio_port_index( tx_pin ) ) ),
                          ( uint8_t )hal_ll_gpio_pin_mask( tx_pin ) );
        }
    }
}

static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map ) {
    hal_ll_uart_set_clock( map, true );

    hal_ll_uart_alternate_functions_set_state( map, true );

    if ( map->is_sau_module ) {
        hal_ll_sau_uart_hw_init( map );
    } else {
        hal_ll_uarta_hw_init( map );
    }
}

// ------------------------------------------------------------------------- END
