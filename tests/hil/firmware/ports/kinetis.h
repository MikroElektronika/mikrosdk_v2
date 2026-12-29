/*!
 * @file  kinetis.h
 * @brief Test stimulus for Kinetis: pulls are in the pin control register and work with every digital function.
 */
#ifndef HIL_PORT_KINETIS_H
#define HIL_PORT_KINETIS_H

/* SWD_CLK and SWD_DIO. */
#define HIL_IS_DEBUG(_name) ( ( GPIO_PA0 == ( _name ) ) || ( GPIO_PA3 == ( _name ) ) )

#define HIL_REG(_pin,_offset) ( *( volatile uint32_t * )( ( uint32_t )( _pin ).base + ( _offset ) ) )
#define HIL_RAW(_pin) ( ( HIL_REG( _pin, 0x10UL ) & ( _pin ).mask ) ? 1 : 0 )

#define HIL_PORT_CAN_PULL
#define hil_port_pull(_pin,_level) hil_port_set_pull( &( _pin ), _level )

/* GPIO modules are 0x40 apart, port control modules 0x1000. */
static void hil_port_set_pull( hil_pin_t *pin, uint8_t level )
{
    uint32_t address = 0x40049000UL + ( ( uint32_t )pin->base - 0x400FF000UL ) * 0x40UL;
    uint32_t mask = pin->mask;

    while ( mask > 1 )
    {
        mask >>= 1;
        address += 4;
    }
    /* The interrupt flag is cleared by writing one. */
    *( volatile uint32_t * )address = ( *( volatile uint32_t * )address & ~0x01000003UL ) | ( level ? 3UL : 2UL );
}

#define HIL_PORT_CAN_HOLD
#define hil_port_hold_low(_pin) \
    { HIL_REG( _pin, 0x08UL ) = ( _pin ).mask; HIL_REG( _pin, 0x14UL ) |= ( _pin ).mask; }
#define hil_port_release(_pin) \
    { HIL_REG( _pin, 0x14UL ) &= ~( uint32_t )( _pin ).mask; }

#define HIL_PORT_CAN_SEE_DRIVE
#define HIL_DRIVEN(_pin) ( ( HIL_REG( _pin, 0x14UL ) & ( _pin ).mask ) ? 1 : 0 )

#endif
