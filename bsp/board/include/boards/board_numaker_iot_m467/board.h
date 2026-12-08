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
 * @file  board.h
 * @brief Main board pin mapping.
 */

#ifndef _BOARD_H_
#define _BOARD_H_

#ifdef __cplusplus
extern "C"
{
#endif

#define BOARD_NAME "NuMaker IoT M467"

#include "mikrobus.h"

// Mapping
#define MIKROBUS_1      1
#define MIKROBUS_1_AN   GPIO_PD11
#define MIKROBUS_1_RST  GPIO_PG11
#define MIKROBUS_1_CS   GPIO_PI10
#define MIKROBUS_1_SCK  GPIO_PI9
#define MIKROBUS_1_MISO GPIO_PI7
#define MIKROBUS_1_MOSI GPIO_PI8
#define MIKROBUS_1_PWM  GPIO_PH11
#define MIKROBUS_1_INT  GPIO_PG12
#define MIKROBUS_1_RX   GPIO_PF10
#define MIKROBUS_1_TX   GPIO_PF11
#define MIKROBUS_1_SCL  GPIO_PG2
#define MIKROBUS_1_SDA  GPIO_PG3

#define MIKROBUS_2      2
#define MIKROBUS_2_AN   GPIO_PD10
#define MIKROBUS_2_RST  GPIO_PG13
#define MIKROBUS_2_CS   GPIO_PG5
#define MIKROBUS_2_SCK  GPIO_PG6
#define MIKROBUS_2_MISO GPIO_PG7
#define MIKROBUS_2_MOSI GPIO_PG8
#define MIKROBUS_2_PWM  GPIO_PD14
#define MIKROBUS_2_INT  GPIO_PG14
#define MIKROBUS_2_RX   GPIO_PF6
#define MIKROBUS_2_TX   GPIO_PF7
#define MIKROBUS_2_SCL  GPIO_PG9
#define MIKROBUS_2_SDA  GPIO_PG10

#define ARDUINO_CONNECTOR_A0        GPIO_PB6
#define ARDUINO_CONNECTOR_A1        GPIO_PB7
#define ARDUINO_CONNECTOR_A2        GPIO_PB8
#define ARDUINO_CONNECTOR_A3        GPIO_PB9
#define ARDUINO_CONNECTOR_A4        GPIO_PB0
#define ARDUINO_CONNECTOR_A5        GPIO_PB1
#define ARDUINO_CONNECTOR_D0        GPIO_PB2
#define ARDUINO_CONNECTOR_D1        GPIO_PB3
#define ARDUINO_CONNECTOR_D2        GPIO_PC9
#define ARDUINO_CONNECTOR_D3        GPIO_PC10
#define ARDUINO_CONNECTOR_D4        GPIO_PC11
#define ARDUINO_CONNECTOR_D5        GPIO_PC12
#define ARDUINO_CONNECTOR_D6        GPIO_PB4
#define ARDUINO_CONNECTOR_D7        GPIO_PB5
#define ARDUINO_CONNECTOR_D8        GPIO_PA5
#define ARDUINO_CONNECTOR_D9        GPIO_PA4
#define ARDUINO_CONNECTOR_D10       GPIO_PA3
#define ARDUINO_CONNECTOR_D11       GPIO_PA0
#define ARDUINO_CONNECTOR_D12       GPIO_PA1
#define ARDUINO_CONNECTOR_D13       GPIO_PA2
#define ARDUINO_CONNECTOR_SCL       GPIO_PG0
#define ARDUINO_CONNECTOR_SDA       GPIO_PG1

#define BUTTON0    GPIO_PH0
#define BUTTON1    GPIO_PH1

#define LED_R      GPIO_PH4
#define LED_Y      GPIO_PH5
#define LED_G      GPIO_PH6

#define USB_UART_TX GPIO_PB13
#define USB_UART_RX GPIO_PB12

#ifdef __cplusplus
}
#endif

#endif    // _BOARD_H_
// ------------------------------------------------------------------------- END
