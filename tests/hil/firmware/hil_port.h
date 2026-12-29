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
 *   HIL_PORT_CAN_HOLD, hil_port_hold_low( pin ), hil_port_release( pin )
 *       Open drain on a pin which is configured as an input. Low is driven, high is released.
 *   HIL_PORT_CAN_CHARGE, hil_port_charge( pin, level )
 *       Drives an analog pin for a short time and returns it to the ADC.
 *   HIL_PORT_UART_LOOPBACK and/or HIL_PORT_SPI_LOOPBACK, hil_port_loopback( state )
 *       Internally connect output to input on all enabled UART and/or SPI modules.
 *   HIL_IS_DEBUG( name )
 *       Not zero for pins of the debug interface. They are not tested, because the report is read through them.
 *   HIL_RAW( pin )
 *       Fast read of a pin level. By default the HAL function is used.
 */
#ifndef HIL_PORT_H
#define HIL_PORT_H

#include "hal_ll_gpio.h"

#include "hil_profile.h"

typedef hal_ll_gpio_pin_t hil_pin_t;

/* "port" in the device file. */
#ifdef HIL_FAMILY_STM32
#include "ports/stm32.h"
#endif

#ifdef HIL_FAMILY_KINETIS
#include "ports/kinetis.h"
#endif

#ifdef HIL_FAMILY_TIVA
#include "ports/tiva.h"
#endif

#if defined(MSP432P401R) || defined(MSP432P401M)
#include "ports/msp432p4.h"
#endif

#ifdef CEC1302
#include "ports/cec1302.h"
#endif

#ifndef HIL_IS_DEBUG
#define HIL_IS_DEBUG(_name) ( 0 )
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

#if !defined( HIL_PORT_UART_LOOPBACK ) && !defined( HIL_PORT_SPI_LOOPBACK )
#define hil_port_loopback(_state)
#endif

#endif
