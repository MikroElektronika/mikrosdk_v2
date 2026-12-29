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

#include "hal_ll_rcc.h"
#include "hal_ll_uart.h"
#include "delays.h"
#include "hal_ll_gpio.h"
#include "hal_ll_core.h"
#include "hal_ll_core_defines.h"
#include "hal_ll_uart_pin_map.h"

// ------------------------------------------------------------- PRIVATE MACROS
/*!< @brief Handle state of every module. */
static volatile hal_ll_uart_handle_register_t hal_ll_module_state[ UART_MODULE_COUNT ];

#define hal_ll_uart_get_module_state_address ( ( hal_ll_uart_handle_register_t * )*handle )
#define hal_ll_uart_get_handle ( hal_ll_uart_handle_register_t * )hal_ll_uart_get_module_state_address->hal_ll_uart_handle
#define hal_ll_uart_get_base_from_hal_handle ( ( hal_ll_uart_hw_specifics_map_t * )( ( hal_ll_uart_handle_register_t * )\
    ( ( ( hal_ll_uart_handle_register_t * )( handle ) )->hal_ll_uart_handle ) )->hal_ll_uart_handle )->base

// Registers of the logical device which the UART belongs to.
#define HAL_LL_UART_ACTIVATE_OFFSET      (0x330UL)
#define HAL_LL_UART_CONFIG_OFFSET        (0x3F0UL)
#define HAL_LL_UART_ACTIVE               (0x01U)
// Internal clock, not inverted, reset only with the supply of the MCU.
#define HAL_LL_UART_CONFIG_INTERNAL      (0x00U)

#define HAL_LL_UART_IER_RX               (0x01U)
#define HAL_LL_UART_IER_TX               (0x02U)

#define HAL_LL_UART_FCR_FIFO_ENABLE      (0x01U)
#define HAL_LL_UART_FCR_CLEAR            (0x06U)

#define HAL_LL_UART_LCR_STOP_LONG        (0x04U)
#define HAL_LL_UART_LCR_PARITY           (0x08U)
#define HAL_LL_UART_LCR_PARITY_EVEN      (0x10U)
#define HAL_LL_UART_LCR_DIVISOR_ACCESS   (0x80U)

// Interrupt output of the UART is connected only while this bit is set.
#define HAL_LL_UART_MCR_OUT2             (0x08U)

#define HAL_LL_UART_LSR_RX_READY         (0x01U)
#define HAL_LL_UART_LSR_TX_EMPTY         (0x20U)

#define HAL_LL_UART_CLOCK_STANDARD_HZ    (1843200UL)
// The datasheet has 24 MHz here, but the baud rate measured on the MCU is made from 48 MHz.
#define HAL_LL_UART_CLOCK_FAST_HZ        (48000000UL)
#define HAL_LL_UART_DIVIDER_FAST         (0x8000U)
#define HAL_LL_UART_MAX_DIVIDER          (0x7FFFUL)
#define HAL_LL_UART_OVERSAMPLING         (16)
// The standard clock is used up to this error, in tenths of a percent.
#define HAL_LL_UART_STANDARD_BAUD_ERROR  (15)
// Highest difference between the wanted and the real baud rate, in percents.
#define HAL_LL_UART_MAX_BAUD_ERROR       (3)

// Interrupt aggregator registers, UART is bit 0 of GIRQ15.
#define HAL_LL_UART_GIRQ_BASE            ( ECIA_BASE_ADDRESS + 0x8CUL )
#define HAL_LL_UART_GIRQ_SOURCE          ( *( volatile uint32_t * )( HAL_LL_UART_GIRQ_BASE + 0x0UL ) )
#define HAL_LL_UART_GIRQ_ENABLE          ( *( volatile uint32_t * )( HAL_LL_UART_GIRQ_BASE + 0x4UL ) )
#define HAL_LL_UART_GIRQ_DISABLE         ( *( volatile uint32_t * )( HAL_LL_UART_GIRQ_BASE + 0xCUL ) )
#define HAL_LL_UART_GIRQ_BIT             (0x1UL)

#define HAL_LL_UART_AF_CONFIG_TX        ( GPIO_CFG_MODE_OUTPUT )
#define HAL_LL_UART_AF_CONFIG_RX        ( GPIO_CFG_MODE_INPUT | GPIO_CFG_PULL_UP )

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief UART register structure ( 16550 compatible ). */
typedef struct {
    volatile uint8_t buffer; // Low byte of the divider with the divisor access bit.
    volatile uint8_t ier;    // High byte of the divider with the divisor access bit.
    volatile uint8_t fcr;
    volatile uint8_t lcr;
    volatile uint8_t mcr;
    volatile uint8_t lsr;
    volatile uint8_t msr;
    volatile uint8_t scratch;
} hal_ll_uart_base_handle_t;

/*!< @brief UART baud rate structure. */
typedef struct {
    uint32_t baud;
    uint32_t real_baud;
} hal_ll_uart_baud_t;

/*!< @brief UART hw specific structure. */
typedef struct {
    hal_ll_base_addr_t base;
    uint8_t module_index;
    hal_ll_uart_pins_t pins;
    hal_ll_uart_baud_t baud_rate;
    hal_ll_uart_parity_t parity;
    hal_ll_uart_stop_bits_t stop_bit;
    hal_ll_uart_data_bits_t data_bit;
    uint32_t timeout_polling_write;
} hal_ll_uart_hw_specifics_map_t;

/*!< @brief UART specific error values. */
typedef enum {
    HAL_LL_UART_SUCCESS = 0,
    HAL_LL_UART_WRONG_PINS,
    HAL_LL_UART_MODULE_ERROR,

    HAL_LL_UART_ERROR = (-1)
} hal_ll_uart_err_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief UART hardware specific info. */
static hal_ll_uart_hw_specifics_map_t hal_ll_uart_hw_specifics_map[ UART_MODULE_COUNT + 1 ] = {
    { UART0_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_0 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, { 115200, 0 }, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000 },
    { HAL_LL_MODULE_ERROR, 0xFF, { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, { 0, 0 }, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 0 }
};

static volatile hal_ll_uart_handle_register_t *low_level_handle;
static hal_ll_uart_hw_specifics_map_t *hal_ll_uart_hw_specifics_map_local;

static hal_ll_uart_isr_t irq_handler;
static handle_t objects[ UART_MODULE_COUNT ];

// ---------------------------------------------- PRIVATE FUNCTION DECLARATIONS
static uint8_t hal_ll_uart_check_pins( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin, uint8_t *tx_index, uint8_t *rx_index, hal_ll_uart_handle_register_t *handle_map );
static void hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state );
static hal_ll_uart_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle );
static uint16_t hal_ll_uart_get_divider( uint32_t baud, uint32_t *real_baud );
static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map );
static uint8_t hal_ll_uart_pending( hal_ll_uart_base_handle_t *hal_ll_hw_reg );

// ------------------------------------------------ PUBLIC FUNCTION DEFINITIONS
hal_ll_err_t hal_ll_uart_register_handle( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin, hal_ll_uart_handle_register_t *handle_map, uint8_t *hal_module_id ) {
    uint8_t tx_index;
    uint8_t rx_index;
    uint8_t module_index = hal_ll_uart_check_pins( tx_pin, rx_pin, &tx_index, &rx_index, handle_map );
    hal_ll_uart_hw_specifics_map_t *map;

    if ( HAL_LL_PIN_NC == module_index ) {
        return HAL_LL_UART_WRONG_PINS;
    }
    map = &hal_ll_uart_hw_specifics_map[ module_index ];

    if ( ( map->pins.tx_pin.pin_name != tx_pin ) || ( map->pins.rx_pin.pin_name != rx_pin ) ) {
        hal_ll_uart_alternate_functions_set_state( map, false );
        map->pins.tx_pin.pin_name = hal_ll_uart_tx_map[ tx_index ].pin;
        map->pins.tx_pin.pin_af = hal_ll_uart_tx_map[ tx_index ].af;
        map->pins.rx_pin.pin_name = hal_ll_uart_rx_map[ rx_index ].pin;
        map->pins.rx_pin.pin_af = hal_ll_uart_rx_map[ rx_index ].af;
        hal_ll_uart_alternate_functions_set_state( map, true );
        handle_map[ module_index ].init_ll_state = false;
    }

    *hal_module_id = module_index;
    hal_ll_module_state[ module_index ].hal_ll_uart_handle = ( handle_t * )&map->base;
    handle_map[ module_index ].hal_ll_uart_handle = ( handle_t * )&hal_ll_module_state[ module_index ].hal_ll_uart_handle;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_module_configure_uart( handle_t *handle ) {
    hal_ll_uart_handle_register_t *hal_handle = ( hal_ll_uart_handle_register_t * )*handle;
    uint8_t module_index;

    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) {
        return HAL_LL_UART_MODULE_ERROR;
    }
    module_index = hal_ll_uart_hw_specifics_map_local->module_index;

    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );

    hal_ll_module_state[ module_index ].hal_ll_uart_handle = ( handle_t * )&hal_ll_uart_hw_specifics_map[ module_index ].base;
    hal_ll_module_state[ module_index ].init_ll_state = true;
    hal_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

hal_ll_err_t hal_ll_uart_set_baud( handle_t *handle, uint32_t baud ) {
    uint32_t real_baud;

    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    // Rates which can not be made with enough precision are refused, e.g. 460800 and 921600.
    if ( ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) || !hal_ll_uart_get_divider( baud, &real_baud ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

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

    // Half of a stop bit is not possible, and one and a half is possible only with five data bits.
    if ( ( HAL_LL_UART_STOP_BITS_ONE != stop_bit ) && ( HAL_LL_UART_STOP_BITS_TWO != stop_bit ) &&
         ( ( HAL_LL_UART_STOP_BITS_ONE_AND_A_HALF != stop_bit ) || ( HAL_LL_UART_DATA_BITS_5 != hal_ll_uart_hw_specifics_map_local->data_bit ) ) ) {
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

    if ( ( data_bit < HAL_LL_UART_DATA_BITS_5 ) || ( data_bit > HAL_LL_UART_DATA_BITS_8 ) ) {
        return HAL_LL_UART_MODULE_ERROR;
    }

    low_level_handle->init_ll_state = false;
    hal_ll_uart_hw_specifics_map_local->data_bit = data_bit;
    hal_ll_uart_init( hal_ll_uart_hw_specifics_map_local );
    low_level_handle->init_ll_state = true;

    return HAL_LL_UART_SUCCESS;
}

void hal_ll_uart_set_polling_write_timeout( handle_t *handle, uint32_t timeout ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_uart_hw_specifics_map_local->base ) {
        hal_ll_uart_hw_specifics_map_local->timeout_polling_write = timeout;
    }
}

void hal_ll_uart_close( handle_t *handle ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg;

    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( ( NULL != low_level_handle->hal_ll_uart_handle ) && ( HAL_LL_MODULE_ERROR != hal_ll_uart_hw_specifics_map_local->base ) ) {
        hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )hal_ll_uart_hw_specifics_map_local->base;

        hal_ll_uart_irq_disable( handle, HAL_LL_UART_IRQ_RX );
        hal_ll_uart_irq_disable( handle, HAL_LL_UART_IRQ_TX );
        hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_local, false );
        *( volatile uint8_t * )( hal_ll_uart_hw_specifics_map_local->base + HAL_LL_UART_ACTIVATE_OFFSET ) = 0;
        hal_ll_rcc_disable_clock( HAL_LL_RCC_HOST_SLP_EN, HAL_LL_RCC_SLP_UART0 );

        hal_ll_uart_hw_specifics_map_local->pins.tx_pin.pin_name = HAL_LL_PIN_NC;
        hal_ll_uart_hw_specifics_map_local->pins.tx_pin.pin_af = 0;
        hal_ll_uart_hw_specifics_map_local->pins.rx_pin.pin_name = HAL_LL_PIN_NC;
        hal_ll_uart_hw_specifics_map_local->pins.rx_pin.pin_af = 0;
        hal_ll_uart_hw_specifics_map_local->baud_rate.baud = 115200UL;
        hal_ll_uart_hw_specifics_map_local->baud_rate.real_baud = 0;
        hal_ll_uart_hw_specifics_map_local->parity = HAL_LL_UART_PARITY_DEFAULT;
        hal_ll_uart_hw_specifics_map_local->stop_bit = HAL_LL_UART_STOP_BITS_DEFAULT;
        hal_ll_uart_hw_specifics_map_local->data_bit = HAL_LL_UART_DATA_BITS_DEFAULT;

        // The handler is common for all modules, so only the object is removed.
        objects[ hal_ll_uart_hw_specifics_map_local->module_index ] = 0;

        low_level_handle->hal_ll_uart_handle = NULL;
        low_level_handle->hal_drv_uart_handle = NULL;
        low_level_handle->init_ll_state = false;
    }
}

void hal_ll_uart_register_irq_handler( handle_t *handle, hal_ll_uart_isr_t handler, handle_t obj ) {
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != hal_ll_uart_hw_specifics_map_local->base ) {
        irq_handler = handler;
        objects[ hal_ll_uart_hw_specifics_map_local->module_index ] = obj;
    }
}

void hal_ll_uart_irq_enable( handle_t *handle, hal_ll_uart_irq_t irq ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg;

    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    if ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) {
        return;
    }
    hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )hal_ll_uart_hw_specifics_map_local->base;

    HAL_LL_UART_GIRQ_ENABLE = HAL_LL_UART_GIRQ_BIT;
    if ( HAL_LL_UART_IRQ_RX == irq ) {
        hal_ll_hw_reg->ier |= HAL_LL_UART_IER_RX;
    } else if ( HAL_LL_UART_IRQ_TX == irq ) {
        hal_ll_hw_reg->ier |= HAL_LL_UART_IER_TX;
    }

    hal_ll_core_enable_irq( UART0_NVIC );
}

void hal_ll_uart_irq_disable( handle_t *handle, hal_ll_uart_irq_t irq ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg;
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    // Called from the interrupt too, so the shared pointer is not used here.
    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return;
    }
    hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;

    if ( HAL_LL_UART_IRQ_RX == irq ) {
        hal_ll_hw_reg->ier &= ( uint8_t )~HAL_LL_UART_IER_RX;
    } else if ( HAL_LL_UART_IRQ_TX == irq ) {
        hal_ll_hw_reg->ier &= ( uint8_t )~HAL_LL_UART_IER_TX;
    }

    if ( !( hal_ll_hw_reg->ier & ( HAL_LL_UART_IER_RX | HAL_LL_UART_IER_TX ) ) ) {
        hal_ll_core_disable_irq( UART0_NVIC );
        HAL_LL_UART_GIRQ_DISABLE = HAL_LL_UART_GIRQ_BIT;
    }
}

void hal_ll_uart_write( handle_t *handle, uint8_t wr_data ) {
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != map->base ) {
        ( ( hal_ll_uart_base_handle_t * )map->base )->buffer = wr_data;
    }
}

void hal_ll_uart_write_polling( handle_t *handle, uint8_t wr_data ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg;
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );
    uint32_t time_counter = map->timeout_polling_write;

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return;
    }
    hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;

    while ( !( hal_ll_hw_reg->lsr & HAL_LL_UART_LSR_TX_EMPTY ) ) {
        if ( !time_counter-- ) {
            return;
        }
        // Default timeout has to be longer than one byte at the lowest baud rate.
        Delay_1us();
    }
    hal_ll_hw_reg->buffer = wr_data;
}

uint8_t hal_ll_uart_read( handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return 0;
    }

    return ( ( hal_ll_uart_base_handle_t * )map->base )->buffer;
}

uint8_t hal_ll_uart_read_polling( handle_t *handle ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg;
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return 0;
    }
    hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;

    while ( !( hal_ll_hw_reg->lsr & HAL_LL_UART_LSR_RX_READY ) ) {
        // Wait for data.
    }

    return hal_ll_hw_reg->buffer;
}

// ------------------------------------------------------------- INTERRUPT HANDLERS
void MARK_AS_IRQ_HANDLER UART0_Handler( void ) MIKROC_IV( UART0_NVIC ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )UART0_BASE_ADDRESS;
    uint8_t pending;

    // The aggregator remembers the request, so it is cleared before the reason is handled.
    HAL_LL_UART_GIRQ_SOURCE = HAL_LL_UART_GIRQ_BIT;

    pending = hal_ll_uart_pending( hal_ll_hw_reg );
    while ( pending ) {
        if ( pending & HAL_LL_UART_IER_RX ) {
            irq_handler( objects[ hal_ll_uart_module_num( UART_MODULE_0 ) ], HAL_LL_UART_IRQ_RX );
        }
        if ( pending & HAL_LL_UART_IER_TX ) {
            irq_handler( objects[ hal_ll_uart_module_num( UART_MODULE_0 ) ], HAL_LL_UART_IRQ_TX );
        }
        pending = hal_ll_uart_pending( hal_ll_hw_reg );
    }
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
// Returns interrupts which are enabled and have a reason, as bits of the interrupt enable register.
static uint8_t hal_ll_uart_pending( hal_ll_uart_base_handle_t *hal_ll_hw_reg ) {
    uint8_t status = hal_ll_hw_reg->lsr;
    uint8_t pending = 0;

    if ( status & HAL_LL_UART_LSR_RX_READY ) {
        pending |= HAL_LL_UART_IER_RX;
    }
    if ( status & HAL_LL_UART_LSR_TX_EMPTY ) {
        pending |= HAL_LL_UART_IER_TX;
    }

    return pending & hal_ll_hw_reg->ier;
}

static uint8_t hal_ll_uart_check_pins( hal_ll_pin_name_t tx_pin, hal_ll_pin_name_t rx_pin, uint8_t *tx_index, uint8_t *rx_index, hal_ll_uart_handle_register_t *handle_map ) {
    static const uint8_t tx_map_size = ( sizeof( hal_ll_uart_tx_map ) / sizeof( hal_ll_uart_pin_map_t ) );
    static const uint8_t rx_map_size = ( sizeof( hal_ll_uart_rx_map ) / sizeof( hal_ll_uart_pin_map_t ) );
    uint8_t tx_counter;
    uint8_t rx_counter;
    uint8_t module_index = HAL_LL_PIN_NC;

    if ( ( HAL_LL_PIN_NC == tx_pin ) || ( HAL_LL_PIN_NC == rx_pin ) ) {
        return HAL_LL_PIN_NC;
    }

    for ( tx_counter = 0; tx_counter < tx_map_size; tx_counter++ ) {
        for ( rx_counter = 0; rx_counter < rx_map_size; rx_counter++ ) {
            if ( ( hal_ll_uart_tx_map[ tx_counter ].pin == tx_pin ) && ( hal_ll_uart_rx_map[ rx_counter ].pin == rx_pin ) &&
                 ( hal_ll_uart_tx_map[ tx_counter ].module_index == hal_ll_uart_rx_map[ rx_counter ].module_index ) ) {
                module_index = hal_ll_uart_tx_map[ tx_counter ].module_index;
                *tx_index = tx_counter;
                *rx_index = rx_counter;
                // A free module has the advantage over the one which is in use.
                if ( NULL == handle_map[ module_index ].hal_drv_uart_handle ) {
                    return module_index;
                }
            }
        }
    }

    return module_index;
}

static hal_ll_uart_hw_specifics_map_t *hal_ll_get_specifics( handle_t handle ) {
    uint8_t module_count = UART_MODULE_COUNT;

    while ( module_count-- ) {
        if ( hal_ll_uart_get_base_from_hal_handle == hal_ll_uart_hw_specifics_map[ module_count ].base ) {
            return &hal_ll_uart_hw_specifics_map[ module_count ];
        }
    }

    return &hal_ll_uart_hw_specifics_map[ UART_MODULE_COUNT ];
}

static void hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_t *map, bool hal_ll_state ) {
    module_struct module;

    if ( ( HAL_LL_PIN_NC != map->pins.tx_pin.pin_name ) && ( HAL_LL_PIN_NC != map->pins.rx_pin.pin_name ) ) {
        module.pins[ 0 ] = VALUE( map->pins.tx_pin.pin_name, map->pins.tx_pin.pin_af );
        module.pins[ 1 ] = VALUE( map->pins.rx_pin.pin_name, map->pins.rx_pin.pin_af );
        module.pins[ 2 ] = GPIO_MODULE_STRUCT_END;

        module.configs[ 0 ] = HAL_LL_UART_AF_CONFIG_TX;
        module.configs[ 1 ] = HAL_LL_UART_AF_CONFIG_RX;
        module.configs[ 2 ] = GPIO_MODULE_STRUCT_END;

        hal_ll_gpio_module_struct_init( &module, hal_ll_state );
    }
}

/**
 * @brief  Gets the divider for a baud rate.
 *
 * There are two clocks to select from. The standard one is used if it is precise
 * enough, otherwise the one with a smaller error. Returns zero if the baud rate
 * is not possible with any of them.
 */
static uint16_t hal_ll_uart_get_divider( uint32_t baud, uint32_t *real_baud ) {
    uint32_t clock = HAL_LL_UART_CLOCK_STANDARD_HZ / HAL_LL_UART_OVERSAMPLING;
    uint32_t best_error = 0xFFFFFFFFUL;
    uint32_t divider;
    uint32_t rate;
    uint32_t error;
    uint16_t selected = 0;
    uint16_t source = 0;
    uint8_t index;

    if ( !baud || ( baud > ( HAL_LL_UART_CLOCK_FAST_HZ / HAL_LL_UART_OVERSAMPLING ) ) ) {
        return 0;
    }

    for ( index = 0; index < 2; index++ ) {
        divider = ( clock + ( baud / 2 ) ) / baud;
        if ( divider && ( divider <= HAL_LL_UART_MAX_DIVIDER ) ) {
            rate = clock / divider;
            error = ( rate > baud ) ? ( rate - baud ) : ( baud - rate );
            if ( error < best_error ) {
                best_error = error;
                *real_baud = rate;
                selected = source | ( uint16_t )divider;
            }
        }
        if ( best_error <= ( ( baud * HAL_LL_UART_STANDARD_BAUD_ERROR ) / 1000 ) ) {
            break;
        }
        clock = HAL_LL_UART_CLOCK_FAST_HZ / HAL_LL_UART_OVERSAMPLING;
        source = HAL_LL_UART_DIVIDER_FAST;
    }

    return ( best_error <= ( ( baud * HAL_LL_UART_MAX_BAUD_ERROR ) / 100 ) ) ? selected : 0;
}

static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;
    uint8_t line_control = ( uint8_t )( map->data_bit - HAL_LL_UART_DATA_BITS_5 );
    uint8_t enabled_interrupts;
    uint16_t divider;

    if ( HAL_LL_UART_PARITY_NONE != map->parity ) {
        line_control |= HAL_LL_UART_LCR_PARITY;
        if ( HAL_LL_UART_PARITY_EVEN == map->parity ) {
            line_control |= HAL_LL_UART_LCR_PARITY_EVEN;
        }
    }
    // One and a half with five data bits, otherwise two.
    if ( HAL_LL_UART_STOP_BITS_ONE != map->stop_bit ) {
        line_control |= HAL_LL_UART_LCR_STOP_LONG;
    }

    hal_ll_rcc_enable_clock( HAL_LL_RCC_HOST_SLP_EN, HAL_LL_RCC_SLP_UART0 );
    *( volatile uint8_t * )( map->base + HAL_LL_UART_CONFIG_OFFSET ) = HAL_LL_UART_CONFIG_INTERNAL;
    *( volatile uint8_t * )( map->base + HAL_LL_UART_ACTIVATE_OFFSET ) = HAL_LL_UART_ACTIVE;

    // Interrupts must be off, because the divider is on the same addresses as the data and interrupt registers.
    hal_ll_hw_reg->lcr = line_control;
    enabled_interrupts = hal_ll_hw_reg->ier;
    hal_ll_hw_reg->ier = 0;

    divider = hal_ll_uart_get_divider( map->baud_rate.baud, &map->baud_rate.real_baud );
    hal_ll_hw_reg->lcr = line_control | HAL_LL_UART_LCR_DIVISOR_ACCESS;
    hal_ll_hw_reg->buffer = ( uint8_t )divider;
    hal_ll_hw_reg->ier = ( uint8_t )( divider >> 8 );
    hal_ll_hw_reg->lcr = line_control;

    hal_ll_hw_reg->fcr = HAL_LL_UART_FCR_FIFO_ENABLE | HAL_LL_UART_FCR_CLEAR;
    hal_ll_hw_reg->mcr |= HAL_LL_UART_MCR_OUT2;
    hal_ll_uart_alternate_functions_set_state( map, true );
    hal_ll_hw_reg->ier = enabled_interrupts;
}
// ------------------------------------------------------------------------- END
