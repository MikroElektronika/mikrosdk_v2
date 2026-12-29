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

#define BOARD_NAME "EK-RA6B1 Pro Development Kit"

#include "mikrobus.h"

// Mapping
#define MIKROBUS_1      1
#define MIKROBUS_1_AN   GPIO_P018
#define MIKROBUS_1_RST  GPIO_P005
#define MIKROBUS_1_CS   GPIO_P001
#define MIKROBUS_1_SCK  GPIO_P000
#define MIKROBUS_1_MISO GPIO_P003
#define MIKROBUS_1_MOSI GPIO_P002
#define MIKROBUS_1_PWM  GPIO_P022
#define MIKROBUS_1_INT  GPIO_P004
#define MIKROBUS_1_RX   GPIO_P023
#define MIKROBUS_1_TX   GPIO_P015
#define MIKROBUS_1_SCL  GPIO_P014
#define MIKROBUS_1_SDA  GPIO_P017

#define MIKROBUS_2      2
#define MIKROBUS_2_AN   GPIO_P019
#define MIKROBUS_2_RST  GPIO_P102
#define MIKROBUS_2_CS   GPIO_P100
#define MIKROBUS_2_SCK  GPIO_P000
#define MIKROBUS_2_MISO GPIO_P003
#define MIKROBUS_2_MOSI GPIO_P002
#define MIKROBUS_2_PWM  GPIO_P105
#define MIKROBUS_2_INT  GPIO_P101
#define MIKROBUS_2_RX   GPIO_P104
#define MIKROBUS_2_TX   GPIO_P103
#define MIKROBUS_2_SCL  GPIO_P014
#define MIKROBUS_2_SDA  GPIO_P017

#define HEADER_CONNECTOR_J3_D1     // GND
#define HEADER_CONNECTOR_J3_D2     // GND
#define HEADER_CONNECTOR_J3_D3     GPIO_P000
#define HEADER_CONNECTOR_J3_D4     GPIO_P001
#define HEADER_CONNECTOR_J3_D5     GPIO_P002
#define HEADER_CONNECTOR_J3_D6     GPIO_P003
#define HEADER_CONNECTOR_J3_D7     GPIO_P004
#define HEADER_CONNECTOR_J3_D8     GPIO_P005
#define HEADER_CONNECTOR_J3_D9     GPIO_P006
#define HEADER_CONNECTOR_J3_D10    GPIO_P007
#define HEADER_CONNECTOR_J3_D11    // GND
#define HEADER_CONNECTOR_J3_D12    // GND
#define HEADER_CONNECTOR_J3_D13    GPIO_P008
#define HEADER_CONNECTOR_J3_D14    GPIO_P009
#define HEADER_CONNECTOR_J3_D15    GPIO_P010
#define HEADER_CONNECTOR_J3_D16    GPIO_P011
#define HEADER_CONNECTOR_J3_D17    GPIO_P012
#define HEADER_CONNECTOR_J3_D18    GPIO_P013
#define HEADER_CONNECTOR_J3_D19    GPIO_P014
#define HEADER_CONNECTOR_J3_D20    GPIO_P015
#define HEADER_CONNECTOR_J3_D21    // GND
#define HEADER_CONNECTOR_J3_D22    // GND
#define HEADER_CONNECTOR_J3_D23    // RST
#define HEADER_CONNECTOR_J3_D24    // AIN
#define HEADER_CONNECTOR_J3_D25    // GND
#define HEADER_CONNECTOR_J3_D26    // GND
#define HEADER_CONNECTOR_J3_D27    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D28    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D29    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D30    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D31    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D32    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D33    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J3_D34    // Pin not routed (TFBGA72 daughterboard only).

#define HEADER_CONNECTOR_J4_D1     // GND
#define HEADER_CONNECTOR_J4_D2     // GND
#define HEADER_CONNECTOR_J4_D3     GPIO_P100
#define HEADER_CONNECTOR_J4_D4     GPIO_P101
#define HEADER_CONNECTOR_J4_D5     GPIO_P102
#define HEADER_CONNECTOR_J4_D6     GPIO_P103
#define HEADER_CONNECTOR_J4_D7     GPIO_P104
#define HEADER_CONNECTOR_J4_D8     GPIO_P105
#define HEADER_CONNECTOR_J4_D9     GPIO_P106
#define HEADER_CONNECTOR_J4_D10    GPIO_P107
#define HEADER_CONNECTOR_J4_D11    // GND
#define HEADER_CONNECTOR_J4_D12    // GND
#define HEADER_CONNECTOR_J4_D13    GPIO_P016
#define HEADER_CONNECTOR_J4_D14    GPIO_P017
#define HEADER_CONNECTOR_J4_D15    GPIO_P018
#define HEADER_CONNECTOR_J4_D16    GPIO_P019
#define HEADER_CONNECTOR_J4_D17    GPIO_P020
#define HEADER_CONNECTOR_J4_D18    GPIO_P021
#define HEADER_CONNECTOR_J4_D19    GPIO_P022
#define HEADER_CONNECTOR_J4_D20    GPIO_P023
#define HEADER_CONNECTOR_J4_D21    // GND
#define HEADER_CONNECTOR_J4_D22    // GND
#define HEADER_CONNECTOR_J4_D23    // V18_EXT
#define HEADER_CONNECTOR_J4_D24    // V_LDO
#define HEADER_CONNECTOR_J4_D25    // GND
#define HEADER_CONNECTOR_J4_D26    // GND
#define HEADER_CONNECTOR_J4_D27    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D28    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D29    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D30    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D31    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D32    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D33    // Pin not routed (TFBGA72 daughterboard only).
#define HEADER_CONNECTOR_J4_D34    // Pin not routed.

#define HEADER_CONNECTOR_PMOD_D1   GPIO_P021
#define HEADER_CONNECTOR_PMOD_D2   GPIO_P002
#define HEADER_CONNECTOR_PMOD_D3   GPIO_P003
#define HEADER_CONNECTOR_PMOD_D4   GPIO_P000
#define HEADER_CONNECTOR_PMOD_D5   // GND
#define HEADER_CONNECTOR_PMOD_D6   // VCC 3V3
#define HEADER_CONNECTOR_PMOD_D7   GPIO_P006
#define HEADER_CONNECTOR_PMOD_D8   GPIO_P009
#define HEADER_CONNECTOR_PMOD_D9   GPIO_P014
#define HEADER_CONNECTOR_PMOD_D10  GPIO_P017
#define HEADER_CONNECTOR_PMOD_D11  // GND
#define HEADER_CONNECTOR_PMOD_D12  // VCC 3V3

#define BUTTON1    GPIO_P016    // K1 USER (daughterboard)
#define BUTTON2    GPIO_P020    // K3 (motherboard, J8 1-2)

#define LED1       GPIO_P006    // D2 green (daughterboard)

#define USB_UART_TX GPIO_P012
#define USB_UART_RX GPIO_P013

#ifdef __cplusplus
}
#endif

#endif    // _BOARD_H_
// ------------------------------------------------------------------------- END
