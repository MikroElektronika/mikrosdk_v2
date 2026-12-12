# Phase 5 results: third-party code

**Status:** the group format, the file system (FatFs) and USB (TinyUSB) are done. Next: Ethernet MAC (CycloneTCP) and LVGL.

Branch `feature/header-config-2.21.2`. Findings continue the numbering of `PHASE4_RESULTS.md`.

## Optional groups

Third-party sources stay as their authors wrote them, so they cannot have a source guard, and the build must not compile them when they are not needed. Decision 1: they are optional groups in the file lists.

- **One file per group,** `msdk/manifest/groups/<group>.json`, shared by all targets. It names the module that needs it, the folders that hold third-party code, and its include folders and sources.
- **A manifest only lists the groups its target offers:** `"groups": ["file_system"]`.
- **The rule for NECTO:** when `MSDK_CFG_USE_<module>` is 1, add the group's `include_dirs` and `sources` after the manifest's. Otherwise add nothing.
- **Mixed groups:** MikroE's own sources in a group keep their guard. Only the sources under the group's `third_party` folders have none.

Two consequences:

- **The user must turn such a module on in NECTO** (Library Manager), not only in `msdk_user_config.h`: NECTO would not add the files, and the build stops with `file_system.h` not found.
- **No other module may turn a group's module on,** because NECTO would not see it. `check_manifests.py` enforces this.

The example project (`msdk/examples/phase0_ra4m2/CMakeLists.txt`) shows the rule in CMake, with `-DMSDK_MODULES=FILE_SYSTEM`.

## File system

### What was added

| Item | Where |
|---|---|
| Group format: `groups` in the manifest schema, a schema for groups | `msdk/manifest/schema.json`, `msdk/manifest/groups/schema.json` |
| Group `file_system`: 4 include folders, 7 sources (3 are FatFs), offered by all 14 targets | `msdk/manifest/groups/file_system.json`, `msdk/manifest/*.json` |
| Module `FILE_SYSTEM`: turns `PHYSICAL_DRIVE` (and with it `SPI` and `GPIO`) on; same minimum memory as the SD card | `msdk/contract/contract.json` |
| Source guards on MikroE's 4 file system sources | `middleware/filesystem/` |
| `check_manifests.py` checks groups; `check_targets.py` adds them and compares the file system | `msdk/tools/`, `msdk/tests/targets/` |
| 3 config tests (68 in all) | `msdk/tests/config/run_config_tests.py` |

The FatFs sources are not changed. FatFs's options stay in `middleware/filesystem/include/ffconf.h`, as today.

### Verification

- **Devices:** 141 sample devices across all 14 targets compile the same sources to the same code as today's CMake build, including the three FatFs sources. On 7 of them (PIC18 with USB) the program that includes every header hits the known clash of finding 24. The run over all devices is still to do (`HANDOFF.md`).
- **The checks notice mistakes.** `check_manifests.py` caught 18 of 18 broken manifests and groups. On a copy of the SDK, a source missing from the group, a wrong guard, a wrong `third_party` folder and a second `ffconf.h` found first each made `check_targets.py` fail.
- **Module combinations:** every source and a user file compile on STM32F407 with the file system alone, and together with LOG, the LCDs, SPI Ethernet or a TFT display.
- **Links with real MikroC.Core packages:** a program that mounts and formats a drive, and opens, writes, reads and closes a file and a folder, links on PIC32MX795F512L (XC32), PIC18F47K42 (XC8, 73 KB of flash and 2.7 KB of RAM) and R7FA4M2AD3CFP (Clang, 26 KB of code). On dsPIC30F4013 the build stops with the `#error` about too little memory. Nothing was run on hardware.

### Findings

24. **The file system headers do not compile together with `mcu.h` on PIC18 with USB (XC8), in both builds.** FatFs calls its folder type `DIR`. On these MCUs `mcu.h` (MikroC.Core) declares the `DIR` bit of the `USTAT` register as a global name. 24 supported MCUs with enough memory for the file system are affected: PIC18(L)F26J50, 26J53, 27J53, 46J50, 46J53 and 47J53, and PIC18F66J50, 66J55, 66J94, 67J50, 67J94, 86J50, 86J55, 86J94, 87J50, 87J94, 96J94 and 97J94. Today it fails when one file includes both the file system and the UART or LOG headers, as the SDK's own file system test does. In the new build `mikrosdk.h` includes all of them, so it fails whenever `FILE_SYSTEM` and `UART` are both on. The SDK sources compile. The fix belongs in MikroC.Core, whose `mcu.h` already renames other bits that clash with the SDK (see the open decision in `HANDOFF.md`). `check_targets.py` counts these devices and prints the number.
25. **The example project had an old board path (fixed).** `msdk/examples/phase0_ra4m2` still named the board header from before Phase 2 and did not build.
26. **The mikroC part of the file system is not mapped.** CMake defines `FILE_SYSTEM_PIC18_VECTOR_TABLE` for PIC18 with any compiler other than XC8, that is, mikroC. It belongs to the mikroC iteration.

## USB

### What was added

| Item | Where |
|---|---|
| Group `usb`: TinyUSB's folders and 29 sources, offered by the 6 targets that have USB MCUs (STM32, NXP, TIVA, GD32VF103, PIC32, PIC24) | `msdk/manifest/groups/usb.json` |
| Module `USB`: needs an MCU with a supported port, 10 KB of flash and 3 KB of RAM (today's limits), otherwise `#error` | `msdk/contract/contract.json` |
| `usb_hw.h`: one header that includes the MCU's own, named by the profile | `msdk/compat/usb_hw.h`, `MSDK_USB_HW_HEADER` in 1,455 profiles |
| `usb_dcd_pic.c`: picks between TinyUSB's two drivers for PIC32MX | `msdk/src/usb_dcd_pic.c`, `MSDK_USB_PIC32MX460_DRIVER` in 16 profiles |
| Source guards on `usb_isr_routines.c` and MikroE's default callbacks | `msdk/src/`, `thirdparty/usb/tinyusb/callbacks/` |
| `check_generated.py` compares the `usb_hw.h` folder and the TinyUSB drivers with CMake; `check_targets.py` compares all USB sources | `msdk/tools/profile_gen/`, `msdk/tests/targets/` |
| 4 config tests (72 in all) | `msdk/tests/config/run_config_tests.py` |

TinyUSB's library (`thirdparty/usb/tinyusb/lib`) is not changed. All its device drivers are in the group: each one checks the MCU itself and is empty for the others.

**What NECTO has to do:** add the group when `USB` is selected, and set `MSDK_CFG_MCU_CLOCK_MHZ`. Without it `usb_isr_routines.c` stops with `#error`.

### Verification

Only a small number of devices was run here. The full runs are in `HANDOFF.md`.

- **Same code as today's CMake build:** one device each of STM32F103RB, STM32H743ZI, STM32L432, TM4C123GH6PZ, MK64FN1M0VLL12, the RISC-V MCU card, PIC32MZ2048EFH144 and PIC24FJ256GB110 compiles the same sources to the same code, and so do R7FA4M2AD3CFP and PIC18F47K42, which have no USB module here. STM32F407ZG, TM4C129XNC, PIC32MX795F512L, PIC32MX460F512L and four GD32VF103 devices were identical before the last small changes to `usb_hw.h` and were not run again.
- **The profile's USB choices** (`check_generated.py`) were compared for all 2,832 MCUs: 2,817 were equal, and 15 STM32H7 MCUs failed only because the test had no `mcu.h`. After that fix and the later changes, only STM32H743ZI, STM32L432KC, GD32VF103VBT6, TM4C129XNC and PIC32MX460F512L were run again: equal.
- **Real MikroC.Core headers:** the USB sources, `mikrosdk.h` and the three programs in `tests/usb` compile for 53 STM32, 5 TIVA, 9 Kinetis, 15 GD32VF103, 10 PIC32 and 2 PIC24 devices. `mikrosdk.h` with USB and the file system, SPI Ethernet, LOG and the basic modules together compiles on STM32F407ZG, MK64FN1M0VLL12, PIC32MX795F512L, PIC24FJ256GB110 and the RISC-V MCU card.
- **Link:** `tests/usb/test_cdc_msc` links on PIC32MX795F512L (XC32, 49 KB of code, 18 KB of RAM) with the interrupt handler in its vector and the program's own callbacks.
- **The checks notice mistakes:** a driver missing from the group, a removed guard, a wrong `usb_hw.h` folder and the wrong PIC32MX driver were each caught.
- **Nothing was run on hardware.**

### Findings

27. **`usb_hw.h` of TIVA implementations 3 and 4 did not include `interrupts.h` (fixed).** They call `interrupt_enable()`. Implementations 1 and 2 already include it. The fix also applies to today's build.
28. **The RISC-V MCU card has its own crystal.** `usb_hw.h` of GD32VF103 assumes 8 MHz, and 25 MHz when CMake defines the name of this MCU card. Without it the USB clock would be wrong. The profile now says so (`MSDK_USB_HXTAL_HZ`), and a user with another crystal can set the value.
29. **TinyUSB's classes cannot be switched off one by one,** as today: `tusb_config.h` turns them all on except USBTMC and NCM. Only buffer sizes and similar options can be set in `msdk_user_config.h`. Making the classes optional would save flash and RAM.
