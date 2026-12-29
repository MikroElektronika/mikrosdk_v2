/*!
 * @file  tiva.h
 * @brief Test stimulus for TM4C: pull registers work with every digital function.
 */
#ifndef HIL_PORT_TIVA_H
#define HIL_PORT_TIVA_H

/* SWCLK and SWDIO. */
#define HIL_IS_DEBUG(_name) ( ( GPIO_PC0 == ( _name ) ) || ( GPIO_PC1 == ( _name ) ) )

/* The base in the SDK is the data register with all pins selected, 0x3FC after the start of the port. */
#define HIL_REG(_pin,_offset) ( *( volatile uint32_t * )( ( uint32_t )( _pin ).base - 0x3FCUL + ( _offset ) ) )
#define HIL_RAW(_pin) ( ( HIL_REG( _pin, 0x3FCUL ) & ( _pin ).mask ) ? 1 : 0 )

#define HIL_PORT_CAN_PULL
/* Setting one pull clears the other. */
#define hil_port_pull(_pin,_level) \
    { if ( _level ) { HIL_REG( _pin, 0x510UL ) |= ( _pin ).mask; } else { HIL_REG( _pin, 0x514UL ) |= ( _pin ).mask; } }

#define HIL_PORT_CAN_HOLD
#define hil_port_hold_low(_pin) \
    { HIL_REG( _pin, 0x3FCUL ) &= ~( uint32_t )( _pin ).mask; HIL_REG( _pin, 0x400UL ) |= ( _pin ).mask; }
#define hil_port_release(_pin) \
    { HIL_REG( _pin, 0x400UL ) &= ~( uint32_t )( _pin ).mask; }

#define HIL_PORT_CAN_SEE_DRIVE
#define HIL_DRIVEN(_pin) ( ( HIL_REG( _pin, 0x400UL ) & ( _pin ).mask ) ? 1 : 0 )

#endif
