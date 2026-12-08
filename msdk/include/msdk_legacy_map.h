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
 * @file  msdk_legacy_map.h
 * @brief TRANSITIONAL: maps MSDK_* configuration to the legacy macro names.
 *
 * Today's sources test macros that the CMake build passes as -D flags
 * (vendor, core, MACRO_USAGE_*, DRV_TO_HAL, code=, ...). This header defines
 * the same names, with the same values, from the new MSDK_* configuration,
 * so existing sources compile unchanged.
 *
 * MCU-specific legacy names (MCU name, family macros) are defined by the
 * MCU profile in its "legacy" section.
 *
 * Several of these names are reserved identifiers (MISRA C:2012 Rules 21.1
 * and 21.2). This header is deleted once every source tests MSDK_* names.
 */

#ifndef MSDK_LEGACY_MAP_H
#define MSDK_LEGACY_MAP_H

/* mikroC 'code' memory qualifier: the CMake build passes -Dcode= to every
 * non-mikroC target. */
#if (MSDK_COMPILER_MIKROC == 0)
#define code
#endif

/* Vendor macros: the CMake build defines both the upper-case architecture
 * macro (HalLowLevelCommon) and the lower-case vendor id (HalLowLevelCore). */
#if (MSDK_MCU_VENDOR_STM32 == 1)
#define STM32 1
#define stm32 1
#endif
#if (MSDK_MCU_VENDOR_NXP == 1)
#define NXP 1
#define nxp 1
#endif
#if (MSDK_MCU_VENDOR_TIVA == 1)
#define TIVA 1
#define tiva 1
#endif
#if (MSDK_MCU_VENDOR_SAM == 1)
#define SAM 1
#define sam 1
#endif
#if (MSDK_MCU_VENDOR_RENESAS == 1)
#define RENESAS 1
#define renesas 1
#endif
#if (MSDK_MCU_VENDOR_TOSHIBA == 1)
#define TOSHIBA 1
#define toshiba 1
#endif
#if (MSDK_MCU_VENDOR_NUVOTON == 1)
#define NUVOTON 1
#define nuvoton 1
#endif
#if (MSDK_MCU_VENDOR_ADI == 1)
#define ADI 1
#define adi 1
#endif

/* Core macros */
#if (MSDK_MCU_CORE_CM0 == 1)
#define __cortex_m0__ 1
#endif
#if (MSDK_MCU_CORE_CM3 == 1)
#define __cortex_m3__ 1
#endif
#if (MSDK_MCU_CORE_CM4 == 1)
#define __cortex_m4__ 1
#endif
#if (MSDK_MCU_CORE_CM7 == 1)
#define __cortex_m7__ 1
#endif
#if (MSDK_MCU_CORE_CM23 == 1)
#define __cortex_m23__ 1
#endif
#if (MSDK_MCU_CORE_CM33 == 1)
#define __cortex_m33__ 1
#endif
#if (MSDK_MCU_CORE_CM85 == 1)
#define __cortex_m85__ 1
#endif

/* Module usage macros (one per module library today, global here). */
#if (MSDK_CFG_USE_GPIO == 1)
#define MACRO_USAGE_GPIO 1
#endif
#if (MSDK_CFG_USE_UART == 1)
#define MACRO_USAGE_UART 1
#endif
#if (MSDK_CFG_USE_I2C == 1)
#define MACRO_USAGE_I2C 1
#endif
#if (MSDK_CFG_USE_SPI == 1)
#define MACRO_USAGE_SPI 1
#endif
#if (MSDK_CFG_USE_ADC == 1)
#define MACRO_USAGE_ADC 1
#endif
#if (MSDK_CFG_USE_PWM == 1)
#define MACRO_USAGE_TIM 1
#endif
#if (MSDK_CFG_USE_ONEWIRE == 1)
#define MACRO_USAGE_ONE_WIRE 1
#endif
#if (MSDK_CFG_USE_CAN == 1)
#define MACRO_USAGE_CAN 1
#endif
#if (MSDK_CFG_USE_DMA == 1)
#define MACRO_USAGE_DMA 1
#endif
#if (MSDK_CFG_USE_RTC == 1)
#define MACRO_USAGE_RTC 1
#endif

/* Layering */
#if (MSDK_CFG_DRV_TO_HAL == 1)
#define DRV_TO_HAL 1
#else
#define DRV_TO_HAL 0
#endif

#endif /* MSDK_LEGACY_MAP_H */
// ------------------------------------------------------------------------- END
