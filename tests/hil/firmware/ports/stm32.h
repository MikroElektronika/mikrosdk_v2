/*!
 * @file  stm32.h
 * @brief Test stimulus for STM32: pulls work with every digital function, except on STM32F1 where only inputs have them.
 */
#ifndef HIL_PORT_STM32_H
#define HIL_PORT_STM32_H

/* SWDIO and SWCLK. */
#define HIL_IS_DEBUG(_name) ( ( GPIO_PA13 == ( _name ) ) || ( GPIO_PA14 == ( _name ) ) )

#define HIL_REG(_pin,_offset) ( *( volatile uint32_t * )( ( uint32_t )( _pin ).base + ( _offset ) ) )

#define HIL_PORT_CAN_PULL
#define hil_port_pull(_pin,_level) hil_port_set_pull( &( _pin ), _level )

#define HIL_PORT_CAN_HOLD
#define hil_port_hold_low(_pin) hil_port_set_output( &( _pin ), 1 )
#define hil_port_release(_pin)  hil_port_set_output( &( _pin ), 0 )

#define HIL_PORT_CAN_SEE_DRIVE

#define HIL_PORT_CAN_CHARGE

#if defined(__hal_ll_gpio_subset_2__)

#define HIL_RAW(_pin) ( ( uint16_t )( HIL_REG( _pin, 0x08UL ) & ( _pin ).mask ) ? 1 : 0 )

/* CRL and CRH have 4 bits for a pin: returns the register and the lowest of these bits. */
static volatile uint32_t *hil_port_control( hil_pin_t *pin, uint32_t *low_bit )
{
    uint32_t mask = pin->mask;
    uint32_t address = ( uint32_t )pin->base;

    if ( mask > 0xFFUL )
    {
        mask >>= 8;
        address += 4;
    }
    *low_bit = mask * mask * mask * mask;

    return ( volatile uint32_t * )address;
}

static void hil_port_set_pull( hil_pin_t *pin, uint8_t level )
{
    uint32_t low_bit;
    volatile uint32_t *control = hil_port_control( pin, &low_bit );

    /* Digital input only: MODE is zero and CNF is not. */
    if ( ( *control & ( low_bit * 3 ) ) || !( *control & ( low_bit * 12 ) ) )
    {
        return;
    }
    HIL_REG( *pin, 0x10UL ) = level ? ( uint32_t )pin->mask : ( ( uint32_t )pin->mask << 16 );
    *control = ( *control & ~( low_bit * 15 ) ) | ( low_bit * 8 );
}

static void hil_port_set_output( hil_pin_t *pin, uint8_t state )
{
    uint32_t low_bit;
    volatile uint32_t *control = hil_port_control( pin, &low_bit );

    if ( state )
    {
        HIL_REG( *pin, 0x10UL ) = ( uint32_t )pin->mask << 16;
    }
    /* Output push-pull 2 MHz or floating input. */
    *control = ( *control & ~( low_bit * 15 ) ) | ( low_bit * ( state ? 2 : 4 ) );
}

static void hil_port_charge( hil_pin_t *pin, uint8_t level )
{
    uint32_t low_bit;
    volatile uint32_t *control = hil_port_control( pin, &low_bit );

    HIL_REG( *pin, 0x10UL ) = level ? ( uint32_t )pin->mask : ( ( uint32_t )pin->mask << 16 );
    /* Output push-pull 2 MHz, then analog. */
    *control = ( *control & ~( low_bit * 15 ) ) | ( low_bit * 2 );
    Delay_10us();
    *control &= ~( low_bit * 15 );
}

static uint8_t hil_port_driven( hil_pin_t *pin )
{
    uint32_t low_bit;
    volatile uint32_t *control = hil_port_control( pin, &low_bit );

    return ( *control & ( low_bit * 3 ) ) ? 1 : 0;
}
#define HIL_DRIVEN(_pin) hil_port_driven( &( _pin ) )

#else

#define HIL_RAW(_pin) ( ( uint16_t )( HIL_REG( _pin, 0x10UL ) & ( _pin ).mask ) ? 1 : 0 )

static void hil_port_charge( hil_pin_t *pin, uint8_t level )
{
    uint32_t low_bit = ( uint32_t )pin->mask * ( uint32_t )pin->mask;

    HIL_REG( *pin, 0x18UL ) = level ? ( uint32_t )pin->mask : ( ( uint32_t )pin->mask << 16 );
    HIL_REG( *pin, 0x00UL ) = ( HIL_REG( *pin, 0x00UL ) & ~( low_bit * 3 ) ) | low_bit;
    Delay_10us();
    HIL_REG( *pin, 0x00UL ) |= low_bit * 3;
}

/* Two bits for a pin: the square of the pin mask is the lower one. */
#define HIL_BIT(_pin) ( ( uint32_t )( _pin ).mask * ( uint32_t )( _pin ).mask )

static void hil_port_set_pull( hil_pin_t *pin, uint8_t level )
{
    uint32_t low_bit = HIL_BIT( *pin );

    HIL_REG( *pin, 0x0CUL ) = ( HIL_REG( *pin, 0x0CUL ) & ~( low_bit * 3 ) ) | ( level ? low_bit : ( low_bit * 2 ) );
}

static void hil_port_set_output( hil_pin_t *pin, uint8_t state )
{
    uint32_t low_bit = HIL_BIT( *pin );

    if ( state )
    {
        HIL_REG( *pin, 0x18UL ) = ( uint32_t )pin->mask << 16;
        HIL_REG( *pin, 0x00UL ) = ( HIL_REG( *pin, 0x00UL ) & ~( low_bit * 3 ) ) | low_bit;
    }
    else
    {
        HIL_REG( *pin, 0x00UL ) &= ~( low_bit * 3 );
    }
}

#define HIL_DRIVEN(_pin) ( ( HIL_REG( _pin, 0x00UL ) & ( HIL_BIT( _pin ) * 3 ) ) == HIL_BIT( _pin ) )

#endif

#endif
