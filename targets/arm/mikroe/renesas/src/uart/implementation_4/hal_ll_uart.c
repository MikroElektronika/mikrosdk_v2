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
#include "hal_ll_mstpcr.h"
#include "hal_ll_uart_pin_map.h"

/*!< @brief Local handle list */
static volatile hal_ll_uart_handle_register_t hal_ll_module_state[ UART_MODULE_COUNT ];

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Helper macro for getting hal_ll_module_state address. */
#define hal_ll_uart_get_module_state_address ((hal_ll_uart_handle_register_t *)*handle)
/*!< @brief Helper macro for getting module specific register base address. */
#define hal_ll_uart_get_handle (hal_ll_uart_handle_register_t *)(void *)hal_ll_uart_get_module_state_address->hal_ll_uart_handle
/*!< @brief Helper macro for accessing a register of the module. */
#define hal_ll_uart_get_reg(_base,_offset) ((volatile uint32_t *)((_base) + (_offset)))
/*!< @brief Helper macro for getting module specific base address directly from HAL layer handle. */
#define hal_ll_uart_get_base_from_hal_handle ((hal_ll_uart_hw_specifics_map_t *)(void *)((hal_ll_uart_handle_register_t *)(void *)\
                                             (((hal_ll_uart_handle_register_t *)(handle))->hal_ll_uart_handle))->hal_ll_uart_handle)->base
/*!< @brief Helper macro for accessing registers which are not a part of the UART. */
#define hal_ll_uart_reg32(_addr) ((volatile uint32_t *)(_addr))

/*!< @brief Macros defining bit location. */
#define HAL_LL_UART_IER_ERBFI       (0U)
#define HAL_LL_UART_IER_ETBEI       (1U)
#define HAL_LL_UART_LCR_STOP        (2U)
#define HAL_LL_UART_LCR_PEN         (3U)
#define HAL_LL_UART_LCR_EPS         (4U)
#define HAL_LL_UART_LCR_DLAB        (7U)
#define HAL_LL_UART_LSR_DR          (0U)
#define HAL_LL_UART_USR_BUSY        (0U)
#define HAL_LL_UART_USR_TFE         (2U)
#define HAL_LL_UART_ICU_IELSR_IR    (16U)

/*!< @brief Macros defining register bit values. */
#define HAL_LL_UART_FCR_ENABLE      (0x07U) // FIFOs are enabled and empty, RX interrupt for every byte.
#define HAL_LL_UART_SRR_RESET       (0x07U) // UART and both FIFOs.
#define HAL_LL_UART_IIR_ID_MASK     (0x0FU)
#define HAL_LL_UART_IIR_NONE        (0x01U)
#define HAL_LL_UART_IIR_TX_EMPTY    (0x02U)
#define HAL_LL_UART_IIR_RX_DATA     (0x04U)
#define HAL_LL_UART_IIR_LINE_STATUS (0x06U)
#define HAL_LL_UART_IIR_BUSY        (0x07U)
#define HAL_LL_UART_IIR_RX_TIMEOUT  (0x0CU)

/*!< @brief Baud rate divisor has 16 integer and 4 fraction bits, a bit takes 16 divided clocks. */
#define HAL_LL_UART_DIVISOR_MIN     (16U)
#define HAL_LL_UART_DIVISOR_MAX     (0xFFFFFU)

/*!< @brief Default timeouts. */
#define HAL_LL_UART_DEFAULT_TIMEOUT (1000000U)
#define HAL_LL_UART_RESET_TIMEOUT   (100000U)

/*!< @brief Register offsets. */
#define HAL_LL_UART_REG_RBR_THR_DLL (0x00U) // Receive buffer/Transmit holding/Divisor latch low.
#define HAL_LL_UART_REG_IER_DLH     (0x04U) // Interrupt enable/Divisor latch high.
#define HAL_LL_UART_REG_IIR_FCR     (0x08U) // Interrupt identification/FIFO control.
#define HAL_LL_UART_REG_LCR         (0x0CU) // Line control.
#define HAL_LL_UART_REG_MCR         (0x10U) // Modem control.
#define HAL_LL_UART_REG_LSR         (0x14U) // Line status.
#define HAL_LL_UART_REG_USR         (0x7CU) // UART status.
#define HAL_LL_UART_REG_SRR         (0x88U) // Software reset.
#define HAL_LL_UART_REG_DLF         (0xC0U) // Divisor latch fraction.

/*!< @brief UART baud rate structure. */
typedef struct {
    uint32_t baud;
    uint32_t real_baud;
} hal_ll_uart_baud_t;

/*!< @brief UART hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    hal_ll_pin_name_t module_index;
    uint8_t clock_enable_bit;
    uint8_t clock_select_bit;
    uint8_t nvic;
    uint16_t event;
    hal_ll_uart_pins_t pins;
    hal_ll_uart_baud_t baud_rate;
    hal_ll_uart_parity_t parity;
    hal_ll_uart_stop_bits_t stop_bit;
    hal_ll_uart_data_bits_t data_bit;
    uint32_t timeout_polling_write;
} hal_ll_uart_hw_specifics_map_t;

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
    #ifdef UART_MODULE_1
    {HAL_LL_UART1_BASE_ADDR, hal_ll_uart_module_num( UART_MODULE_1 ), HAL_LL_UART1_CLK_ENABLE_BIT, HAL_LL_UART1_CLK_SEL_BIT,
     UART1_NVIC, UART1_EVENT, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT,
     HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, HAL_LL_UART_DEFAULT_TIMEOUT},
    #endif
    #ifdef UART_MODULE_2
    {HAL_LL_UART2_BASE_ADDR, hal_ll_uart_module_num( UART_MODULE_2 ), HAL_LL_UART2_CLK_ENABLE_BIT, HAL_LL_UART2_CLK_SEL_BIT,
     UART2_NVIC, UART2_EVENT, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT,
     HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, HAL_LL_UART_DEFAULT_TIMEOUT},
    #endif
    #ifdef UART_MODULE_3
    {HAL_LL_UART3_BASE_ADDR, hal_ll_uart_module_num( UART_MODULE_3 ), HAL_LL_UART3_CLK_ENABLE_BIT, HAL_LL_UART3_CLK_SEL_BIT,
     UART3_NVIC, UART3_EVENT, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT,
     HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, HAL_LL_UART_DEFAULT_TIMEOUT},
    #endif
    #ifdef UART_MODULE_4
    {HAL_LL_UART4_BASE_ADDR, hal_ll_uart_module_num( UART_MODULE_4 ), HAL_LL_UART4_CLK_ENABLE_BIT, HAL_LL_UART4_CLK_SEL_BIT,
     UART4_NVIC, UART4_EVENT, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, {115200, 0}, HAL_LL_UART_PARITY_DEFAULT,
     HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, HAL_LL_UART_DEFAULT_TIMEOUT},
    #endif

    {HAL_LL_MODULE_ERROR, HAL_LL_PIN_NC, 0, 0, 0, 0, {{HAL_LL_PIN_NC, 0}, {HAL_LL_PIN_NC, 0}}, {0, 0},
     HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 0}
};

/*!< @brief Global handle variables used in functions. */
static volatile hal_ll_uart_handle_register_t *low_level_handle;
static hal_ll_uart_hw_specifics_map_t *hal_ll_uart_hw_specifics_map_local;

/*!< @brief Global interrupt handlers used in functions. */
static hal_ll_uart_isr_t irq_handler;
static handle_t objects[ UART_MODULE_COUNT ];

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
/**
  * @brief  Check if pins are adequate.
  *
  * Every pin can be connected to every UART. Pins which are already
  * mapped keep their module, otherwise the first free module is used.
  *
  * @param[in]  tx_pin - TX pre-defined pin name.
  * @param[in]  rx_pin - RX pre-defined pin name.
  * @param[in]  *index_list - Array containing map index numbers.
  * @param[in]  *handle_map - HAL layer handle list.
  * @return hal_ll_pin_name_t Module index based on pins.
  */
static hal_ll_pin_name_t hal_ll_uart_check_pins( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin,
                                                 hal_ll_uart_pin_id *index_list,
                                                 const hal_ll_uart_handle_register_t *handle_map );

/**
 * @brief  Maps new-found module specific values.
 *
 * @param[in]  module_index UART HW module index -- 0,1,2...
 * @param[in]  *index_list  Array with TX and RX map index values.
 * @return  None
 */
static void hal_ll_uart_map_pins( uint8_t module_index, const hal_ll_uart_pin_id *index_list );

/**
  * @brief  Sets UART pin alternate function state.
  *
  * Direction of the TX pin is controlled by the UART.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  hal_ll_state - Init/De-init
  * @return void None.
  */
static void hal_ll_uart_alternate_functions_set_state( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Get local hardware specific map.
  *
  * @param[in]  handle - Object specific context handler.
  * @return hal_ll_uart_hw_specifics_map_t Map address.
  */
static hal_ll_uart_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );

/**
  * @brief  Enable clock for UART module on hardware level.
  *
  * @param[in]  map - Object specific context handler.
  * @param[in]  hal_ll_state - True(enable clock)/False(disable clock).
  * @return void None.
  */
static void hal_ll_uart_set_clock( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );

/**
  * @brief  Resets the UART and waits until it isn't busy.
  *
  * Line control register can't be written while the UART is busy.
  *
  * @param[in]  hal_ll_hw_reg - UART registers.
  * @return void None.
  */
static void hal_ll_uart_reset( hal_ll_base_addr_t hal_ll_hw_reg );

/**
 * @brief  Initialize UART module.
 *
 * Interrupts which were enabled stay enabled.
 *
 * @param[in]  map - Object specific context handler.
 * @return void None.
 */
static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map );

/**
 * @brief  Common interrupt handling.
 *
 * All requests are served before returning, as the controller
 * only reports a new event when the request line was inactive.
 *
 * @param[in]  module_index UART module number.
 * @return void None.
 */
static void hal_ll_uart_isr( uint8_t module_index );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_uart_register_handle( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin,
                                          hal_ll_uart_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    hal_ll_uart_pin_id index_list[ UART_MODULE_COUNT ] = { 0 };
    hal_ll_pin_name_t pin_check_result = hal_ll_uart_check_pins( tx_pin, rx_pin, index_list, handle_map );

    // Check if pins are valid.
    if ( HAL_LL_PIN_NC == pin_check_result ) {
        return HAL_LL_UART_WRONG_PINS;
    }

    if ( ( hal_ll_uart_hw_specifics_map[ pin_check_result ].pins.tx_pin.pin_name != tx_pin ) ||
         ( hal_ll_uart_hw_specifics_map[ pin_check_result ].pins.rx_pin.pin_name != rx_pin ) ) {
        hal_ll_uart_alternate_functions_set_state( &hal_ll_uart_hw_specifics_map[ pin_check_result ], false );

        hal_ll_uart_map_pins( pin_check_result, index_list );

        hal_ll_uart_alternate_functions_set_state( &hal_ll_uart_hw_specifics_map[ pin_check_result ], true );

        handle_map[ pin_check_result ].init_ll_state = false;
    }

    *hal_module_id = pin_check_result;

    hal_ll_module_state[ pin_check_result ].hal_ll_uart_handle =
            ( handle_t * )( void * )&hal_ll_uart_hw_specifics_map[ pin_check_result ].base;

    handle_map[ pin_check_result ].hal_ll_uart_handle =
            ( handle_t * )( void * )&hal_ll_module_state[ pin_check_result ].hal_ll_uart_handle;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_uart( handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    hal_ll_uart_handle_register_t *hal_handle = ( hal_ll_uart_handle_register_t * )*handle;
    uint8_t pin_check_result = hal_ll_uart_hw_specifics_map_local->module_index;

    if ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    hal_ll_module_state[ pin_check_result ].hal_ll_uart_handle =
            ( handle_t * )( void * )&hal_ll_uart_hw_specifics_map[ pin_check_result ].base;
    hal_ll_module_state[ pin_check_result ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_uart_set_baud( handle_t *handle, uint32_t baud ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) || ( 0U == baud ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;

    hal_ll_uart_hw_specifics_map_local->baud_rate.baud = baud;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    low_level_handle->init_ll_state = true;

    return ( hal_ll_err_t )hal_ll_uart_hw_specifics_map_local->baud_rate.real_baud;
}

hal_ll_err_t hal_ll_uart_set_parity( handle_t *handle, hal_ll_uart_parity_t parity ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) || ( parity > HAL_LL_UART_PARITY_ODD ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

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
    if ( ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) ||
         ( ( HAL_LL_UART_STOP_BITS_ONE != stop_bit ) && ( HAL_LL_UART_STOP_BITS_TWO != stop_bit ) ) ) {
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

    // From 5 to 8 data bits are supported.
    if ( ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) ||
         ( data_bit < HAL_LL_UART_DATA_BITS_5 ) || ( data_bit > HAL_LL_UART_DATA_BITS_8 ) ) {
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

    if ( HAL_LL_MODULE_ERROR != hal_ll_uart_hw_specifics_map_local->base ) {
        hal_ll_uart_hw_specifics_map_local->timeout_polling_write = timeout;
    }
}

void hal_ll_uart_close( handle_t *handle ) {
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_uart_hw_specifics_map_local->base ) {
        hal_ll_uart_hw_specifics_map_t *map = hal_ll_uart_hw_specifics_map_local;

        hal_ll_uart_irq_disable( handle, HAL_LL_UART_IRQ_RX );
        hal_ll_uart_irq_disable( handle, HAL_LL_UART_IRQ_TX );
        hal_ll_core_disable_irq( map->nvic );
        write_reg( hal_ll_uart_reg32( HAL_LL_ICU_IELSR_BASE_ADDRESS + ( ( uint32_t )map->nvic * 4U ) ), 0 );

        hal_ll_uart_set_clock( map, true );
        hal_ll_uart_reset( map->base );
        hal_ll_uart_alternate_functions_set_state( map, false );
        hal_ll_uart_set_clock( map, false );

        map->pins.tx_pin.pin_name = HAL_LL_PIN_NC;
        map->pins.rx_pin.pin_name = HAL_LL_PIN_NC;
        map->pins.tx_pin.pin_af = 0;
        map->pins.rx_pin.pin_af = 0;

        map->baud_rate.baud = 115200UL;
        map->baud_rate.real_baud = 0;
        map->parity = HAL_LL_UART_PARITY_DEFAULT;
        map->stop_bit = HAL_LL_UART_STOP_BITS_DEFAULT;
        map->data_bit = HAL_LL_UART_DATA_BITS_DEFAULT;

        objects[ map->module_index ] = 0;

        low_level_handle->hal_ll_uart_handle = NULL;
        low_level_handle->hal_drv_uart_handle = NULL;

        low_level_handle->init_ll_state = false;
    }
}

void hal_ll_uart_register_irq_handler( const handle_t *handle, hal_ll_uart_isr_t handler, handle_t obj ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_uart_hw_specifics_map_local->base ) {
        irq_handler = handler;
        objects[ hal_ll_uart_hw_specifics_map_local->module_index ] = obj;
    }
}

void hal_ll_uart_irq_enable( const handle_t *handle, hal_ll_uart_irq_t irq ) {
    const hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return;
    }

    // Both interrupts share one request line.
    if ( map->event != *hal_ll_uart_reg32( HAL_LL_ICU_IELSR_BASE_ADDRESS + ( ( uint32_t )map->nvic * 4U ) ) ) {
        write_reg( hal_ll_uart_reg32( HAL_LL_ICU_IELSR_BASE_ADDRESS + ( ( uint32_t )map->nvic * 4U ) ), map->event );
    }
    hal_ll_core_enable_irq( map->nvic );

    if ( HAL_LL_UART_IRQ_RX == irq ) {
        set_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), HAL_LL_UART_IER_ERBFI );
    } else {
        // Request is active right away if the transmitter is empty.
        set_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), HAL_LL_UART_IER_ETBEI );
    }
}

void hal_ll_uart_irq_disable( const handle_t *handle, hal_ll_uart_irq_t irq ) {
    const hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return;
    }

    if ( HAL_LL_UART_IRQ_RX == irq ) {
        clear_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), HAL_LL_UART_IER_ERBFI );
    } else {
        clear_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), HAL_LL_UART_IER_ETBEI );
    }
}

void hal_ll_uart_write( const handle_t *handle, uint8_t wr_data ) {
    const hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    write_reg( hal_ll_uart_get_reg( map->base, HAL_LL_UART_REG_RBR_THR_DLL ), wr_data );
}

void hal_ll_uart_write_polling( const handle_t *handle, uint8_t wr_data ) {
    const hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    uint32_t time_counter = map->timeout_polling_write;

    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_RBR_THR_DLL ), wr_data );

    // Wait until the byte leaves the FIFO, so nothing is lost if the module is closed or changed after a write.
    while ( 0U == check_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_USR ), HAL_LL_UART_USR_TFE ) ) {
        // Timeout check.
        if ( 0U == time_counter ) {
            return;
        }
        time_counter--;
    }
}

uint8_t hal_ll_uart_read( const handle_t *handle ) {
    const hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    return ( uint8_t )read_reg( hal_ll_uart_get_reg( map->base, HAL_LL_UART_REG_RBR_THR_DLL ) );
}

uint8_t hal_ll_uart_read_polling( const handle_t *handle ) {
    const hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;

    while ( 0U == check_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_LSR ), HAL_LL_UART_LSR_DR ) ) {
        // Wait for data to be received.
    }

    return ( uint8_t )read_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_RBR_THR_DLL ) );
}

// --------------------------------------------------------- EXCEPTION HANDLERS
static void hal_ll_uart_isr( uint8_t module_index ) {
    const hal_ll_uart_hw_specifics_map_t *map = &hal_ll_uart_hw_specifics_map[ module_index ];
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    bool is_registered = ( NULL != irq_handler ) && ( 0U != objects[ module_index ] );
    uint32_t request;

    clear_reg_bit( hal_ll_uart_reg32( HAL_LL_ICU_IELSR_BASE_ADDRESS + ( ( uint32_t )map->nvic * 4U ) ), HAL_LL_UART_ICU_IELSR_IR );

    request = read_reg_bits( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IIR_FCR ), HAL_LL_UART_IIR_ID_MASK );
    while ( HAL_LL_UART_IIR_NONE != request ) {
        switch ( request ) {
            case HAL_LL_UART_IIR_TX_EMPTY:
                if ( is_registered ) {
                    irq_handler( objects[ module_index ], HAL_LL_UART_IRQ_TX );
                }
                break;

            case HAL_LL_UART_IIR_RX_DATA:
            case HAL_LL_UART_IIR_RX_TIMEOUT:
                if ( is_registered && ( 0U != check_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_LSR ), HAL_LL_UART_LSR_DR ) ) ) {
                    irq_handler( objects[ module_index ], HAL_LL_UART_IRQ_RX );
                } else {
                    // Reading clears a request which has no data or no handler.
                    ( void )read_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_RBR_THR_DLL ) );
                }
                break;

            case HAL_LL_UART_IIR_LINE_STATUS:
                ( void )read_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_LSR ) );
                break;

            case HAL_LL_UART_IIR_BUSY:
                ( void )read_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_USR ) );
                break;

            default:
                // Other requests are not enabled.
                break;
        }

        request = read_reg_bits( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IIR_FCR ), HAL_LL_UART_IIR_ID_MASK );
    }
}

#ifdef UART_MODULE_1
/*!< @brief UART1 interrupt. */
static void hal_ll_uart1_isr( void ) {
    hal_ll_uart_isr( hal_ll_uart_module_num( UART_MODULE_1 ) );
}
#endif

#ifdef UART_MODULE_2
/*!< @brief UART2 interrupt. */
static void hal_ll_uart2_isr( void ) {
    hal_ll_uart_isr( hal_ll_uart_module_num( UART_MODULE_2 ) );
}
#endif

#ifdef UART_MODULE_3
/*!< @brief UART3 interrupt. */
static void hal_ll_uart3_isr( void ) {
    hal_ll_uart_isr( hal_ll_uart_module_num( UART_MODULE_3 ) );
}
#endif

#ifdef UART_MODULE_4
/*!< @brief UART4 interrupt. */
static void hal_ll_uart4_isr( void ) {
    hal_ll_uart_isr( hal_ll_uart_module_num( UART_MODULE_4 ) );
}
#endif

extern const fsp_vector_t g_vector_table[ UART_MODULE_COUNT ];
/*!< @brief Vectors of the first interrupt controller events, in the order of UARTn_NVIC values. */
const fsp_vector_t g_vector_table[ UART_MODULE_COUNT ] __attribute__(( section( ".application_vectors" ) )) __attribute__(( __used__ )) = {
    #ifdef UART_MODULE_1
    [ UART1_NVIC ] = hal_ll_uart1_isr,
    #endif
    #ifdef UART_MODULE_2
    [ UART2_NVIC ] = hal_ll_uart2_isr,
    #endif
    #ifdef UART_MODULE_3
    [ UART3_NVIC ] = hal_ll_uart3_isr,
    #endif
    #ifdef UART_MODULE_4
    [ UART4_NVIC ] = hal_ll_uart4_isr,
    #endif
};

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static hal_ll_pin_name_t hal_ll_uart_check_pins( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin,
                                                 hal_ll_uart_pin_id *index_list,
                                                 const hal_ll_uart_handle_register_t *handle_map ) {
    static const uint16_t tx_map_size = ( sizeof( hal_ll_uart_tx_map ) / sizeof( hal_ll_uart_pin_map_t ) );
    static const uint16_t rx_map_size = ( sizeof( hal_ll_uart_rx_map ) / sizeof( hal_ll_uart_pin_map_t ) );
    hal_ll_pin_name_t hal_ll_module_id = HAL_LL_PIN_NC;

    if ( ( HAL_LL_PIN_NC == tx_pin ) || ( HAL_LL_PIN_NC == rx_pin ) || ( tx_pin == rx_pin ) ) {
        return HAL_LL_PIN_NC;
    }

    // Pins which are opened again keep their module, otherwise they would be taken away from it.
    for ( uint8_t i = 0; i < ( uint8_t )UART_MODULE_COUNT; i++ ) {
        if ( ( hal_ll_uart_hw_specifics_map[ i ].pins.tx_pin.pin_name == tx_pin ) &&
             ( hal_ll_uart_hw_specifics_map[ i ].pins.rx_pin.pin_name == rx_pin ) ) {
            return i;
        }
    }

    for ( uint16_t tx_index = 0; tx_index < tx_map_size; tx_index++ ) {
        if ( hal_ll_uart_tx_map[ tx_index ].pin == tx_pin ) {
            for ( uint16_t rx_index = 0; rx_index < rx_map_size; rx_index++ ) {
                if ( ( hal_ll_uart_rx_map[ rx_index ].pin == rx_pin ) &&
                     ( hal_ll_uart_rx_map[ rx_index ].module_index == hal_ll_uart_tx_map[ tx_index ].module_index ) ) {
                    // Get module number.
                    hal_ll_module_id = hal_ll_uart_tx_map[ tx_index ].module_index;

                    // Map pin names.
                    index_list[ hal_ll_module_id ].pin_tx = tx_index;
                    index_list[ hal_ll_module_id ].pin_rx = rx_index;

                    // Check if module is taken.
                    if ( NULL == handle_map[ hal_ll_module_id ].hal_drv_uart_handle ) {
                        return hal_ll_module_id;
                    }
                }
            }
        }
    }

    // All modules are taken, the last one is used again.
    return hal_ll_module_id;
}

static hal_ll_uart_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t hal_ll_module_count = UART_MODULE_COUNT;
    // Read once, the handle is reached through several pointers.
    const hal_ll_base_addr_t base = hal_ll_uart_get_base_from_hal_handle;

    while ( 0U != hal_ll_module_count ) {
        hal_ll_module_count--;
        if ( base == hal_ll_uart_hw_specifics_map[ hal_ll_module_count ].base ) {
            return &hal_ll_uart_hw_specifics_map[ hal_ll_module_count ];
        }
    }

    return &hal_ll_uart_hw_specifics_map[ UART_MODULE_COUNT ];
}

static void hal_ll_uart_set_clock( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    if ( hal_ll_state ) {
        // Clock source is selected first, switching it on an active UART disturbs register writes.
        write_reg( hal_ll_uart_reg32( HAL_LL_CRG_COM_SET_CLK_REG_ADDR ), 1UL << map->clock_select_bit );
        write_reg( hal_ll_uart_reg32( HAL_LL_CRG_COM_SET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );
    } else {
        write_reg( hal_ll_uart_reg32( HAL_LL_CRG_COM_RESET_CLK_REG_ADDR ), 1UL << map->clock_enable_bit );
    }
}

static void hal_ll_uart_map_pins( uint8_t module_index, const hal_ll_uart_pin_id *index_list ) {
    hal_ll_uart_pins_t *pins = &hal_ll_uart_hw_specifics_map[ module_index ].pins;

    pins->tx_pin.pin_name = hal_ll_uart_tx_map[ index_list[ module_index ].pin_tx ].pin;
    pins->rx_pin.pin_name = hal_ll_uart_rx_map[ index_list[ module_index ].pin_rx ].pin;
    pins->tx_pin.pin_af = hal_ll_uart_tx_map[ index_list[ module_index ].pin_tx ].af;
    pins->rx_pin.pin_af = hal_ll_uart_rx_map[ index_list[ module_index ].pin_rx ].af;
}

static void hal_ll_uart_alternate_functions_set_state( const hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( ( HAL_LL_PIN_NC != map->pins.tx_pin.pin_name ) && ( HAL_LL_PIN_NC != map->pins.rx_pin.pin_name ) ) {
        module.pins[ 0 ] = VALUE( map->pins.tx_pin.pin_name, map->pins.tx_pin.pin_af );
        module.pins[ 1 ] = VALUE( map->pins.rx_pin.pin_name, map->pins.rx_pin.pin_af );
        module.pins[ 2 ] = GPIO_MODULE_STRUCT_END;

        module.configs[ 0 ] = GPIO_CFG_DIGITAL_INPUT;
        module.configs[ 1 ] = GPIO_CFG_DIGITAL_INPUT | GPIO_CFG_PORT_PULL_UP_ENABLE;
        module.configs[ 2 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

static void hal_ll_uart_reset( hal_ll_base_addr_t hal_ll_hw_reg ) {
    uint32_t time_counter = HAL_LL_UART_RESET_TIMEOUT;

    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_SRR ), HAL_LL_UART_SRR_RESET );

    while ( ( 0U != check_reg_bit( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_USR ), HAL_LL_UART_USR_BUSY ) ) && ( 0U != time_counter ) ) {
        time_counter--;
    }
}

static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map ) {
    hal_ll_base_addr_t hal_ll_hw_reg = map->base;
    system_clocks_t system_clocks;
    uint32_t interrupts;
    uint32_t divisor;
    uint32_t lcr;

    SYSTEM_GetClocksFrequency( &system_clocks );

    hal_ll_uart_set_clock( map, true );

    interrupts = read_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ) );
    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), 0 );
    hal_ll_uart_reset( hal_ll_hw_reg );

    // Divisor in 1/16 steps is clock / (16 * baud) * 16, rounded to the nearest value.
    divisor = ( system_clocks.sysclk + ( map->baud_rate.baud / 2U ) ) / map->baud_rate.baud;
    if ( divisor < HAL_LL_UART_DIVISOR_MIN ) {
        divisor = HAL_LL_UART_DIVISOR_MIN;
    } else if ( divisor > HAL_LL_UART_DIVISOR_MAX ) {
        divisor = HAL_LL_UART_DIVISOR_MAX;
    } else {
        // Divisor is in the supported range.
    }
    map->baud_rate.real_baud = system_clocks.sysclk / divisor;

    // Data bits 5, 6, 7 and 8 are 0, 1, 2 and 3 in the register.
    lcr = ( uint32_t )map->data_bit - ( uint32_t )HAL_LL_UART_DATA_BITS_5;
    if ( HAL_LL_UART_STOP_BITS_TWO == map->stop_bit ) {
        lcr |= 1UL << HAL_LL_UART_LCR_STOP;
    }
    if ( HAL_LL_UART_PARITY_NONE != map->parity ) {
        lcr |= 1UL << HAL_LL_UART_LCR_PEN;
        if ( HAL_LL_UART_PARITY_EVEN == map->parity ) {
            lcr |= 1UL << HAL_LL_UART_LCR_EPS;
        }
    }

    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_MCR ), 0 );
    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IIR_FCR ), HAL_LL_UART_FCR_ENABLE );

    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_LCR ), 1UL << HAL_LL_UART_LCR_DLAB );
    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_DLF ), divisor & 0x0FU );
    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_RBR_THR_DLL ), ( divisor >> 4 ) & 0xFFU );
    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), ( divisor >> 12 ) & 0xFFU );
    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_LCR ), lcr );

    hal_ll_uart_alternate_functions_set_state( map, true );

    write_reg( hal_ll_uart_get_reg( hal_ll_hw_reg, HAL_LL_UART_REG_IER_DLH ), interrupts );
}

// ------------------------------------------------------------------------- END
