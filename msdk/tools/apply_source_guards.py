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
STM32 = '(MSDK_MCU_VENDOR_STM32 == 1)'
NXP = '(MSDK_MCU_VENDOR_NXP == 1)'
TIVA = '(MSDK_MCU_VENDOR_TIVA == 1)'
SAM = '(MSDK_MCU_VENDOR_SAM == 1)'
TOSHIBA = '(MSDK_MCU_VENDOR_TOSHIBA == 1)'
NUVOTON = '(MSDK_MCU_VENDOR_NUVOTON == 1)'
ADI = '(MSDK_MCU_VENDOR_ADI == 1)'
PIC32 = '(MSDK_MCU_VENDOR_PIC32 == 1)'
DSPIC = '(MSDK_MCU_VENDOR_DSPIC == 1)'
PIC18 = '(MSDK_MCU_VENDOR_PIC18 == 1)'
AVR = '(MSDK_MCU_VENDOR_AVR == 1)'
GIGADEVICE = '(MSDK_MCU_VENDOR_GIGADEVICE == 1)'
RENESAS_RX = '(MSDK_MCU_VENDOR_RENESAS_RX == 1)'
SCI_USERS = '((MSDK_CFG_USE_UART == 1) || (MSDK_CFG_USE_I2C == 1) || (MSDK_CFG_USE_SPI == 1))'


def impl_guards(vendor, impl, use, pattern, count):
    """Guards for implementation_1..count of one module: vendor, module switch
    (None: always, e.g. GPIO) and MSDK_IMPL_<impl> == N."""
    use_cond = f' && (MSDK_CFG_USE_{use} == 1)' if use else ''
    return {pattern.format(n): f'{vendor}{use_cond} && (MSDK_IMPL_{impl} == {n})'
            for n in range(1, count + 1)}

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
    # SAU (RA0 serial array unit): only RA0 UART and I2C use it, not SPI.
    'targets/arm/mikroe/renesas/src/sau/implementation_1/hal_ll_sau.c':
        RENESAS + ' && ((MSDK_CFG_USE_UART == 1) || (MSDK_CFG_USE_I2C == 1)) && (MSDK_IMPL_SAU == 1)',
    **impl_guards(RENESAS, 'I2C', 'I2C', 'targets/arm/mikroe/renesas/src/i2c/implementation_{}/hal_ll_i2c_master.c', 3),
    # I3C: compiled with I2C on every RA except RA0.
    **impl_guards(RENESAS, 'I3C', 'I2C', 'targets/arm/mikroe/renesas/src/i3c/implementation_{}/hal_ll_i3c.c', 1),
    **impl_guards(RENESAS, 'SPI', 'SPI', 'targets/arm/mikroe/renesas/src/spi_master/implementation_{}/hal_ll_spi_master.c', 3),
    **impl_guards(RENESAS, 'PWM', 'PWM', 'targets/arm/mikroe/renesas/src/tim/implementation_{}/hal_ll_tim.c', 2),
    **impl_guards(RENESAS, 'ADC', 'ADC', 'targets/arm/mikroe/renesas/src/adc/implementation_{}/hal_ll_adc.c', 3),
    'targets/arm/mikroe/renesas/src/one_wire/hal_ll_one_wire.c':
        RENESAS + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # STM32 core ports: the CMake build picks m0/m3/m4/m7 from the 6th
    # character of the MCU name, which always matches the profile's core.
    'targets/arm/mikroe/core/src/stm32/m0/hal_ll_core_port.c':
        STM32 + ' && ((MSDK_MCU_CORE_CM0 == 1) || (MSDK_MCU_CORE_CM0PLUS == 1))',
    'targets/arm/mikroe/core/src/stm32/m3/hal_ll_core_port.c':
        STM32 + ' && (MSDK_MCU_CORE_CM3 == 1)',
    'targets/arm/mikroe/core/src/stm32/m4/hal_ll_core_port.c':
        STM32 + ' && (MSDK_MCU_CORE_CM4 == 1)',
    'targets/arm/mikroe/core/src/stm32/m7/hal_ll_core_port.c':
        STM32 + ' && (MSDK_MCU_CORE_CM7 == 1)',

    # STM32 low level. GPIO follows the vendor (pin muxing for every module).
    'targets/arm/mikroe/stm32/src/gpio/hal_ll_gpio.c':
        STM32,
    **impl_guards(STM32, 'GPIO', None, 'targets/arm/mikroe/stm32/src/gpio/implementation_{}/hal_ll_gpio_port.c', 2),
    **impl_guards(STM32, 'UART', 'UART', 'targets/arm/mikroe/stm32/src/uart/implementation_{}/hal_ll_uart.c', 2),
    **impl_guards(STM32, 'I2C', 'I2C', 'targets/arm/mikroe/stm32/src/i2c/implementation_{}/hal_ll_i2c_master.c', 2),
    **impl_guards(STM32, 'SPI', 'SPI', 'targets/arm/mikroe/stm32/src/spi_master/implementation_{}/hal_ll_spi_master.c', 2),
    **impl_guards(STM32, 'PWM', 'PWM', 'targets/arm/mikroe/stm32/src/tim/implementation_{}/hal_ll_tim.c', 2),
    **impl_guards(STM32, 'CAN', 'CAN', 'targets/arm/mikroe/stm32/src/can/implementation_{}/hal_ll_can.c', 1),
    **impl_guards(STM32, 'DMA', 'DMA', 'targets/arm/mikroe/stm32/src/dma/implementation_{}/hal_ll_dma.c', 2),
    **impl_guards(STM32, 'RTC', 'RTC', 'targets/arm/mikroe/stm32/src/rtc/implementation_{}/hal_ll_rtc.c', 8),
    'targets/arm/mikroe/stm32/src/adc/implementation_2/hal_ll_adc.c':
        STM32 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 2)',
    **{f'targets/arm/mikroe/stm32/src/adc/implementation_{i}/subimplementation_{s}/hal_ll_adc.c':
       STM32 + f' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == {i}) && (MSDK_SUBIMPL_ADC == {s})'
       for i, n in ((1, 3), (3, 2), (4, 2)) for s in range(1, n + 1)},
    'targets/arm/mikroe/stm32/src/one_wire/hal_ll_one_wire.c':
        STM32 + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # NXP Kinetis core ports: CMake picks m4 (M4EF, M4DSP) or m7 from CORE_NAME.
    'targets/arm/mikroe/core/src/nxp/m4/hal_ll_core_port.c':
        NXP + ' && (MSDK_MCU_CORE_CM4 == 1)',
    'targets/arm/mikroe/core/src/nxp/m7/hal_ll_core_port.c':
        NXP + ' && (MSDK_MCU_CORE_CM7 == 1)',

    # NXP Kinetis low level. One pin-map folder per module (no variants).
    'targets/arm/mikroe/nxp/src/gpio/hal_ll_gpio.c':
        NXP,
    **impl_guards(NXP, 'GPIO', None, 'targets/arm/mikroe/nxp/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(NXP, 'UART', 'UART', 'targets/arm/mikroe/nxp/src/uart/implementation_{}/hal_ll_uart.c', 2),
    **impl_guards(NXP, 'I2C', 'I2C', 'targets/arm/mikroe/nxp/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(NXP, 'SPI', 'SPI', 'targets/arm/mikroe/nxp/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(NXP, 'PWM', 'PWM', 'targets/arm/mikroe/nxp/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(NXP, 'ADC', 'ADC', 'targets/arm/mikroe/nxp/src/adc/implementation_{}/hal_ll_adc.c', 2),
    **impl_guards(NXP, 'CAN', 'CAN', 'targets/arm/mikroe/nxp/src/can/implementation_{}/hal_ll_can.c', 1),
    **impl_guards(NXP, 'DMA', 'DMA', 'targets/arm/mikroe/nxp/src/dma/implementation_{}/hal_ll_dma.c', 1),
    **impl_guards(NXP, 'RTC', 'RTC', 'targets/arm/mikroe/nxp/src/rtc/implementation_{}/hal_ll_rtc.c', 1),
    'targets/arm/mikroe/nxp/src/one_wire/hal_ll_one_wire.c':
        NXP + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # TI Tiva C core port: every Tiva device is Cortex-M4.
    'targets/arm/mikroe/core/src/tiva/m4/hal_ll_core_port.c':
        TIVA + ' && (MSDK_MCU_CORE_CM4 == 1)',

    # TI Tiva C low level. One pin-map folder per module (no variants).
    # RTC: implementation 1 for TM4C129, 2 for TM4C123[137BG].
    'targets/arm/mikroe/tiva/src/gpio/hal_ll_gpio.c':
        TIVA,
    **impl_guards(TIVA, 'GPIO', None, 'targets/arm/mikroe/tiva/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(TIVA, 'UART', 'UART', 'targets/arm/mikroe/tiva/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(TIVA, 'I2C', 'I2C', 'targets/arm/mikroe/tiva/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(TIVA, 'SPI', 'SPI', 'targets/arm/mikroe/tiva/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(TIVA, 'PWM', 'PWM', 'targets/arm/mikroe/tiva/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(TIVA, 'ADC', 'ADC', 'targets/arm/mikroe/tiva/src/adc/implementation_{}/hal_ll_adc.c', 1),
    **impl_guards(TIVA, 'CAN', 'CAN', 'targets/arm/mikroe/tiva/src/can/implementation_{}/hal_ll_can.c', 1),
    **impl_guards(TIVA, 'DMA', 'DMA', 'targets/arm/mikroe/tiva/src/dma/implementation_{}/hal_ll_dma.c', 1),
    **impl_guards(TIVA, 'RTC', 'RTC', 'targets/arm/mikroe/tiva/src/rtc/implementation_{}/hal_ll_rtc.c', 2),
    'targets/arm/mikroe/tiva/src/one_wire/hal_ll_one_wire.c':
        TIVA + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # Microchip SAM core port: every supported SAM (E70, S70, V7x) is Cortex-M7.
    'targets/arm/mikroe/core/src/sam/m7/hal_ll_core_port.c':
        SAM + ' && (MSDK_MCU_CORE_CM7 == 1)',

    # Microchip SAM low level: one implementation per module (ATSAM[ESV]7),
    # in implementations/implementation_N folders, one-wire included.
    'targets/arm/mikroe/sam/src/gpio/hal_ll_gpio.c':
        SAM,
    **impl_guards(SAM, 'GPIO', None, 'targets/arm/mikroe/sam/src/gpio/implementations/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(SAM, 'UART', 'UART', 'targets/arm/mikroe/sam/src/uart/implementations/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(SAM, 'I2C', 'I2C', 'targets/arm/mikroe/sam/src/i2c/implementations/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(SAM, 'SPI', 'SPI', 'targets/arm/mikroe/sam/src/spi_master/implementations/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(SAM, 'PWM', 'PWM', 'targets/arm/mikroe/sam/src/tim/implementations/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(SAM, 'ADC', 'ADC', 'targets/arm/mikroe/sam/src/adc/implementations/implementation_{}/hal_ll_adc.c', 1),
    **impl_guards(SAM, 'ONEWIRE', 'ONEWIRE', 'targets/arm/mikroe/sam/src/one_wire/implementations/implementation_{}/hal_ll_one_wire.c', 1),

    # Toshiba TXZ+ core port: every supported Toshiba (TMPM4K, TMPM4L) is Cortex-M4.
    'targets/arm/mikroe/core/src/toshiba/m4/hal_ll_core_port.c':
        TOSHIBA + ' && (MSDK_MCU_CORE_CM4 == 1)',

    # Toshiba low level. I2C: implementation 1 for TMPM4K, 2 for TMPM4L;
    # every other module has one implementation and one pin-map variant.
    'targets/arm/mikroe/toshiba/src/gpio/hal_ll_gpio.c':
        TOSHIBA,
    **impl_guards(TOSHIBA, 'GPIO', None, 'targets/arm/mikroe/toshiba/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(TOSHIBA, 'UART', 'UART', 'targets/arm/mikroe/toshiba/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(TOSHIBA, 'I2C', 'I2C', 'targets/arm/mikroe/toshiba/src/i2c/implementation_{}/hal_ll_i2c_master.c', 2),
    **impl_guards(TOSHIBA, 'SPI', 'SPI', 'targets/arm/mikroe/toshiba/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(TOSHIBA, 'PWM', 'PWM', 'targets/arm/mikroe/toshiba/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(TOSHIBA, 'ADC', 'ADC', 'targets/arm/mikroe/toshiba/src/adc/implementation_{}/hal_ll_adc.c', 1),
    'targets/arm/mikroe/toshiba/src/one_wire/hal_ll_one_wire.c':
        TOSHIBA + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # Nuvoton core port: every supported Nuvoton (M2354) is Cortex-M23.
    'targets/arm/mikroe/core/src/nuvoton/m23/hal_ll_core_port.c':
        NUVOTON + ' && (MSDK_MCU_CORE_CM23 == 1)',

    # Nuvoton low level: one implementation and one pin-map variant per module.
    'targets/arm/mikroe/nuvoton/src/gpio/hal_ll_gpio.c':
        NUVOTON,
    **impl_guards(NUVOTON, 'GPIO', None, 'targets/arm/mikroe/nuvoton/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(NUVOTON, 'UART', 'UART', 'targets/arm/mikroe/nuvoton/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(NUVOTON, 'I2C', 'I2C', 'targets/arm/mikroe/nuvoton/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(NUVOTON, 'SPI', 'SPI', 'targets/arm/mikroe/nuvoton/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(NUVOTON, 'PWM', 'PWM', 'targets/arm/mikroe/nuvoton/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(NUVOTON, 'ADC', 'ADC', 'targets/arm/mikroe/nuvoton/src/adc/implementation_{}/hal_ll_adc.c', 1),
    'targets/arm/mikroe/nuvoton/src/one_wire/hal_ll_one_wire.c':
        NUVOTON + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # Analog Devices core port: every supported ADI MCU (MAX32xxx) is Cortex-M4.
    'targets/arm/mikroe/core/src/adi/m4/hal_ll_core_port.c':
        ADI + ' && (MSDK_MCU_CORE_CM4 == 1)',

    # Analog Devices low level: one implementation and one pin-map variant per module.
    'targets/arm/mikroe/adi/src/gpio/hal_ll_gpio.c':
        ADI,
    **impl_guards(ADI, 'GPIO', None, 'targets/arm/mikroe/adi/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(ADI, 'UART', 'UART', 'targets/arm/mikroe/adi/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(ADI, 'I2C', 'I2C', 'targets/arm/mikroe/adi/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(ADI, 'SPI', 'SPI', 'targets/arm/mikroe/adi/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(ADI, 'PWM', 'PWM', 'targets/arm/mikroe/adi/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(ADI, 'ADC', 'ADC', 'targets/arm/mikroe/adi/src/adc/implementation_{}/hal_ll_adc.c', 1),
    'targets/arm/mikroe/adi/src/one_wire/hal_ll_one_wire.c':
        ADI + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # PIC32 core layer (core/src/hal_ll_core.c is not compiled by CMake either).
    'targets/pic_32bit/mikroe/core/src/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_PIC32 == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/pic_32bit/mikroe/core/src/implementation_2/hal_ll_core.c':
        '(MSDK_MCU_ARCH_PIC32 == 1) && (MSDK_IMPL_CORE == 2)',
    # Errata: CMake always builds it, but only I2C calls it (PIC32MZ EC stop workaround).
    'targets/pic_32bit/mikroe/errata/src/hal_ll_errata.c':
        PIC32 + ' && (MSDK_CFG_USE_I2C == 1)',

    # PIC32 low level. GPIO and PPS (pin muxing) follow the vendor.
    **impl_guards(PIC32, 'GPIO', None, 'targets/pic_32bit/mikroe/pic32/src/gpio/implementation_{}/hal_ll_gpio.c', 1),
    'targets/pic_32bit/mikroe/pic32/src/gpio/implementation_1/subimplementation_1/hal_ll_gpio_port.c':
        PIC32 + ' && (MSDK_IMPL_GPIO == 1) && (MSDK_SUBIMPL_GPIO == 1)',
    'targets/pic_32bit/mikroe/pic32/src/pps/hal_ll_pps.c':
        PIC32,
    **impl_guards(PIC32, 'PPS', None, 'targets/pic_32bit/mikroe/pic32/src/pps/implementation_{}/hal_ll_pps_port.c', 1),
    **impl_guards(PIC32, 'UART', 'UART', 'targets/pic_32bit/mikroe/pic32/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(PIC32, 'I2C', 'I2C', 'targets/pic_32bit/mikroe/pic32/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(PIC32, 'SPI', 'SPI', 'targets/pic_32bit/mikroe/pic32/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(PIC32, 'PWM', 'PWM', 'targets/pic_32bit/mikroe/pic32/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(PIC32, 'ADC', 'ADC', 'targets/pic_32bit/mikroe/pic32/src/adc/implementation_{}/hal_ll_adc.c', 2),
    **impl_guards(PIC32, 'CAN', 'CAN', 'targets/pic_32bit/mikroe/pic32/src/can/implementation_{}/hal_ll_can.c', 1),
    **impl_guards(PIC32, 'DMA', 'DMA', 'targets/pic_32bit/mikroe/pic32/src/dma/implementation_{}/hal_ll_dma.c', 1),
    **impl_guards(PIC32, 'RTC', 'RTC', 'targets/pic_32bit/mikroe/pic32/src/rtc/implementation_{}/hal_ll_rtc.c', 1),
    'targets/pic_32bit/mikroe/pic32/src/one_wire/hal_ll_one_wire.c':
        PIC32 + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # dsPIC/PIC24 core layer (core/src/hal_ll_core.c is not compiled by CMake either).
    'targets/pic_16bit/mikroe/core/src/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_PIC16 == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/pic_16bit/mikroe/core/src/implementation_2/hal_ll_core.c':
        '(MSDK_MCU_ARCH_PIC16 == 1) && (MSDK_IMPL_CORE == 2)',

    # dsPIC/PIC24 low level. GPIO and PPS (pin muxing) follow the vendor.
    **impl_guards(DSPIC, 'GPIO', None, 'targets/pic_16bit/mikroe/dspic/src/gpio/implementation_{}/hal_ll_gpio.c', 1),
    'targets/pic_16bit/mikroe/dspic/src/gpio/implementation_1/subimplementation_1/hal_ll_gpio_port.c':
        DSPIC + ' && (MSDK_IMPL_GPIO == 1) && (MSDK_SUBIMPL_GPIO == 1)',
    'targets/pic_16bit/mikroe/dspic/src/pps/hal_ll_pps.c':
        DSPIC,
    **impl_guards(DSPIC, 'PPS', None, 'targets/pic_16bit/mikroe/dspic/src/pps/implementation_{}/hal_ll_pps_port.c', 1),
    **impl_guards(DSPIC, 'UART', 'UART', 'targets/pic_16bit/mikroe/dspic/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(DSPIC, 'I2C', 'I2C', 'targets/pic_16bit/mikroe/dspic/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(DSPIC, 'SPI', 'SPI', 'targets/pic_16bit/mikroe/dspic/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(DSPIC, 'PWM', 'PWM', 'targets/pic_16bit/mikroe/dspic/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(DSPIC, 'ADC', 'ADC', 'targets/pic_16bit/mikroe/dspic/src/adc/implementation_{}/hal_ll_adc.c', 1),
    **impl_guards(DSPIC, 'CAN', 'CAN', 'targets/pic_16bit/mikroe/dspic/src/can/implementation_{}/hal_ll_can.c', 1),
    'targets/pic_16bit/mikroe/dspic/src/one_wire/hal_ll_one_wire.c':
        DSPIC + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # PIC18 core layer (core/src/hal_ll_core.c is not compiled by CMake either).
    'targets/pic_8bit/mikroe/core/src/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_PIC8 == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/pic_8bit/mikroe/core/src/implementation_2/hal_ll_core.c':
        '(MSDK_MCU_ARCH_PIC8 == 1) && (MSDK_IMPL_CORE == 2)',

    # PIC18 low level. GPIO and PPS (pin muxing) follow the vendor.
    **impl_guards(PIC18, 'GPIO', None, 'targets/pic_8bit/mikroe/pic18/src/gpio/implementation_{}/hal_ll_gpio.c', 1),
    'targets/pic_8bit/mikroe/pic18/src/gpio/implementation_1/subimplementation_1/hal_ll_gpio_port.c':
        PIC18 + ' && (MSDK_IMPL_GPIO == 1) && (MSDK_SUBIMPL_GPIO == 1)',
    'targets/pic_8bit/mikroe/pic18/src/gpio/implementation_1/subimplementation_2/hal_ll_gpio_port.c':
        PIC18 + ' && (MSDK_IMPL_GPIO == 1) && (MSDK_SUBIMPL_GPIO == 2)',
    'targets/pic_8bit/mikroe/pic18/src/pps/hal_ll_pps.c':
        PIC18,
    **impl_guards(PIC18, 'PPS', None, 'targets/pic_8bit/mikroe/pic18/src/pps/implementation_{}/hal_ll_pps_port.c', 1),
    **impl_guards(PIC18, 'UART', 'UART', 'targets/pic_8bit/mikroe/pic18/src/uart/implementation_{}/hal_ll_uart.c', 2),
    **impl_guards(PIC18, 'I2C', 'I2C', 'targets/pic_8bit/mikroe/pic18/src/i2c/implementation_{}/hal_ll_i2c_master.c', 2),
    **impl_guards(PIC18, 'SPI', 'SPI', 'targets/pic_8bit/mikroe/pic18/src/spi_master/implementation_{}/hal_ll_spi_master.c', 2),
    **impl_guards(PIC18, 'PWM', 'PWM', 'targets/pic_8bit/mikroe/pic18/src/tim/implementation_{}/hal_ll_tim.c', 2),
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_1/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 1)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_2/subimplementation_1/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 2) && (MSDK_SUBIMPL_ADC == 1)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_2/subimplementation_2/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 2) && (MSDK_SUBIMPL_ADC == 2)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_2/subimplementation_3/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 2) && (MSDK_SUBIMPL_ADC == 3)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_3/subimplementation_1/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 3) && (MSDK_SUBIMPL_ADC == 1)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_3/subimplementation_2/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 3) && (MSDK_SUBIMPL_ADC == 2)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_4/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 4)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_5/subimplementation_1/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 5) && (MSDK_SUBIMPL_ADC == 1)',
    'targets/pic_8bit/mikroe/pic18/src/adc/implementation_5/subimplementation_2/hal_ll_adc.c':
        PIC18 + ' && (MSDK_CFG_USE_ADC == 1) && (MSDK_IMPL_ADC == 5) && (MSDK_SUBIMPL_ADC == 2)',
    **impl_guards(PIC18, 'CAN', 'CAN', 'targets/pic_8bit/mikroe/pic18/src/can/implementation_{}/hal_ll_can.c', 1),
    **impl_guards(PIC18, 'DMA', 'DMA', 'targets/pic_8bit/mikroe/pic18/src/dma/implementation_{}/hal_ll_dma.c', 2),
    'targets/pic_8bit/mikroe/pic18/src/one_wire/hal_ll_one_wire.c':
        PIC18 + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # AVR core layer (core/src/hal_ll_core.c is not compiled by CMake either).
    'targets/avr_8bit/mikroe/core/src/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_AVR8 == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/avr_8bit/mikroe/core/src/implementation_2/hal_ll_core.c':
        '(MSDK_MCU_ARCH_AVR8 == 1) && (MSDK_IMPL_CORE == 2)',

    # AVR low level.
    **impl_guards(AVR, 'GPIO', None, 'targets/avr_8bit/mikroe/avr/src/gpio/implementation_{}/hal_ll_gpio.c', 1),
    'targets/avr_8bit/mikroe/avr/src/gpio/implementation_1/subimplementation_1/hal_ll_gpio_port.c':
        AVR + ' && (MSDK_IMPL_GPIO == 1) && (MSDK_SUBIMPL_GPIO == 1)',
    **impl_guards(AVR, 'UART', 'UART', 'targets/avr_8bit/mikroe/avr/src/uart/implementation_{}/hal_ll_uart.c', 2),
    **impl_guards(AVR, 'I2C', 'I2C', 'targets/avr_8bit/mikroe/avr/src/i2c/implementation_{}/hal_ll_i2c_master.c', 3),
    **impl_guards(AVR, 'SPI', 'SPI', 'targets/avr_8bit/mikroe/avr/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(AVR, 'PWM', 'PWM', 'targets/avr_8bit/mikroe/avr/src/tim/implementation_{}/hal_ll_tim.c', 3),
    **impl_guards(AVR, 'ADC', 'ADC', 'targets/avr_8bit/mikroe/avr/src/adc/implementation_{}/hal_ll_adc.c', 2),
    'targets/avr_8bit/mikroe/avr/src/one_wire/hal_ll_one_wire.c':
        AVR + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # RISC-V core layer (core/src/hal_ll_core.c is not compiled by CMake either).
    'targets/riscv/mikroe/core/src/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_RISCV == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/riscv/mikroe/core/src/implementation_2/hal_ll_core.c':
        '(MSDK_MCU_ARCH_RISCV == 1) && (MSDK_IMPL_CORE == 2)',
    'targets/riscv/mikroe/core/src/gigadevice/bumblebee/hal_ll_core_port.c':
        GIGADEVICE,

    # GigaDevice GD32VF (RISC-V) low level: one implementation per module.
    'targets/riscv/mikroe/gigadevice/src/gpio/hal_ll_gpio.c': GIGADEVICE,
    **impl_guards(GIGADEVICE, 'GPIO', None, 'targets/riscv/mikroe/gigadevice/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    **impl_guards(GIGADEVICE, 'UART', 'UART', 'targets/riscv/mikroe/gigadevice/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(GIGADEVICE, 'I2C', 'I2C', 'targets/riscv/mikroe/gigadevice/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(GIGADEVICE, 'SPI', 'SPI', 'targets/riscv/mikroe/gigadevice/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(GIGADEVICE, 'PWM', 'PWM', 'targets/riscv/mikroe/gigadevice/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(GIGADEVICE, 'ADC', 'ADC', 'targets/riscv/mikroe/gigadevice/src/adc/implementation_{}/hal_ll_adc.c', 1),
    **impl_guards(GIGADEVICE, 'CAN', 'CAN', 'targets/riscv/mikroe/gigadevice/src/can/implementation_{}/hal_ll_can.c', 1),
    **impl_guards(GIGADEVICE, 'DMA', 'DMA', 'targets/riscv/mikroe/gigadevice/src/dma/implementation_{}/hal_ll_dma.c', 1),
    **impl_guards(GIGADEVICE, 'RTC', 'RTC', 'targets/riscv/mikroe/gigadevice/src/rtc/implementation_{}/hal_ll_rtc.c', 1),
    'targets/riscv/mikroe/gigadevice/src/one_wire/hal_ll_one_wire.c':
        GIGADEVICE + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # RX core layer.
    'targets/rx/mikroe/core/src/implementation_1/hal_ll_core.c':
        '(MSDK_MCU_ARCH_RX == 1) && (MSDK_IMPL_CORE == 1)',
    'targets/rx/mikroe/core/src/renesas/rx/hal_ll_core_port.c':
        RENESAS_RX,

    # Renesas RX low level: one implementation per module. UART, I2C and SPI
    # use the serial interface (SCI); I3C is compiled with I2C.
    'targets/rx/mikroe/renesas/src/gpio/hal_ll_gpio.c': RENESAS_RX,
    **impl_guards(RENESAS_RX, 'GPIO', None, 'targets/rx/mikroe/renesas/src/gpio/implementation_{}/hal_ll_gpio_port.c', 1),
    'targets/rx/mikroe/renesas/src/sci/implementation_1/hal_ll_sci.c':
        RENESAS_RX + ' && ' + SCI_USERS + ' && (MSDK_IMPL_SCI == 1)',
    **impl_guards(RENESAS_RX, 'UART', 'UART', 'targets/rx/mikroe/renesas/src/uart/implementation_{}/hal_ll_uart.c', 1),
    **impl_guards(RENESAS_RX, 'I2C', 'I2C', 'targets/rx/mikroe/renesas/src/i2c/implementation_{}/hal_ll_i2c_master.c', 1),
    **impl_guards(RENESAS_RX, 'I3C', 'I2C', 'targets/rx/mikroe/renesas/src/i3c/implementation_{}/hal_ll_i3c.c', 1),
    **impl_guards(RENESAS_RX, 'SPI', 'SPI', 'targets/rx/mikroe/renesas/src/spi_master/implementation_{}/hal_ll_spi_master.c', 1),
    **impl_guards(RENESAS_RX, 'PWM', 'PWM', 'targets/rx/mikroe/renesas/src/tim/implementation_{}/hal_ll_tim.c', 1),
    **impl_guards(RENESAS_RX, 'ADC', 'ADC', 'targets/rx/mikroe/renesas/src/adc/implementation_{}/hal_ll_adc.c', 1),
    'targets/rx/mikroe/renesas/src/one_wire/hal_ll_one_wire.c':
        RENESAS_RX + ' && (MSDK_CFG_USE_ONEWIRE == 1)',

    # Upper layers (vendor independent).
    'hal/lib/src/lib_hal_gpio/hal_gpio.c': '(MSDK_CFG_USE_GPIO == 1)',
    'hal/lib/src/lib_hal_uart/hal_uart.c': '(MSDK_CFG_USE_UART == 1)',
    'hal/lib/src/lib_hal_i2c_master/hal_i2c_master.c': '(MSDK_CFG_USE_I2C == 1)',
    'hal/lib/src/lib_hal_spi_master/hal_spi_master.c': '(MSDK_CFG_USE_SPI == 1)',
    'hal/lib/src/lib_hal_pwm/hal_pwm.c': '(MSDK_CFG_USE_PWM == 1)',
    'hal/lib/src/lib_hal_adc/hal_adc.c': '(MSDK_CFG_USE_ADC == 1)',
    'hal/lib/src/lib_hal_one_wire/hal_one_wire.c': '(MSDK_CFG_USE_ONEWIRE == 1)',
    'hal/lib/src/lib_hal_can/hal_can.c': '(MSDK_CFG_USE_CAN == 1)',
    'hal/lib/src/lib_hal_dma/hal_dma.c': '(MSDK_CFG_USE_DMA == 1)',
    # The mikroC variant cannot test functions against NULL.
    'hal/lib/src/lib_hal_rtc/implementation_1/hal_rtc.c':
        '(MSDK_CFG_USE_RTC == 1) && (MSDK_COMPILER_MIKROC == 1)',
    'hal/lib/src/lib_hal_rtc/implementation_2/hal_rtc.c':
        '(MSDK_CFG_USE_RTC == 1) && (MSDK_COMPILER_MIKROC == 0)',
    'drv/lib/src/lib_drv_digital_out/drv_digital_out.c': '(MSDK_CFG_USE_GPIO == 1)',
    'drv/lib/src/lib_drv_digital_in/drv_digital_in.c': '(MSDK_CFG_USE_GPIO == 1)',
    'drv/lib/src/lib_drv_port/drv_port.c': '(MSDK_CFG_USE_GPIO == 1)',
    'drv/lib/src/lib_drv_uart/drv_uart.c': '(MSDK_CFG_USE_UART == 1)',
    'drv/lib/src/lib_drv_i2c_master/drv_i2c_master.c': '(MSDK_CFG_USE_I2C == 1)',
    'drv/lib/src/lib_drv_spi_master/drv_spi_master.c': '(MSDK_CFG_USE_SPI == 1)',
    'drv/lib/src/lib_drv_pwm/drv_pwm.c': '(MSDK_CFG_USE_PWM == 1)',
    'drv/lib/src/lib_drv_analog_in/drv_analog_in.c': '(MSDK_CFG_USE_ADC == 1)',
    'drv/lib/src/lib_drv_one_wire/drv_one_wire.c': '(MSDK_CFG_USE_ONEWIRE == 1)',
    'drv/lib/src/lib_drv_can/drv_can.c': '(MSDK_CFG_USE_CAN == 1)',
    'drv/lib/src/lib_drv_dma/drv_dma.c': '(MSDK_CFG_USE_DMA == 1)',
    'drv/lib/src/lib_drv_rtc/drv_rtc.c': '(MSDK_CFG_USE_RTC == 1)',
    'platform/ring/lib/src/ring.c': '(MSDK_CFG_USE_RING == 1)',
    'platform/conversions/lib/src/conversions.c': '(MSDK_CFG_USE_CONVERSIONS == 1)',
    'platform/sprint/lib/src/sprint.c': '(MSDK_CFG_USE_SPRINT == 1)',
    'platform/simulation/button/lib/src/simulation_button.c': '(MSDK_CFG_USE_SIM_BUTTON == 1)',
    'platform/trace/lib/src/trace.c': '(MSDK_CFG_USE_TRACE == 1)',
    'platform/trace/lib/src/wrappers/trace_adc.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_ADC == 1)',
    'platform/trace/lib/src/wrappers/trace_gpio_in.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_GPIO == 1)',
    'platform/trace/lib/src/wrappers/trace_gpio_out.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_GPIO == 1)',
    'platform/trace/lib/src/wrappers/trace_i2c.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_I2C == 1)',
    'platform/trace/lib/src/wrappers/trace_one_wire.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_ONEWIRE == 1)',
    'platform/trace/lib/src/wrappers/trace_spi.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_SPI == 1)',
    'platform/trace/lib/src/wrappers/trace_uart.c':
        '(MSDK_CFG_USE_TRACE == 1) && (MSDK_CFG_USE_UART == 1)',
    'api/log/lib/src/uart/log.c': '(MSDK_CFG_USE_LOG == 1) && (MSDK_CFG_LOG_INTERFACE == 0)',
    'api/log/lib/src/uart/log_printf_implementation.c':
        '(MSDK_CFG_USE_LOG == 1) && (MSDK_CFG_LOG_INTERFACE == 0)',
    'api/log/lib/src/std_out/log.c': '(MSDK_CFG_USE_LOG == 1) && (MSDK_CFG_LOG_INTERFACE == 1)',

    # Display stack: graphic library, touch panel, VTFT, display components and drivers.
    'api/gl/lib/src/gl.c': '(MSDK_CFG_USE_GL == 1)',
    'api/gl/lib/src/gl_text.c': '(MSDK_CFG_USE_GL == 1)',
    'api/gl/lib/src/gl_shapes.c': '(MSDK_CFG_USE_GL == 1)',
    'api/gl/lib/src/gl_image.c': '(MSDK_CFG_USE_GL == 1)',
    'api/tp/lib/src/tp/tp.c': '(MSDK_CFG_USE_TP == 1) && (MSDK_DISPLAY_TFT7 == 0)',
    'api/tp/lib/src/tp_mikroe/tp.c': '(MSDK_CFG_USE_TP == 1) && (MSDK_DISPLAY_TFT7 == 1)',
    'api/vtft/lib_vtft/src/vtft.c': '(MSDK_CFG_USE_VTFT == 1)',
    'api/vtft/lib_vtft/src/vtft_drawing.c': '(MSDK_CFG_USE_VTFT == 1)',
    'api/vtft/lib_vtft/src/vtft_touch.c': '(MSDK_CFG_USE_VTFT == 1)',
    'components/tft7/lib/src/tft7.c': '(MSDK_CFG_USE_TFT7 == 1)',
    'components/tft8/lib/src/tft8.c': '(MSDK_CFG_USE_TFT8 == 1)',
    'components/ips/lib/src/ips.c': '(MSDK_CFG_USE_IPS == 1)',
    'middleware/ssd1963/lib/src/ssd1963.c': '(MSDK_CFG_USE_SSD1963 == 1)',
    'middleware/ili9341/lib/src/ili9341.c': '(MSDK_CFG_USE_ILI9341 == 1)',
    'middleware/st7789/lib/src/st7789.c': '(MSDK_CFG_USE_ST7789 == 1)',
    'middleware/ft5xx6/lib/src/ft5xx6.c': '(MSDK_CFG_USE_FT5XX6 == 1)',
    'middleware/stmpe811/lib/src/stmpe811.c': '(MSDK_CFG_USE_STMPE811 == 1)',
    'middleware/tsc2003/lib/src/tsc2003.c': '(MSDK_CFG_USE_TSC2003 == 1)',
    'middleware/tp_mikroe/lib/src/tp_mikroe.c': '(MSDK_CFG_USE_TP_MIKROE == 1)',
    'middleware/touch_controller/lib/src/touch_controller.c': '(MSDK_CFG_USE_TOUCH_CONTROLLER == 1)',
    'middleware/ft800/lib/src/ft800.c': '(MSDK_CFG_USE_FT800 == 1)',
    'middleware/ft800/lib/src/ft800_cmd.c': '(MSDK_CFG_USE_FT800 == 1)',
    'middleware/ft800/lib/src/ft800_designer.c': '(MSDK_CFG_USE_FT800 == 1)',

    # Character LCD, GLCD, SD card, SPI Ethernet.
    'middleware/lcd/lib/src/lcd.c': '(MSDK_CFG_USE_LCD == 1)',
    'middleware/lcd/lib/src/drivers/controller/hd44780_lcd_controller.c': '(MSDK_CFG_USE_LCD == 1)',
    'middleware/glcd/lib/src/glcd.c': '(MSDK_CFG_USE_GLCD == 1)',
    'middleware/physical_drive/src/physical_drive.c': '(MSDK_CFG_USE_PHYSICAL_DRIVE == 1)',
    'middleware/physical_drive/sd/sdspi/src/sdspi_physical_drive.c': '(MSDK_CFG_USE_PHYSICAL_DRIVE == 1)',
    # File system (group file_system; the FatFs sources next to these have no guard).
    'middleware/filesystem/src/file_system.c': '(MSDK_CFG_USE_FILE_SYSTEM == 1)',
    'middleware/filesystem/src/file.c': '(MSDK_CFG_USE_FILE_SYSTEM == 1)',
    'middleware/filesystem/src/dir.c': '(MSDK_CFG_USE_FILE_SYSTEM == 1)',
    'middleware/filesystem/fat/src/fatfs.c': '(MSDK_CFG_USE_FILE_SYSTEM == 1)',
    # USB (group usb; the TinyUSB sources have no guard).
    'msdk/src/usb_isr_routines.c': '(MSDK_CFG_USE_USB == 1)',
    'msdk/src/usb_dcd_pic.c': '(MSDK_CFG_USE_USB == 1)',
    'thirdparty/usb/tinyusb/callbacks/callbacks_default.c': '(MSDK_CFG_USE_USB == 1)',
    # Ethernet (groups ethernet and ethernet_<vendor>; the CycloneTCP sources have no guard).
    'msdk/src/eth_mac_driver.c': '(MSDK_CFG_USE_ETH == 1)',
    'msdk/src/eth_stm32_hal.c': '(MSDK_CFG_USE_ETH == 1) && (MSDK_ETH_STM32_FAMILY != 7)',
    'msdk/src/eth_stm32_hal_gpio.c': '(MSDK_CFG_USE_ETH == 1)',
    'msdk/src/eth_stm32_hal_rcc.c': '(MSDK_CFG_USE_ETH == 1)',
    'msdk/src/eth_stm32_hal_rcc_ex.c': '(MSDK_CFG_USE_ETH == 1) && ((MSDK_ETH_STM32_FAMILY == 1) || (MSDK_ETH_STM32_FAMILY == 7))',
    'msdk/src/eth_stm32_system.c': '(MSDK_CFG_USE_ETH == 1) && ((MSDK_ETH_STM32_FAMILY == 1) || (MSDK_ETH_STM32_FAMILY == 7))',
    'msdk/src/eth_tiva_gpio.c': '(MSDK_CFG_USE_ETH == 1)',
    'msdk/src/eth_tiva_interrupt.c': '(MSDK_CFG_USE_ETH == 1)',
    'msdk/src/eth_tiva_sysctl.c': '(MSDK_CFG_USE_ETH == 1)',
    'middleware/ethernet/core/eth_transport.c': '(MSDK_CFG_USE_ETH_TRANSPORT == 1)',
    'middleware/ethernet/spi/eth_bus_spi.c': '(MSDK_CFG_USE_ETH_BUS_SPI == 1)',
    'middleware/ethernet/net/eth_net.c': '(MSDK_CFG_USE_ETH_NET == 1)',
    'components/ethernet/enc28j60/enc28j60.c': '(MSDK_CFG_USE_ENC28J60 == 1)',
    'components/ethernet/lan8651/lan8651.c': '(MSDK_CFG_USE_LAN8651 == 1)',
    'components/ethernet/lan9250/lan9250.c': '(MSDK_CFG_USE_LAN9250 == 1)',
    'components/ethernet/w5500_wizip55/w5500.c': '(MSDK_CFG_USE_W5500 == 1)',
    'components/ethernet/w6100/w6100.c': '(MSDK_CFG_USE_W6100 == 1)',
}


def guard_text(condition, eol):
    return (
        '#include "msdk_config.h"' + eol
        + '#if (MSDK_LEGACY_CMAKE_BUILD == 1) || (' + condition + ') '
        + GUARD_MARK + eol
        + eol
    )


def guard_line(condition):
    return '#if (MSDK_LEGACY_CMAKE_BUILD == 1) || (' + condition + ') ' + GUARD_MARK


def current_guard(raw):
    """The file's '#if ... MSDK_SOURCE_GUARD' line, or None if unguarded."""
    for line in raw.splitlines():
        if line.startswith('#if ') and line.endswith(GUARD_MARK):
            return line
    return None


def apply(path, condition):
    """Add the guard, or rewrite it when the condition changed.
    Returns 'guarded', 'updated' or None (already up to date)."""
    raw = path.read_bytes().decode('utf-8')
    have = current_guard(raw)
    if have is not None:
        if have == guard_line(condition):
            return None
        path.write_bytes(raw.replace(have, guard_line(condition), 1).encode('utf-8'))
        return 'updated'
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
    return 'guarded'


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--check', action='store_true',
                        help='only report files whose guard is missing or out of date')
    args = parser.parse_args()

    stale = []
    for rel, condition in GUARDS.items():
        path = SDK_ROOT / rel
        if not path.is_file():
            raise SystemExit(f'missing source file: {rel}')
        if args.check:
            have = current_guard(path.read_text(encoding='utf-8'))
            if have is None:
                stale.append(f'{rel} (no guard)')
            elif have != guard_line(condition):
                stale.append(f'{rel} (guard differs from GUARDS)')
        else:
            result = apply(path, condition)
            if result:
                print(f'{result}: {rel}')

    if args.check and stale:
        print('source guards missing or out of date (run apply_source_guards.py):')
        for item in stale:
            print(f'  {item}')
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
