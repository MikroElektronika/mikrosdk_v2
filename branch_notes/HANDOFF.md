# Handoff: header-configured mikroSDK build (Phases 0–5)

State as of 2026-12-12. Read this first, then `plan.md` (the plan; `analysis_prompt.md` is the request it answers) and `PHASE{0,1,2,3,4,5,6}_RESULTS.md` (what each phase did and found). Everything in `branch_notes/` is temporary: see `README.md` here.

## Goal in one paragraph

Stop building mikroSDK with CMake at NECTO setup time. Instead, macros in headers configure the SDK, and the SDK is compiled together with the user project. NECTO writes `config/msdk_necto_config.h`, and the user can override values in `config/msdk_user_config.h`, which takes precedence. A generated per-MCU profile header and a per-board header replace the regex logic in `cmake/utils.cmake`, the per-module `CMakeLists.txt` files and the 831 `board.cmake` files. Everything must stay compatible with MISRA C:2012.

## Branch

Since 2026-12-12 all the work is on one branch, `feature/header-config-2.21.2`, based on `mikrosdk-2.21.2-release`. Continue there. It holds the commits of Phases 0–3 and one commit per Phase 4 slice.

The older branches were based on `master`, which has 433 board files that the 2.21.2 release does not. So 180 board headers were regenerated here: 77 boards (AT-START, NuMaker and others) have no board folder in the release, and their headers stop with `#error`. After merging `master`, or moving to a newer release, run `generate_boards.py` again.

## Earlier branches and PRs (stacked drafts, replaced by the branch above)

| Phase | Branch | PR | Base | CI |
|---|---|---|---|---|
| Analysis report | (commit `6c42c9378`, part of the Phase 0 branch) | — | — | — |
| 0: spike (RA4M2, Clang) | `spike/phase0-header-config` | #882 | `feature/header-config` | passed |
| 1: infrastructure | `spike/phase1-infrastructure` | #883 | `spike/phase0-header-config` | passed |
| 2: profile + board generator | `spike/phase2-profile-generator` | #884 | `spike/phase1-infrastructure` | passed (including `equivalence`) |
| 3: `targets/` layer, STM32 | `spike/phase3-stm32` | #894 | `spike/phase2-profile-generator` | passed (including `targets`) |
| 3: `targets/` layer, NXP | `spike/phase3-nxp` | #895 | `spike/phase3-stm32` | see the PR |
| 3: `targets/` layer, TIVA | `spike/phase3-tiva` | #896 | `spike/phase3-nxp` | see the PR |
| 3: `targets/` layer, SAM | `spike/phase3-sam` | #897 | `spike/phase3-tiva` | see the PR |
| 3: `targets/` layer, Renesas RA | `spike/phase3-renesas` | #898 | `spike/phase3-sam` | see the PR |
| 3: `targets/` layer, Toshiba | `spike/phase3-toshiba` | #899 | `spike/phase3-renesas` | see the PR |
| 3: `targets/` layer, Nuvoton | `spike/phase3-nuvoton` | #900 | `spike/phase3-toshiba` | see the PR |
| 3: `targets/` layer, ADI | `spike/phase3-adi` | #901 | `spike/phase3-nuvoton` | see the PR |
| 3: `targets/` layer, PIC32 | `spike/phase3-pic32` | #902 | `spike/phase3-adi` | passed |
| 3: `targets/` layer, dsPIC/PIC24 | `spike/phase3-dspic` | #903 | `spike/phase3-pic32` | passed |
| 3: `targets/` layer, PIC18 | `spike/phase3-pic18` | #904 | `spike/phase3-dspic` | passed |
| 3: `targets/` layer, AVR | `spike/phase3-avr` | #905 | `spike/phase3-pic18` | passed |
| 3: `targets/` layer, RISC-V | `spike/phase3-riscv` | #906 | `spike/phase3-avr` | passed |
| 3: `targets/` layer, RX | `spike/phase3-rx` | #907 | `spike/phase3-riscv` | passed |
| 4: HAL and DRV | only on `feature/header-config-2.21.2` | none | — | — |
| 4: platform and LOG | only on `feature/header-config-2.21.2` | none | — | — |
| 4: display stack | only on `feature/header-config-2.21.2` | none | — | — |
| 4: LCD, GLCD, SD card, SPI Ethernet | only on `feature/header-config-2.21.2` | none | — | — |
| 4: board support | only on `feature/header-config-2.21.2` | none | — | — |
| 4: generated files | only on `feature/header-config-2.21.2` | none | — | — |
| 5: optional groups, file system (FatFs) | only on `feature/header-config-2.21.2` | none | — | — |
| 5: USB (TinyUSB) | only on `feature/header-config-2.21.2` | none | — | — |
| 5: Ethernet (CycloneTCP) | only on `feature/header-config-2.21.2` | none | — | — |
| 5: LVGL | only on `feature/header-config-2.21.2` | none | — | — |


## Machine-specific paths (home PC values; adjust)

| What | Home PC path | Used by |
|---|---|---|
| NECTO database (open **read-only**) | `C:\Users\PC\Downloads\database_live\necto_db.db` | `export_devices.py --db`, `export_boards.py --db` (only when the database changes) |
| CMake (3.18+) | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/CMake/bin/cmake.exe` | oracles, `check_targets.py --cmake` |
| Ninja | `C:/MikroElektronika/NECTOStudio/bin/ninja.exe` | `check_targets.py --ninja` |
| XC32 v4.35 | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/xc32/XC32/bin/xc32-gcc.exe` | `check_targets.py --manifest pic_32bit_pic32 --cc` |
| XC16 v2.10 | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/xc16/XC16/bin/xc16-gcc.exe` | `check_targets.py --manifest pic_16bit_dspic --cc` |
| XC8 v2.46 | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/xc8/XC8/bin/xc8-cc.exe` | `check_targets.py --manifest pic_8bit_pic18 --cc` |
| PIC18 NECTO setup (PIC18F47K42, XC8, EasyPIC v8) | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/setups/044aa47f-b1fe-42c5-a971-778afee30945` | PIC18 link test (MikroC.Core) |
| avr-gcc 5.4 (inside XC8 v2.46) | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/xc8/XC8/avr/bin/avr-gcc.exe` | `check_targets.py --manifest avr_8bit_avr --cc` |
| RISC-V GCC 10.2 | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/gcc/riscv/riscv32-unknown-elf-gcc/bin/riscv32-unknown-elf-gcc.exe` | `check_targets.py --manifest riscv_gigadevice --cc` |
| rx-elf-gcc 14.2 | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/gcc/rx/rx-elf-gcc/bin/rx-elf-gcc.exe` | `check_targets.py --manifest rx_renesas --cc` |
| dsPIC30 NECTO setup (dsPIC30F4013, XC16, EasyPIC v8 for dsPIC30) | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/setups/b13e96ae-538b-4dfb-818a-6daa172d7f24` | dsPIC link test (MikroC.Core) |
| PIC32 NECTO setup (PIC32MX795F512L, XC32, Fusion for PIC32 v8) | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/setups/01861621-d399-4d40-b393-12ba338db7bd` | PIC32 link test (MikroC.Core, linker script) |
| Clang with ARM backend | `C:/Users/PC/AppData/Local/MIKROE/NECTOStudio7/packages/compilers/clang/clang/bin/clang.exe` | config checks, `check_targets.py --cc` |
| NECTO source (read only, never modify) | `c:\git\github\necto_studio\` | reference for how NECTO builds today |
| Python | use `python`, not `python3` (Windows) | all tools |

The home PC has 8 cores and no STM32 MikroC.Core (only the RA4M2 GCC/Clang core), so STM32, NXP, TIVA and SAM cannot be linked there.

## How to run everything

```sh
# Phase 2: profiles and boards
python msdk/tools/profile_gen/export_devices.py --db <necto_db.db>           # only when the database changes
python msdk/tools/profile_gen/oracle.py --cmake <cmake> --out <scratch> -j 8
python msdk/tools/profile_gen/check_rules.py --oracle <scratch>/oracle.json --strict
python msdk/tools/profile_gen/generate_profiles.py [--check]
python msdk/tests/config/check_profiles.py --cc clang --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tools/profile_gen/export_boards.py --db <necto_db.db>            # only when the database changes
python msdk/tools/profile_gen/board_oracle.py --cmake <cmake> --out <scratch> -j 8
python msdk/tools/profile_gen/check_boards.py --oracle <scratch>/board_oracle.json
python msdk/tools/profile_gen/generate_boards.py [--check]
python msdk/tests/config/check_board_headers.py --cc clang --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tests/config/check_board_contents.py --cc clang --cflags="--target=arm-none-eabi"
python msdk/tools/gen_contract.py [--check]                                  # after editing msdk/contract/contract.json
python msdk/tests/config/run_config_tests.py --cc <clang> --cflags="--target=arm-none-eabi -Wall -Wextra -Werror -Wundef"

# Phase 3: converted targets
python msdk/tools/apply_source_guards.py [--check]
python msdk/tools/gen_pin_map_redirects.py [--check]
python msdk/tools/check_manifests.py
python msdk/tests/targets/check_targets.py --manifest arm_stm32|arm_nxp|arm_tiva|arm_sam|arm_renesas|arm_toshiba|arm_nuvoton|arm_adi --cc <clang> --cmake <cmake> --ninja <ninja> -j 8 [--out <scratch>/diff]
```

`check_targets.py` for STM32 takes about 10 s per device per core (about 30 minutes for all 1,291 STM32 devices on 8 cores). NXP (140 devices) takes about 2.5 minutes, TIVA (86) and SAM (132) about 1.5 each. PIC32 (403, `--manifest pic_32bit_pic32 --cc <xc32-gcc>`) takes about 17 minutes, dsPIC/PIC24 (921, `--manifest pic_16bit_dspic --cc <xc16-gcc>`) about 33, PIC18 (717, `--manifest pic_8bit_pic18 --cc <xc8-cc>`) about 20, AVR (202, `--manifest avr_8bit_avr --cc <avr-gcc>`) about 11. RISC-V (15, `--manifest riscv_gigadevice --cc <riscv32-unknown-elf-gcc>`) takes 20 seconds, RX (132, `--manifest rx_renesas --cc <rx-elf-gcc>`) about 4 minutes. Use `-k STM32F407` for a quick run.

## Where Phase 3 is

Done for STM32 (committed on `spike/phase3-stm32`, PR #894; see `PHASE3_RESULTS.md`):

- source guards on all 36 STM32 HAL_LL and STM32 core-port sources;
- generated pin-map redirects (`targets/arm/mikroe/stm32/include/msdk_compat/`);
- `msdk/manifest/arm_stm32.json`;
- `MSDK_CFG_TP_TSC2003`: the Phase 2 profiles wrongly baked in the "no TSC2003 touch panel" display setting; it became a NECTO option (since Phase 4: `MSDK_CFG_TP_TYPE`) and the profiles were regenerated;
- `msdk/tests/targets/check_targets.py`: for every device, the new build compiles the same `targets/` sources as today's real CMake configure, to the same preprocessed text or byte-identical objects;
- CI job `targets` (matrix over converted manifests).

Done for NXP Kinetis (committed on `spike/phase3-nxp`, PR #895): guards on 15 sources, `msdk/manifest/arm_nxp.json` (no pin-map redirects needed), `arm_nxp` added to the `targets` CI matrix; 140 of 140 devices identical.

Done for TI Tiva C (committed on `spike/phase3-tiva`, PR #896): guards on 13 sources, `msdk/manifest/arm_tiva.json` (no pin-map redirects needed), `arm_tiva` in the `targets` CI matrix; 86 of 86 devices identical. Finding 10: today's CMake build compiles Tiva I2C with the TM4C123 register layout on TM4C129 (harmless, unused fields).

Done for Microchip SAM (committed on `spike/phase3-sam`, PR #897): guards on 9 sources, `msdk/manifest/arm_sam.json` (no pin-map redirects needed), `arm_sam` in the `targets` CI matrix; 132 of 132 devices identical.

Done for Renesas RA, completing the Phase 0 slice (committed on `spike/phase3-renesas`, PR #898): guards on the remaining 13 sources (I2C, I3C, SPI, PWM, ADC, one-wire), SAU guard narrowed to UART/I2C, pin-map redirects for I2C/SPI/PWM/ADC, `msdk/manifest/arm_renesas.json` extended, `arm_renesas` in the `targets` CI matrix (2 shards); 668 of 668 devices identical, and the Phase 0 RA4M2 example still links at the same size. `apply_source_guards.py` now updates changed guards and `--check` reports them.

Done for Toshiba (committed on `spike/phase3-toshiba`, PR #899): guards on 10 sources, `msdk/manifest/arm_toshiba.json` (no pin-map redirects needed), `arm_toshiba` in the `targets` CI matrix; 26 of 26 devices identical.

Done for Nuvoton (committed on `spike/phase3-nuvoton`, PR #900): guards on 9 sources, `msdk/manifest/arm_nuvoton.json` (no pin-map redirects needed), `arm_nuvoton` in the `targets` CI matrix; 6 of 6 devices identical.

Done for Analog Devices (committed on `spike/phase3-adi`, PR #901): guards on 9 sources, `msdk/manifest/arm_adi.json` (no pin-map redirects needed), `arm_adi` in the `targets` CI matrix; 3 of 3 profiles (MAX32690) identical. Every ARM vendor is now converted.

Done for PIC32 (committed on `spike/phase3-pic32`, PR #902): guards on 17 sources, `msdk/manifest/pic_32bit_pic32.json`, `check_targets.py` picks the compiler per architecture (XC32 for PIC32), the stub MikroC.Core exports `OSC_KHZ`; 403 of 403 devices identical after fixing a typo in the PIC32 I2C CMake file (finding 12, decided: fix it); a GPIO + UART project links with XC32 and the real MikroC.Core. CI installs XC32 v6.00 (decided).

Done for dsPIC/PIC24 (committed on `spike/phase3-dspic`, PR #903): guards on 13 sources, `msdk/manifest/pic_16bit_dspic.json`, a redirect for the generated `hal_ll_core_macros.h`, XC16 in `check_targets.py`; 921 of 921 devices identical after fixing the ADC register layout on 15 PIC24FJ GB606/GB610 profiles (finding 14, decided: fix it); a GPIO + UART project links with XC16 and the real MikroC.Core. Not in CI (decided): run the check locally.

Done for PIC18 (committed on `spike/phase3-pic18`, PR #904): guards on 28 sources, `msdk/manifest/pic_8bit_pic18.json` (no redirects needed), XC8 in `check_targets.py`; 717 of 717 devices identical; a GPIO + UART project links with XC8 v2.46 and the real MikroC.Core. CI uses XC8 v4.00 with Microchip's device packs. Finding 15: the SDK's PIC18 code needs pointer casts before it can move to XC8 v4.

Done for AVR (committed on `spike/phase3-avr`, PR #905): guards on 16 sources, `msdk/manifest/avr_8bit_avr.json` (no redirects needed), avr-gcc in `check_targets.py`; 202 of 202 devices identical, also with mikroC's macros defined. NECTO supports AVR only with mikroC, so AVR projects cannot use the new build before the mikroC iteration (finding 19).

Done for RISC-V (committed on `spike/phase3-riscv`, PR #906): guards on 14 sources, `msdk/manifest/riscv_gigadevice.json` (no redirects needed), GCC or clang in `check_targets.py`; 15 of 15 devices identical with both. Not linked: no RISC-V MikroC.Core on the home PC.

Done for RX (committed on `spike/phase3-rx`, PR #907): guards on 12 sources, `msdk/manifest/rx_renesas.json` (no redirects needed), rx-elf-gcc in `check_targets.py`, with clang as a stand-in for CI; 132 of 132 devices identical with both. Not linked: no RX MikroC.Core on the home PC. Every architecture is now converted.

Not done: the AI-generated STM32 tree (decision 15); a link and size test on a real STM32, NXP, TIVA or SAM device (needs a core package).

## Where Phase 4 is

First slice, HAL and DRV: done (results in `PHASE4_RESULTS.md`). `check_targets.py` now covers these layers too, so full runs take longer than the Phase 3 times above.

Second slice, platform and LOG: done.

Third slice, display stack (`api/gl`, `api/tp`, `api/vtft`, the TFT and IPS components, display and touch drivers): done.

Fourth slice, LCD, GLCD, SD card and SPI Ethernet drivers: done. The file system, `hw_eth` and `hw_usb` need third-party code and wait for Phase 5.

Fifth slice, board support: done. Custom boards use `msdk/boards/CUSTOM_BOARD.h`.

Sixth slice, the files CMake generates: done. The USB and Ethernet files take their values from the MCU profile.

All Phase 4 slices are done. What is left of Phase 4 is the full device comparison below.

## Where Phase 5 is

First slice, the group format and the file system with FatFs: done (results in `PHASE5_RESULTS.md`). A module that needs third-party code has a file in `msdk/manifest/groups/`; NECTO adds its files when the module is on. `check_targets.py` compares the file system too.

Second slice, USB with TinyUSB (group `usb`): done. NECTO must add the group and set `MSDK_CFG_MCU_CLOCK_MHZ`. `check_targets.py` compares it too.

Third slice, Ethernet with CycloneTCP (module `ETH`, groups `ethernet` and `ethernet_<vendor>`): done. NECTO must add every group of the manifest whose module is on. The release step that renames `code` to `_code` in CycloneTCP must stay (finding 31). `check_targets.py` compares it too.

Fourth slice, LVGL (module and group `lvgl`): done. NECTO can turn the module on, or leave it off and keep copying LVGL into the project. `check_targets.py` compares it too.

All Phase 5 slices are done.

## Where Phase 6 is

First slice, the test programs: done (results in `PHASE6_RESULTS.md`). `msdk/tests/programs/check_programs.py` builds each program of `tests/` as a project does. A new program in `tests/` must also get a line in `msdk/tests/programs/programs.json`; `--catalogue` checks that. The migration guide is `msdk/MIGRATION.md`. Second slice, the size comparison: done. `msdk/tests/programs/compare_size.py` links each program against today's CMake libraries and against the new build's objects, as a static library and one by one. As a static library, no program is more than 2 % larger on the five devices run (ARM, PIC32, RISC-V, dsPIC); one by one, some are much larger (finding 45, decision 21). Not done: MISRA with the real configuration headers, hardware.

## Full device comparison (to do)

It proves that all converted layers together compile to the same code as today's CMake build, for all 4,742 device + package combinations. It was started on the home PC on 2026-12-12 (commit `0ab301e25`) and stopped on purpose, to run on the work PC. The LCD, GLCD, SD card and SPI Ethernet drivers, the file system, USB, Ethernet and LVGL were added after that, so run all 14 targets, including the four that had finished.

| Target | Devices | Result |
|---|---|---|
| `arm_adi` | 3 | identical |
| `arm_nuvoton` | 6 | identical |
| `arm_toshiba` | 26 | identical |
| `arm_tiva` | 86 | identical |
| `arm_sam` | 132 | to do (was running, no difference seen) |
| `arm_nxp` | 140 | to do |
| `riscv_gigadevice` | 15 | to do |
| `rx_renesas` | 132 | to do |
| `arm_renesas` | 668 | to do |
| `avr_8bit_avr` | 202 | to do |
| `pic_32bit_pic32` | 403 | to do |
| `pic_8bit_pic18` | 717 | to do |
| `pic_16bit_dspic` | 921 | to do |
| `arm_stm32` | 1,291 | to do |

Before the run: pull this branch, install the compilers listed under "Machine-specific paths" through NECTO, and set the four values at the top of the script. Run it in Git Bash from the repo root. Do not edit or switch the repo while it runs (use a separate `git worktree` if you need to work), and keep the PC from going to sleep.

```sh
P=C:/Users/<user>/AppData/Local/MIKROE/NECTOStudio7/packages   # NECTO packages
NINJA=C:/MikroElektronika/NECTOStudio/bin/ninja.exe
OUT=C:/msdk_compare                                            # outside the repo
JOBS=$(nproc)

mkdir -p "$OUT"
CL=$P/compilers/clang/clang/bin/clang.exe
run() {
  m=$1; cc=$2; shift 2
  python msdk/tests/targets/check_targets.py --manifest $m --cc "$cc" --cmake "$P/CMake/bin/cmake.exe" \
    --ninja "$NINJA" -j $JOBS --out "$OUT/diff_$m" "$@" > "$OUT/$m.log" 2>&1
  echo "$m: $(tail -1 "$OUT/$m.log")" | tee -a "$OUT/summary.txt"
}
for m in arm_adi arm_nuvoton arm_toshiba arm_tiva arm_sam arm_nxp arm_renesas arm_stm32; do run $m "$CL"; done
run riscv_gigadevice "$P/compilers/gcc/riscv/riscv32-unknown-elf-gcc/bin/riscv32-unknown-elf-gcc.exe"
run rx_renesas "$P/compilers/gcc/rx/rx-elf-gcc/bin/rx-elf-gcc.exe"
run avr_8bit_avr "$P/compilers/xc8/XC8/avr/bin/avr-gcc.exe" --define __MIKROC__ --define __MIKROC_AI__ --define __MIKROC_AI_FOR_AVR__
run pic_32bit_pic32 "$P/compilers/xc32/XC32/bin/xc32-gcc.exe"
run pic_8bit_pic18 "$P/compilers/xc8/XC8/bin/xc8-cc.exe"
run pic_16bit_dspic "$P/compilers/xc16/XC16/bin/xc16-gcc.exe"
```

Also compare the generated USB and Ethernet settings of all 2,832 MCUs. It should end with `0 differ`:

```sh
python msdk/tools/profile_gen/check_generated.py --cmake "$P/CMake/bin/cmake.exe" --cc "$CL" --cflags="--target=arm-none-eabi" --out "$OUT/generated"
```

On the home PC only a few devices per check are run; everything larger belongs on the work PC.

On the home PC (8 cores) the ARM targets took about 5 seconds per device, and the whole run was estimated at 7 to 9 hours. That was before USB, Ethernet and LVGL were added, so expect it to take longer.

It passes when all 14 lines of `summary.txt` end with `0 differ`. The PIC18 log also prints a number of devices with the known `DIR` clash (Phase 5 finding 24); that is expected. Then put the numbers in `PHASE4_RESULTS.md` (status and the two "Devices" lines under Verification) and delete this section. If a device differs, its log names the file and `diff_<target>/` holds the difference. Repeat one target alone with its `run` line, or a few devices with `-k <device>`.

## Next work

1. Run the full device comparison on the work PC (see "Full device comparison (to do)" below).
2. CI jobs that fail with HTTP 403 from `packages.microsoft.com` in `apt-get update` only need a rerun.
3. Phase 6: feed the real config headers to the MISRA workflow, run the programs on hardware. Run `compare_size.py` on more devices on the work PC.
4. Items already flagged for Phase 3:
   - move sources to `MSDK_WEAK` (92 conflicting `#define __weak` lines under `targets/`, Phase 1 finding 2);
   - fill the `"legacy": null` entries in the contract as each target is converted (Phase 1 finding 6).

## Decisions

### Made (2026-12-11)

- **2. Module enable defaults:** every module off by default; NECTO enables them from the Library Manager.
- **3. Repo size:** generated profiles and board headers stay committed.
- **4. File-list format:** JSON (`msdk/manifest/*.json`).
- **PIC32 I2C CMake typo (finding 12):** fix it in the CMake file, so both builds switch I2C module power as intended.
- **PIC32 in CI:** install Microchip's free XC32 for Linux in the `targets` job.
- **PIC24 GB606/GB610 ADC (finding 14, 2026-12-12):** fix the CMake pattern order, so both builds use the right registers.
- **dsPIC/PIC24 in CI (2026-12-12):** left out; XC16 for Linux would need an unattended licence acceptance.
- **Default ADC resolution on RX (Phase 4 finding 3, 2026-12-12):** 12-bit, in CMake and in the profiles.
- **Float conversion (Phase 4 finding 8, 2026-12-12):** the IEEE variant whenever the compiler is not mikroC, in both builds.
- **Display drivers on PIC18 with XC8 (Phase 4 finding 13, 2026-12-12):** define `Hi`, `Lo`, `min` and `max` for XC8 too, in both builds.
- **10. Generic board fallback (2026-12-12):** none. A card or DIP board with no matching device stops with `#error`, so a wrong board never gives wrong pins unnoticed.
- **1. Third-party libraries (2026-12-12):** optional groups in the file list (LVGL, TinyUSB, CycloneTCP, FatFs). NECTO adds a group when its `MSDK_CFG_USE_*` is on. The third-party sources stay unmodified.

### Waiting for you

#### From the analysis report (section 7)

5. **FLATTEN_ME:** keep as `MSDK_CFG_FLATTEN_LEVEL`, or remove in this major release. *Placeholder: kept.*
6. **mikroC fallback:** if mikroC can't do computed `#include`, NECTO adds the single per-MCU folder to the include path instead. Acceptable for the mikroC iteration?

#### From Phase 0

7. **`ring_buf8_pop()` assert:** it has never been compiled for any vendor (the `#if ( vendor != renesas )` compared undefined macros). Should it exist, and for which targets? *Placeholder: `MSDK_CFG_RING_ASSERT` default 0, i.e. today's behaviour.*
8. **`R7FA4M2AD3CFP` redefinition** (Phase 0 finding 4): MikroC.Core's `core_header.h` defines it empty, the legacy section defines it as 1. Fix in MikroC.Core (out of scope here, other team) or drop it from the profile's legacy section?

#### From Phase 2

9. **Shields for 102 boards:** their `board.cmake` needs a shield but the database has no `_MSDK_SHIELD_`, so today's CMake fails for every device on them. The board headers take it from a new `MSDK_CFG_SHIELD_HEADER`. NECTO has no shield setting. Where should the value come from?

   *Recommended: add `_MSDK_SHIELD_` to these boards in the NECTO database, then run `export_boards.py` and `generate_boards.py`.* 49 of the 102 have a board folder in the 2.21.2 release. Proposed values, from the board names and the connector names in their `board.h`; confirm the ones marked (?) with the hardware team:

   | Boards | `_MSDK_SHIELD_` |
   |---|---|
   | 19 Infineon / Cypress boards (`BOARD_CY8CKIT_*`, `BOARD_FM0_*`, `BOARD_FM4_*`, `BOARD_KIT_PSOC4_*`, `BOARD_KIT_XMC*`); none has a supported device yet | `shield_for_arduino_uno` |
   | `MIKROMEDIA_3_FOR_*` (12) | `shield_mikromedia_v8_3` |
   | `MIKROMEDIA_4_FOR_PIC32MZ_CAPACITIVE` | `shield_mikromedia_v8_4` |
   | `MIKROMEDIA_5_FOR_PIC32MZ_CAPACITIVE` | `shield_mikromedia_v8_5` |
   | `MIKROMEDIA_7_CAPACITIVE`, `_CAPACITIVE_FPI_BEZEL`, `_CAPACITIVE_FPI_FRAME`, `_RESISTIVE` | `shield_mikromedia_7_stm32` or `shield_mikromedia_v8_7` (?) |
   | `MIKROMEDIA_FOR_*` (10) | `shield_mikromedia` |
   | `MIKROMEDIA_PLUS_FOR_STM32`, `_STM32F7` | `shield_mikromedia_plus_stm32` |
11. **TIVA `__cortex_m4__`:** the legacy map now defines it on TIVA, which CMake never did, so `platform/trace` behaves differently there. Accept, or exclude TIVA in the legacy map?
12. **SiBRAIN STM32L4R5ZI card, 100/TQFP package:** no STM32 package config exists, so it is skipped (listed in `msdk/profiles/index.json`). Fix the database entry, or leave it skipped?

#### From Phase 3

14. **STM32 link test:** to link and size-compare a real STM32 project (as Phase 0 did for RA4M2), an STM32 GCC/Clang core package must be installed in NECTO (e.g. by creating an STM32F407 setup). Install one, or rely on the object comparison?
15. **AI-generated STM32 SDK:** 157 devices in the database (STM32G4 83, STM32G0 43, STM32L4 18, STM32C0 13) have `AI_GENERATED_SDK` in their `sdk_config`; the CMake build then uses `targets/arm/mikroe/ai_generated/stm32` (116 sources) instead of `targets/arm/mikroe/stm32`. Phase 2 left them out (`export_devices.py`), so they have no profiles and are not converted. Convert them as their own target (`arm_stm32_ai`: profile rules, guards, manifest, `check_targets`), or leave them out of the header-configured SDK for now?

#### From Phase 4

18. **FT5xx6 register map (finding 14):** FT5x16, FT5x26 and FT5x46 displays always get the FT5x06 map. Decided on 2026-12-12 to leave it for now: a fix changes how real displays behave, so it needs a test on hardware first.

#### From Phase 5

19. **`DIR` on PIC18 with USB (finding 24):** FatFs's `DIR` type clashes with a register bit in MikroC.Core's `mcu.h` on 24 MCUs, today and in the new build. *Recommended: rename the bit in `mcu.h`, where other clashing bits are already renamed. That is in MikroC.Core, so the core team has to do it.* Until then the file system and UART do not work together there.

#### From Phase 6

20. **UNI CLICKER `BUTTON_4` (finding 42):** the board header names `GPIO_PG4`, which not every MCU card has. Which connector pin is the button on? Needs the board's schematic.
21. **The SDK as a static library in the project (finding 45):** the plan has NECTO add the manifest's sources to the program. Linked that way, enabled modules the program does not call still pull in code from the compiler's library: +7 % to +134 % on some test programs. *Recommended: NECTO compiles the sources into a static library target of the project and links the program with it; the size is then today's.* `msdk/README.md` already says so as a recommendation.

#### Other PRs

13. When to turn the drafts (#882, #883, #884, and Phase 3) into ready-for-review, and whether to merge them into `feature/header-config` one by one or as a stack.

## Rules for working on this

- Never modify the NECTO repo; reading it is fine.
- Open the database read-only.
- Ask rather than assume on important decisions.
- MikroC.Core (mcu.h, delays.h, startup, linker scripts, compiler flags) and the mikroC compiler are out of scope.
- Everything goes on the one branch, `feature/header-config-2.21.2`. Open no PR unless explicitly asked.
- The working notes (this file, the plan, the prompt and the phase reports) live in `branch_notes/` on the branch. Delete the folder before merging anywhere (`branch_notes/README.md`).
- Commit and push only when explicitly asked. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`; PR bodies end with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`.
- Never commit `sdk_restructure_analysis_prompt.md` (it stays local, untracked).
- On Windows, heredoc-based Python edits broke on escapes and CRLF; use a proper editor/Edit tool for multi-line source changes.
