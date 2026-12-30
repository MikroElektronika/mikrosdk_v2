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

#define BOARD_NAME "RL78 G21 Fast Prototyping Board"

#include "hal_target.h"
#include "shield.h"

// Mapping
#define ARDUINO_CONNECTOR_A0        GPIO_P22
#define ARDUINO_CONNECTOR_A1        GPIO_P23
#define ARDUINO_CONNECTOR_A2        GPIO_P24
#define ARDUINO_CONNECTOR_A3        GPIO_P25
#define ARDUINO_CONNECTOR_A4        GPIO_P26
#define ARDUINO_CONNECTOR_A5        GPIO_P27
#define ARDUINO_CONNECTOR_D0        GPIO_P71
#define ARDUINO_CONNECTOR_D1        GPIO_P72
#define ARDUINO_CONNECTOR_D2        GPIO_P30
#define ARDUINO_CONNECTOR_D3        GPIO_P10
#define ARDUINO_CONNECTOR_D4        GPIO_P50
#define ARDUINO_CONNECTOR_D5        GPIO_P42
#define ARDUINO_CONNECTOR_D6        GPIO_P41
#define ARDUINO_CONNECTOR_D7        GPIO_P51
#define ARDUINO_CONNECTOR_D8        GPIO_P73
#define ARDUINO_CONNECTOR_D9        GPIO_P06
#define ARDUINO_CONNECTOR_D10       GPIO_P05
#define ARDUINO_CONNECTOR_D11       GPIO_P17
#define ARDUINO_CONNECTOR_D12       GPIO_P16
#define ARDUINO_CONNECTOR_D13       GPIO_P55
#define ARDUINO_CONNECTOR_SCL       GPIO_P60
#define ARDUINO_CONNECTOR_SDA       GPIO_P61

#define HEADER_CONNECTOR_J1_D1      GPIO_P120
#define HEADER_CONNECTOR_J1_D2      GPIO_P43
#define HEADER_CONNECTOR_J1_D3      GPIO_P42
#define HEADER_CONNECTOR_J1_D4      GPIO_P41
#define HEADER_CONNECTOR_J1_D5      GPIO_P40
#define HEADER_CONNECTOR_J1_D6      // Pin not routed.
#define HEADER_CONNECTOR_J1_D7      GPIO_P124
#define HEADER_CONNECTOR_J1_D8      GPIO_P123
#define HEADER_CONNECTOR_J1_D9      GPIO_P137
#define HEADER_CONNECTOR_J1_D10     GPIO_P122
#define HEADER_CONNECTOR_J1_D11     GPIO_P121
#define HEADER_CONNECTOR_J1_D12     // Pin not routed.
#define HEADER_CONNECTOR_J1_D13     // Pin not routed.
#define HEADER_CONNECTOR_J1_D14     // Pin not routed.
#define HEADER_CONNECTOR_J1_D15     // Pin not routed.
#define HEADER_CONNECTOR_J1_D16     // Pin not routed.
#define HEADER_CONNECTOR_J1_D17     GPIO_P60
#define HEADER_CONNECTOR_J1_D18     GPIO_P61
#define HEADER_CONNECTOR_J1_D19     GPIO_P34
#define HEADER_CONNECTOR_J1_D20     GPIO_P33
#define HEADER_CONNECTOR_J1_D21     GPIO_P31
#define HEADER_CONNECTOR_J1_D22     GPIO_P77
#define HEADER_CONNECTOR_J1_D23     GPIO_P76
#define HEADER_CONNECTOR_J1_D24     GPIO_P75
#define HEADER_CONNECTOR_J1_D25     GPIO_P74
#define HEADER_CONNECTOR_J1_D26     GPIO_P73
#define HEADER_CONNECTOR_J1_D27     GPIO_P72
#define HEADER_CONNECTOR_J1_D28     GPIO_P71
#define HEADER_CONNECTOR_J1_D29     GPIO_P70
#define HEADER_CONNECTOR_J1_D30     GPIO_P06
#define HEADER_CONNECTOR_J1_D31     GPIO_P05
#define HEADER_CONNECTOR_J1_D32     GPIO_P30

#define HEADER_CONNECTOR_J2_D1      GPIO_P50
#define HEADER_CONNECTOR_J2_D2      GPIO_P51
#define HEADER_CONNECTOR_J2_D3      GPIO_P52
#define HEADER_CONNECTOR_J2_D4      GPIO_P53
#define HEADER_CONNECTOR_J2_D5      GPIO_P54
#define HEADER_CONNECTOR_J2_D6      GPIO_P55
#define HEADER_CONNECTOR_J2_D7      GPIO_P17
#define HEADER_CONNECTOR_J2_D8      GPIO_P16
#define HEADER_CONNECTOR_J2_D9      GPIO_P15
#define HEADER_CONNECTOR_J2_D10     GPIO_P14
#define HEADER_CONNECTOR_J2_D11     GPIO_P13
#define HEADER_CONNECTOR_J2_D12     GPIO_P12
#define HEADER_CONNECTOR_J2_D13     GPIO_P11
#define HEADER_CONNECTOR_J2_D14     GPIO_P10
#define HEADER_CONNECTOR_J2_D15     GPIO_P146
#define HEADER_CONNECTOR_J2_D16     GPIO_P147
#define HEADER_CONNECTOR_J2_D17     GPIO_P27
#define HEADER_CONNECTOR_J2_D18     GPIO_P26
#define HEADER_CONNECTOR_J2_D19     GPIO_P25
#define HEADER_CONNECTOR_J2_D20     GPIO_P24
#define HEADER_CONNECTOR_J2_D21     GPIO_P23
#define HEADER_CONNECTOR_J2_D22     GPIO_P22
#define HEADER_CONNECTOR_J2_D23     GPIO_P21
#define HEADER_CONNECTOR_J2_D24     GPIO_P20
#define HEADER_CONNECTOR_J2_D25     GPIO_P130
#define HEADER_CONNECTOR_J2_D26     GPIO_P04
#define HEADER_CONNECTOR_J2_D27     GPIO_P03
#define HEADER_CONNECTOR_J2_D28     GPIO_P02
#define HEADER_CONNECTOR_J2_D29     GPIO_P01
#define HEADER_CONNECTOR_J2_D30     GPIO_P00
#define HEADER_CONNECTOR_J2_D31     GPIO_P141
#define HEADER_CONNECTOR_J2_D32     GPIO_P140

#define BUTTON1    GPIO_P137

#define LED1       GPIO_P33
#define LED2       GPIO_P34

#ifdef __cplusplus
}
#endif

#endif    // _BOARD_H_
// ------------------------------------------------------------------------- END
