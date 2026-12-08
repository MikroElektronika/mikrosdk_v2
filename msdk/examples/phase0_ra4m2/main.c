/*!
 * @file  main.c
 * @brief Phase 0 spike: GPIO + UART on Clicker 4 for RA4M2, with the SDK
 *        compiled from source and configured by headers only.
 *
 * Blinks LED_1 and prints a counter on the mikroBUS 1 UART (P409 TX, P408 RX).
 * The configuration lives in config/msdk_necto_config.h and
 * config/msdk_user_config.h, not in this file.
 */

#include "mikrosdk.h"
#include "delays.h"

static digital_out_t led;
static uart_t uart;
static uart_config_t uart_cfg;
static uint8_t uart_rx_buffer[64];
static uint8_t uart_tx_buffer[64];

int main( void )
{
    uint8_t counter = 0U;
    char message[] = "count: 0\r\n";

    /* Preinit is called by the MikroC.Core startup on targets that need it. */

    (void)digital_out_init( &led, LED_1 );

    uart_configure_default( &uart_cfg );
    uart_cfg.rx_pin = MIKROBUS_1_RX;
    uart_cfg.tx_pin = MIKROBUS_1_TX;
    uart_cfg.tx_ring_size = sizeof( uart_tx_buffer );
    uart_cfg.rx_ring_size = sizeof( uart_rx_buffer );
    uart.tx_ring_buffer = uart_tx_buffer;
    uart.rx_ring_buffer = uart_rx_buffer;

    if ( UART_SUCCESS == uart_open( &uart, &uart_cfg ) )
    {
        (void)uart_set_baud( &uart, 115200UL );
        uart_set_blocking( &uart, true );
    }

    for ( ; ; )
    {
        (void)digital_out_toggle( &led );
        message[7] = (char)( '0' + ( counter % 10U ) );
        (void)uart_print( &uart, message );
        counter++;
        Delay_ms( 500 );
    }

    return 0;
}
