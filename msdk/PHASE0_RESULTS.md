# Phase 0 results: header-configured mikroSDK spike

**Verdict:** the approach works. A project built from source, configured only by headers and a static file list, produces the same code as today's CMake-built SDK. The old CMake build keeps working alongside it.

The plan is in `sdk_restructure_analysis_report.md`. The contract is in `msdk/README.md`.

## What was built

| Item | Where |
|---|---|
| Config chain, defaults, checks, compiler ID | `msdk/include/` |
| Main header | `msdk/include/mikrosdk.h` |
| Redirects replacing per-MCU include folders and the generated `flatten_me.h` | `msdk/compat/`, `targets/arm/mikroe/renesas/include/msdk_compat/` |
| MCU profile (hand-written, generator format) | `msdk/profiles/arm/renesas/R7FA4M2AD3CFP.h` |
| Static file list | `msdk/manifest/arm_renesas.json` (16 include folders, 21 sources) |
| Source guards (4 lines per file) | 21 files: ARM core, Renesas GPIO/UART/SCI/SAU, HAL/DRV GPIO and UART, ring buffer |
| Old CMake build kept working | `cmake/utils.cmake`: `MSDK_LEGACY_CMAKE_BUILD=1` + `msdk/include` on each SDK library |
| Example project (what NECTO will generate) | `msdk/examples/phase0_ra4m2/` |
| Tools | `msdk/tools/apply_source_guards.py`, `msdk/tools/compare_preprocessed.py` |

**Target:** R7FA4M2AD3CFP (Clicker 4 for RA4M2) with NECTO's Clang 18. The plan named STM32F407ZG with GCC ARM, but GCC ARM and an STM32F4 GCC core package are not installed on the development machine. RA4M2 with Clang had everything installed, including a NECTO setup to compare against.

## Results

| Check | Result |
|---|---|
| New build: configure, compile, link | ✅ No SDK CMake; `main.c` + 21 SDK sources + MikroC.Core |
| Old CMake build after the changes | ✅ Configures and builds the same libraries |
| Preprocessed output, every source both builds compile (12 files) | ✅ Identical. 9 of 12 differ only in declaration order, because `<stdint.h>` is now included earlier. |
| Sources not used by this MCU (9 variants) | ✅ Compile to empty objects (0 symbols, 0 bytes) |
| Firmware size, Debug (`-O0`) | text 13,814 vs 13,818 bytes, data and bss equal |
| Firmware size, `-Os` | ✅ Identical: text 9,446, data 375, bss 1,516 |
| Linked symbols, `-Os` | ✅ The same 243 symbols with the same sizes. Only function order differs (object files instead of archives), so the images are not byte-identical. |
| User value overrides NECTO value and profile value | ✅ |
| Invalid configuration (`MSDK_CFG_USE_CAN` on RA4M2, UART without ring buffer) | ✅ Clear `#error` |
| Computed `#include`, relative redirects, `#ifndef` chain on Clang, XC8, XC16, XC32 | ✅ All pass; `msdk_compiler.h` identifies each correctly |
| Same test through mikroC's preprocessor (MCPP 2.7.2) | ✅ Passes. Preprocessor only; the full mikroC pipeline is still untested. |

The reference for all comparisons is this repository's current SDK, built with its own CMake for the same MCU, flags and MikroC.Core.

## Findings

### Need a decision

1. **`ring.c` assert.** `#if ( vendor != renesas )` compared two macros that are never defined when `ring.c` is compiled, so it was always false and the assert in `ring_buf8_pop()` has never been compiled, for any vendor. The new build defines `renesas` globally, which would have switched the assert on for Renesas, the one case the comment excludes. Today's behaviour is kept with `MSDK_CFG_RING_ASSERT` (default 0). Decide whether the assert should exist, and for which targets.

### Bugs in today's CMake build

2. **Junk defines.** `find_cortex()` mishandles its list argument. Every Renesas HAL_LL library is compiled with the junk defines `PARENT_SCOPE` and `__cortex_not_supported__`. Harmless today, but it shows how fragile string-built define lists are.
3. **Duplicate compiles.** `hal_ll_sci.c` is compiled three times, into the I2C, SPI and UART libraries, each time with different `MACRO_USAGE_*` defines and pin-map include folders. The new build compiles it once.
4. **Incompatible macro redefinition.** MikroC.Core's `core_header.h` defines `R7FA4M2AD3CFP` as empty, while CMake passes `-DR7FA4M2AD3CFP` (= 1). That is an incompatible redefinition, which clang only warns about. It exists in both builds and needs fixing in MikroC.Core or in the profile's legacy section.
5. **Undefined macro in `#if`.** The generated `flatten_me.h` leaves `FLATTEN_ME_LEVEL` undefined while sources test `#if (FLATTEN_ME_LEVEL < FLATTEN_ME_LEVEL_LOW)` (MISRA C:2012 Rule 20.9). The static replacement always defines it.
6. **Configure writes into the source tree.** It writes generated files into the repository and sets `git update-index --assume-unchanged` on three TinyUSB files every time it runs. The new model removes both.

### Design adjustments made during the spike

7. **Per-MCU headers include each other by bare name across folders.** For example, `mcu_definitions.h` includes `mcu_reg_addresses.h`, which lives elsewhere. Two redirect headers in `msdk/compat/` resolve this through paths in the profile, so none of the ~3,600 per-MCU folders need changes.
8. **Profiles live in `msdk/profiles/<arch>/<vendor>/`, not next to `mcu_definitions.h`.** This keeps generated files in one place, and the profile has to name paths in two folders anyway.
9. **Low-level GPIO is compiled whenever the vendor matches**, not only with `MSDK_CFG_USE_GPIO`. UART (and I2C, SPI, PWM) call into it for pin muxing. `--gc-sections` removes what is unused.
10. **The C startup is inside `lib_core.a`** (Renesas RA). NECTO's project helper only adds assembly startup files. The example project takes a startup file only when the core ships an assembly one.
11. **The old CMake build is kept working** (`MSDK_LEGACY_CMAKE_BUILD`), so the SDK can keep shipping during the 6–8 month migration. This wasn't in the plan.
12. **Repository fix.** `.gitignore` ignored every `flatten_me.h`. An exception now keeps `msdk/compat/flatten_me.h` tracked.

### For the NECTO team

13. **Contract.** NECTO will generate `config/msdk_necto_config.h` (contract in `msdk/README.md`), create `config/msdk_user_config.h` once, add `config/` plus the manifest's folders and sources to the project, and keep MikroC.Core and the flags, with `--gc-sections` required.
14. **Manifest key.** The database should store the manifest name (HAL_LL target, e.g. `arm_renesas`) and the profile path per MCU, so NECTO needs no MCU logic.
15. **Stale setups.** Existing setups hold SDK binaries from the version they were created with: the RA4M2 setup here is SDK 2.17.9 and lacks macros the current SDK defines (`RA4`, `RA4M2`). Compiling from source removes that class of mismatch.

## How the checks were run

1. **Reference build.** The current SDK built with its CMake and a toolchain file equivalent to NECTO's Clang template (`MCU_NAME=R7FA4M2AD3CFP`, `CORE_NAME=M33EF`, same flags, same MikroC.Core).
2. **Equivalence.** `python msdk/tools/compare_preprocessed.py <reference>/compile_commands.json <new>/compile_commands.json <out>`.
3. **Size.** The same application linked against the reference build's static libraries and the setup's `lib_core.a`, compared with `llvm-size` and `llvm-nm -S`.
4. **Compilers.** A small project using the real `msdk/include` chain, compiled with `clang`, `xc32-gcc -mprocessor=32MX795F512L`, `xc16-gcc -mcpu=30F4013` and `xc8-cc -mcpu=18F47K42 -std=c99`, and preprocessed with mikroC's `mcpp.exe`.

## Not covered by Phase 0

- **Other targets and compilers:** any vendor other than Renesas RA, any module other than GPIO/UART, and GCC ARM, RISC-V and RX builds.
- **Profile generator:** the regex port is Phase 2.
- **Board headers:** only one, by computed include.
- **Third-party libraries.**
- **A MISRA tool run:** cppcheck isn't installed on the development machine.
- **Hardware:** the image was built but not flashed to a board.
