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
 * @brief UART HAL LOW LEVEL layer implementation for eUSCI_A modules of the MSP432P4 family.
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

#define HAL_LL_UART_CTLW0_SWRST         (0x0001U)
#define HAL_LL_UART_CTLW0_SSEL_SMCLK    (0x0080U)
#define HAL_LL_UART_CTLW0_SPB           (0x0800U)
#define HAL_LL_UART_CTLW0_7BIT          (0x1000U)
#define HAL_LL_UART_CTLW0_PAR_EVEN      (0x4000U)
#define HAL_LL_UART_CTLW0_PEN           (0x8000U)

#define HAL_LL_UART_MCTLW_OS16          (0x0001U)
#define HAL_LL_UART_MCTLW_BRF_OFFSET    (4)
#define HAL_LL_UART_MCTLW_BRS_OFFSET    (8)
#define HAL_LL_UART_OVERSAMPLING        (16)

#define HAL_LL_UART_RX_FLAG             (0x0001U)
#define HAL_LL_UART_TX_FLAG             (0x0002U)

#define HAL_LL_UART_MIN_DIVIDER         (3)
#define HAL_LL_UART_MAX_BRW             (0xFFFFUL)
#define HAL_LL_UART_FRACTION_SCALE      (10000UL)

#define HAL_LL_UART_AF_CONFIG_TX        ( GPIO_CFG_MODE_INPUT )
#define HAL_LL_UART_AF_CONFIG_RX        ( GPIO_CFG_MODE_INPUT | GPIO_CFG_PULL_UP )

// -------------------------------------------------------------- PRIVATE TYPES
/*!< @brief eUSCI_A register structure. */
typedef struct {
    volatile uint16_t ctlw0;
    volatile uint16_t ctlw1;
    uint16_t __unused0;
    volatile uint16_t brw;
    volatile uint16_t mctlw;
    volatile uint16_t statw;
    volatile uint16_t rxbuf;
    volatile uint16_t txbuf;
    volatile uint16_t abctl;
    volatile uint16_t irctl;
    uint16_t __unused1[ 3 ];
    volatile uint16_t ie;
    volatile uint16_t ifg;
    volatile uint16_t vector;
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

/*!< @brief Second stage modulation for a fractional part of the divider. */
typedef struct {
    uint16_t fraction;
    uint8_t modulation;
} hal_ll_uart_modulation_t;

// ------------------------------------------------------------------ VARIABLES
/*!< @brief UCBRSx settings from the MSP432P4 technical reference manual. */
static const hal_ll_uart_modulation_t hal_ll_uart_modulation_map[] = {
    { 0,    0x00 }, { 529,  0x01 }, { 715,  0x02 }, { 835,  0x04 },
    { 1001, 0x08 }, { 1252, 0x10 }, { 1430, 0x20 }, { 1670, 0x11 },
    { 2147, 0x21 }, { 2224, 0x22 }, { 2503, 0x44 }, { 3000, 0x25 },
    { 3335, 0x49 }, { 3575, 0x4A }, { 3753, 0x52 }, { 4003, 0x92 },
    { 4286, 0x53 }, { 4378, 0x55 }, { 5002, 0xAA }, { 5715, 0x6B },
    { 6003, 0xAD }, { 6254, 0xB5 }, { 6432, 0xB6 }, { 6667, 0xD6 },
    { 7001, 0xB7 }, { 7147, 0xBB }, { 7503, 0xDD }, { 7861, 0xED },
    { 8004, 0xEE }, { 8333, 0xBF }, { 8464, 0xDF }, { 8572, 0xEF },
    { 8751, 0xF7 }, { 9004, 0xFB }, { 9170, 0xFD }, { 9288, 0xFE }
};

/*!< @brief UART hardware specific info. */
static hal_ll_uart_hw_specifics_map_t hal_ll_uart_hw_specifics_map[ UART_MODULE_COUNT + 1 ] = {
    { EUSCI_A0_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_0 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, { 115200, 0 }, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000 },
    { EUSCI_A1_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_1 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, { 115200, 0 }, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000 },
    { EUSCI_A2_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_2 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, { 115200, 0 }, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000 },
    { EUSCI_A3_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_3 ), { { HAL_LL_PIN_NC, 0 }, { HAL_LL_PIN_NC, 0 } }, { 115200, 0 }, HAL_LL_UART_PARITY_DEFAULT, HAL_LL_UART_STOP_BITS_DEFAULT, HAL_LL_UART_DATA_BITS_DEFAULT, 10000 },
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
static void hal_ll_uart_set_baud_bare_metal( hal_ll_uart_hw_specifics_map_t *map );
static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map );
static uint8_t hal_ll_uart_get_nvic( uint8_t module_index );
static void hal_ll_uart_irq_process( hal_ll_base_addr_t base, uint8_t module_index );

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
    low_level_handle = hal_ll_uart_get_handle;
    hal_ll_uart_hw_specifics_map_local = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( ( HAL_LL_MODULE_ERROR == hal_ll_uart_hw_specifics_map_local->base ) || !baud ||
         ( ( hal_ll_rcc_get_smclk() / baud ) < HAL_LL_UART_MIN_DIVIDER ) ) {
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

    // eUSCI supports only one or two stop bits.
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

    // eUSCI supports only seven or eight data bits.
    if ( ( HAL_LL_UART_DATA_BITS_7 != data_bit ) && ( HAL_LL_UART_DATA_BITS_8 != data_bit ) ) {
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
        hal_ll_hw_reg->ctlw0 = HAL_LL_UART_CTLW0_SWRST;
        hal_ll_uart_alternate_functions_set_state( hal_ll_uart_hw_specifics_map_local, false );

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

    if ( HAL_LL_UART_IRQ_RX == irq ) {
        hal_ll_hw_reg->ie |= HAL_LL_UART_RX_FLAG;
    } else if ( HAL_LL_UART_IRQ_TX == irq ) {
        hal_ll_hw_reg->ie |= HAL_LL_UART_TX_FLAG;
    }

    hal_ll_core_enable_irq( hal_ll_uart_get_nvic( hal_ll_uart_hw_specifics_map_local->module_index ) );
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
        hal_ll_hw_reg->ie &= ~( uint32_t )HAL_LL_UART_RX_FLAG;
    } else if ( HAL_LL_UART_IRQ_TX == irq ) {
        hal_ll_hw_reg->ie &= ~( uint32_t )HAL_LL_UART_TX_FLAG;
    }

    if ( !( hal_ll_hw_reg->ie & ( HAL_LL_UART_RX_FLAG | HAL_LL_UART_TX_FLAG ) ) ) {
        hal_ll_core_disable_irq( hal_ll_uart_get_nvic( map->module_index ) );
    }
}

void hal_ll_uart_write( handle_t *handle, uint8_t wr_data ) {
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR != map->base ) {
        ( ( hal_ll_uart_base_handle_t * )map->base )->txbuf = wr_data;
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

    while ( !( hal_ll_hw_reg->ifg & HAL_LL_UART_TX_FLAG ) ) {
        if ( !time_counter-- ) {
            return;
        }
        // Default timeout has to be longer than one byte at the lowest baud rate.
        Delay_1us();
    }
    hal_ll_hw_reg->txbuf = wr_data;
}

uint8_t hal_ll_uart_read( handle_t *handle ) {
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return 0;
    }

    // Reading the buffer clears the interrupt flag and all receive errors.
    return ( uint8_t )( ( hal_ll_uart_base_handle_t * )map->base )->rxbuf;
}

uint8_t hal_ll_uart_read_polling( handle_t *handle ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg;
    hal_ll_uart_hw_specifics_map_t *map = hal_ll_get_specifics( hal_ll_uart_get_module_state_address );

    if ( HAL_LL_MODULE_ERROR == map->base ) {
        return 0;
    }
    hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;

    while ( !( hal_ll_hw_reg->ifg & HAL_LL_UART_RX_FLAG ) ) {
        // Wait for data.
    }

    return ( uint8_t )hal_ll_hw_reg->rxbuf;
}

// ------------------------------------------------------------- INTERRUPT HANDLERS
void MARK_AS_IRQ_HANDLER EUSCIA0_IRQHandler( void ) MIKROC_IV( UART0_NVIC ) {
    hal_ll_uart_irq_process( EUSCI_A0_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_0 ) );
}

void MARK_AS_IRQ_HANDLER EUSCIA1_IRQHandler( void ) MIKROC_IV( UART1_NVIC ) {
    hal_ll_uart_irq_process( EUSCI_A1_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_1 ) );
}

void MARK_AS_IRQ_HANDLER EUSCIA2_IRQHandler( void ) MIKROC_IV( UART2_NVIC ) {
    hal_ll_uart_irq_process( EUSCI_A2_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_2 ) );
}

void MARK_AS_IRQ_HANDLER EUSCIA3_IRQHandler( void ) MIKROC_IV( UART3_NVIC ) {
    hal_ll_uart_irq_process( EUSCI_A3_BASE_ADDRESS, hal_ll_uart_module_num( UART_MODULE_3 ) );
}

// ----------------------------------------------- PRIVATE FUNCTION DEFINITIONS
static void hal_ll_uart_irq_process( hal_ll_base_addr_t base, uint8_t module_index ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )base;

    // Flags are cleared by accessing the data buffers inside of the handler.
    if ( hal_ll_hw_reg->ie & hal_ll_hw_reg->ifg & HAL_LL_UART_RX_FLAG ) {
        irq_handler( objects[ module_index ], HAL_LL_UART_IRQ_RX );
    }
    if ( hal_ll_hw_reg->ie & hal_ll_hw_reg->ifg & HAL_LL_UART_TX_FLAG ) {
        irq_handler( objects[ module_index ], HAL_LL_UART_IRQ_TX );
    }
}

static uint8_t hal_ll_uart_get_nvic( uint8_t module_index ) {
    return UART0_NVIC + module_index;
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
 * @brief  Sets the baud rate.
 *
 * Clock is divided with N = SMCLK / baud. With 16 or more clocks per bit,
 * oversampling is used. The fractional part of N is compensated with bit
 * clock modulation.
 */
static void hal_ll_uart_set_baud_bare_metal( hal_ll_uart_hw_specifics_map_t *map ) {
    static const uint8_t modulation_map_size = ( sizeof( hal_ll_uart_modulation_map ) / sizeof( hal_ll_uart_modulation_t ) );
    hal_ll_uart_base_handle_t *hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;
    uint32_t clock = hal_ll_rcc_get_smclk();
    uint32_t baud = map->baud_rate.baud;
    uint32_t divider = clock / baud;
    uint32_t remainder = clock % baud;
    uint32_t fraction;
    uint32_t eighths;
    uint8_t modulation = 0;
    uint8_t index;

    // Scale both values down, so the multiplication fits into 32 bits.
    while ( remainder > ( 0xFFFFFFFFUL / HAL_LL_UART_FRACTION_SCALE ) ) {
        remainder >>= 1;
        baud >>= 1;
    }
    fraction = ( remainder * HAL_LL_UART_FRACTION_SCALE ) / baud;

    for ( index = 0; index < modulation_map_size; index++ ) {
        if ( fraction >= hal_ll_uart_modulation_map[ index ].fraction ) {
            modulation = hal_ll_uart_modulation_map[ index ].modulation;
        }
    }

    if ( divider >= HAL_LL_UART_OVERSAMPLING ) {
        if ( ( divider / HAL_LL_UART_OVERSAMPLING ) > HAL_LL_UART_MAX_BRW ) {
            divider = HAL_LL_UART_MAX_BRW * HAL_LL_UART_OVERSAMPLING;
        }
        hal_ll_hw_reg->brw = divider / HAL_LL_UART_OVERSAMPLING;
        hal_ll_hw_reg->mctlw = ( ( uint16_t )modulation << HAL_LL_UART_MCTLW_BRS_OFFSET ) |
                               ( ( divider % HAL_LL_UART_OVERSAMPLING ) << HAL_LL_UART_MCTLW_BRF_OFFSET ) |
                               HAL_LL_UART_MCTLW_OS16;
    } else {
        hal_ll_hw_reg->brw = divider;
        hal_ll_hw_reg->mctlw = ( uint16_t )modulation << HAL_LL_UART_MCTLW_BRS_OFFSET;
    }

    // Every modulation bit prolongs one of eight data bits for one clock.
    eighths = divider * 8;
    while ( modulation ) {
        eighths += modulation & 1;
        modulation >>= 1;
    }
    map->baud_rate.real_baud = ( clock * 8 ) / eighths;
}

static void hal_ll_uart_init( hal_ll_uart_hw_specifics_map_t *map ) {
    hal_ll_uart_base_handle_t *hal_ll_hw_reg = ( hal_ll_uart_base_handle_t * )map->base;
    uint16_t control = HAL_LL_UART_CTLW0_SSEL_SMCLK;
    // Software reset clears interrupt enable bits, so they are restored after it.
    uint16_t enabled_interrupts = hal_ll_hw_reg->ie;

    if ( HAL_LL_UART_PARITY_NONE != map->parity ) {
        control |= HAL_LL_UART_CTLW0_PEN;
        if ( HAL_LL_UART_PARITY_EVEN == map->parity ) {
            control |= HAL_LL_UART_CTLW0_PAR_EVEN;
        }
    }
    if ( HAL_LL_UART_STOP_BITS_TWO == map->stop_bit ) {
        control |= HAL_LL_UART_CTLW0_SPB;
    }
    if ( HAL_LL_UART_DATA_BITS_7 == map->data_bit ) {
        control |= HAL_LL_UART_CTLW0_7BIT;
    }

    hal_ll_hw_reg->ctlw0 = HAL_LL_UART_CTLW0_SWRST;
    hal_ll_uart_alternate_functions_set_state( map, true );
    hal_ll_hw_reg->ctlw0 = control | HAL_LL_UART_CTLW0_SWRST;
    hal_ll_uart_set_baud_bare_metal( map );
    hal_ll_hw_reg->ctlw0 = control;
    hal_ll_hw_reg->ie = enabled_interrupts;
}
// ------------------------------------------------------------------------- END
