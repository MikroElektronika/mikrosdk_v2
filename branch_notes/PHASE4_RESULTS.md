# Phase 4 results: upper layers

Phase 4 converts the layers above `targets/` to the header-configured build, in slices: HAL and DRV first, then platform, API, components, middleware, board support, and the generated files. Third-party libraries are Phase 5.

**Status:** the HAL, DRV, platform, LOG and display layers are converted for every target, and so are the character LCD, GLCD, SD card and SPI Ethernet drivers, board support, and the files CMake generates. This was the last slice. The goal is that, for all 4,742 device + package combinations with a profile, the new build compiles the same sources to the same code as today's CMake build. **That full comparison of all layers together is not finished yet.** What has been compared so far, with no differences left:

| Layers | Compared |
|---|---|
| HAL and DRV | every PIC32 (403), PIC18 (717) and dsPIC/PIC24 (921) device |
| HAL, DRV, platform, LOG and display stack | sample devices of every architecture |
| All of these, plus LCD, GLCD, SD card and SPI Ethernet | sample devices of every architecture |

These two runs were made before the work moved to the 2.21.2 release branch. The two bases differ only in board files, not in the sources of these layers. On the release branch, all layers together are identical on every ADI (3), Nuvoton (6), Toshiba (26) and TIVA (86) device so far. `HANDOFF.md` says how to run the rest.

## What was added (HAL and DRV)

| Item | Where |
|---|---|
| Source guards on the remaining 18 sources: HAL I2C, SPI, PWM, ADC, one-wire, CAN, DMA, RTC (2 variants), and DRV port, I2C, SPI, PWM, analog in, one-wire, CAN, DMA, RTC. Each follows its `MSDK_CFG_USE_<MODULE>`; port follows GPIO. HAL RTC variant 1 is for mikroC, variant 2 for every other compiler | `msdk/tools/apply_source_guards.py`, sources under `hal/lib/src/` and `drv/lib/src/` |
| All 14 file lists have the same 24 upper-layer sources, and `bsp/generic/include` (the SPI headers need `generic_pointer.h`) | `msdk/manifest/*.json` |
| Contract: `MSDK_MCU_ADC_RESOLUTION`, the default ADC resolution of the HAL and DRV layers (0 = not set, 10 or 12; anything else stops with `#error`), with the legacy names `HAL_ADC_RESOLUTION_CMAKE` and `ANALOG_IN_RESOLUTION_CMAKE`; `API_EXISTS` for the DRV RTC | `msdk/contract/contract.json`, `msdk/tools/gen_contract.py`, generated headers |
| Port of `set_resolution()` from `cmake/utils.cmake`; every profile regenerated with its value | `msdk/tools/profile_gen/rules/base.py`, `msdk/profiles/` |
| `check_targets.py` compares the HAL, DRV and ring buffer sources too. New third check: a file that includes `mikrosdk.h` with every supported module on must compile | `msdk/tests/targets/` |
| 3 config tests for the ADC resolution (34 in all) | `msdk/tests/config/run_config_tests.py` |

## Source changes outside the guards

1. **`hal_owner` in `hal_one_wire.c` is now always `static`** (finding 1).
2. **`hal_ll_pin_pps_t` moved to `hal_ll_target.h`** on dsPIC/PIC24 and PIC18 (finding 2).
3. **RX defaults to a 12-bit ADC** in `set_resolution()` in `cmake/utils.cmake` (finding 3).

All three also apply to today's CMake build.

## Verification

- **Every device:** see the table. The compilers are the ones Phase 3 used: Clang for ARM, XC32 v4.35, XC16 v2.10, XC8 v2.46, avr-gcc 5.4 with mikroC's macros, RISC-V GCC 10.2, rx-elf-gcc 14.2.
- **The check notices mistakes.** On a copy of the SDK, each of these made it fail: ADC resolution 10 instead of 12 on STM32F407ZE; a different value than CMake's on RX; a wrong guard on the DRV CAN source; both HAL RTC variants on; `API_EXISTS` 0 instead of 1; two headers that define the same type differently.
- **Links with real MikroC.Core packages:** a program that uses every module the device has links on PIC32MX795F512L (XC32), dsPIC30F4013 (XC16) and PIC18F47K42 (XC8), with `MSDK_CFG_DRV_TO_HAL` 0 and 1. Nothing was run on hardware.
- **Modules that are off add no code:** on the PIC32 the same program has 35.7 KB of code with every module on and 14.1 KB with only GPIO on.
- **Not linked:** ARM, RISC-V, RX and AVR.

## Findings

1. **One-wire was the only HAL or DRV difference.** CMake passes `DRV_TO_HAL` to the DRV one-wire library but not to the HAL one, and both test it with `#ifdef`. So `hal_owner` was a global variable in today's build and `static` in the new one. No other file uses it: the DRV one-wire driver always goes through the HAL. It is now `static` in both builds, as the source comment intended.
2. **CAN and I2C could not be used in the same file on 171 devices** (89 dsPIC/PIC24, 82 PIC18). Both low-level headers defined the same structure, `hal_ll_pin_pps_t`, which C does not allow. Today this breaks any file that includes both drivers. In the new build it would break every project with both modules on, because `mikrosdk.h` includes all of them. The structure now has one definition.
3. **RX had no default ADC resolution, so opening the ADC with default settings failed there.** `set_resolution()` in `cmake/utils.cmake` had no branch for RX, so the HAL and DRV default was "not set". The RX low level only accepts 12-bit and rejected it, so `analog_in_open()` returned an error unless the application set 12-bit itself. Both builds now default to 12-bit on all 132 RX devices.
4. **`TOOLCHAIN_ID_ONE_WIRE_SPECIFICS` is dead.** The HAL one-wire CMake file defines it with GCC, but no source tests it. It is not carried over.
5. **Phase 3 finding 20 is closed.** The default ADC resolution is now compared through the HAL and DRV code that uses it.
6. **With mikroC's macros, the third check is skipped (AVR).** The SPI headers then use mikroC-only pointer keywords, which avr-gcc cannot compile. Without those macros it passes on AVR.
7. **`hal_rtc.c` has a global variable called `initialized`** when `DRV_TO_HAL` is 0, in both builds. An application with a global of the same name will not link. Not changed.

## Platform and LOG

### What was added

| Item | Where |
|---|---|
| Source guards on 14 sources: conversions, sprint, simulated button, trace (and its 7 driver wrappers), LOG over UART (2 files) and LOG to standard output | `msdk/tools/apply_source_guards.py`, sources under `platform/` and `api/log/` |
| Contract: modules `CONVERSIONS`, `SPRINT`, `SIM_BUTTON`, `LOG` and `TRACE`, and the option `MSDK_CFG_LOG_INTERFACE`. A module can now require another one depending on an option (`requires_if`), be limited to some architectures (`archs`), and list the linker options it needs | `msdk/contract/contract.json`, `msdk/tools/gen_contract.py` |
| `log.h` redirect: picks the UART or the standard output header | `msdk/compat/log.h` |
| All 14 file lists: 14 more sources, 6 more include folders | `msdk/manifest/*.json` |
| `check_targets.py` compares these layers too; `--log stdout` compares the other LOG interface. The reference build includes a small application, because today's CMake build compiles the trace wrappers in the user's application | `msdk/tests/targets/` |
| 7 config tests (41 in all) | `msdk/tests/config/run_config_tests.py` |

The graphics, touch panel and VTFT libraries under `api/` depend on the selected display, so they are in the display slice below, together with the display components and drivers.

### Changes to today's CMake build

`conversions.c` uses the IEEE float layout with every compiler except mikroC (finding 8).

The trace wrappers now have a source guard, but today's build compiles them in the application, which has neither `msdk_config.h` nor `MSDK_LEGACY_CMAKE_BUILD`. `platform/trace/lib/CMakeLists.txt` now gives the application both, and installs `msdk_config.h` next to the wrappers.

### Verification

- **Devices:** sample devices are identical; the run over all devices is not finished.
- **Float fix:** `float_to_str()` was built with RISC-V GCC in both variants and run in an emulator with 13 values (0, negative, small, large, infinite). The 8-bit variant was wrong for 9 of them before the fix; now it gives the same text as the 32-bit variant for all 13.
- **Module combinations:** every source and a user file compile on STM32F407ZE with each of 10 combinations, e.g. trace alone, trace with only I2C, LOG to standard output, and everything off.
- **Links with real MikroC.Core packages:** LOG, sprint and the simulated button link on PIC32MX795F512L, dsPIC30F4013 and PIC18F47K42. On the PIC32 the trace is linked too, and the driver calls go through its wrappers. Nothing was run on hardware.

### Findings

8. **Floats were converted wrongly on SAM and on PIC18 with XC8 (fixed).** `conversions.c` has an 8-bit variant that expected mikroC's float layout, where the sign is in the third byte. CMake selects it for every PIC18 and AVR, and for every MCU with "AT" in its name, which includes SAM (ATSAM...). Both SAM and XC8 use IEEE floats, where that bit belongs to the exponent. So `float_to_str( 1.0 )` gave `-2.5e-1` and `-273.15` gave `-`. This affected 132 SAM devices, and 717 PIC18 devices when built with XC8. The mikroC layout is now used only when mikroC compiles the file, in both builds.
9. **SAM also misses the 64-bit conversion functions**, for the same reason: it gets the reduced set meant for small MCUs.
10. **`-Dclang-llvm` and similar.** The LOG library passes the toolchain's name as a macro. Names with a hyphen are not valid macro names. Only two names are ever tested (`gcc_arm_none_eabi` and `mchp_xc32`), and only those are carried over.
11. **`MIKROSDK_TRACE` reaches more code in the new build.** Today only the trace library and the application see it. Now every SDK source does. It only matters with `MSDK_CFG_FLATTEN_LEVEL` 3, where GPIO calls made inside the SDK are then traced as well.

## Display stack

### What was added

| Item | Where |
|---|---|
| Source guards on 23 sources: graphics, touch panel (2 variants) and VTFT; the TFT 7, TFT 8 and IPS components; the ILI9341, SSD1963, ST7789, FT800, FT5xx6, STMPE811, TSC2003 and resistive touch drivers; the touch controller | `msdk/tools/apply_source_guards.py`, sources under `api/`, `components/` and `middleware/` |
| Contract: 15 modules, the options `MSDK_CFG_TFT_*` and `MSDK_CFG_TP_*`, and the tables that turn the database's display values into numbers. A module can now be limited to some displays. `MSDK_CFG_TP_TSC2003` (Phase 3) is gone: `MSDK_CFG_TP_TYPE` replaces it | `msdk/contract/contract.json`, `msdk/tools/gen_contract.py` |
| Port of the display logic in CMake: bus width and touch wiring per board, TFT bus per MCU card | `msdk/tools/profile_gen/rules/display.py`; profiles and board headers regenerated |
| Redirects for the headers CMake picks by include path (`tp.h`, `lvgl_common.h`) or generates (`ips_lvgl_mikrobus.h`) | `msdk/compat/` |
| All 14 file lists: 23 more sources, 14 more include folders | `msdk/manifest/*.json` |
| The 100 displays in the database and the boards each one fits; a check of the display settings against CMake | `msdk/tools/profile_gen/export_displays.py`, `displays.json`, `check_displays.py` |
| `check_targets.py` gives each device one board and display: one NECTO offers for it, else its generic board with a TFT board or IPS display. `--display EASY` limits the displays used | `msdk/tests/targets/` |
| 11 config tests (52 in all) | `msdk/tests/config/run_config_tests.py` |

**Board headers are now part of the configuration chain.** `msdk_config.h` includes the board header before the defaults. Until now only `board.h` included it, after the defaults, so its `MSDK_BOARD_HAS_*` values were ignored (finding 12). The generated board headers only hold selection values now; `mikrosdk.h` includes the pin names (`board.h`) at its end.

**Change to today's CMake build:** the display drivers now get `Hi`, `Lo`, `min` and `max` with XC8 too (finding 13).

### Verification

- **Devices:** sample devices of every architecture are identical; the run over all devices is not finished.
- **Display settings:** for all 818 distinct board and MCU card pairs, the new headers give the same display macros as today's CMake files.
- **Board headers and profiles:** after the board header change, all 9,043 board and device combinations and all 4,742 profiles still pass.
- **The check notices mistakes.** On a copy of the SDK, each of these made it fail: a wrong touch rotation; 16-bit instead of 8-bit display bus; a wrong guard on the FT5xx6 source; the wrong variant behind `tp.h`; the wrong variant behind `lvgl_common.h`; another mikroBUS socket for an IPS display.
- **Module combinations:** every source and a user file compile on STM32F407 for 24 module and display combinations (the EasyTFT ones with the EasyMx Pro v7 board, the rest with Fusion v8): each module alone, each kind of display, each touch panel, and a display with no module on.
- **Links with real MikroC.Core packages:** a graphics and touch program links on PIC32MX795F512L with a TFT board, an EasyTFT and an IPS display, on dsPIC30F4013 with an EasyTFT, and on PIC18F47K42 (XC8) with an EasyTFT and an IPS display. Nothing was run on hardware.

### Findings

12. **The board header's values were ignored (Phase 2 bug, fixed).** `msdk_defaults.h` came first and set every `MSDK_BOARD_HAS_*` to 0. The Phase 2 checks passed because they included the board header directly.
13. **Display drivers did not link on PIC18 with XC8 (fixed).** `gl_shapes.c`, `ili9341.c`, `ssd1963.c` and `st7789.c` (and three `lvgl_common.h` headers) got `Hi`, `Lo`, `min` and `max` only when `__GNUC__` is defined. XC8 does not define it, so the calls stayed unresolved and the linker stopped. They now get them with XC8 too, in both builds.
14. **FT5x16, FT5x26 and FT5x46 touch controllers get the FT5x06 register map, in both builds.** `ft5xx6.c` tests `#if (SELECTED_CONTROLLER == FT5X06_CONTROLLER)`, but neither name is a macro with a value there, so the preprocessor compares 0 with 0 and always takes the first branch. Not changed; see the open decision in `HANDOFF.md`.
15. **IPS Display Clicks always use mikroBUS 1 today.** NECTO passes `MIKROBUS_POSITION_IPSDISPLAY1`, but `components/ips/lib/CMakeLists.txt` strips the trailing 1 and reads `MIKROBUS_POSITION_IPSDISPLAY`, which is never set. The new `MSDK_CFG_TFT_MIKROBUS` does not have this problem.
16. **Three drivers never get the display size from CMake.** The CMake files of `stmpe811`, `tp_mikroe` and `ft5xx6` read `MSDK_TFT_*` instead of `_MSDK_TFT_*_`. It does no harm, because the touch panel library passes the right values as well.
17. **A missing TFT connector is now an error.** On DIP sockets other than DIP40, and on the TM4C123GH6PMI card, CMake silently leaves the EasyTFT modules out, and the project fails later. The new build stops with an `#error` that says why.

## LCD, GLCD, SD card and SPI Ethernet

### What was added

| Item | Where |
|---|---|
| Source guards on 13 sources: character LCD (2), GLCD, SD card over SPI (2), the SPI Ethernet layers (3) and chips (5) | `msdk/tools/apply_source_guards.py`, sources under `middleware/` and `components/ethernet/` |
| Contract: modules `PLOT` (header only), `LCD`, `GLCD`, `PHYSICAL_DRIVE`, `ETH_TRANSPORT`, `ETH_BUS_SPI`, `ETH_NET`, `ENC28J60`, `LAN8651`, `LAN9250`, `W5500`, `W6100`. A module can now need a board (`needs_board`) or a minimum of memory (`min_flash`, `min_ram`) | `msdk/contract/contract.json`, `msdk/tools/gen_contract.py` |
| All 14 file lists: 13 more sources, 16 more include folders | `msdk/manifest/*.json` |
| `check_targets.py` compares these drivers too | `msdk/tests/targets/` |
| 5 config tests (57 in all) | `msdk/tests/config/run_config_tests.py` |

The rest of `middleware/` waits for Phase 5, because it needs third-party code: the file system (FatFs), and `hw_eth` and `hw_usb` (CycloneTCP, TinyUSB).

### Source changes outside the guards

1. **`glcd.c` has its own constant, `GLCD_PI`** (finding 18).
2. **`lcd_controllers.h` is a fixed header.** CMake used to write it into the source tree at every configure, always with the same content. That step and its template (`cmake/InstallDriversLcdController.cmake.in`) are gone.

Both also apply to today's CMake build.

### Verification

- **Devices:** sample devices of every architecture are identical; the run over all devices is not finished.
- **The check notices mistakes.** On a copy of the SDK, each of these made it fail: `PI` instead of `GLCD_PI`; a wrong guard on the W5500 source; a wrong guard on the LCD source; a source missing from the file list.
- **Module combinations:** every source and a user file compile on STM32F407 with each new module alone, with GLCD and the graphics library together, and with LCD, GLCD and a TFT board together.
- **Links with real MikroC.Core packages:** one program with all of these modules links on PIC32MX795F512L (XC32) and PIC18F47K42 (XC8). On dsPIC30F4013 (XC16) the character LCD links, and so do the ENC28J60, W5500 and LAN8651 together. GLCD and LAN9250 do not fit in that chip's 2 KB of RAM. Nothing was run on hardware.

### Findings

18. **GLCD would have used another value of `PI`.** `glcd.h` defines `PI` as 3.14159265359 unless it already exists. The graphics library's build flags set it to `M_PI`. Today each library is built with its own flags. In the new build all sources share one configuration, so GLCD would have changed whenever `GL` is on. `glcd.c` now uses its own constant, with the value it has today.
19. **Too little memory for the SD card is now an error.** CMake silently leaves the SD card driver and the file system out when the MCU has less than 64 KB of flash or 3 KB of RAM. The new build stops with an `#error` that says why. mikroC has other limits (32 KB flash and 2.5 KB RAM on ARM, 96 KB flash on PIC), which belong to the mikroC iteration.

## Board support

`bsp/` has no C sources, only headers, so there are no guards and no new modules. Phase 2 wrote the board headers (`msdk/boards/`). This slice adds custom boards and proves the contents.

### What was added

| Item | Where |
|---|---|
| Board header for boards made with NECTO's custom board tool | `msdk/boards/CUSTOM_BOARD.h`, written by `generate_boards.py`; `custom_board` in `msdk/boards/index.json` |
| Check that `board.h` and the other board headers give a program the same contents as today | `msdk/tests/config/check_board_contents.py`, in the `equivalence` CI job |
| 4 config tests (61 in all) | `msdk/tests/config/run_config_tests.py` |

**Custom boards.** NECTO's tool writes a `board.h` and a `board.cmake` outside the SDK, and CMake gets the list of `board.cmake` files. In the new build NECTO writes two macros instead, and `board.cmake` is no longer needed:

```c
#define MSDK_CFG_BOARD_HEADER        "msdk/boards/CUSTOM_BOARD.h"
#define MSDK_CFG_CUSTOM_BOARD_HEADER "<path>/custom_board/<name>/board.h"
```

The path can be absolute, or relative to the project's `config/` folder if NECTO copies `board.h` there (then the project also builds on another PC).

### Verification

- **Contents:** all 7,033 board and device pairs that today's CMake files can select headers for give a program the same macros and declarations in both builds. 222 of them are boards without a shield in the database, compared with a shield named for the check. The other 2,010 pairs stop in both builds. Only the preprocessor runs; about 8 minutes on 8 cores.
- **The check notices mistakes.** On a copy of the SDK, each of these made it fail: the wrong DIP socket file, the wrong shield, the wrong board folder, and an empty `mcu_card.h` redirect.
- **Custom board:** a board folder written from NECTO's own templates gives the same 1,743 macros as today's CMake files (run with `__MSDK_CUSTOM_BOARD_INCLUDES__`), and a program that uses its pins compiles.

### Findings

20. **Every board without a shield has one that fits in the SDK.** In the 2.21.2 release, 49 boards that need a shield and have a board folder have no `_MSDK_SHIELD_` in the database (Phase 2 finding 18). 30 of them take supported devices, and all 30 are Mikromedia boards; today's build fails for those. NECTO has no shield setting either. The gaps look like omissions: the resistive 4" PIC32MZ Mikromedia has its shield, the capacitive one does not. `HANDOFF.md`, decision 9, lists a proposed shield for each board.
21. **Many Nucleo boards leave `shield.h` to the program.** Their `board.h` does not include it. It is found by name in both builds.
22. **The Explorer 8 kit only works with DIP devices.** Its `board.h` uses the PIM socket when the C macro `_MSDK_MCU_CARD_NAME_` is defined, but that name is only a CMake variable, so the macro is never set. 113 other device pairs on this board stop in both builds. Not changed here.

## Files CMake generates

CMake writes some files into the source tree for the selected MCU. Every one of them now has a fixed counterpart in the new build:

| Generated file | Fixed file | Slice |
|---|---|---|
| `flatten_me.h`, dsPIC `hal_ll_core_macros.h` | `msdk/compat/flatten_me.h`, the MCU profile | Phases 1 and 2 |
| `ips_lvgl_mikrobus.h`, `lcd_controllers.h` | `msdk/compat/ips_lvgl_mikrobus.h`, the fixed header in `middleware/lcd` | earlier Phase 4 slices |
| `tusb_config.h`, `usb_isr_routines.h` (TinyUSB) | `msdk/compat/` | this one |
| `usb_isr_routines.c` (TinyUSB) | `msdk/src/usb_isr_routines.c` | this one |
| `eth_driver.h` (CycloneTCP) | `msdk/compat/eth_driver.h` | this one |

The package files (`*Config.cmake`, the alias headers) have no counterpart, because the new build has no packages.

### What was added

| Item | Where |
|---|---|
| Port of the USB and Ethernet rules in CMake: which MCUs have them, TinyUSB's MCU option, the interrupt handler, the MAC driver | `msdk/tools/profile_gen/rules/connectivity.py` |
| Profile values `MSDK_MCU_HAS_USB`, `MSDK_USB_*`, `MSDK_MCU_HAS_ETH`, `MSDK_ETH_*`; 1,474 profiles changed | `msdk/contract/contract.json`, `msdk/profiles/` |
| `MSDK_CFG_MCU_CLOCK_MHZ`, set by NECTO, for `SystemCoreClock` | `msdk/README.md` |
| Check against the files CMake writes, in the `equivalence` CI job | `msdk/tools/profile_gen/check_generated.py`, `cmake_generated.cmake` |
| 4 config tests (65 in all) | `msdk/tests/config/run_config_tests.py` |

`usb_isr_routines.c` is not in the file lists yet, and there are no USB or Ethernet MAC modules. Both come with TinyUSB and CycloneTCP in Phase 5. Today's CMake build still generates its own files; nothing changed there.

### Verification

- **Against CMake:** for all 2,832 MCU names, the profiles say USB and Ethernet exactly where CMake does (918 with USB, 285 with Ethernet), and the fixed files give the same macros, declarations and source text as the generated ones.
- **The check notices mistakes.** On a copy of the SDK, each of these made it fail: a wrong interrupt handler, a wrong MAC driver, USB missing on an MCU, a changed TinyUSB setting, a wrong interrupt attribute, and a missing STM32 device name.
- **Real compilers:** `usb_isr_routines.c` compiles with TinyUSB's own headers for STM32F407 (Clang), PIC32MX795F512L (XC32) and PIC24FJ256GB110 (XC16), and the interrupt handler gets the right name. `usb_hw.h` was an empty stand-in. Nothing was linked or run on hardware.
- **Converted sources are unaffected:** 29 devices whose profiles changed are still identical in `check_targets.py`. The configuration chain passes for all 4,742 profiles.

### Findings

23. **The STM32 device name is now visible everywhere.** CMake writes a name such as `STM32F103xB` into `tusb_config.h`, so only USB code sees it. A macro cannot build a name, so the profile's legacy section defines it, and every source sees it. Outside TinyUSB only `hw_eth.h` tests such a name, `STM32F107xC`, which CMake defines for it anyway.

## How to run

```sh
python msdk/tests/targets/check_targets.py --manifest <target> --cc <compiler> --cmake <cmake> --ninja <ninja> -j 8 [-k <device>]
```

```sh
python msdk/tools/profile_gen/export_displays.py --db <necto_db.db>   # only when the database changes
python msdk/tools/profile_gen/check_displays.py --cmake <cmake> --cc <clang> --out <scratch>
```

```sh
python msdk/tools/profile_gen/check_generated.py --cmake <cmake> --cc <clang> --cflags="--target=arm-none-eabi" --out <scratch>
```

```sh
python msdk/tests/config/check_board_contents.py --cc <clang> --cflags="--target=arm-none-eabi" [-k <board or device>]
```

Compilers and paths per target are in `HANDOFF.md`.
