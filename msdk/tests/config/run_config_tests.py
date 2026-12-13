#!/usr/bin/env python3
"""Host tests for the mikroSDK configuration chain (msdk/include/msdk_config.h).

Each case writes a throw-away project (config/msdk_user_config.h,
config/msdk_necto_config.h, and optionally its own MCU profile), then
preprocesses a test file that includes msdk_config.h and checks the result:

  - "expect": C preprocessor conditions that must all be true;
  - "error":  text the compiler output must contain (the case must fail).

Only the preprocessor and syntax check run, so any C99 compiler works; no
target headers or MikroC.Core are needed.

Usage:
    python msdk/tests/config/run_config_tests.py [--cc gcc] [--cflags="..."] [-k NAME] [-v]

Pass --cflags with "=", because its value starts with "-", e.g.
    --cc clang --cflags="--target=arm-none-eabi -mcpu=cortex-m33"
Exit code 1 if any case fails.
"""

import argparse
import pathlib
import shlex
import subprocess
import sys
import tempfile

SDK_ROOT = pathlib.Path(__file__).resolve().parents[3]
RA4M2 = '"msdk/profiles/arm/renesas/R7FA4M2AD3CFP_100LQFP.h"'

STM32F4 = '"msdk/profiles/arm/stm32/STM32F407ZG_144LQFP.h"'
PIC18 = '"msdk/profiles/pic_8bit/pic18/PIC18F47K42_40PDIP.h"'
PIC32MX = '"msdk/profiles/pic_32bit/pic32/PIC32MX795F512L_100TQFP.h"'


def necto(*lines, profile=RA4M2):
    """A msdk_necto_config.h the way NECTO writes it: every value in #ifndef."""
    out = [f'#ifndef MSDK_CFG_MCU_PROFILE\n#define MSDK_CFG_MCU_PROFILE {profile}\n#endif'] if profile else []
    for line in lines:
        name, value = line.split(None, 1)
        out.append(f'#ifndef {name}\n#define {name} {value}\n#endif')
    return '\n'.join(out) + '\n'


def user(*lines):
    """A msdk_user_config.h the way a user writes it: plain #define."""
    return ''.join(f'#define {line}\n' for line in lines)


PROFILE_BASE = {
    'MSDK_PROFILE_VERSION': '1',
    'MSDK_MCU_ARCH_ARM': '1',
    'MSDK_MCU_VENDOR_STM32': '1',
    'MSDK_MCU_CORE_CM4': '1',
    'MSDK_MCU_HAS_FPU': '1',
    'MSDK_MCU_HAS_GPIO': '1',
    'MSDK_MCU_HAS_UART': '1',
    'MSDK_MCU_HAS_CAN': '1',
}


def profile(**changes):
    """A test MCU profile: PROFILE_BASE with changes (None removes a value)."""
    values = dict(PROFILE_BASE)
    values.update(changes)
    return ''.join(f'#define {k} ({v})\n' for k, v in values.items() if v is not None)


TEST_PROFILE = '"test_profile.h"'

# The 5" capacitive TFT board: TFT_BOARD_5_CAPACITIVE, FT5xx6 touch panel.
TFT_5_CAPACITIVE = ('MSDK_CFG_TFT_BOARD (7)', 'MSDK_CFG_TFT_WIDTH (800)', 'MSDK_CFG_TFT_HEIGHT (480)',
                    'MSDK_CFG_TP_TYPE (1)', 'MSDK_CFG_TP_CONTROLLER (1)', 'MSDK_CFG_TP_ROTATE (180)')

CASES = [
    # ---------------------------------------------------------------- defaults
    dict(name='defaults_from_real_profile',
         necto=necto(),
         expect=['MSDK_PROFILE_VERSION == 1',
                 'MSDK_MCU_ARCH_ARM == 1', 'MSDK_MCU_ARCH_PIC32 == 0',
                 'MSDK_MCU_VENDOR_RENESAS == 1', 'MSDK_MCU_VENDOR_STM32 == 0',
                 'MSDK_MCU_CORE_CM33 == 1', 'MSDK_MCU_HAS_FPU == 1',
                 'MSDK_CFG_USE_GPIO == 0', 'MSDK_CFG_USE_UART == 0', 'MSDK_CFG_USE_RING == 0',
                 'MSDK_CFG_DRV_TO_HAL == 0', 'MSDK_CFG_FLATTEN_LEVEL == 0', 'MSDK_CFG_RING_ASSERT == 0',
                 'MSDK_IMPL_CAN == 0', 'MSDK_SUBIMPL_GPIO == 0', 'MSDK_IMPL_UART == 1']),
    dict(name='compiler_identified_once',
         necto=necto(),
         expect=['(MSDK_COMPILER_MIKROC + MSDK_COMPILER_XC8 + MSDK_COMPILER_XC16 + MSDK_COMPILER_XC32'
                 ' + MSDK_COMPILER_CLANG + MSDK_COMPILER_GCC) == 1',
                 'MSDK_COMPILER_MIKROC == 0']),

    # -------------------------------------------------------------- precedence
    dict(name='necto_value_used',
         necto=necto('MSDK_CFG_USE_GPIO (1)', 'MSDK_CFG_FLATTEN_LEVEL (1)'),
         expect=['MSDK_CFG_USE_GPIO == 1', 'MSDK_CFG_FLATTEN_LEVEL == 1']),
    dict(name='user_beats_necto',
         user=user('MSDK_CFG_FLATTEN_LEVEL (3)', 'MSDK_CFG_USE_GPIO (0)'),
         necto=necto('MSDK_CFG_USE_GPIO (1)', 'MSDK_CFG_FLATTEN_LEVEL (1)'),
         expect=['MSDK_CFG_FLATTEN_LEVEL == 3', 'MSDK_CFG_USE_GPIO == 0']),
    dict(name='user_beats_profile',
         user=user('MSDK_IMPL_UART_PIN_MAP (2)'),
         necto=necto(),
         expect=['MSDK_IMPL_UART_PIN_MAP == 2']),
    dict(name='user_can_choose_profile',
         user=user('MSDK_CFG_MCU_PROFILE ' + TEST_PROFILE),
         necto=necto(),
         profile=profile(),
         expect=['MSDK_MCU_VENDOR_STM32 == 1', 'MSDK_MCU_VENDOR_RENESAS == 0']),

    # ------------------------------------------------------------ dependencies
    dict(name='uart_turns_ring_on',
         necto=necto('MSDK_CFG_USE_UART (1)'),
         expect=['MSDK_CFG_USE_RING == 1']),
    dict(name='uart_without_ring_fails',
         user=user('MSDK_CFG_USE_RING (0)'),
         necto=necto('MSDK_CFG_USE_UART (1)'),
         error='MSDK_CFG_USE_UART needs MSDK_CFG_USE_RING = 1'),
    dict(name='ring_alone_allowed',
         necto=necto('MSDK_CFG_USE_RING (1)'),
         expect=['MSDK_CFG_USE_RING == 1', 'MSDK_CFG_USE_UART == 0']),
    dict(name='module_missing_on_mcu_fails',
         necto=necto('MSDK_CFG_USE_CAN (1)'),
         error='the selected MCU has no supported CAN module'),

    dict(name='log_turns_uart_and_ring_on',
         necto=necto('MSDK_CFG_USE_LOG (1)'),
         expect=['MSDK_CFG_USE_UART == 1', 'MSDK_CFG_USE_RING == 1', 'MSDK_CFG_LOG_INTERFACE == 0',
                 'defined(INTERFACE_LOGGER_UART)']),
    dict(name='log_to_stdout_needs_no_uart',
         necto=necto('MSDK_CFG_USE_LOG (1)', 'MSDK_CFG_LOG_INTERFACE (1)'),
         expect=['MSDK_CFG_USE_UART == 0', 'MSDK_CFG_USE_RING == 0', 'defined(INTERFACE_LOGGER_STDOUT)']),
    dict(name='log_without_uart_fails',
         user=user('MSDK_CFG_USE_UART (0)'),
         necto=necto('MSDK_CFG_USE_LOG (1)'),
         error='MSDK_CFG_USE_LOG with MSDK_CFG_LOG_INTERFACE = 0 needs MSDK_CFG_USE_UART = 1'),
    dict(name='sprint_turns_conversions_on',
         necto=necto('MSDK_CFG_USE_SPRINT (1)'),
         expect=['MSDK_CFG_USE_CONVERSIONS == 1', 'defined(__CONVERSIONS_SET__)',
                 'defined(__CONVERSIONS_CHIPS_16BIT_32BIT__)', '!defined(__CONVERSIONS_SUBSET__)']),
    dict(name='trace_defines_legacy_name',
         necto=necto('MSDK_CFG_USE_TRACE (1)'),
         expect=['defined(MIKROSDK_TRACE)']),
    dict(name='trace_off_has_no_legacy_name',
         necto=necto(),
         expect=['MSDK_CFG_USE_TRACE == 0', '!defined(MIKROSDK_TRACE)']),
    dict(name='trace_on_unsupported_architecture_fails',
         necto=necto('MSDK_CFG_USE_TRACE (1)', profile=TEST_PROFILE),
         profile=profile(MSDK_MCU_ARCH_ARM=None, MSDK_MCU_VENDOR_STM32=None, MSDK_MCU_CORE_CM4=None,
                         MSDK_MCU_ARCH_AVR8='1', MSDK_MCU_VENDOR_AVR='1', MSDK_MCU_CORE_AVR_GT64K='1'),
         error='TRACE does not support this architecture'),

    # ------------------------------------------------------------ value ranges
    dict(name='use_not_boolean_fails',
         necto=necto('MSDK_CFG_USE_GPIO (2)'),
         error='MSDK_CFG_USE_GPIO must be 0 or 1'),
    dict(name='drv_to_hal_not_boolean_fails',
         user=user('MSDK_CFG_DRV_TO_HAL (2)'),
         necto=necto(),
         error='MSDK_CFG_DRV_TO_HAL must be 0 or 1'),
    dict(name='flatten_level_too_high_fails',
         user=user('MSDK_CFG_FLATTEN_LEVEL (4)'),
         necto=necto(),
         error='MSDK_CFG_FLATTEN_LEVEL must be between 0 and 3'),

    # ---------------------------------------------------------------- profiles
    dict(name='missing_profile_fails',
         necto=necto(profile=None),
         error='MSDK_CFG_MCU_PROFILE is not defined'),
    dict(name='missing_necto_config_fails',
         necto=None,
         error='msdk_necto_config.h'),
    dict(name='test_profile_valid',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(),
         expect=['MSDK_MCU_HAS_FPU == 1', 'MSDK_MCU_HAS_I2C == 0']),
    dict(name='profile_version_wrong_fails',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_PROFILE_VERSION='2'),
         error='MSDK_PROFILE_VERSION must be 1'),
    dict(name='profile_without_version_fails',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_PROFILE_VERSION=None),
         error='MSDK_PROFILE_VERSION must be 1'),
    dict(name='two_architectures_fail',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_MCU_ARCH_RISCV='1'),
         error='exactly one MSDK_MCU_ARCH_* value'),
    dict(name='no_vendor_fails',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_MCU_VENDOR_STM32=None),
         error='exactly one MSDK_MCU_VENDOR_* value'),
    dict(name='two_cores_fail',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_MCU_CORE_CM7='1'),
         error='exactly one MSDK_MCU_CORE_* value'),
    dict(name='vendor_of_other_arch_fails',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_MCU_VENDOR_STM32=None, MSDK_MCU_VENDOR_PIC32='1'),
         error='MSDK_MCU_VENDOR_PIC32 needs MSDK_MCU_ARCH_PIC32'),
    dict(name='core_of_other_arch_fails',
         necto=necto(profile=TEST_PROFILE),
         profile=profile(MSDK_MCU_CORE_CM4=None, MSDK_MCU_CORE_MIPS32='1'),
         error='MSDK_MCU_CORE_MIPS32 needs MSDK_MCU_ARCH_PIC32'),

    # ----------------------------------------------------------- legacy names
    dict(name='legacy_names_mapped',
         necto=necto('MSDK_CFG_USE_UART (1)', 'MSDK_CFG_USE_PWM (1)'),
         expect=['RENESAS == 1', 'renesas == 1', '__cortex_m33__ == 1', 'R7FA4M2 == 1',
                 'MACRO_USAGE_UART == 1', 'MACRO_USAGE_TIM == 1', '!defined(MACRO_USAGE_GPIO)',
                 'DRV_TO_HAL == 0', 'defined(code)', '!defined(STM32)']),
    dict(name='legacy_drv_to_hal',
         user=user('MSDK_CFG_DRV_TO_HAL (1)'),
         necto=necto(),
         expect=['DRV_TO_HAL == 1']),
    dict(name='legacy_touch_panel_default',
         necto=necto(),
         expect=['defined(__TFT_NON_TSC2003__)', '!defined(__TFT_RESISTIVE_TSC2003__)']),
    dict(name='legacy_touch_panel_tsc2003',
         necto=necto('MSDK_CFG_TP_TYPE (3)'),
         expect=['defined(__TFT_RESISTIVE_TSC2003__)', '!defined(__TFT_NON_TSC2003__)']),
    dict(name='touch_panel_out_of_range_fails',
         user=user('MSDK_CFG_TP_TYPE (6)'),
         necto=necto(),
         error='MSDK_CFG_TP_TYPE must be between 0 and 5'),

    # ---------------------------------------------------------------- other drivers
    dict(name='ethernet_chip_turns_its_layers_on',
         necto=necto('MSDK_CFG_USE_W5500 (1)'),
         expect=['MSDK_CFG_USE_ETH_BUS_SPI == 1', 'MSDK_CFG_USE_ETH_TRANSPORT == 1', 'MSDK_CFG_USE_SPI == 1',
                 'MSDK_CFG_USE_GPIO == 1', 'MSDK_CFG_USE_ETH_NET == 0', 'MSDK_CFG_USE_ENC28J60 == 0']),
    dict(name='lcd_without_board_fails',
         necto=necto('MSDK_CFG_USE_LCD (1)'),
         error='MSDK_CFG_USE_LCD needs a board'),
    dict(name='glcd_without_board_fails',
         necto=necto('MSDK_CFG_USE_GLCD (1)'),
         error='MSDK_CFG_USE_GLCD needs a board'),
    dict(name='physical_drive_turns_spi_on',
         necto=necto('MSDK_CFG_USE_PHYSICAL_DRIVE (1)'),
         expect=['MSDK_CFG_USE_SPI == 1', 'MSDK_CFG_USE_GPIO == 1', 'MSDK_CFG_USE_LCD == 0']),
    dict(name='physical_drive_without_memory_fails',
         user=user('MSDK_MCU_RAM_SIZE (2048UL)'),
         necto=necto('MSDK_CFG_USE_PHYSICAL_DRIVE (1)'),
         error='does not have enough memory'),
    dict(name='file_system_turns_the_sd_card_on',
         necto=necto('MSDK_CFG_USE_FILE_SYSTEM (1)'),
         expect=['MSDK_CFG_USE_PHYSICAL_DRIVE == 1', 'MSDK_CFG_USE_SPI == 1', 'MSDK_CFG_USE_GPIO == 1']),
    dict(name='file_system_without_memory_fails',
         user=user('MSDK_MCU_FLASH_SIZE (32768UL)'),
         necto=necto('MSDK_CFG_USE_FILE_SYSTEM (1)'),
         error='MSDK_CFG_USE_FILE_SYSTEM is 1, but the selected MCU does not have enough memory'),
    dict(name='file_system_with_the_sd_card_off_fails',
         user=user('MSDK_CFG_USE_PHYSICAL_DRIVE (0)'),
         necto=necto('MSDK_CFG_USE_FILE_SYSTEM (1)'),
         error='MSDK_CFG_USE_FILE_SYSTEM needs MSDK_CFG_USE_PHYSICAL_DRIVE = 1'),
    # ---------------------------------------------------------------- USB
    dict(name='usb_is_off_by_default',
         necto=necto(profile=STM32F4),
         expect=['MSDK_CFG_USE_USB == 0', 'MSDK_MCU_HAS_USB == 1']),
    dict(name='usb_gets_its_settings_from_the_profile',
         necto=necto('MSDK_CFG_USE_USB (1)', 'MSDK_CFG_MCU_CLOCK_MHZ (48)', profile=STM32F4),
         expect=['MSDK_CFG_USE_USB == 1', 'MSDK_USB_PIC32MX460_DRIVER == 0', 'MSDK_USB_HXTAL_HZ == 0']),
    dict(name='usb_without_a_port_fails',
         necto=necto('MSDK_CFG_USE_USB (1)', 'MSDK_CFG_MCU_CLOCK_MHZ (48)'),
         error='MSDK_CFG_USE_USB is 1, but the selected MCU has no supported USB module'),
    dict(name='usb_without_memory_fails',
         user=user('MSDK_MCU_RAM_SIZE (2048UL)'),
         necto=necto('MSDK_CFG_USE_USB (1)', 'MSDK_CFG_MCU_CLOCK_MHZ (48)', profile=STM32F4),
         error='MSDK_CFG_USE_USB is 1, but the selected MCU does not have enough memory'),
    # ---------------------------------------------------------------- Ethernet MAC
    dict(name='ethernet_is_off_by_default',
         necto=necto(profile=STM32F4),
         expect=['MSDK_CFG_USE_ETH == 0', 'MSDK_MCU_HAS_ETH == 1']),
    dict(name='ethernet_turns_on_the_log_and_gets_its_settings_from_the_profile',
         necto=necto('MSDK_CFG_USE_ETH (1)', profile=STM32F4),
         expect=['MSDK_CFG_USE_ETH == 1', 'MSDK_CFG_USE_LOG == 1', 'MSDK_ETH_STM32_FAMILY == 4']),
    dict(name='ethernet_with_the_log_off_fails',
         user=user('MSDK_CFG_USE_LOG (0)'),
         necto=necto('MSDK_CFG_USE_ETH (1)', profile=STM32F4),
         error='MSDK_CFG_USE_ETH needs MSDK_CFG_USE_LOG = 1'),
    dict(name='ethernet_without_a_mac_fails',
         necto=necto('MSDK_CFG_USE_ETH (1)'),
         error='MSDK_CFG_USE_ETH is 1, but the selected MCU has no supported ETH module'),
    dict(name='ethernet_without_memory_fails',
         user=user('MSDK_MCU_RAM_SIZE (2048UL)'),
         necto=necto('MSDK_CFG_USE_ETH (1)', profile=STM32F4),
         error='MSDK_CFG_USE_ETH is 1, but the selected MCU does not have enough memory'),
    dict(name='ethernet_on_pic32_needs_more_memory',
         user=user('MSDK_MCU_RAM_SIZE (32768UL)'),
         necto=necto('MSDK_CFG_USE_ETH (1)', profile=PIC32MX),
         error='MSDK_CFG_USE_ETH is 1, but the selected MCU does not have enough memory'),
    # ---------------------------------------------------------------- LVGL
    dict(name='lvgl_is_off_by_default',
         necto=necto(profile=STM32F4),
         expect=['MSDK_CFG_USE_LVGL == 0']),
    dict(name='lvgl_heavy_configuration_with_enough_memory',
         necto=necto(profile=STM32F4),
         extra_includes=['lv_conf.h'], cflags=['-Wno-undef'],  # LVGL's own file
         expect=['LV_USE_CHART == 1', 'LV_USE_FLEX == 1', 'defined(code)']),
    dict(name='lvgl_light_configuration_with_less_flash',
         user=user('MSDK_MCU_FLASH_SIZE (524287UL)'),
         necto=necto(profile=STM32F4),
         extra_includes=['lv_conf.h'], cflags=['-Wno-undef'],
         expect=['LV_USE_CHART == 0', 'LV_USE_FLEX == 0']),
    dict(name='lvgl_light_configuration_with_less_ram',
         user=user('MSDK_MCU_RAM_SIZE (131071UL)'),
         necto=necto(profile=STM32F4),
         extra_includes=['lv_conf.h'], cflags=['-Wno-undef'],
         expect=['LV_USE_CHART == 0', 'LV_USE_FLEX == 0']),
    dict(name='lvgl_configuration_of_the_project',
         files={'config/my_lv_conf.h': '#define LV_USE_CHART 7\n'},
         user=user('MSDK_CFG_LVGL_CONF_HEADER "my_lv_conf.h"'),
         necto=necto(profile=STM32F4),
         extra_includes=['lv_conf.h'],
         expect=['LV_USE_CHART == 7', '!defined(LV_USE_FLEX)']),
    dict(name='lvgl_on_pic18_fails',
         necto=necto('MSDK_CFG_USE_LVGL (1)', profile=PIC18),
         error='LVGL does not support this architecture'),
    # ---------------------------------------------------------------- board
    dict(name='custom_board_outside_the_sdk',
         files={'my board/board.h': '#ifndef MY_BOARD_H\n#define MY_BOARD_H\n#define BOARD_NAME "My board"\n'
                                    '#define CUSTOM_PIN (7)\n#endif\n'},
         necto=necto('MSDK_CFG_BOARD_HEADER "msdk/boards/CUSTOM_BOARD.h"',
                     'MSDK_CFG_CUSTOM_BOARD_HEADER "@DIR@/my board/board.h"'),
         extra_includes=['board.h'],
         expect=['CUSTOM_PIN == 7', 'MSDK_BOARD_HAS_MIKROBUS == 1', 'MSDK_BOARD_HAS_MCU_CARD == 0',
                 'MSDK_BOARD_HAS_DIP_SOCKET == 0', 'MSDK_BOARD_HAS_SHIELD == 0']),
    dict(name='custom_board_next_to_the_configuration',
         files={'config/my_board.h': '#define CUSTOM_PIN (8)\n'},
         necto=necto('MSDK_CFG_BOARD_HEADER "msdk/boards/CUSTOM_BOARD.h"',
                     'MSDK_CFG_CUSTOM_BOARD_HEADER "my_board.h"'),
         extra_includes=['board.h'],
         expect=['CUSTOM_PIN == 8']),
    dict(name='custom_board_without_header_fails',
         necto=necto('MSDK_CFG_BOARD_HEADER "msdk/boards/CUSTOM_BOARD.h"'),
         error='MSDK_CFG_CUSTOM_BOARD_HEADER does not name its board.h'),
    dict(name='shield_board_without_shield_fails',
         necto=necto('MSDK_CFG_BOARD_HEADER "msdk/boards/MIKROMEDIA_3_FOR_KINETIS_CAPACITIVE.h"'),
         error='set MSDK_CFG_SHIELD_HEADER'),
    # ---------------------------------------------------------------- USB and Ethernet files
    dict(name='usb_config_from_profile',
         necto=necto(profile=STM32F4),
         extra_includes=['tusb_config.h'],
         expect=['MSDK_MCU_HAS_USB == 1', 'defined(CFG_TUSB_MCU)', 'CFG_TUD_ENABLED == 1', 'defined(__HAS_DEVICE__)']),
    dict(name='user_beats_usb_config',
         user=user('CFG_TUD_CDC_RX_BUFSIZE (256)', '__USE_MIKROE_ISR__ (0)'),
         necto=necto(profile=STM32F4),
         extra_includes=['tusb_config.h'],
         expect=['CFG_TUD_CDC_RX_BUFSIZE == 256', '__USE_MIKROE_ISR__ == 0']),
    dict(name='usb_config_without_usb_fails',
         necto=necto(),
         extra_includes=['tusb_config.h'],
         error='has no USB device port'),
    dict(name='eth_driver_without_ethernet_fails',
         necto=necto(),
         extra_includes=['eth_driver.h'],
         error='no supported Ethernet MAC'),
    # ---------------------------------------------------------------- display
    dict(name='no_display_by_default',
         necto=necto('MSDK_CFG_USE_GL (1)'),
         expect=['MSDK_CFG_TFT_BOARD == 0', '(MSDK_DISPLAY_TFT7 + MSDK_DISPLAY_TFT8 + MSDK_DISPLAY_IPS) == 0',
                 'MSDK_CFG_USE_GPIO == 0', '!defined(TFT_MAP_PINOUTS)', 'defined(__TP_IC_UNDEFINED__)']),
    dict(name='touch_controller_turns_its_drivers_on',
         necto=necto('MSDK_CFG_USE_TOUCH_CONTROLLER (1)', *TFT_5_CAPACITIVE),
         expect=['MSDK_DISPLAY_TFT8 == 1', 'MSDK_CFG_USE_TFT8 == 1', 'MSDK_CFG_USE_SSD1963 == 1',
                 'MSDK_CFG_USE_FT5XX6 == 1', 'MSDK_CFG_USE_STMPE811 == 0', 'MSDK_CFG_USE_GL == 1',
                 'MSDK_CFG_USE_TP == 1', 'MSDK_CFG_USE_I2C == 1', 'MSDK_CFG_USE_GPIO == 1',
                 'defined(__capacitive__)', '!defined(__resistive__)', 'defined(__TP_FT5XX6__)',
                 'defined(__16_bit_interface__)', 'defined(ft5xx6)', 'defined(tft8)', '_TFT_WIDTH_ == 800']),
    dict(name='easytft_turns_its_drivers_on',
         necto=necto('MSDK_CFG_USE_TOUCH_CONTROLLER (1)', 'MSDK_CFG_TFT_BOARD (1)', 'MSDK_CFG_TFT_WIDTH (320)',
                     'MSDK_CFG_TFT_HEIGHT (240)', 'MSDK_CFG_TP_TYPE (4)'),
         expect=['MSDK_DISPLAY_TFT7 == 1', 'MSDK_CFG_USE_TFT7 == 1', 'MSDK_CFG_USE_ILI9341 == 1',
                 'MSDK_CFG_USE_TP_MIKROE == 1', 'MSDK_CFG_USE_ADC == 1', 'MSDK_CFG_USE_PWM == 1',
                 'MSDK_CFG_USE_I2C == 0', 'defined(TP_MIKROE_TRANSISTOR_LOGIC)', 'defined(tp_mikroe)']),
    dict(name='board_header_sets_display_bus',
         necto=necto('MSDK_CFG_BOARD_HEADER "msdk/boards/EASYPIC_FUSION_V7.h"', 'MSDK_CFG_TFT_BOARD (1)',
                     'MSDK_CFG_USE_TP_MIKROE (1)',
                     profile='"msdk/profiles/pic_32bit/pic32/EASYPIC_FUSION_V7_ETH_MCUCARD_WITH_PIC32MX795F512L_100TQFP.h"'),
         expect=['MSDK_BOARD_HAS_MCU_CARD == 1', 'MSDK_BOARD_TFT7_BUS == 8', 'MSDK_BOARD_TP_WIRING == 2',
                 'defined(__8_bit_interface__)', '!defined(TP_MIKROE_TRANSISTOR_LOGIC)']),
    dict(name='user_beats_board_display_bus',
         user=user('MSDK_BOARD_TFT8_BUS (8)'),
         necto=necto(*TFT_5_CAPACITIVE),
         expect=['defined(__8_bit_interface__)', '!defined(__16_bit_interface__)']),
    dict(name='touch_controller_without_display_fails',
         necto=necto('MSDK_CFG_USE_TOUCH_CONTROLLER (1)'),
         error='TOUCH_CONTROLLER does not go with the selected display'),
    dict(name='driver_of_other_display_fails',
         necto=necto('MSDK_CFG_USE_ILI9341 (1)', *TFT_5_CAPACITIVE),
         error='ILI9341 does not go with the selected display'),
    dict(name='touch_panel_of_other_display_fails',
         user=user('MSDK_CFG_TP_TYPE (4)'),
         necto=necto(*TFT_5_CAPACITIVE),
         error='MSDK_CFG_TP_TYPE 4 (MIKROE) does not go with the selected display'),
    dict(name='ft5xx6_without_controller_fails',
         user=user('MSDK_CFG_TP_CONTROLLER (0)'),
         necto=necto('MSDK_CFG_USE_TOUCH_CONTROLLER (1)', *TFT_5_CAPACITIVE),
         error='An FT5xx6 touch panel needs MSDK_CFG_TP_CONTROLLER'),
    dict(name='easytft_without_dip40_fails',
         necto=necto('MSDK_CFG_USE_TFT7 (1)', 'MSDK_CFG_TFT_BOARD (1)', 'MSDK_BOARD_HAS_DIP_SOCKET (1)',
                     'MSDK_MCU_DIP_SOCKET (28)'),
         error='no pins on the board'),
    dict(name='rotation_not_a_right_angle_fails',
         user=user('MSDK_CFG_TP_ROTATE (45)'),
         necto=necto(),
         error='MSDK_CFG_TP_ROTATE must be 0, 90, 180 or 270'),
    dict(name='legacy_adc_resolution_from_profile',
         necto=necto(),
         expect=['MSDK_MCU_ADC_RESOLUTION == 12', 'defined(HAL_ADC_RESOLUTION_CMAKE)',
                 'defined(ANALOG_IN_RESOLUTION_CMAKE)', 'API_EXISTS == 1']),
    dict(name='user_beats_profile_adc_resolution',
         user=user('MSDK_MCU_ADC_RESOLUTION (10)'),
         necto=necto(),
         expect=['MSDK_MCU_ADC_RESOLUTION == 10', 'defined(HAL_ADC_RESOLUTION_CMAKE)']),
    dict(name='adc_resolution_unsupported_fails',
         user=user('MSDK_MCU_ADC_RESOLUTION (8)'),
         necto=necto(),
         error='MSDK_MCU_ADC_RESOLUTION must be 0, 10 or 12'),
    dict(name='flatten_compat_off',
         necto=necto(),
         extra_includes=['flatten_me.h'],
         expect=['!defined(FLATTEN_ME)', 'FLATTEN_ME_LEVEL_NONE == 0']),
    dict(name='flatten_compat_on',
         user=user('MSDK_CFG_FLATTEN_LEVEL (2)'),
         necto=necto(),
         extra_includes=['flatten_me.h'],
         expect=['defined(FLATTEN_ME)', 'FLATTEN_ME_LEVEL == FLATTEN_ME_LEVEL_MID']),

    # ---------------------------------------------------------- old CMake build
    dict(name='legacy_cmake_build_is_inert',
         necto=None,
         cflags=['-DMSDK_LEGACY_CMAKE_BUILD=1'],
         expect=['!defined(MSDK_CFG_USE_GPIO)', '!defined(MSDK_PROFILE_VERSION)']),
]


def run_case(case, cc, cflags, workdir):
    d = workdir / case['name']
    (d / 'config').mkdir(parents=True)
    (d / 'config' / 'msdk_user_config.h').write_text(case.get('user', ''), encoding='utf-8')
    if case.get('necto') is not None:
        (d / 'config' / 'msdk_necto_config.h').write_text(case['necto'].replace('@DIR@', d.as_posix()), encoding='utf-8')
    for name, text in case.get('files', {}).items():
        (d / name).parent.mkdir(parents=True, exist_ok=True)
        (d / name).write_text(text, encoding='utf-8')
    if 'profile' in case:
        (d / 'test_profile.h').write_text(case['profile'], encoding='utf-8')

    src = ['#include "msdk_config.h"']
    src += [f'#include "{h}"' for h in case.get('extra_includes', [])]
    for i, cond in enumerate(case.get('expect', [])):
        src.append(f'#if !({cond})\n#error "EXPECT {i} FAILED: {cond}"\n#endif')
    src.append('int msdk_config_test_tu;')
    (d / 'test.c').write_text('\n'.join(src) + '\n', encoding='utf-8')

    cmd = [cc, *cflags, *case.get('cflags', []), '-std=c99', '-fsyntax-only',
           '-I', str(d / 'config'), '-I', str(d),
           '-I', str(SDK_ROOT / 'msdk' / 'include'), '-I', str(SDK_ROOT / 'msdk' / 'compat'),
           '-I', str(SDK_ROOT), str(d / 'test.c')]
    r = subprocess.run(cmd, capture_output=True, text=True)
    output = r.stdout + r.stderr

    if 'error' in case:
        if r.returncode == 0:
            return False, 'expected a build error, but it compiled'
        if case['error'] not in output:
            return False, f'expected error text "{case["error"]}" not found:\n{output}'
        return True, ''
    if r.returncode != 0:
        return False, output
    return True, ''


def main():
    parser = argparse.ArgumentParser(description='mikroSDK configuration chain tests')
    parser.add_argument('--cc', default='gcc', help='C compiler (default: gcc)')
    parser.add_argument('--cflags', default='', help='extra compiler flags, e.g. "--target=arm-none-eabi"')
    parser.add_argument('-k', dest='only', help='run only cases whose name contains this text')
    parser.add_argument('-v', action='store_true', help='print every case')
    args = parser.parse_args()

    cases = [c for c in CASES if not args.only or args.only in c['name']]
    failed = []
    with tempfile.TemporaryDirectory(prefix='msdk_cfg_') as tmp:
        for case in cases:
            ok, detail = run_case(case, args.cc, shlex.split(args.cflags), pathlib.Path(tmp))
            if args.v or not ok:
                print(f"{'PASS' if ok else 'FAIL'}  {case['name']}")
            if not ok:
                print('    ' + detail.strip().replace('\n', '\n    '))
                failed.append(case['name'])
    print(f'{len(cases) - len(failed)} passed, {len(failed)} failed')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
