#!/usr/bin/env python3
"""Add (or check) the mikroSDK source guard in SDK .c files.

Every SDK source file listed in a manifest is always handed to the compiler.
The guard decides whether its body is compiled for the current configuration:

    #include "msdk_config.h"
    #if (MSDK_LEGACY_CMAKE_BUILD == 1) || (<condition>)
    ... original file body ...
    #endif /* MSDK_SOURCE_GUARD */

msdk_config.h is included outside the guard, so a disabled file still holds
the declarations from <stdint.h> (ISO C forbids an empty translation unit).
MSDK_LEGACY_CMAKE_BUILD keeps the CMake build working while it still exists:
there, CMake has already chosen the file, so the guard is always true.

The guard goes before the first #include line, below the licence header.
The script never touches a file that already has a guard, and keeps each
file's line endings.

Usage:
    python msdk/tools/apply_source_guards.py           # add missing guards
    python msdk/tools/apply_source_guards.py --check   # exit 1 if any is missing
"""

import argparse
import pathlib
import sys

SDK_ROOT = pathlib.Path(__file__).resolve().parents[2]

GUARD_MARK = '/* MSDK_SOURCE_GUARD */'

RENESAS = '(MSDK_MCU_VENDOR_RENESAS == 1)'
SCI_USERS = '((MSDK_CFG_USE_UART == 1) || (MSDK_CFG_USE_I2C == 1) || (MSDK_CFG_USE_SPI == 1))'

# Source file (relative to the SDK root) -> condition for compiling its body.
GUARDS = {
    # ARM core layer (shared by all ARM vendors).
    'targets/arm/mikroe/core/src/core/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_ARM == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/arm/mikroe/core/src/core/implementation_2/hal_ll_core.c':
        '(MSDK_MCU_ARCH_ARM == 1) && (MSDK_IMPL_CORE == 2)',
    'targets/arm/mikroe/core/src/renesas/m23/hal_ll_core_port.c':
        RENESAS + ' && (MSDK_MCU_CORE_CM23 == 1)',
    'targets/arm/mikroe/core/src/renesas/m33/hal_ll_core_port.c':
        RENESAS + ' && (MSDK_MCU_CORE_CM33 == 1)',
    'targets/arm/mikroe/core/src/renesas/m4/hal_ll_core_port.c':
        RENESAS + ' && (MSDK_MCU_CORE_CM4 == 1)',
    'targets/arm/mikroe/core/src/renesas/m85/hal_ll_core_port.c':
        RENESAS + ' && (MSDK_MCU_CORE_CM85 == 1)',

    # Renesas RA low level: GPIO is needed by every peripheral (pin muxing),
    # so it follows the vendor, not MSDK_CFG_USE_GPIO. --gc-sections drops
    # what is not used.
    'targets/arm/mikroe/renesas/src/gpio/hal_ll_gpio.c':
        RENESAS,
    'targets/arm/mikroe/renesas/src/gpio/implementation_1/hal_ll_gpio_port.c':
        RENESAS + ' && (MSDK_IMPL_GPIO == 1)',
    'targets/arm/mikroe/renesas/src/gpio/implementation_2/hal_ll_gpio_port.c':
        RENESAS + ' && (MSDK_IMPL_GPIO == 2)',
    'targets/arm/mikroe/renesas/src/uart/implementation_1/hal_ll_uart.c':
        RENESAS + ' && (MSDK_CFG_USE_UART == 1) && (MSDK_IMPL_UART == 1)',
    'targets/arm/mikroe/renesas/src/uart/implementation_2/hal_ll_uart.c':
        RENESAS + ' && (MSDK_CFG_USE_UART == 1) && (MSDK_IMPL_UART == 2)',
    'targets/arm/mikroe/renesas/src/uart/implementation_3/hal_ll_uart.c':
        RENESAS + ' && (MSDK_CFG_USE_UART == 1) && (MSDK_IMPL_UART == 3)',
    'targets/arm/mikroe/renesas/src/sci/implementation_1/hal_ll_sci.c':
        RENESAS + ' && ' + SCI_USERS + ' && (MSDK_IMPL_SCI == 1)',
    'targets/arm/mikroe/renesas/src/sci/implementation_2/hal_ll_sci.c':
        RENESAS + ' && ' + SCI_USERS + ' && (MSDK_IMPL_SCI == 2)',
    'targets/arm/mikroe/renesas/src/sau/implementation_1/hal_ll_sau.c':
        RENESAS + ' && ' + SCI_USERS + ' && (MSDK_IMPL_SAU == 1)',

    # Upper layers (vendor independent).
    'hal/lib/src/lib_hal_gpio/hal_gpio.c': '(MSDK_CFG_USE_GPIO == 1)',
    'hal/lib/src/lib_hal_uart/hal_uart.c': '(MSDK_CFG_USE_UART == 1)',
    'drv/lib/src/lib_drv_digital_out/drv_digital_out.c': '(MSDK_CFG_USE_GPIO == 1)',
    'drv/lib/src/lib_drv_digital_in/drv_digital_in.c': '(MSDK_CFG_USE_GPIO == 1)',
    'drv/lib/src/lib_drv_uart/drv_uart.c': '(MSDK_CFG_USE_UART == 1)',
    'platform/ring/lib/src/ring.c': '(MSDK_CFG_USE_RING == 1)',
}


def guard_text(condition, eol):
    return (
        '#include "msdk_config.h"' + eol
        + '#if (MSDK_LEGACY_CMAKE_BUILD == 1) || (' + condition + ') '
        + GUARD_MARK + eol
        + eol
    )


def apply(path, condition):
    raw = path.read_bytes().decode('utf-8')
    if GUARD_MARK in raw:
        return False
    eol = '\r\n' if '\r\n' in raw else '\n'
    lines = raw.split(eol)
    for i, line in enumerate(lines):
        if line.lstrip().startswith('#include'):
            break
    else:
        raise SystemExit(f'{path}: no #include line to anchor the guard')
    body = eol.join(lines[:i]) + eol + guard_text(condition, eol) + eol.join(lines[i:])
    if not body.endswith(eol):
        body += eol
    body += '#endif ' + GUARD_MARK + eol
    path.write_bytes(body.encode('utf-8'))
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--check', action='store_true',
                        help='only report files without a guard')
    args = parser.parse_args()

    missing = []
    for rel, condition in GUARDS.items():
        path = SDK_ROOT / rel
        if not path.is_file():
            raise SystemExit(f'missing source file: {rel}')
        if args.check:
            if GUARD_MARK not in path.read_text(encoding='utf-8'):
                missing.append(rel)
        elif apply(path, condition):
            print(f'guarded: {rel}')

    if args.check and missing:
        print('files without a source guard:')
        for rel in missing:
            print(f'  {rel}')
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
