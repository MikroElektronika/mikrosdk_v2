# Phase 3 results: `targets/` layer

Phase 3 converts the `targets/` layer (HAL_LL and the per-architecture core) to the header-configured build, one vendor at a time, in the order STM32 → other ARM vendors → PIC32 → dsPIC/PIC24 → PIC18 → AVR → RISC-V → RX. Each conversion adds source guards, pin-map redirects and a manifest, and proves for every device of that vendor that the new build compiles the same sources to the same code as today's CMake build.

**Status:** every architecture is converted: all 4,742 device + package combinations that have a profile. STM32, NXP, TIVA, SAM, Renesas RA, Toshiba, Nuvoton and ADI are done (every ARM vendor), and PIC32, dsPIC/PIC24, PIC18, AVR, RISC-V and RX. AVR needs the mikroC iteration before NECTO can use it (finding 19), and the AI-generated STM32 tree is not converted (finding 11).

| Target | Manifest | Devices | Result |
|---|---|---|---|
| STM32 (ARM) | `msdk/manifest/arm_stm32.json` | 1,291 | ✅ all identical |
| NXP Kinetis (ARM) | `msdk/manifest/arm_nxp.json` | 140 | ✅ all identical |
| TI Tiva C (ARM) | `msdk/manifest/arm_tiva.json` | 86 | ✅ all identical |
| Microchip SAM E70/S70/V7x (ARM) | `msdk/manifest/arm_sam.json` | 132 | ✅ all identical |
| Renesas RA (ARM), completed | `msdk/manifest/arm_renesas.json` | 668 | ✅ all identical |
| Toshiba TXZ+ (ARM) | `msdk/manifest/arm_toshiba.json` | 26 | ✅ all identical |
| Nuvoton M2354 (ARM) | `msdk/manifest/arm_nuvoton.json` | 6 | ✅ all identical |
| Analog Devices MAX32690 (ARM) | `msdk/manifest/arm_adi.json` | 3 | ✅ all identical |
| Microchip PIC32MX/MZ (MIPS) | `msdk/manifest/pic_32bit_pic32.json` | 403 | ✅ all identical (after fixing a CMake typo, finding 12) |
| Microchip dsPIC30/dsPIC33/PIC24 (16-bit) | `msdk/manifest/pic_16bit_dspic.json` | 921 | ✅ all identical (after fixing an ADC register layout bug, finding 14) |
| Microchip PIC18 (8-bit) | `msdk/manifest/pic_8bit_pic18.json` | 717 | ✅ all identical |
| Microchip AVR (8-bit) | `msdk/manifest/avr_8bit_avr.json` | 202 | ✅ all identical, checked with avr-gcc; not usable in NECTO before the mikroC iteration (finding 19) |
| GigaDevice GD32VF103 (RISC-V) | `msdk/manifest/riscv_gigadevice.json` | 15 | ✅ all identical |
| Renesas RX26T (RXv3) | `msdk/manifest/rx_renesas.json` | 132 | ✅ all identical |

Decisions this phase builds on (2026-12-11): modules default to off, generated profiles and board headers stay committed, manifests are JSON.

## What was added (STM32)

| Item | Where |
|---|---|
| Source guards on every STM32 HAL_LL source (GPIO, UART, I2C, SPI, PWM, ADC, CAN, DMA, RTC, one-wire) and the STM32 core ports (m0, m3, m4, m7): 36 files | `msdk/tools/apply_source_guards.py` (conditions), the sources under `targets/arm/mikroe/stm32/src/` and `targets/arm/mikroe/core/src/stm32/` |
| Pin-map redirects (UART, I2C, SPI, PWM, ADC), generated; the Phase 0 Renesas redirect is now generated too | `msdk/tools/gen_pin_map_redirects.py` → `targets/arm/mikroe/<vendor>/include/msdk_compat/` |
| File list: 23 include folders, 43 sources | `msdk/manifest/arm_stm32.json` |
| Contract: `MSDK_CFG_TP_TSC2003` (finding 1) | `msdk/contract/contract.json`, generated headers, profiles regenerated (4,727 changed) |
| Target equivalence check, against a reference CMake project that configures today's `targets/` CMake files | `msdk/tests/targets/check_targets.py`, `msdk/tests/targets/reference/` |
| CI: redirect `--check` in `checks`; new `targets` job (matrix of converted manifests) | `.github/workflows/msdkChecks.yaml` |
| Config tests for the touch-panel option (31 tests now) | `msdk/tests/config/run_config_tests.py` |

The STM32 manifest also lists the upper layers already converted in Phase 0 (HAL and DRV for GPIO and UART, ring buffer), so a GPIO/UART project can be built. The other HAL and DRV libraries have toolchain-dependent CMake definitions (`TOOLCHAIN_ID_ONE_WIRE_SPECIFICS`, `API_EXISTS`, the MikroC RTC variant) and belong to Phase 4.

Sources keep testing the legacy macro names (`STM32F4xx`, `__hal_ll_gpio_subset_1__`, ...), which the profile's legacy section and `msdk_legacy_map.h` provide. Renaming them to `MSDK_*` is only possible once the CMake build is gone, because the CMake build still compiles the same files with `-D` flags.

## What was added (NXP)

| Item | Where |
|---|---|
| Source guards on every NXP HAL_LL source and the NXP core ports (m4, m7): 15 files | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/nxp/src/` and `targets/arm/mikroe/core/src/nxp/` |
| File list: 27 include folders, 23 sources. NXP has one pin-map folder per module, so its folders go straight on the include path and no redirects are needed | `msdk/manifest/arm_nxp.json` |
| CI: `arm_nxp` in the `targets` job; the matrix now lists a shard count per manifest | `.github/workflows/msdkChecks.yaml` |

## What was added (TIVA)

| Item | Where |
|---|---|
| Source guards on every Tiva HAL_LL source and the Tiva core port (m4): 13 files. RTC has two implementations (1 for TM4C129, 2 for TM4C123[137BG]); every other module has one | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/tiva/src/` and `targets/arm/mikroe/core/src/tiva/` |
| File list: 27 include folders, 21 sources. Each module has a single pin-map variant, so its `implementation_1` folder goes straight on the include path and no redirects are needed | `msdk/manifest/arm_tiva.json` |
| CI: `arm_tiva` in the `targets` job | `.github/workflows/msdkChecks.yaml` |

## What was added (SAM)

| Item | Where |
|---|---|
| Source guards on every SAM HAL_LL source and the SAM core port (m7): 9 files. Every module, one-wire included, has one implementation in an `implementations/implementation_1` folder, chosen by `MSDK_IMPL_<MODULE>` | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/sam/src/` and `targets/arm/mikroe/core/src/sam/` |
| File list: 24 include folders, 17 sources. The single `implementation_1` folders (GPIO constants, one-wire header, pin maps) go straight on the include path; no redirects are needed. SAM has no CAN, DMA or RTC sources | `msdk/manifest/arm_sam.json` |
| CI: `arm_sam` in the `targets` job | `.github/workflows/msdkChecks.yaml` |

## What was added (Renesas RA)

Phase 0 converted the core ports, GPIO, UART, SCI and SAU. This completes the vendor.

| Item | Where |
|---|---|
| Source guards on the remaining 13 sources: I2C (3 implementations), I3C, SPI (3), PWM (2), ADC (3), one-wire. I3C has no CMake file of its own: the I2C library compiles it on every RA except RA0, so it follows `MSDK_CFG_USE_I2C` and `MSDK_IMPL_I3C` | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/renesas/src/` |
| SAU guard narrowed: only RA0 UART and I2C use the serial array unit, so it no longer follows `MSDK_CFG_USE_SPI` | same |
| Pin-map redirects for I2C, SPI, PWM and ADC (two variants each; RA0 uses variant 2) | `msdk/tools/gen_pin_map_redirects.py`, `targets/arm/mikroe/renesas/include/msdk_compat/` |
| File list extended from the Phase 0 slice: 22 include folders, 34 sources | `msdk/manifest/arm_renesas.json` |
| `apply_source_guards.py` now rewrites a guard whose condition changed, and `--check` reports it (before, only missing guards were found) | `msdk/tools/apply_source_guards.py` |
| CI: `arm_renesas` in the `targets` job, 2 shards | `.github/workflows/msdkChecks.yaml` |

## What was added (Toshiba)

| Item | Where |
|---|---|
| Source guards on every Toshiba HAL_LL source and the Toshiba core port (m4): 10 files. I2C has two implementations (1 for TMPM4K, 2 for TMPM4L); every other module has one | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/toshiba/src/` and `targets/arm/mikroe/core/src/toshiba/` |
| File list: 23 include folders, 18 sources. One pin-map variant per module, so the `implementation_1` folders go straight on the include path; no redirects are needed. Toshiba has no CAN, DMA or RTC sources | `msdk/manifest/arm_toshiba.json` |
| CI: `arm_toshiba` in the `targets` job | `.github/workflows/msdkChecks.yaml` |

## What was added (Nuvoton)

| Item | Where |
|---|---|
| Source guards on every Nuvoton HAL_LL source and the Nuvoton core port (m23): 9 files. One implementation per module | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/nuvoton/src/` and `targets/arm/mikroe/core/src/nuvoton/` |
| File list: 23 include folders, 17 sources; one pin-map variant per module, no redirects. No CAN, DMA or RTC sources | `msdk/manifest/arm_nuvoton.json` |
| CI: `arm_nuvoton` in the `targets` job | `.github/workflows/msdkChecks.yaml` |

## What was added (ADI)

| Item | Where |
|---|---|
| Source guards on every ADI HAL_LL source and the ADI core port (m4): 9 files. One implementation per module | `msdk/tools/apply_source_guards.py`, sources under `targets/arm/mikroe/adi/src/` and `targets/arm/mikroe/core/src/adi/` |
| File list: 23 include folders, 17 sources; one pin-map variant per module, no redirects. No CAN, DMA or RTC sources | `msdk/manifest/arm_adi.json` |
| CI: `arm_adi` in the `targets` job | `.github/workflows/msdkChecks.yaml` |

## What was added (PIC32)

The first architecture other than ARM.

| Item | Where |
|---|---|
| Source guards on 17 sources: PIC32 core (2 implementations), errata, GPIO (implementation + subimplementation), PPS, UART, I2C, SPI, PWM, ADC (1 for PIC32MX, 2 for PIC32MZ), CAN, DMA, RTC, one-wire. GPIO and PPS (pin muxing) follow the vendor. Errata: CMake always builds it, but only I2C calls it (a PIC32MZ EC I2C stop workaround), so it follows `MSDK_CFG_USE_I2C` | `msdk/tools/apply_source_guards.py`, sources under `targets/pic_32bit/mikroe/` |
| File list: 24 include folders, 23 sources. The per-MCU PPS connection header (about 190 folders) is reached through the Phase 1 redirect `msdk/compat/hal_ll_pps_connection_defs.h` and the profile's `MSDK_PPS_CONNECTION_DEFS_HEADER`; no pin-map redirects are needed | `msdk/manifest/pic_32bit_pic32.json` |
| `check_targets.py` takes the toolchain from the manifest's architecture: clang for `arm_*`, Microchip XC32 for `pic_32bit_*` (new `reference/toolchain-xc32.cmake`, NECTO's XC32 flags). The stub MikroC.Core now also exports `OSC_KHZ`, as the real package does (`INTERFACE_COMPILE_DEFINITIONS`); the PIC32 clock macros need it | `msdk/tests/targets/` |
| CMake typo fixed in the PIC32 I2C library (finding 12), and the Phase 2 rule that copied it | `targets/pic_32bit/mikroe/pic32/src/i2c/CMakeLists.txt`, `msdk/tools/profile_gen/rules/pic32.py` |
| CI: `pic_32bit_pic32` in the `targets` job, 4 shards, with Microchip's free XC32 v6.00 for Linux (downloaded, SHA-256 checked, cached). XC32 v5 and newer ship without PIC32MX/MZ device files, so CI also downloads Microchip's device packs (PIC32MX, PIC32MZ-EC, PIC32MZ-EF; Apache 2.0) and passes them with `check_targets.py --dfp`. Three MCUs with a trailing B (bootloader variants, e.g. PIC32MX270F256DB) are not in the packs and use the base device. Each check compares both builds with the same compiler, so the version need not match NECTO's (v4.35) | `.github/workflows/msdkChecks.yaml` |

## What was added (dsPIC/PIC24)

| Item | Where |
|---|---|
| Source guards on 13 sources: dsPIC core (2 implementations; every device uses 1), GPIO (implementation + subimplementation), PPS, UART, I2C, SPI, PWM, ADC, CAN, one-wire. GPIO and PPS (pin muxing) follow the vendor | `msdk/tools/apply_source_guards.py`, sources under `targets/pic_16bit/mikroe/` |
| File list: 22 include folders, 19 sources. No pin-map redirects are needed | `msdk/manifest/pic_16bit_dspic.json` |
| Redirect for the dsPIC core's `hal_ll_core_macros.h`. CMake rewrites that file in the source tree at every configure, with UART interrupt bits and registers that depend on the device. The profiles already define these macros, so the redirect only checks that they are there | `targets/pic_16bit/mikroe/core/include/msdk_compat/hal_ll_core_macros.h` |
| `check_targets.py`: Microchip XC16 for `pic_16bit_*` (new `reference/toolchain-xc16.cmake`, NECTO's XC16 flags). The reference build writes `hal_ll_core_macros.h` into its own build folder, so parallel runs do not overwrite each other or the source tree. The stub MikroC.Core also exports `FOSC_PER_CYC`, as the real dsPIC package does | `msdk/tests/targets/` |
| ADC register layout fixed on PIC24FJ128/256/512 GB606/GB610 (finding 14), in the CMake file and the Phase 2 rule that copied it; 15 profiles regenerated | `targets/pic_16bit/mikroe/dspic/src/adc/CMakeLists.txt`, `msdk/tools/profile_gen/rules/dspic.py`, `msdk/profiles/pic_16bit/dspic/` |
| Not in CI (decided 2026-12-12): XC16 for Linux comes only as an installer, and running it unattended would accept Microchip's licence agreement. Run the check locally after changing dsPIC/PIC24 files | — |

## What was added (PIC18)

| Item | Where |
|---|---|
| Source guards on 28 sources: PIC18 core (2 implementations), GPIO (implementation + 2 subimplementations), PPS, UART (2), I2C (2), SPI (2), PWM (2), ADC (5 implementations, 9 files), CAN, DMA (2), one-wire. GPIO and PPS (pin muxing) follow the vendor | `msdk/tools/apply_source_guards.py`, sources under `targets/pic_8bit/mikroe/` |
| File list: 23 include folders, 34 sources. No pin-map redirects are needed. `bsp/generic/include` is on the include path because the SPI driver includes `generic_pointer.h` | `msdk/manifest/pic_8bit_pic18.json` |
| `check_targets.py`: Microchip XC8 for `pic_8bit_*` (new `reference/toolchain-xc8.cmake`). XC8 has no `-isystem` and no `-P`, so the check uses `-I` and removes the line markers itself | `msdk/tests/targets/` |
| CI: `pic_8bit_pic18` in the `targets` job, 4 shards, with Microchip's XC8 v4.00 for Linux (a plain archive, no installer; SHA-256 checked, cached). XC8 v4 ships without PIC18 device files, so CI also downloads four device packs (PIC18F-J, PIC18F-K, PIC18F-Q, PIC18Fxxxx; Apache 2.0), as for PIC32 | `.github/workflows/msdkChecks.yaml` |

## What was added (AVR)

| Item | Where |
|---|---|
| Source guards on 16 sources: AVR core (2 implementations), GPIO (implementation + subimplementation), UART (2), I2C (3), SPI, PWM (3), ADC (2), one-wire. AVR has no CAN, DMA or RTC sources | `msdk/tools/apply_source_guards.py`, sources under `targets/avr_8bit/mikroe/` |
| File list: 19 include folders, 22 sources. No pin-map redirects are needed | `msdk/manifest/avr_8bit_avr.json` |
| `check_targets.py`: avr-gcc for `avr_8bit_*` (new `reference/toolchain-gcc-avr.cmake`), standing in for mikroC, the only compiler NECTO offers for AVR. A new `--define` option adds a macro to both builds, so the code that mikroC's macros select is compared too | `msdk/tests/targets/` |
| CI: `avr_8bit_avr` in the `targets` job, with Ubuntu's `gcc-avr` and mikroC's macros | `.github/workflows/msdkChecks.yaml` |

## What was added (RISC-V)

| Item | Where |
|---|---|
| Source guards on 14 sources: RISC-V core (2 implementations; every device uses 1) and the Bumblebee core port, GPIO (2 files), UART, I2C, SPI, PWM, ADC, CAN, DMA, RTC, one-wire. One implementation per module | `msdk/tools/apply_source_guards.py`, sources under `targets/riscv/mikroe/` |
| File list: 27 include folders, 20 sources. Each module has a single pin-map variant, so its `implementation_1` folder goes straight on the include path and no redirects are needed | `msdk/manifest/riscv_gigadevice.json` |
| `check_targets.py`: GCC or clang for `riscv_*` (new `reference/toolchain-riscv.cmake`, NECTO's RISC-V flags). The stub MikroC.Core also has `rcu_typedef.h`, which the real RISC-V core package provides | `msdk/tests/targets/` |
| CI: `riscv_gigadevice` in the `targets` job, with Ubuntu's clang and picolibc's RISC-V headers | `.github/workflows/msdkChecks.yaml` |

## What was added (RX)

| Item | Where |
|---|---|
| Source guards on 12 sources: RX core and its core port, GPIO (2 files), SCI, UART, I2C, I3C, SPI, PWM, ADC, one-wire. One implementation per module. As on Renesas RA, SCI is compiled when UART, I2C or SPI is on, and I3C follows `MSDK_CFG_USE_I2C` | `msdk/tools/apply_source_guards.py`, sources under `targets/rx/mikroe/` |
| File list: 25 include folders, 18 sources. Each module has a single pin-map variant, so no redirects are needed. RX has no CAN, DMA or RTC sources | `msdk/manifest/rx_renesas.json` |
| `check_targets.py`: rx-elf-gcc for `rx_*` (new `reference/toolchain-rx.cmake`). Clang with the ARM backend can stand in for it, because the RX sources test no compiler macros | `msdk/tests/targets/` |
| CI: `rx_renesas` in the `targets` job, with the ARM clang as the stand-in | `.github/workflows/msdkChecks.yaml` |

## How the check works

For every device whose profile names the manifest, `check_targets.py` builds two versions of the `targets/` layer:

- **Reference.** `msdk/tests/targets/reference/` is a small CMake project that runs today's `platform/ring`, `hal/interface` and `targets/` CMake files with the SDK's own `cmake/utils.cmake`, with the device's NECTO inputs from `devices.json`. CMake writes `compile_commands.json`: the exact sources, `-D` flags and include folders of today's build. Nothing is compiled by CMake. (A full SDK configure also needs a board, a display and other NECTO inputs that do not affect `targets/`.)
- **New.** The manifest's include folders and sources, plus a `config/` folder that selects the device's profile and switches on every module the profile says the MCU has.

Then, per device:

1. **Selection.** The manifest sources whose guard is on must be exactly the `targets/` sources the reference compiles.
2. **Code.** Each of those sources is preprocessed (`-E -P`) in both builds. It passes if the text is identical, or identical apart from the order of top-level lines (the new build includes `<stdint.h>` first). Otherwise both builds compile it at `-Os` and `-O0`, and the object files must be byte-identical.

The second criterion is needed because some `-D` flags that CMake gives to one library become global in the new build (finding 2): a source may then see a declaration it does not use. That cannot change its code, and the object comparison proves it did not.

MikroC.Core is replaced in both builds by empty stub headers (`core_header.h`, `delays.h`, `mcu.h`). The comparison is about what the SDK selects and compiles, not the core package.

## Verification

| Check | Result |
|---|---|
| STM32: selection and code, every device + package (`check_targets.py --manifest arm_stm32`) | ✅ 1,291 of 1,291 devices: the same sources, and of 16,160 source comparisons 2,582 preprocess identically, 5,164 identically apart from line order, 8,414 to byte-identical objects (finding 2). 52 minutes on 8 cores; CI splits it over 4 runners. Same result in CI (Ubuntu clang, newlib headers). |
| NXP: selection and code, every device + package (`check_targets.py --manifest arm_nxp`) | ✅ 140 of 140 devices: the same sources, and of 1,697 source comparisons 756 preprocess identically and 941 identically apart from line order; no object comparison was needed. 2.5 minutes on 8 cores. A deliberately wrong UART guard (`MSDK_IMPL_UART == 2` on implementation 1) is caught on MK64FN1M0VLL12. |
| TIVA: selection and code, every device + package (`check_targets.py --manifest arm_tiva`) | ✅ 86 of 86 devices: the same sources, and of 1,103 source comparisons 516 preprocess identically, 555 identically apart from line order and 32 to byte-identical objects (finding 10). 1.5 minutes on 8 cores. A deliberately wrong RTC guard (`MSDK_IMPL_RTC == 2` on implementation 1) is caught on TM4C1294NCPDT. |
| SAM: selection and code, every device + package (`check_targets.py --manifest arm_sam`) | ✅ 132 of 132 devices: the same sources, and of 1,320 source comparisons 660 preprocess identically and 660 identically apart from line order; no object comparison was needed. 1.5 minutes on 8 cores. A deliberately wrong GPIO port guard (`MSDK_IMPL_GPIO == 2`) is caught on the ATSAME70Q21 devices. |
| Renesas RA: selection and code, every device + package (`check_targets.py --manifest arm_renesas`) | ✅ 668 of 668 devices: the same sources, and of 7,961 source comparisons 1,336 preprocess identically and 6,625 identically apart from line order; no object comparison was needed. A wrong I3C guard and a swapped PWM pin-map redirect are both caught on R7FA4M2AD3CFP. |
| Toshiba: selection and code, every device + package (`check_targets.py --manifest arm_toshiba`) | ✅ 26 of 26 devices: the same sources, and of 260 source comparisons 52 preprocess identically and 208 identically apart from line order; no object comparison was needed. A wrong I2C guard (implementation 2 enabled for TMPM4K) is caught on TMPM4KNFYAFG. |
| Nuvoton: selection and code, every device + package (`check_targets.py --manifest arm_nuvoton`) | ✅ 6 of 6 devices: the same sources, and of 60 source comparisons 12 preprocess identically and 48 identically apart from line order. A wrong GPIO port guard is caught on all 6. |
| ADI: selection and code, every device + package (`check_targets.py --manifest arm_adi`) | ✅ 3 of 3 profiles (all MAX32690): the same sources, and of 30 source comparisons 6 preprocess identically and 24 identically apart from line order. A wrong UART guard is caught on all 3. |
| PIC32: selection and code, every device + package (`check_targets.py --manifest pic_32bit_pic32`, XC32 v4.35) | ✅ 403 of 403 devices: the same sources, and of 5,753 source comparisons 806 preprocess identically and 4,947 identically apart from line order. 17 minutes on 8 cores. Swapping the two ADC guards is caught both ways (PIC32MX795F512L, PIC32MZ2048EFH144). |
| PIC32: Phase 0-style project (GPIO + UART, Fusion for PIC32 v8, PIC32MX795F512L) built from the manifest with XC32 v4.35 and the real MikroC.Core of a NECTO setup | ✅ Compiles and links: text 13,717, data 372, bss 500 (the free XC32 ignores `-Os`). Not size-compared: the setup's prebuilt SDK is release 2.13.1, not this tree. |
| PIC32 rules (Phase 2) after the typo fix: `oracle.py -k PIC32` + `check_rules.py --strict` | ✅ 403 identical; profiles unchanged (`generate_profiles.py --check`). |
| dsPIC/PIC24: selection and code, every device + package (`check_targets.py --manifest pic_16bit_dspic`, XC16 v2.10) | ✅ 921 of 921 devices: the same sources, and of 10,220 source comparisons 1,842 preprocess identically and 8,378 identically apart from line order. 33 minutes on 8 cores. A wrong PWM guard and a wrong UART interrupt bit in a profile are both caught on dsPIC30F4013. |
| dsPIC/PIC24: Phase 0-style project (GPIO + UART, EasyPIC v8 for dsPIC30, dsPIC30F4013) built from the manifest with XC16 v2.10 and the real MikroC.Core of a NECTO setup | ✅ Compiles and links: 7,716 bytes of program memory (15%), 670 bytes of data (32%), free XC16. Not run on hardware and not size-compared: the setup's prebuilt SDK is release 2.13.0. |
| dsPIC/PIC24 rules (Phase 2) after the ADC fix: `oracle.py` + `check_rules.py --strict` | ✅ 921 identical; only `OFFSET` changed, in 15 profiles. |
| PIC18: selection and code, every device + package (`check_targets.py --manifest pic_8bit_pic18`, XC8 v2.46, the version NECTO uses) | ✅ 717 of 717 devices: the same sources, and of 8,049 source comparisons 2,151 preprocess identically and 5,898 identically apart from line order; no object comparison was needed. 20 minutes on 8 cores. A wrong ADC guard and a wrong SPI speed value in a profile are both caught on PIC18F45K50 and PIC18F45K22. |
| PIC18: the same with XC8 v4.00 and the device packs (the CI combination, run on Windows) | ✅ 717 of 717 devices, with the same counts as v2.46. 17 minutes on 8 cores. |
| PIC18: Phase 0-style project (GPIO + UART, EasyPIC v8, PIC18F47K42) built from the manifest with XC8 v2.46 and the real MikroC.Core of a NECTO setup | ✅ Compiles and links: 25,564 bytes of program memory (19.5%), 616 bytes of data (7.5%), without optimisation. Not run on hardware and not size-compared: the setup's prebuilt SDK is release 2.13.1. |
| AVR: selection and code, every device + package (`check_targets.py --manifest avr_8bit_avr`, avr-gcc 5.4 from XC8 v2.46) | ✅ 202 of 202 devices: the same sources, and of 1,818 source comparisons 404 preprocess identically and 1,414 identically apart from line order; no object comparison was needed. A wrong I2C guard and a wrong SPI register in a profile are both caught on ATXMEGA128A1U and ATMEGA328PB. |
| AVR: the same with mikroC's macros (`--define __MIKROC__ --define __MIKROC_AI__ --define __MIKROC_AI_FOR_AVR__`) | ✅ 202 of 202 devices, with the same counts. 11 minutes on 8 cores. |
| AVR: link test | Not possible: there is no AVR project without mikroC. |
| RISC-V: selection and code, every device + package (`check_targets.py --manifest riscv_gigadevice`), with both compilers NECTO offers: GCC 10.2 and Clang 18 | ✅ 15 of 15 devices with each: the same sources, and of 195 source comparisons 105 preprocess identically and 90 identically apart from line order; no object comparison was needed. 20 seconds. A wrong DMA guard and a wrong MCU definitions header in a profile are both caught on GD32VF103VBT6. |
| RISC-V: every source of the manifest compiled for GD32VF103VBT6 with GCC 10.2, all modules on, stub MikroC.Core | ✅ 20 of 20 compile. Not linked: this PC has no RISC-V MikroC.Core. |
| RX: selection and code, every device + package (`check_targets.py --manifest rx_renesas`), with rx-elf-gcc 14.2 and with Clang 18 as the stand-in | ✅ 132 of 132 devices with each: the same sources, and of 1,584 source comparisons 396 preprocess identically and 1,188 identically apart from line order; no object comparison was needed. 4 minutes on 8 cores. A wrong SCI guard and a wrong MCU definitions header in a profile are both caught on R5F526T8ADFL. |
| RX: every source of the manifest compiled for R5F526T8ADFL with rx-elf-gcc 14.2, all modules on, stub MikroC.Core | ✅ 18 of 18 compile, with the options of finding 21. Not linked: this PC has no RX MikroC.Core. |
| Renesas RA: Phase 0 example (RA4M2, Clang, linked) with the extended file list | ✅ Builds and links; `-Os` size unchanged from Phase 0 (text 9,446, data 375, bss 1,516): the added modules are off and cost nothing. |
| The check detects mistakes (deliberately wrong guard, wrong pin-map redirect) | ✅ UART guard asking for implementation 2: "reference compiles …/uart/implementation_1/hal_ll_uart.c, the new build does not". PWM pin-map redirect with variants swapped: "object code differs (-Os)". Files restored afterwards. |
| Config tests | 31 of 31 pass |
| Generated headers, guards, redirects, manifests, profiles: `--check` | clean |

Locally the check runs with NECTO's Clang 18 (LLVM Embedded Toolchain for Arm). CI runs it with Ubuntu's clang and newlib headers.

## Findings

1. **The profiles baked in a display setting (Phase 2 bug, fixed).** Every vendor's I2C CMake file defines `__TFT_RESISTIVE_TSC2003__` or `__TFT_NON_TSC2003__` from NECTO's display selection (`_MSDK_TFT_TP_`), not from the MCU. The oracle ran without a display, so all 4,727 profiles with I2C carried `__TFT_NON_TSC2003__`, and a setup with a TSC2003 touch panel would have lost the I2C delays the panel needs. The value is now the NECTO option `MSDK_CFG_TP_TSC2003` (default 0); `msdk_legacy_map.h` defines the matching legacy name, and the profiles no longer contain either. (Phase 4 replaced the option with `MSDK_CFG_TP_TYPE`.)
2. **Per-library definitions become global.** CMake defines `__hal_ll_gpio_subset_N__` only for the GPIO library and `MACRO_USAGE_<X>` only for library X; the new build defines them for every file. In STM32 this only adds an unused `hal_ll_gpio_base_handle_t` typedef to the other modules' files (objects byte-identical). Each vendor's check shows whether this stays harmless.
3. **Generic macro names in STM32 profiles.** The DMA CMake file defines `IMPL_2` (STM32F0x0, STM32L0) or `IMPL_3` (STM32L4R/S, STM32G, STM32H). They are global in the new build, through the profile's legacy section, and could clash with user code. They go away when the DMA source tests an `MSDK_*` value instead, after the CMake build is removed.
4. **`find_mcu_header_path()` drops earlier definitions.** It sets the caller's list to the family names only (`STM32F407xx`, `STM32F40x`, `STM32F4xx`), discarding what was appended before the call: the `find_cortex()` result in every STM32 module, the MCU name in ADC and GPIO, `MACRO_USAGE_GPIO` in GPIO and `MACRO_USAGE_RTC` in RTC. The core library supplies the cortex and vendor names anyway, and nothing tests the lost names, so this has no effect today; the profiles reproduce what CMake actually passes.
5. **Junk include folders in the STM32 PWM library.** `src/tim/CMakeLists.txt` uses `::` as a comment inside `target_include_directories`, so CMake adds the folders `::`, `BEGIN`, `TIM` and `END`. They do not exist and change nothing.
6. **Dead file.** `targets/arm/mikroe/core/src/hal_ll_core.c` is never compiled by any CMake file. It is left out of the manifests.
7. **The STM32 core port follows the MCU name, not the core.** CMake picks `m0/m3/m4/m7` from the 6th character of the MCU name. For all 1,291 STM32 profiles this matches the database core, so the guards use `MSDK_MCU_CORE_*`.
8. **No STM32 MikroC.Core on the development machine.** Only the RA4M2 GCC/Clang core is installed, so STM32 was not linked or size-compared as RA4M2 was in Phase 0. The object comparison covers the SDK code; a link test needs an STM32 core package (NECTO setup) and is a follow-up. The same holds for NXP.
9. **NXP's per-module definitions are harmless when global.** The NXP CMake files give single modules extra definitions (`HAL_LL_RCC_CLOCK_OUTPUT`, `I2C_MASTER_CHIP_SELECT`, `UART_STOP_BIT_NUMBER_SELECT`, `__mk__`/`__mkv__`, `__MKX_CHIPS__` for CAN only, `MKV5xHSADC`, `MK8xLPUART`, ...). In the new build they come from the profile's legacy section for every file; no NXP source changes even its preprocessed text because of it.
10. **Today's Tiva I2C build uses the TM4C123 register layout on TM4C129.** The Tiva GPIO CMake file defines the first 7 characters of the MCU name (`TM4C129` or `TM4C123`) for GPIO and every library that links GPIO (SPI, PWM, one-wire), but not for I2C. `hal_ll_i2c_master.c` tests `#ifdef TM4C129` to choose the last fields of its register struct (`mblen`, `mbcnt` versus `mcr2`), so the CMake build gets the TM4C123 layout on all 32 TM4C129 devices. The new build defines `TM4C129` for every file and gets the TM4C129 layout. The fields are at the end of the struct and unused, so the objects are byte-identical; the new build is the correct one.
11. **The AI-generated STM32 tree is not converted.** `targets/arm/mikroe/ai_generated/stm32` (116 sources) replaces the STM32 tree when a device's `sdk_config` has `AI_GENERATED_SDK`; 157 database devices (STM32G4, G0, L4, C0) do. Phase 2 left them out, so they have no profiles. Whether to convert them is decision 15 in `HANDOFF.md`.

12. **Typo in today's PIC32 I2C CMake file.** `list(APPEND "HAL_LL_PERIPHERAL_MODULE_DISABLE")` names no list, so it does nothing: the I2C library never got the define, while GPIO, SPI, ADC and PPS do on the same 182 MCUs (PIC32MX1xx-5xx with peripheral module disable, all PIC32MZ). `hal_ll_i2c_master.c` uses it to switch the I2C module's power on at init and off at close. The new build defines it for every file, so the first run differed on exactly those 182 devices. Fixed in the CMake file (decided 2026-12-11), so both builds now switch I2C module power as the code intends. The I2C file compiles cleanly with it; it is not yet tested on hardware.
13. **MikroC.Core exports compile definitions.** The real package passes `OSC_KHZ`, `__LANGUAGE_C__`, `MikroCCoreVersion` and `PREINIT_SUPPORTED` to every user through `INTERFACE_COMPILE_DEFINITIONS`, not through a header. The PIC32 clock macro `Get_Fosc_kHz()` needs `OSC_KHZ`. A NECTO project that links MikroC.Core gets them unchanged; the test stub now exports `OSC_KHZ`.
14. **Wrong ADC register layout on PIC24FJ128/256/512 GB606/GB610 in today's CMake build.** The ADC CMake file tests the pattern for older parts before the `G[AB]6[01][06]` one, and it also matches these names. They got `OFFSET=15` without `GB610`, which puts `AD1CON1` at 0x732, a result buffer. Microchip's linker scripts have it at 0x746 (`ADC1BUF0` + 26 words), which is what `OFFSET=25` gives, and the 1024K parts already had it. The ADC cannot have worked on these 15 device + package combinations. Fixed by testing the specific pattern first (decided 2026-12-12). Not yet tested on hardware.
15. **The SDK's PIC18 code does not compile with XC8 v4 as it is.** `targets/pic_8bit/mikroe/common/include/hal_ll_bit_control.h` (lines 79, 96 and 112) assigns integers to pointers without a cast. XC8 v2.46 accepts this; XC8 v4.00 reports an error. This is the same in both builds. It does not affect NECTO today, which uses v2.46, and it does not affect the CI check, which only preprocesses. It needs explicit casts before a move to XC8 v4. Not changed here.
16. **`#pragma optimize` in the PIC18 UART drivers does nothing under XC8** (open question from Phase 1, finding 4). XC8 v4.00 warns that the pragma is unknown, and v2.46 generates the same code with and without it. It stays unguarded; whether it matters to mikroC is for the mikroC iteration.
17. **PIC18 projects must call `preinit()`.** On parts with vectored interrupts (PIC18F47K42), the interrupt handlers link only if the configuration bit `MVECEN` is off. MikroC.Core sets it in the object file that holds `preinit()`, so without that call XC8 reports that `UART_IRQHandler` "does not service any interrupt sources". The `main()` NECTO generates already calls it.
18. **Unused macro.** The PIC18 DMA CMake file defines `HAL_LL_DMA_GPR_END_ADDRESS`, but no source uses it. The profiles reproduce it.
19. **AVR works only with mikroC, so the new build cannot be used for it yet.** In the NECTO database, all 202 AVR device + package combinations support mikroC for AVR and nothing else. The sources depend on it: on ATMEGA328PB and ATXMEGA128A1U, avr-gcc rejects every source the devices use except the GPIO port file, mostly because of mikroC's `asm` syntax and `->` on structs. This conversion makes the AVR sources ready, and the checks show that the selection and the preprocessed code match today's build. It has not been compiled with mikroC. AVR projects can move to the new build in the mikroC iteration, once mikroC is shown to handle the computed `#include` (decision 6 in `HANDOFF.md`).
20. **The `targets/` check does not cover `HAL_LL_ADC_RESOLUTION_CMAKE` on RISC-V.** It only sets the enum constant `HAL_LL_ADC_RESOLUTION_DEFAULT`, which no RISC-V `targets/` source reads, so a wrong value gives the same objects here. The Phase 2 rules check compares the value itself with CMake's. The matching DRV value (`ANALOG_IN_RESOLUTION_CMAKE`) is used in `drv_analog_in.c`, so the Phase 4 check has to cover it (it does: `PHASE4_RESULTS.md`, finding 5).
21. **RX code needs three warning options with rx-elf-gcc 14.** GCC 14 treats integer/pointer conversions, incompatible pointer types and implicit declarations as errors. Conversions and pointer types fail in UART, I2C, SPI, PWM, ADC and the UART HAL, so a build needs at least `-Wno-int-conversion -Wno-incompatible-pointer-types`. The implicit declarations seen here come from the empty stub `delays.h`, so the third option (`-Wno-implicit-function-declaration`) may only be needed in the test. Both builds behave the same. NECTO's RX flags are not on this PC, so whether it already passes these options is not confirmed.

## How to run

```sh
python msdk/tools/apply_source_guards.py --check
python msdk/tools/gen_pin_map_redirects.py --check
python msdk/tools/check_manifests.py
python msdk/tests/targets/check_targets.py --manifest arm_stm32 \
    --cc <clang> --cmake <cmake> --ninja <ninja> [--sysroot <arm-none-eabi headers>] \
    [-k TEXT] [-j N] [--out DIR [--keep]]
python msdk/tests/targets/check_targets.py --manifest pic_32bit_pic32 --cc <xc32-gcc> --cmake <cmake> --ninja <ninja> \
    [--dfp <folder with unpacked device packs>]   # needed for XC32 v5 and newer
python msdk/tests/targets/check_targets.py --manifest pic_16bit_dspic --cc <xc16-gcc> --cmake <cmake> --ninja <ninja>
python msdk/tests/targets/check_targets.py --manifest pic_8bit_pic18 --cc <xc8-cc> --cmake <cmake> --ninja <ninja> \
    [--dfp <folder with unpacked device packs>]   # needed for XC8 v4 and newer
python msdk/tests/targets/check_targets.py --manifest avr_8bit_avr --cc <avr-gcc> --cmake <cmake> --ninja <ninja> \
    [--define __MIKROC__ --define __MIKROC_AI__ --define __MIKROC_AI_FOR_AVR__]   # compare the code mikroC would see
python msdk/tests/targets/check_targets.py --manifest riscv_gigadevice --cc <riscv32-unknown-elf-gcc> --cmake <cmake> --ninja <ninja>
python msdk/tests/targets/check_targets.py --manifest rx_renesas --cc <rx-elf-gcc> --cmake <cmake> --ninja <ninja>
```

For `arm_*` manifests `--cc` must be a clang with the ARM backend; for `pic_32bit_*` it is Microchip's `xc32-gcc` (NECTO: `packages/compilers/xc32/XC32/bin/xc32-gcc.exe`), for `pic_16bit_*` `xc16-gcc` (`packages/compilers/xc16/XC16/bin/xc16-gcc.exe`), for `pic_8bit_*` `xc8-cc` (`packages/compilers/xc8/XC8/bin/xc8-cc.exe`), and for `avr_8bit_*` any `avr-gcc` with avr-libc (`packages/compilers/xc8/XC8/avr/bin/avr-gcc.exe`). For `riscv_*` it is RISC-V GCC (`packages/compilers/gcc/riscv/riscv32-unknown-elf-gcc/bin/riscv32-unknown-elf-gcc.exe`), or a clang with the RISC-V backend plus `--sysroot` (the GCC package's `riscv-none-embed` folder, or `/usr/lib/picolibc/riscv64-unknown-elf` on Debian/Ubuntu). For `rx_*` it is `rx-elf-gcc` (`packages/compilers/gcc/rx/rx-elf-gcc/bin/rx-elf-gcc.exe`), or the clang used for `arm_*`. NECTO's clang (`packages/compilers/clang/clang/bin/clang.exe`) needs no `--sysroot`; on Debian/Ubuntu use `--sysroot /usr/lib/arm-none-eabi` (package `libnewlib-arm-none-eabi`). With `--out`, the differing sources are written there as `.diff` files.

To convert the next vendor:

1. Add its sources and conditions to `msdk/tools/apply_source_guards.py`, then run it.
2. Add its pin-map folders to `msdk/tools/gen_pin_map_redirects.py`, then run it.
3. Write `msdk/manifest/<arch>_<vendor>.json` and run `msdk/tools/check_manifests.py`.
4. Run `check_targets.py --manifest <arch>_<vendor>` until every device passes.
5. Add the manifest to the `targets` job matrix in `.github/workflows/msdkChecks.yaml`.

A new architecture also needs its compiler in `TOOLCHAINS` in `check_targets.py`, a `reference/toolchain-*.cmake` file, and the compiler in the CI job.
