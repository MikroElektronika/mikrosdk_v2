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
 * @file  msdk_compiler.h
 * @brief Compiler identification for mikroSDK.
 *
 * Gives every supported compiler one MSDK_COMPILER_* value (always defined,
 * 0 or 1), so SDK code tests these instead of compiler-specific macros, and
 * wraps the few compiler extensions that are the same on every architecture:
 *
 *   MSDK_WEAK   weak symbol, overridable by a strong definition elsewhere
 *               (not on XC8: see below)
 *   MSDK_NOP()  one no-operation instruction
 *
 * Interrupt handler decoration stays in the per-architecture headers
 * (hal_ll_core_defines.h): it differs per architecture, not per compiler.
 *
 * MISRA C:2012 Directive 4.3: inline assembly appears only inside MSDK_NOP().
 */

#ifndef MSDK_COMPILER_H
#define MSDK_COMPILER_H

#if defined(__MIKROC_AI__) || defined(__MIKROC__)
#define MSDK_COMPILER_MIKROC (1)
#else
#define MSDK_COMPILER_MIKROC (0)
#endif

#if defined(__XC8) || defined(__XC8__)
#define MSDK_COMPILER_XC8 (1)
#else
#define MSDK_COMPILER_XC8 (0)
#endif

#if defined(__XC16__)
#define MSDK_COMPILER_XC16 (1)
#else
#define MSDK_COMPILER_XC16 (0)
#endif

#if defined(__XC32__) || defined(__XC32)
#define MSDK_COMPILER_XC32 (1)
#else
#define MSDK_COMPILER_XC32 (0)
#endif

/* XC8 (C99 front end) and mikroC AI may define __clang__, and XC16/XC32
 * define __GNUC__, so the vendor compilers are excluded explicitly. */
#if defined(__clang__) && (MSDK_COMPILER_XC8 == 0) && (MSDK_COMPILER_MIKROC == 0)
#define MSDK_COMPILER_CLANG (1)
#else
#define MSDK_COMPILER_CLANG (0)
#endif

#if defined(__GNUC__) && !defined(__clang__) && (MSDK_COMPILER_XC8 == 0) && \
    (MSDK_COMPILER_XC16 == 0) && (MSDK_COMPILER_XC32 == 0) && (MSDK_COMPILER_MIKROC == 0)
#define MSDK_COMPILER_GCC (1)
#else
#define MSDK_COMPILER_GCC (0)
#endif

#if ((MSDK_COMPILER_MIKROC + MSDK_COMPILER_XC8 + MSDK_COMPILER_XC16 + \
      MSDK_COMPILER_XC32 + MSDK_COMPILER_CLANG + MSDK_COMPILER_GCC) != 1)
#error "mikroSDK: unsupported or ambiguous compiler."
#endif

/* XC8 accepts the weak attribute but ignores it: a second, strong definition
 * still fails with error 237 ("function redefined"). On XC8 a weak symbol
 * therefore cannot be overridden, and MSDK_WEAK is empty there so that this
 * is visible instead of silently ignored. */
#if (MSDK_COMPILER_XC8 == 1)
#define MSDK_WEAK
#else
#define MSDK_WEAK __attribute__((weak))
#endif

#if (MSDK_COMPILER_XC8 == 1)
#define MSDK_NOP() __asm("nop")
#elif (MSDK_COMPILER_MIKROC == 1)
#define MSDK_NOP() asm nop
#else
#define MSDK_NOP() __asm__ volatile ("nop")
#endif

#endif /* MSDK_COMPILER_H */
// ------------------------------------------------------------------------- END
