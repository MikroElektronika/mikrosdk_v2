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
 * @file  R7FA4M2AD3CFP.h
 * @brief mikroSDK MCU profile: R7FA4M2AD3CFP (Renesas RA4M2, LQFP100).
 *
 * PHASE 0: written by hand in the format the profile generator
 * (Phase 2) will produce. Every value is what the CMake build derives today
 * from MCU_NAME=R7FA4M2AD3CFP, CORE_NAME=M33EF and the database:
 *   - architecture/vendor: cmake/utils.cmake find_chip_architecture(),
 *     targets/arm/mikroe/core/CMakeLists.txt, hal/interface/CMakeLists.txt
 *   - core:   core/CMakeLists.txt (CORE_NAME M33EF -> __cortex_m33__, m33)
 *   - modules: set_module_support() (R7 is in none of the CAN/DMA/RTC lists)
 *   - variants: core_implementation_select(), renesas/src/{gpio,uart}/CMakeLists.txt
 *   - memory: database Devices.flash / Devices.ram
 *
 * Every value is wrapped in #ifndef, so the user section can override it.
 */

#ifndef MSDK_PROFILE_R7FA4M2AD3CFP_H
#define MSDK_PROFILE_R7FA4M2AD3CFP_H

#ifndef MSDK_PROFILE_VERSION
#define MSDK_PROFILE_VERSION (1)
#endif

/* Identity */
#ifndef MSDK_MCU_NAME
#define MSDK_MCU_NAME "R7FA4M2AD3CFP"
#endif
#ifndef MSDK_MCU_ARCH_ARM
#define MSDK_MCU_ARCH_ARM (1)
#endif
#ifndef MSDK_MCU_VENDOR_RENESAS
#define MSDK_MCU_VENDOR_RENESAS (1)
#endif
#ifndef MSDK_MCU_CORE_CM33
#define MSDK_MCU_CORE_CM33 (1)
#endif

/* Memory (bytes) */
#ifndef MSDK_MCU_FLASH_SIZE
#define MSDK_MCU_FLASH_SIZE (524288UL)
#endif
#ifndef MSDK_MCU_RAM_SIZE
#define MSDK_MCU_RAM_SIZE (131072UL)
#endif

/* Per-MCU headers (replace the per-MCU include folders) */
#ifndef MSDK_MCU_DEFINITIONS_HEADER
#define MSDK_MCU_DEFINITIONS_HEADER "targets/arm/mikroe/common/include/mcu_definitions/RENESAS/R7FA4M2AD3CFP/mcu_definitions.h"
#endif
#ifndef MSDK_MCU_REG_ADDRESSES_HEADER
#define MSDK_MCU_REG_ADDRESSES_HEADER "targets/arm/mikroe/common/include/mcu_reg_addresses/RENESAS/R7FA4M2AD3CFP/mcu_reg_addresses.h"
#endif

/* Peripheral availability */
#ifndef MSDK_MCU_HAS_GPIO
#define MSDK_MCU_HAS_GPIO (1)
#endif
#ifndef MSDK_MCU_HAS_UART
#define MSDK_MCU_HAS_UART (1)
#endif
#ifndef MSDK_MCU_HAS_I2C
#define MSDK_MCU_HAS_I2C (1)
#endif
#ifndef MSDK_MCU_HAS_SPI
#define MSDK_MCU_HAS_SPI (1)
#endif
#ifndef MSDK_MCU_HAS_ADC
#define MSDK_MCU_HAS_ADC (1)
#endif
#ifndef MSDK_MCU_HAS_PWM
#define MSDK_MCU_HAS_PWM (1)
#endif
#ifndef MSDK_MCU_HAS_ONEWIRE
#define MSDK_MCU_HAS_ONEWIRE (1)
#endif
#ifndef MSDK_MCU_HAS_CAN
#define MSDK_MCU_HAS_CAN (0)
#endif
#ifndef MSDK_MCU_HAS_DMA
#define MSDK_MCU_HAS_DMA (0)
#endif
#ifndef MSDK_MCU_HAS_RTC
#define MSDK_MCU_HAS_RTC (0)
#endif

/* Implementation variants */
#ifndef MSDK_IMPL_CORE
#define MSDK_IMPL_CORE (1)
#endif
#ifndef MSDK_IMPL_GPIO
#define MSDK_IMPL_GPIO (1)
#endif
#ifndef MSDK_IMPL_UART
#define MSDK_IMPL_UART (1)
#endif
#ifndef MSDK_IMPL_UART_PIN_MAP
#define MSDK_IMPL_UART_PIN_MAP (1)
#endif
#ifndef MSDK_IMPL_SCI
#define MSDK_IMPL_SCI (1)
#endif
#ifndef MSDK_IMPL_SAU
#define MSDK_IMPL_SAU (0)
#endif

/* ------------------------------------------------------------------------ */
/* TRANSITIONAL legacy section: MCU-specific names today's sources test.    */
/* Values match the CMake -D flags (configure_family_name() in              */
/* targets/arm/mikroe/renesas/src/hal_ll/CMakeLists.txt). Removed together  */
/* with msdk_legacy_map.h.                                                   */
/* ------------------------------------------------------------------------ */
#define R7FA4M2AD3CFP 1
#define R7FA4M2 1
#define RA4 1
#define RA4M2 1

#endif /* MSDK_PROFILE_R7FA4M2AD3CFP_H */
// ------------------------------------------------------------------------- END
