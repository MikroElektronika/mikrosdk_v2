# Phase 4 results: upper layers

Phase 4 converts the layers above `targets/` to the header-configured build, in slices: HAL and DRV first, then platform, API, components, middleware, board support, and the generated files. Third-party libraries are Phase 5.

**Status:** the HAL, DRV, platform and LOG layers are converted for every target. @STATUS2@ For all 4,742 device + package combinations with a profile, the new build compiles the same `targets/`, `hal/`, `drv/` and `platform/ring/` sources to the same code as today's CMake build.

@TABLE@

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

The graphics, touch panel and VTFT libraries under `api/` depend on the selected display, so they belong to the display slice, together with the display components and drivers.

### Changes to today's CMake build

`conversions.c` uses the IEEE float layout with every compiler except mikroC (finding 8).

The trace wrappers now have a source guard, but today's build compiles them in the application, which has neither `msdk_config.h` nor `MSDK_LEGACY_CMAKE_BUILD`. `platform/trace/lib/CMakeLists.txt` now gives the application both, and installs `msdk_config.h` next to the wrappers.

### Verification

@VERIFY2@
- **Float fix:** `float_to_str()` was built with RISC-V GCC in both variants and run in an emulator with 13 values (0, negative, small, large, infinite). The 8-bit variant was wrong for 9 of them before the fix; now it gives the same text as the 32-bit variant for all 13.
- **Module combinations:** every source and a user file compile on STM32F407ZE with each of 10 combinations, e.g. trace alone, trace with only I2C, LOG to standard output, and everything off.
- **Links with real MikroC.Core packages:** LOG, sprint and the simulated button link on PIC32MX795F512L, dsPIC30F4013 and PIC18F47K42. On the PIC32 the trace is linked too, and the driver calls go through its wrappers. Nothing was run on hardware.

### Findings

8. **Floats were converted wrongly on SAM and on PIC18 with XC8 (fixed).** `conversions.c` has an 8-bit variant that expected mikroC's float layout, where the sign is in the third byte. CMake selects it for every PIC18 and AVR, and for every MCU with "AT" in its name, which includes SAM (ATSAM...). Both SAM and XC8 use IEEE floats, where that bit belongs to the exponent. So `float_to_str( 1.0 )` gave `-2.5e-1` and `-273.15` gave `-`. This affected 132 SAM devices, and 717 PIC18 devices when built with XC8. The mikroC layout is now used only when mikroC compiles the file, in both builds.
9. **SAM also misses the 64-bit conversion functions**, for the same reason: it gets the reduced set meant for small MCUs.
10. **`-Dclang-llvm` and similar.** The LOG library passes the toolchain's name as a macro. Names with a hyphen are not valid macro names. Only two names are ever tested (`gcc_arm_none_eabi` and `mchp_xc32`), and only those are carried over.
11. **`MIKROSDK_TRACE` reaches more code in the new build.** Today only the trace library and the application see it. Now every SDK source does. It only matters with `MSDK_CFG_FLATTEN_LEVEL` 3, where GPIO calls made inside the SDK are then traced as well.

## How to run

```sh
python msdk/tests/targets/check_targets.py --manifest <target> --cc <compiler> --cmake <cmake> --ninja <ninja> -j 8 [-k <device>]
```

Compilers and paths per target are in `HANDOFF.md`.
