# Phase 2 results: profile generator

Phase 2 replaces the CMake logic that decides, per MCU, what the SDK build compiles and defines. That logic becomes a Python port plus generated MCU profile headers. The CMake build itself is unchanged, and no target is converted yet; that is Phase 3.

**Status:** done. MCU profiles for every device with SDK support and headers for every board, both proven equal to today's CMake choices.

## What was added

| Item | Where |
|---|---|
| Device list: every device + package (+ core, for dual-core devices) with SDK support, with the configuration NECTO passes to the build today | `msdk/tools/profile_gen/export_devices.py` → `devices.json` (4,743 entries) |
| CMake oracle: runs the real `targets/` CMake files in script mode with stubbed commands, and records libraries, sources, definitions, include folders and generated files | `cmake_oracle.cmake`, `oracle.py` |
| Python port of the CMake rules: `cmake/utils.cmake`, `cmake/dsPicUtils.cmake` and every `targets/*/mikroe/**/CMakeLists.txt` except `ai_generated` | `msdk/tools/profile_gen/rules/` (14 modules, about 1,700 lines) |
| Equivalence test: port against oracle for every entry | `check_rules.py` (`facts.py` defines what is compared) |
| Profile generator, with `--check` for CI | `generate_profiles.py` → `msdk/profiles/<arch>/<vendor>/*.h` (4,742) and `msdk/profiles/index.json` |
| Contract additions: `I3C`, `PPS` and `PPS_CONNECTIONS` variants; `MSDK_SUBIMPL_*` (GPIO, ADC, ADC pin map); the per-MCU header macros; `MSDK_MCU_DIP_SOCKET`; `MSDK_BOARD_HAS_*`; `legacy_driver` names | `msdk/contract/contract.json`, `msdk_defaults.h` (regenerated) |
| Config-chain check for every profile | `msdk/tests/config/check_profiles.py` |
| Board export, board oracle, board port, board headers and their checks | `export_boards.py` → `boards.json`, `board_oracle.py`, `rules/board.py`, `check_boards.py`, `generate_boards.py` → `msdk/boards/`, `msdk/tests/config/check_board_headers.py` |
| Forwarding headers for the per-MCU and board files | `msdk/compat/` (`can_definitions.h`, `dma_definitions.h`, `hal_ll_pps_connection_defs.h`, `board.h`, `mcu_card.h`, `dip_socket.h`, `pim_socket.h`, `shield.h`) |
| CI: generators `--check`, profile and board checks, and an `equivalence` job running both oracles | `.github/workflows/msdkChecks.yaml` |

The hand-written Phase 0 profile `R7FA4M2AD3CFP.h` is replaced by the generated `R7FA4M2AD3CFP_100LQFP.h`.

## How it works

```
NECTO database ──export_devices.py──► devices.json ──┬─► oracle.py (CMake, script mode) ──► oracle.json
                                                      │                                         │
                                                      └─► rules/ (Python port) ──► facts ◄── facts ┘
                                                                         │          check_rules.py: must be equal
                                                                         ▼
                                                          generate_profiles.py ──► msdk/profiles/
```

- **The oracle** is the CMake build itself: the real `CMakeLists.txt` files run in `cmake -P` mode, and the commands that need a project (`add_library`, `target_compile_definitions`, `configure_file`, `install`, ...) are replaced with functions that record their arguments. About 0.2 s per entry, 4 minutes for all of them with 16 jobs. It is needed only while the CMake build exists, and is deleted with it.
- **The facts** compared per entry are: architecture and vendor folder, the HAL_LL libraries, every source file, the pin-map include folders, the per-MCU include folders (including PPS connection definitions), every definition, the global definitions (errata), the files generated into the source tree, and the lines of the generated dsPIC `hal_ll_core_macros.h`.
- **The port** mirrors the CMake files one function per folder, in the same order and with the same conditions, so the two can be read side by side. Bugs are ported as CMake behaves (see Findings); the equivalence test proves it.
- **A profile** holds:
  - identity: `MSDK_MCU_NAME`, `MSDK_MCU_ARCH_*`, `MSDK_MCU_VENDOR_*`, `MSDK_MCU_CORE_*`, `MSDK_MCU_HAS_FPU`, and flash and RAM size from the database;
  - per-MCU header paths: `MSDK_MCU_DEFINITIONS_HEADER`, `MSDK_MCU_REG_ADDRESSES_HEADER`, and where present `MSDK_MCU_CAN_DEFINITIONS_HEADER`, `MSDK_MCU_DMA_DEFINITIONS_HEADER`, `MSDK_PPS_CONNECTION_DEFS_HEADER`;
  - `MSDK_MCU_HAS_<module>`: 1 when CMake builds the module library;
  - `MSDK_IMPL_<x>` / `MSDK_SUBIMPL_<x>`: the `implementation_N` / `subimplementation_M` folders of the sources and pin maps CMake picks;
  - a transitional **legacy section**: every definition the CMake build passes to the HAL_LL libraries, so today's sources compile unchanged. Names `msdk_legacy_map.h` already derives (vendor, core, `MACRO_USAGE_*`, `DRV_TO_HAL`, `code`) are left out.
- **`index.json`** maps each device + package (+ core) to its profile path and its manifest name. NECTO uses it to fill `MSDK_CFG_MCU_PROFILE`.

Profile file names are `<device uid>_<pins><package>[_<core>].h`, e.g. `R7FA4M2AD3CFP_100LQFP.h`, `STM32F407ZG_144LQFP.h`.

## Verification

- **Equivalence:** `check_rules.py --strict` reports 4,743 identical, 0 different, 0 not ported. Covered: STM32 1,292, Renesas RA 668, NXP 140, TIVA 86, SAM 132, Toshiba 26, Nuvoton 6, ADI 3, GigaDevice RISC-V 15, Renesas RX 132, AVR 202, PIC18 717, PIC32 403, dsPIC/PIC24 921.
- **The test catches mistakes:** a wrong GPIO rule gave 233 differences, a wrong cortex definition 668, and a wrong dsPIC core macro 32.
- **Every profile passes the configuration chain:** `check_profiles.py` compiles `msdk_config.h` once per profile, with every module the MCU has switched on, using Clang `-Wall -Wextra -Werror -Wundef`: 4,742 of 4,742 pass. This also proves that no legacy name clashes with `msdk_legacy_map.h` and that every header path exists.
- **Config tests:** 28 of 28 pass against the generated RA4M2 profile.
- **Phase 0 still holds with the generated profile:** the 12 shared translation units of the RA4M2 example preprocess identically to the CMake reference build (declaration order only).
- **Generator is deterministic:** `generate_profiles.py --check` reports no stale files after generation.

## Size

4,742 profiles, 29.5 MB uncompressed (6.2 KB each on average, of which 1.7 KB is the licence header), 0.5 MB compressed. This bears on open decision 3 (commit the profiles, or generate them at release time).

## Findings

Today's CMake behaviour that the port reproduces, and that Phase 3 should fix or keep on purpose:

1. **`find_cortex()` never yields M3, M4 or M7.** Only a `0` as 7th character is recognised; the other branches test `CMAKE_MATCH_1` after a failed `MATCHES` has cleared it. Every other name gets `__cortex_not_supported__`, plus a `PARENT_SCOPE` definition.
2. **`find_cortex()`, `find_mcu_header_path()` and `set_module_support()` replace the caller's list** instead of appending. On STM32 this drops the cortex define, the MCU name, `MACRO_USAGE_GPIO` and `MACRO_USAGE_RTC` from the affected libraries.
3. **FPU checks use `EQUAL` (numeric) on `"M4EF"`**, so they are always false.
4. **CMake regular expressions have no `{n}` quantifier.** `[0-9]{2}` matches the literal text `{2}`, so the PIC32 pattern `PIC32MX([12][0-9]{2}|330|...)` never matches PIC32MX1xx/2xx. `HAL_LL_PERIPHERAL_MODULE_DISABLE` and `HAL_LL_PPS_MX_ENABLE` are therefore never set for them.
5. **`${X}"xx"` keeps the quotes:** the PIC18 core defines `PIC18"xx"` / `PIC18L"xx"`, which is not a macro name. NXP RTC defines `hal_ll_rtc.h`. No source tests any of them; the profiles leave them out and say so in a comment.
6. **Missing `MACRO_USAGE_*`:** NXP and TIVA CAN, PIC32 CAN and DMA, PIC18 CAN, RISC-V (all but CAN, DMA, RTC, one-wire), RX I2C and UART, AVR UART. PIC18 and dsPIC UART append it after the list was used. In the new build `MACRO_USAGE_*` follows `MSDK_CFG_USE_*` instead (Phase 1 legacy map).
7. **PIC32 I2C:** `list(APPEND "HAL_LL_PERIPHERAL_MODULE_DISABLE")` names no list, so it does nothing.
8. **PIC18 DMA on Q43/Q8x:** `HAL_LL_DMA_GPR_END_ADDRESS` is empty, because only K42 names set it.
9. **dsPIC SPI always defines `__mcu_not_supported__`.**
10. **`dspic_core_set_macros()` works by accident:** it sets `${list}` (undefined), so the first list item, the caller's variable name, becomes the target.
11. **`errata_check()` sets the wrong variable** but the result is still right. The SAM regex `J[19|2\[01]` is malformed.
12. **TIVA never gets a core definition** (`__cortex_not_supported__` only), while the legacy map defines `__cortex_m4__` from `MSDK_MCU_CORE_CM4`. `hal_ll_core_defines.h` does not test it for TIVA, but `platform/trace` does, so trace support changes on TIVA in the new build (arguably a fix).
13. **Module-local definitions become global.** In CMake a definition reaches only the libraries that link the module; in a profile it reaches every file. No definition has two different values for one MCU (checked for all 4,743), but Phase 3 has to check each name that is now visible to more files.
14. **NECTO passes `_MSDK_PACKAGE_PIN_COUNT_` and `_MSDK_PACKAGE_ID_`**, derived from the package uid. SAM and ADI need the pin count for their per-MCU folders; the export includes both.
15. **Database:** `SIBRAIN_FOR_STM32L4R5ZI` with package 100/TQFP has no `stm_sdk_config`, so its per-MCU folder does not exist and today's build cannot compile it. The generator skips it and lists it in `index.json`.

## Boards

The 831 `board.cmake` files and `bsp/board/CMakeLists.txt` are replaced the same way:

- **Export:** `export_boards.py` writes `boards.json`: the 860 boards with SDK support, their `sdk_config` (`_MSDK_BOARD_NAME_`, `_MSDK_SHIELD_`, ...) and the devices each supports (`BoardToDevice`).
- **Oracle:** `board_oracle.py` runs `bsp/` in CMake script mode, the way NECTO's setup build does (`SDK_SETUP_BUILD=TRUE`), for every distinct board + device input (6,520), and records `lib_board`'s include folders and whether CMake fails.
- **Port:** `rules/board.py` reads the `board.cmake` files in CMake's order and ports `bsp/board/CMakeLists.txt`, including where it fails. `check_boards.py`: 6,520 identical, 0 different (1,063 of them are CMake errors, and the port fails on exactly those). A wrong `dip28b` rule gave 11 differences.
- **Board headers:** `generate_boards.py` writes `msdk/boards/<board uid>.h` (860, 2.8 MB) and `msdk/boards/index.json`. A board header sets `MSDK_BOARD_HAS_*` and the paths of the board's headers, picks the device-dependent parts with `#if` on profile values (`MSDK_MCU_CARD_HEADER`, `MSDK_MCU_DIP_SOCKET`, both new in the profile), and includes the board's own `board.h`. The headers `board.h` includes by name (`mcu_card.h`, `dip_socket.h`, `pim_socket.h`, `shield.h`) are forwarded by `msdk/compat/`. NECTO sets `MSDK_CFG_BOARD_HEADER` from `index.json`.
- **Check:** `check_board_headers.py` preprocesses every board + device pair (9,043) with the device's profile and the board header: 9,043 pass. Each picks the files the ported rules pick, and the 2,247 pairs CMake cannot build stop with `#error`.
- **Legacy names:** `lib_board` defines `MikroSDKDriver<module>` for each driver package CMake finds. They now follow `MSDK_CFG_USE_*` in `msdk_legacy_map.h` (contract `legacy_driver`); three EasyPIC v8 `board.h` files test `MikroSDKDriverCAN`.

Board findings:

16. **NECTO's setup build names an MCU-card folder that does not exist.** With `SDK_SETUP_BUILD`, the card folder is `mcu_cards/<card>/<MCU_NAME>`, but every card keeps `mcu_card.h` directly in `mcu_cards/<card>/`. The board headers use the existing file.
17. **The "generic board" fallbacks never run.** `string(TOLOWER ${X} ...)` and `if(${X} STREQUAL "")` fail when `X` is empty, because the argument disappears. So a card board with a device that has no card, or a DIP board with a device that has no DIP socket type, stops with a CMake error instead of falling back to `board_generic`. The board header stops with `#error` there too; whether these pairs should fall back to the generic board is a decision for Phase 4.
18. **102 shield boards have no shield in the database** (`_MSDK_SHIELD_` missing) while their `board.cmake` sets `SHIELD TRUE`, so CMake fails for every device on them (282 inputs). The board header takes the shield from `MSDK_CFG_SHIELD_HEADER` (NECTO or the user) and uses the database value as the default where there is one. Where NECTO gets the shield for these boards is not visible in the database.
19. **Four boards have no board folder** (`CEC1302_CLICKER`, `CEC1702_CLICKER`, `CLICKER_2_FOR_CEC1302`, `CLICKER_2_FOR_CEC1702`); their headers stop with `#error`. No device in `devices.json` uses them.
20. **The board glob depends on the working folder:** `file(GLOB_RECURSE ... ${dir}/board/include/boards *.cmake)` passes `*.cmake` as a second, relative expression. It works only because CMake resolves it against `bsp/board`.

## How to run

```sh
python msdk/tools/profile_gen/export_devices.py --db <necto_db.db>           # only when the database changes
python msdk/tools/profile_gen/oracle.py --cmake <cmake> --out <scratch> -j 16
python msdk/tools/profile_gen/check_rules.py --oracle <scratch>/oracle.json --strict
python msdk/tools/profile_gen/generate_profiles.py [--check]
python msdk/tests/config/check_profiles.py --cc clang --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tools/profile_gen/export_boards.py --db <necto_db.db>            # only when the database changes
python msdk/tools/profile_gen/board_oracle.py --cmake <cmake> --out <scratch> -j 16
python msdk/tools/profile_gen/check_boards.py --oracle <scratch>/board_oracle.json
python msdk/tools/profile_gen/generate_boards.py [--check]
python msdk/tests/config/check_board_headers.py --cc clang --cflags="-Wall -Wextra -Werror -Wundef"
```

CI runs all of these except the two exports (`.github/workflows/msdkChecks.yaml`; the oracles run in the `equivalence` job).
