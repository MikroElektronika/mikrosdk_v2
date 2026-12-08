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
 * @file  msdk_defaults.h
 * @brief Default value for every mikroSDK configuration macro.
 *
 * Included after the user section, the NECTO section and the MCU profile.
 * Anything still undefined at this point gets its default here, so every
 * macro the SDK tests in #if is always defined (MISRA C:2012 Rule 20.9).
 * Boolean switches are 0 or 1 and are tested as (X == 1).
 */

#ifndef MSDK_DEFAULTS_H
#define MSDK_DEFAULTS_H

/* ------------------------------------------------------------------------ */
/* Module switches (set by NECTO from the Library Manager, or by the user)  */
/* ------------------------------------------------------------------------ */
#ifndef MSDK_CFG_USE_GPIO
#define MSDK_CFG_USE_GPIO (0)
#endif
#ifndef MSDK_CFG_USE_UART
#define MSDK_CFG_USE_UART (0)
#endif
#ifndef MSDK_CFG_USE_I2C
#define MSDK_CFG_USE_I2C (0)
#endif
#ifndef MSDK_CFG_USE_SPI
#define MSDK_CFG_USE_SPI (0)
#endif
#ifndef MSDK_CFG_USE_ADC
#define MSDK_CFG_USE_ADC (0)
#endif
#ifndef MSDK_CFG_USE_PWM
#define MSDK_CFG_USE_PWM (0)
#endif
#ifndef MSDK_CFG_USE_ONEWIRE
#define MSDK_CFG_USE_ONEWIRE (0)
#endif
#ifndef MSDK_CFG_USE_CAN
#define MSDK_CFG_USE_CAN (0)
#endif
#ifndef MSDK_CFG_USE_DMA
#define MSDK_CFG_USE_DMA (0)
#endif
#ifndef MSDK_CFG_USE_RTC
#define MSDK_CFG_USE_RTC (0)
#endif

/* The UART driver needs the ring buffer, so it is on whenever UART is on. */
#ifndef MSDK_CFG_USE_RING
#if (MSDK_CFG_USE_UART == 1)
#define MSDK_CFG_USE_RING (1)
#else
#define MSDK_CFG_USE_RING (0)
#endif
#endif

/* ------------------------------------------------------------------------ */
/* Behaviour switches                                                        */
/* ------------------------------------------------------------------------ */
/* 1: DRV calls HAL, which calls HAL_LL. 0: DRV calls HAL_LL directly
 * (today's default, REDUCE_LAYER=true). */
#ifndef MSDK_CFG_DRV_TO_HAL
#define MSDK_CFG_DRV_TO_HAL (0)
#endif

/* 0 = none, 1 = HAL_LL, 2 = HAL_LL + HAL, 3 = HAL_LL + HAL + DRV. */
#ifndef MSDK_CFG_FLATTEN_LEVEL
#define MSDK_CFG_FLATTEN_LEVEL (0)
#endif

/* 1: ring_buf8_pop() asserts the buffer is not empty. Off: that assert has
 * never been compiled in the CMake build (see platform/ring/lib/src/ring.c). */
#ifndef MSDK_CFG_RING_ASSERT
#define MSDK_CFG_RING_ASSERT (0)
#endif

/* ------------------------------------------------------------------------ */
/* Profile values: the MCU profile sets the ones that apply to it.          */
/* ------------------------------------------------------------------------ */
#ifndef MSDK_PROFILE_VERSION
#define MSDK_PROFILE_VERSION (0)
#endif

/* Architecture */
#ifndef MSDK_MCU_ARCH_ARM
#define MSDK_MCU_ARCH_ARM (0)
#endif
#ifndef MSDK_MCU_ARCH_RISCV
#define MSDK_MCU_ARCH_RISCV (0)
#endif
#ifndef MSDK_MCU_ARCH_PIC8
#define MSDK_MCU_ARCH_PIC8 (0)
#endif
#ifndef MSDK_MCU_ARCH_PIC16
#define MSDK_MCU_ARCH_PIC16 (0)
#endif
#ifndef MSDK_MCU_ARCH_PIC32
#define MSDK_MCU_ARCH_PIC32 (0)
#endif
#ifndef MSDK_MCU_ARCH_AVR8
#define MSDK_MCU_ARCH_AVR8 (0)
#endif
#ifndef MSDK_MCU_ARCH_RX
#define MSDK_MCU_ARCH_RX (0)
#endif

/* Vendor (HAL_LL target) */
#ifndef MSDK_MCU_VENDOR_STM32
#define MSDK_MCU_VENDOR_STM32 (0)
#endif
#ifndef MSDK_MCU_VENDOR_NXP
#define MSDK_MCU_VENDOR_NXP (0)
#endif
#ifndef MSDK_MCU_VENDOR_TIVA
#define MSDK_MCU_VENDOR_TIVA (0)
#endif
#ifndef MSDK_MCU_VENDOR_SAM
#define MSDK_MCU_VENDOR_SAM (0)
#endif
#ifndef MSDK_MCU_VENDOR_RENESAS
#define MSDK_MCU_VENDOR_RENESAS (0)
#endif
#ifndef MSDK_MCU_VENDOR_TOSHIBA
#define MSDK_MCU_VENDOR_TOSHIBA (0)
#endif
#ifndef MSDK_MCU_VENDOR_NUVOTON
#define MSDK_MCU_VENDOR_NUVOTON (0)
#endif
#ifndef MSDK_MCU_VENDOR_ADI
#define MSDK_MCU_VENDOR_ADI (0)
#endif

/* Core */
#ifndef MSDK_MCU_CORE_CM0
#define MSDK_MCU_CORE_CM0 (0)
#endif
#ifndef MSDK_MCU_CORE_CM3
#define MSDK_MCU_CORE_CM3 (0)
#endif
#ifndef MSDK_MCU_CORE_CM4
#define MSDK_MCU_CORE_CM4 (0)
#endif
#ifndef MSDK_MCU_CORE_CM7
#define MSDK_MCU_CORE_CM7 (0)
#endif
#ifndef MSDK_MCU_CORE_CM23
#define MSDK_MCU_CORE_CM23 (0)
#endif
#ifndef MSDK_MCU_CORE_CM33
#define MSDK_MCU_CORE_CM33 (0)
#endif
#ifndef MSDK_MCU_CORE_CM85
#define MSDK_MCU_CORE_CM85 (0)
#endif

/* Peripheral availability */
#ifndef MSDK_MCU_HAS_GPIO
#define MSDK_MCU_HAS_GPIO (0)
#endif
#ifndef MSDK_MCU_HAS_UART
#define MSDK_MCU_HAS_UART (0)
#endif
#ifndef MSDK_MCU_HAS_I2C
#define MSDK_MCU_HAS_I2C (0)
#endif
#ifndef MSDK_MCU_HAS_SPI
#define MSDK_MCU_HAS_SPI (0)
#endif
#ifndef MSDK_MCU_HAS_ADC
#define MSDK_MCU_HAS_ADC (0)
#endif
#ifndef MSDK_MCU_HAS_PWM
#define MSDK_MCU_HAS_PWM (0)
#endif
#ifndef MSDK_MCU_HAS_ONEWIRE
#define MSDK_MCU_HAS_ONEWIRE (0)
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

/* Implementation variants (0 = none) */
#ifndef MSDK_IMPL_CORE
#define MSDK_IMPL_CORE (0)
#endif
#ifndef MSDK_IMPL_GPIO
#define MSDK_IMPL_GPIO (0)
#endif
#ifndef MSDK_IMPL_UART
#define MSDK_IMPL_UART (0)
#endif
#ifndef MSDK_IMPL_UART_PIN_MAP
#define MSDK_IMPL_UART_PIN_MAP (0)
#endif
#ifndef MSDK_IMPL_SCI
#define MSDK_IMPL_SCI (0)
#endif
#ifndef MSDK_IMPL_SAU
#define MSDK_IMPL_SAU (0)
#endif

#endif /* MSDK_DEFAULTS_H */
// ------------------------------------------------------------------------- END
