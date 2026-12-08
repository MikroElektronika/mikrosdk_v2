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
 * @file  msdk_config_check.h
 * @brief Compile-time validation of the mikroSDK configuration.
 *
 * Stops the build with a readable #error when the configuration is
 * incomplete or asks for something the selected MCU does not have.
 */

#ifndef MSDK_CONFIG_CHECK_H
#define MSDK_CONFIG_CHECK_H

/* ------------------------------------------------------------------------ */
/* Profile                                                                   */
/* ------------------------------------------------------------------------ */
#if (MSDK_PROFILE_VERSION != 1)
#error "Unsupported or missing MCU profile (MSDK_PROFILE_VERSION must be 1). Regenerate the profile or check MSDK_CFG_MCU_PROFILE."
#endif

#if ((MSDK_MCU_ARCH_ARM + MSDK_MCU_ARCH_RISCV + MSDK_MCU_ARCH_PIC8 + \
      MSDK_MCU_ARCH_PIC16 + MSDK_MCU_ARCH_PIC32 + MSDK_MCU_ARCH_AVR8 + \
      MSDK_MCU_ARCH_RX) != 1)
#error "The MCU profile must select exactly one MSDK_MCU_ARCH_* value."
#endif

/* ------------------------------------------------------------------------ */
/* Value ranges                                                              */
/* ------------------------------------------------------------------------ */
#if ((MSDK_CFG_DRV_TO_HAL != 0) && (MSDK_CFG_DRV_TO_HAL != 1))
#error "MSDK_CFG_DRV_TO_HAL must be 0 or 1."
#endif

#if ((MSDK_CFG_FLATTEN_LEVEL < 0) || (MSDK_CFG_FLATTEN_LEVEL > 3))
#error "MSDK_CFG_FLATTEN_LEVEL must be 0, 1, 2 or 3."
#endif

/* ------------------------------------------------------------------------ */
/* Modules the MCU must support                                              */
/* ------------------------------------------------------------------------ */
#if ((MSDK_CFG_USE_GPIO == 1) && (MSDK_MCU_HAS_GPIO != 1))
#error "MSDK_CFG_USE_GPIO is 1, but the selected MCU has no supported GPIO module."
#endif
#if ((MSDK_CFG_USE_UART == 1) && (MSDK_MCU_HAS_UART != 1))
#error "MSDK_CFG_USE_UART is 1, but the selected MCU has no supported UART module."
#endif
#if ((MSDK_CFG_USE_I2C == 1) && (MSDK_MCU_HAS_I2C != 1))
#error "MSDK_CFG_USE_I2C is 1, but the selected MCU has no supported I2C module."
#endif
#if ((MSDK_CFG_USE_SPI == 1) && (MSDK_MCU_HAS_SPI != 1))
#error "MSDK_CFG_USE_SPI is 1, but the selected MCU has no supported SPI module."
#endif
#if ((MSDK_CFG_USE_ADC == 1) && (MSDK_MCU_HAS_ADC != 1))
#error "MSDK_CFG_USE_ADC is 1, but the selected MCU has no supported ADC module."
#endif
#if ((MSDK_CFG_USE_PWM == 1) && (MSDK_MCU_HAS_PWM != 1))
#error "MSDK_CFG_USE_PWM is 1, but the selected MCU has no supported PWM module."
#endif
#if ((MSDK_CFG_USE_ONEWIRE == 1) && (MSDK_MCU_HAS_ONEWIRE != 1))
#error "MSDK_CFG_USE_ONEWIRE is 1, but the selected MCU has no supported 1-Wire module."
#endif
#if ((MSDK_CFG_USE_CAN == 1) && (MSDK_MCU_HAS_CAN != 1))
#error "MSDK_CFG_USE_CAN is 1, but the selected MCU has no supported CAN module."
#endif
#if ((MSDK_CFG_USE_DMA == 1) && (MSDK_MCU_HAS_DMA != 1))
#error "MSDK_CFG_USE_DMA is 1, but the selected MCU has no supported DMA module."
#endif
#if ((MSDK_CFG_USE_RTC == 1) && (MSDK_MCU_HAS_RTC != 1))
#error "MSDK_CFG_USE_RTC is 1, but the selected MCU has no supported RTC module."
#endif

/* ------------------------------------------------------------------------ */
/* Module dependencies                                                       */
/* ------------------------------------------------------------------------ */
#if ((MSDK_CFG_USE_UART == 1) && (MSDK_CFG_USE_RING != 1))
#error "MSDK_CFG_USE_UART needs MSDK_CFG_USE_RING = 1 (the UART driver uses the ring buffer)."
#endif

#endif /* MSDK_CONFIG_CHECK_H */
// ------------------------------------------------------------------------- END
