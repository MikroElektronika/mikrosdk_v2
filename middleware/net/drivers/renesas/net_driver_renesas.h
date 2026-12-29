/****************************************************************************
**
** Copyright ( C ) ${COPYRIGHT_YEAR} MikroElektronika d.o.o.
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
 * @file net_driver_renesas.h
 * @brief net_driver_t for the Ethernet controller (ETHERC + EDMAC) of
 * Renesas RA6M2, RA6M3, RA6E1, RA6M4, RA6M5, RA8M1, RA8D1, RA8E1 and RA8T1 (RMII).
 * @details Polled (no interrupts): received frames are taken from a ring of
 * DMA descriptors by net_poll(). The PHY is reached over MDIO, driven by
 * software through the ETHERC PHY interface register (PIR), and handled
 * through net_phy.h. Pins, RMII mode and the module clock are set up by the
 * driver, no FSP needed. The MCU group (NET_RENESAS_RA6M3 / RA6M5 / RA8) and
 * the default board wiring come from the build (middleware/net/CMakeLists.txt).
 *
 * Board wiring (Renesas evaluation kits, RMII "B" pin group):
 *   EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1, MCK-RA8T1:
 *     P401 ET0_MDC, P402 ET0_MDIO, P405 TXD_EN, P406 TXD1, P700 TXD0,
 *     P701 REF50CK, P702 RXD0, P703 RXD1, P704 RX_ER, P705 CRS_DV;
 *   AIK-RA8D1: the same, but MDC on P214, MDIO on P211 and TXD1 on P404.
 *   The 50 MHz RMII reference clock comes from the PHY.
 *   EK-RA8M1: remove jumper J61 (fitted for I3C) to connect these pins to the
 *   ICS1894 PHY; with J61 fitted MDIO is not driven and init fails (-1).
 *   The driver disables the battery-domain RTC input on shared Ethernet pins
 *   (P402 for EK MDIO, P404 for AIK TXD1), preserving other battery inputs.
 *
 * TrustZone devices (RA6E1/M4/M5 and RA8): CMake links net_renesas_dma.ld to
 * reserve the last 32 KiB of SRAM for descriptors and buffers. Program the
 * matching non-secure SRAM partition using the device partition tool; placing
 * data in a linker section alone does not change the IDAU. See middleware/net/
 * README.md. RA6E1/M4/M5 initialization returns -4 if the buffers are secure.
 *
 * @code
 * static net_driver_t drv;
 * net_renesas_cfg_t eth_cfg;
 * net_renesas_cfg_setup( &eth_cfg );   // board defaults
 * net_driver_renesas( &drv, &eth_cfg );
 * cfg.driver = &drv;                   // net_config_t, then net_init()
 * @endcode
 */

#ifndef NET_DRIVER_RENESAS_H
#define NET_DRIVER_RENESAS_H

#ifdef __cplusplus
extern "C"{
#endif

#include "net_driver.h"
#include "net_phy.h"
#include "drv_digital_out.h"

/*! Receive and transmit buffers (one frame each, 1536 bytes). */
#ifndef NET_RENESAS_RX_BUFFERS
#define NET_RENESAS_RX_BUFFERS 8
#endif
#ifndef NET_RENESAS_TX_BUFFERS
#define NET_RENESAS_TX_BUFFERS 4
#endif

/*! @brief RMII and MDIO pins. */
typedef enum
{
    NET_RENESAS_PINS_EK = 0,        /*!< EK-RA6M3/M4/M5, EK-RA8M1/D1, MCK-RA8T1 (see the file description).
                                         Needs a package with P700-P705. */
    NET_RENESAS_PINS_AIK_RA8D1,     /*!< AIK-RA8D1: MDC P214, MDIO P211, TXD1 P404, the rest as EK. */
    NET_RENESAS_PINS_APPLICATION    /*!< Set up by the application: pins_init is called (may be NULL). */
} net_renesas_pins_t;

/*! @brief Driver configuration, see net_renesas_cfg_setup(). */
typedef struct
{
    net_renesas_pins_t pins;
    void ( *pins_init )( void );    /*!< NET_RENESAS_PINS_APPLICATION: puts the RMII and MDIO pins
                                         on their ETHERC function (PSEL 0x17), and disables any
                                         shared battery-domain inputs on P402-P404. */
    pin_name_t phy_reset;           /*!< PHY reset pin (active low), HAL_PIN_NC if none (default). */
    uint8_t phy_addr;               /*!< PHY address 0..31, or NET_PHY_ADDR_AUTO (default) to scan. */
    uint8_t mdio_wait;              /*!< PIR accesses per quarter MDC period (default 8, as FSP);
                                         raise it if the PHY does not answer. */
} net_renesas_cfg_t;

/*! @brief Defaults for the board the SDK is built for. */
void net_renesas_cfg_setup( net_renesas_cfg_t *cfg );

/*!
 * @brief Fill @p drv for the on-chip Ethernet. The hardware is started by
 * net_init() (driver init callback); init fails when the pins are not
 * available in the package (-3), the PHY does not answer (-1), or the SRAM
 * IDAU partition blocks DMA on RA6E1/M4/M5 (-4). Only one
 * instance exists.
 * @param[in] cfg Copied, may be discarded afterwards.
 */
void net_driver_renesas( net_driver_t *drv, const net_renesas_cfg_t *cfg );

/*! @brief The PHY found at init (address, identifier), for diagnostics. */
const net_phy_t *net_driver_renesas_phy( void );

#ifdef __cplusplus
}
#endif

#endif // NET_DRIVER_RENESAS_H
// ------------------------------------------------------------------------- END
