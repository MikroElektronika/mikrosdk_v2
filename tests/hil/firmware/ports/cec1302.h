/*!
 * @file  cec1302.h
 * @brief Test stimulus for CEC1302: pulls are in the pin control register and work with every function.
 */
#ifndef HIL_PORT_CEC1302_H
#define HIL_PORT_CEC1302_H

#define HIL_RAW(_pin) ( *( volatile uint8_t * )( ( _pin ).base + 0x80UL ) & ( _pin ).mask )
#define HIL_OUT(_pin) ( *( volatile uint8_t * )( _pin ).base )

static volatile uint32_t *hil_port_control( hil_pin_t *pin )
{
    uint32_t name = ( pin->base - 0x40081280UL ) * 8;
    uint8_t mask = pin->mask;

    while ( mask > 1 )
    {
        mask >>= 1;
        name++;
    }

    return ( volatile uint32_t * )( 0x40081000UL + name * 4 );
}

#define HIL_PORT_CAN_PULL
#define hil_port_pull(_pin,_level) hil_port_set( &( _pin ), 0x3UL, ( _level ) ? 0x1UL : 0x2UL )

static void hil_port_set( hil_pin_t *pin, uint32_t clear, uint32_t set )
{
    volatile uint32_t *control = hil_port_control( pin );

    *control = ( *control & ~clear ) | set;
}

/* Open drain on a pin which is configured as an input: for lines with external pull up resistors. */
#define HIL_PORT_CAN_HOLD
#define hil_port_hold_low(_pin) \
    { HIL_OUT( _pin ) &= ( uint8_t )~( _pin ).mask; hil_port_set( &( _pin ), 0, 0x200UL ); }
#define hil_port_release(_pin) \
    { hil_port_set( &( _pin ), 0x200UL, 0 ); }

/* Not zero while the pin is an output, for drivers which release the line like open drain. */
#define HIL_PORT_CAN_SEE_DRIVE
#define HIL_DRIVEN(_pin) ( *hil_port_control( &( _pin ) ) & 0x200UL )

/* Loopback mode of the UART. SPI modules do not have it. */
#define HIL_PORT_UART_LOOPBACK
static void hil_port_loopback( uint8_t state )
{
    volatile uint8_t *modem_control = ( volatile uint8_t * )0x400F1C04UL;

    if ( state )
    {
        *modem_control |= 0x10U;
    }
    else
    {
        *modem_control &= 0xEFU;
    }
}

#endif
