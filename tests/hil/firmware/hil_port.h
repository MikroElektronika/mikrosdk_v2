/*!
 * @file  hil_port.h
 * @brief The only part of the firmware which depends on the MCU family.
 *
 * Everything here is optional. Without a port file, tests which need a
 * stimulus use a jumper wire if they find one, or are reported as not covered.
 *
 * To add a family, create ports/<family>.h and define any of these:
 *   HIL_PORT_CAN_PULL, hil_port_pull( pin, level )
 *       Weakly pull a pin, WITHOUT changing its function or direction.
 *   HIL_PORT_CAN_SEE_DRIVE, HIL_DRIVEN( pin )
 *       Not zero while the pin is an output. Shows One Wire timing without a pull up resistor.
 *   HIL_PORT_CAN_LOOPBACK, hil_port_loopback( state )
 *       Internally connect output to input on all enabled UART and SPI modules.
 *   HIL_RAW( pin )
 *       Fast read of a pin level. By default the HAL function is used.
 */
#ifndef HIL_PORT_H
#define HIL_PORT_H

#include "hal_ll_gpio.h"

typedef hal_ll_gpio_pin_t hil_pin_t;

#if defined(MSP432P401R) || defined(MSP432P401M)
#include "ports/msp432p4.h"
#endif

#ifndef HIL_RAW
#define HIL_RAW(_pin) hal_ll_gpio_read_pin_input( &( _pin ) )
#endif

#ifndef HIL_PORT_CAN_PULL
#define hil_port_pull(_pin,_level)
#endif

#ifndef HIL_PORT_CAN_SEE_DRIVE
#define HIL_DRIVEN(_pin) ( 0 )
#endif

#ifndef HIL_PORT_CAN_LOOPBACK
#define hil_port_loopback(_state)
#endif

#endif
