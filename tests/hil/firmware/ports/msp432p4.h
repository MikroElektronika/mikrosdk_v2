/*!
 * @file  msp432p4.h
 * @brief Test stimulus for MSP432P4: PxREN and PxOUT work in peripheral mode too.
 */
#ifndef HIL_PORT_MSP432P4_H
#define HIL_PORT_MSP432P4_H

#define HIL_RAW(_pin) ( *( volatile uint8_t * )( _pin ).base & ( _pin ).mask )

#define HIL_PORT_CAN_PULL
/* The whole port is pulled, except outputs: boards connect pins of one port through LED and
   pull resistor networks, which a single internal pull (about 35k) can not overcome. */
#define HIL_REG(_pin) ( ( hal_ll_gpio_base_handle_t * )( _pin ).base )
#define hil_port_pull(_pin,_level) \
    if ( _level ) { HIL_REG( _pin )->out |= ( uint8_t )~HIL_REG( _pin )->dir; } \
    else { HIL_REG( _pin )->out &= HIL_REG( _pin )->dir; } \
    HIL_REG( _pin )->ren |= ( uint8_t )~HIL_REG( _pin )->dir

/* Open drain on a pin which is configured as an input: for lines with external pull up resistors. */
#define HIL_PORT_CAN_HOLD
#define hil_port_hold_low(_pin) \
    { HIL_REG( _pin )->out &= ( uint8_t )~( _pin ).mask; HIL_REG( _pin )->dir |= ( _pin ).mask; }
#define hil_port_release(_pin) \
    { HIL_REG( _pin )->dir &= ( uint8_t )~( _pin ).mask; }

/* Not zero while the pin is an output, for drivers which release the line like open drain. */
#define HIL_PORT_CAN_SEE_DRIVE
#define HIL_DRIVEN(_pin) ( ( ( hal_ll_gpio_base_handle_t * )( _pin ).base )->dir & ( _pin ).mask )

#define HIL_PORT_UART_LOOPBACK
#define HIL_PORT_SPI_LOOPBACK

/* UCLISTEN of all eUSCI modules, written while the module is in reset. */
static void hil_port_loopback( uint8_t state )
{
    uint8_t index;
    uint32_t module_base;
    volatile uint16_t *control;
    volatile uint16_t *listen;
    volatile uint16_t *enabled;
    uint16_t interrupts;

    for ( index = 0; index < 8; index++ )
    {
        module_base = 0x40001000UL + ( uint32_t )index * 0x400UL;
        control = ( volatile uint16_t * )module_base;
        listen = ( volatile uint16_t * )( module_base + ( ( index < 4 ) ? 0x0AUL : 0x08UL ) );
        enabled = ( volatile uint16_t * )( module_base + ( ( index < 4 ) ? 0x1AUL : 0x2AUL ) );
        /* I2C has no loopback. */
        if ( ( *control & 1 ) || ( ( *control & 0x0700U ) == 0x0700U ) )
        {
            continue;
        }
        interrupts = *enabled;
        *control |= 1;
        if ( state )
        {
            *listen |= 0x80U;
        }
        else
        {
            *listen &= ~0x80U;
        }
        *control &= ~1;
        *enabled = interrupts;
    }
}

#endif
