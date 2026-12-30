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
 * @file  hal_ll_per.h
 * @brief Reset and Clock control defines necessary for HAL.
 */

#ifndef HAL_LL_PER_H_
#define HAL_LL_PER_H_

#ifdef __cplusplus
extern "C"{
#endif

#include <stdint.h>

/**
 *  Peripheral enable register addresses used in source
 */
#define PER0_REG_ADDRESS      ( uint32_t * )0xF00F0
#define PER1_REG_ADDRESS      ( uint32_t * )0xF00FA
#define PER2_REG_ADDRESS      ( uint32_t * )0xF00FC

/**
 *  Bit positions in the peripheral enable registers
 */
// PER0
#define PER0_TAU0EN_POS 0U // TAU0
#define PER0_SAU0EN_POS 2U // SAU0
#define PER0_SAU1EN_POS 3U // SAU1
#define PER0_IICA0EN_POS 4U // IICA0
#define PER0_ADCEN_POS 5U // ADC
#define PER0_IICA1EN_POS 6U // IICA1
// PER1
#define PER1_UTA0EN_POS 2U // UARTA0
#define PER1_TML32EN_POS 4U // TML32
// PER2
#define PER2_UTA1EN_POS 2U // UARTA1
#define PER2_UTA2EN_POS 3U // UARTA2
#define PER2_UTA3EN_POS 4U // UARTA3
#define PER2_TKBEN_POS 5U // TKB

/**
 * @brief SAU unit register block, SSRm0 (F0100H / F0140H) up to SSCm.
 * @details Shared by the UART and SPI (CSI) drivers.
 */
typedef struct
{
    uint16_t ssr[4];      /*!< 0x00 SSRmn - status. */
    uint16_t sir[4];      /*!< 0x08 SIRmn - error flag clear trigger. */
    uint16_t smr[4];      /*!< 0x10 SMRmn - mode. */
    uint16_t scr[4];      /*!< 0x18 SCRmn - communication format. */
    uint16_t se;          /*!< 0x20 SEm   - channel enable status. */
    uint16_t ss;          /*!< 0x22 SSm   - channel start trigger. */
    uint16_t st;          /*!< 0x24 STm   - channel stop trigger. */
    uint16_t sps;         /*!< 0x26 SPSm  - prescaler select. */
    uint16_t so;          /*!< 0x28 SOm   - serial output level. */
    uint16_t soe;         /*!< 0x2A SOEm  - serial output enable. */
    uint16_t reserved[4]; /*!< 0x2C */
    uint16_t sol;         /*!< 0x34 SOLm  - output level inversion. */
    uint16_t reserved1;   /*!< 0x36 */
    uint16_t ssc;         /*!< 0x38 SSCm  - SNOOZE control. */
} hal_ll_sau_base_handle_t;

/**
 * @brief TAU0 register block, TMR00 (F0190H) up to TOM0.
 */
typedef struct
{
    uint16_t tmr[8];    /*!< 0x00 TMR0n - mode. */
    uint16_t tsr[8];    /*!< 0x10 TSR0n - status. */
    uint16_t te;        /*!< 0x20 TE0   - channel enable status. */
    uint16_t ts;        /*!< 0x22 TS0   - channel start trigger. */
    uint16_t tt;        /*!< 0x24 TT0   - channel stop trigger. */
    uint16_t tps;       /*!< 0x26 TPS0  - prescaler select. */
    uint16_t to;        /*!< 0x28 TO0   - output level. */
    uint16_t toe;       /*!< 0x2A TOE0  - output enable. */
    uint16_t tol;       /*!< 0x2C TOL0  - output level inversion. */
    uint16_t tom;       /*!< 0x2E TOM0  - output mode. */
} hal_ll_tau_base_handle_t;

/**
 * @brief UARTAn register block, TXBAn up to UTAnCK.
 */
typedef struct
{
    uint8_t txb;          /*!< 0x00 TXBAn   - transmit buffer. */
    uint8_t rxb;          /*!< 0x01 RXBAn   - receive buffer. */
    uint8_t asim0;        /*!< 0x02 ASIMAn0 - operation enable, interrupt mode. */
    uint8_t asim1;        /*!< 0x03 ASIMAn1 - frame format. */
    uint8_t brgc;         /*!< 0x04 BRGCAn  - baud rate divider. */
    uint8_t asis;         /*!< 0x05 ASISAn  - status flags. */
    uint8_t asct;         /*!< 0x06 ASCTAn  - error flag clear trigger. */
    uint8_t reserved[9];  /*!< 0x07 */
    uint8_t utack;        /*!< 0x10 UTAnCK  - clock select. */
} hal_ll_uarta_base_handle_t;

/**
 * @brief Timer KBn register block, TKBCRn0 up to TKBCTLn1.
 */
typedef struct
{
    uint16_t cr[4];         /*!< 0x00 TKBCRn0-3 - period and output edges. */
    uint16_t reserved0[5];  /*!< 0x08 */
    uint8_t  trg;           /*!< 0x12 TKBTRGn  - batch overwrite trigger. */
    uint8_t  flg;           /*!< 0x13 TKBFLGn  - status flags. */
    uint16_t reserved1[7];  /*!< 0x14 */
    uint16_t ctl0;          /*!< 0x22 TKBCTLn0 - optional functions. */
    uint16_t reserved2;     /*!< 0x24 */
    uint8_t  ioc0;          /*!< 0x26 TKBIOCn0 - default and active level. */
    uint8_t  clr;           /*!< 0x27 TKBCLRn  - flag clear trigger. */
    uint8_t  ioc1;          /*!< 0x28 TKBIOCn1 - output enable. */
    uint8_t  ctl1;          /*!< 0x29 TKBCTLn1 - count enable, clock and mode. */
} hal_ll_tkb_base_handle_t;

typedef struct
{
    uint32_t placeholder;
} system_clocks_t;

/**
 * @brief Gets clock values.
 * @param[out] system_clocks_t System clocks structure.
 * @return system_clocks_t Structure containing clock values.
 */
void SYSTEM_GetClocksFrequency( system_clocks_t * SYSTEM_Clocks );

#ifdef __cplusplus
}
#endif

#endif // HAL_LL_PER_H_
// ------------------------------------------------------------------------- END
