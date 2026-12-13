# Phase 5 results: third-party code

**Status:** the group format, the file system (FatFs), USB (TinyUSB), Ethernet (CycloneTCP) and LVGL are done. Only the full device runs are left (`HANDOFF.md`).

Branch `feature/header-config-2.21.2`. Findings continue the numbering of `PHASE4_RESULTS.md`.

## Optional groups

Third-party sources stay as their authors wrote them, so they cannot have a source guard, and the build must not compile them when they are not needed. Decision 1: they are optional groups in the file lists.

- **One file per group,** `msdk/manifest/groups/<group>.json`, shared by all targets. It names the module that needs it, the folders that hold third-party code, and its include folders and sources.
- **A manifest only lists the groups its target offers:** `"groups": ["file_system"]`.
- **The rule for NECTO:** when `MSDK_CFG_USE_<module>` is 1, add the group's `include_dirs` and `sources` after the manifest's. Otherwise add nothing. Several groups can belong to one module; add them all.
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
30. **TinyUSB's Kinetis and TIVA drivers need `__NOP()` (fixed).** MikroC.Core's `mcu.h` does not give it to them on these two vendors. GCC 14 stops with an error, which CMake lowers to a warning for TinyUSB. A program that calls `tud_remote_wakeup()` then fails to link, today as well. `msdk/compat/usb_hw.h` now defines it. Found during the Ethernet slice.

## Ethernet

This is the Ethernet module inside the MCU, with CycloneTCP. The SPI Ethernet chips were done in Phase 4.

### What was added

| Item | Where |
|---|---|
| Group `ethernet`: CycloneTCP's folders and 116 sources, and the wrapper of the MAC driver; offered by STM32, NXP, TIVA and PIC32 | `msdk/manifest/groups/ethernet.json` |
| Groups `ethernet_stm32`, `ethernet_nxp`, `ethernet_tiva`: the vendor files CycloneTCP needs. They belong to the same module | `msdk/manifest/groups/` |
| Module `ETH`: turns `LOG` on; today's memory limits, with a higher one for PIC32 (300 KB of flash, 48 KB of RAM), otherwise `#error` | `msdk/contract/contract.json` |
| Wrapper sources that include the one file the MCU needs: the MAC driver, ST's HAL files and TI's driver library | `msdk/src/eth_*.c` |
| `hw_eth.h`, `os_port_config.h`, `fsl_device_registers.h`: replace include folders and definitions that CMake picks per MCU | `msdk/compat/` |
| MAC driver, pin setup header, vendor names and the PHY chip of the MCU card | 460 profiles |
| PHY chip, and the pin setup header where the board wires the PHY differently | 18 board headers |
| `check_targets.py` compares all Ethernet sources with CMake | `msdk/tests/targets/` |
| 6 config tests (78 in all) | `msdk/tests/config/run_config_tests.py` |

CycloneTCP's sources are not changed.

**What NECTO has to do:** add *every* group of the manifest whose module is on. `ETH` has two groups on STM32, NXP and TIVA.

**What the application has to do, as today:**

- Include `hw_eth.h` in exactly one source file. It defines the function that sets up the Ethernet pins, so `mikrosdk.h` does not include it.
- Define a logger named `console` (`log_t console;`). CycloneTCP prints to it.
- On PIC32, define `uint32_t timeout;` and count it up every millisecond. The pin setup waits on it.

### Verification

Only a small number of devices was run here. The full runs are in `HANDOFF.md`.

- **Same code as today's CMake build:** one device each of STM32F107VC, STM32F207ZG, STM32F407ZG, STM32F746ZG, MK64FN1M0VDC12, MK60DN512VLQ10, MKV58F1M0VLQ24, TM4C129XNCZAD, PIC32MX795F512L and PIC32MZ2048EFH144 compiles the same sources to the same code.
- **Real MikroC.Core headers:** every Ethernet source and a user file compile for the same MCUs with GCC for ARM 14.2 and XC32, without extra flags.
- **Links:** a program with the TCP/IP stack, DHCP, IPv6 and the HTTP client links on PIC32MX795F512L with its real MikroC.Core. On STM32F107VC, STM32F407ZG, STM32F746ZG (also with the Mikromedia 7 board), MK64FN1M0VDC12 and TM4C129XNCZAD it was linked without MikroC.Core: no symbol is defined twice, and the only missing ones are MikroC.Core's clock functions.
- **Module combinations:** the same program links on the STM32F407ZG, MK64FN1M0VDC12 and TM4C129XNCZAD MCU cards with USB, the file system, the LCD and the basic modules on.
- **The checks notice mistakes:** on a copy of the SDK, the HAL file of another STM32 family, a source missing from the group, a wrong CycloneTCP setting and a wrong PHY chip each made `check_targets.py` fail.
- **Nothing was run on hardware.**

### Findings

31. **CycloneTCP only compiles after the packaging step.** It has structure fields named `code`, and the SDK defines `code` as empty for every compiler other than mikroC. The release workflow renames the fields to `_code` (`scripts/keyword_replace.py`). In the repository itself 5 files do not compile, in either build. The step must stay in the release workflow. The compile and link checks above were made on a copy with that step done.
32. **CycloneTCP is under the GPL, or a commercial licence from Oryx Embedded.** Today's build accepts the GPL terms for the user without saying so (`GPL_LICENSE_TERMS_ACCEPTED`), and the new one does the same. MikroE should decide whether that is right.
33. **Today NECTO's build offers Ethernet only with GCC for ARM and XC32.** The new build does not check the compiler. With Clang the sources compile on STM32F407ZG, but no program was linked.
34. **MK65 has no pin setup.** Its `hw_eth.h` is a placeholder, as today.
35. **CycloneTCP's options cannot be set in `msdk_user_config.h`,** as today. `net_config.h` defines them without `#ifndef`.

## LVGL

### What was added

| Item | Where |
|---|---|
| Group `lvgl`: LVGL 9.4.0 with the 459 sources CMake builds, offered by the ARM, PIC32, RISC-V and RX targets, as today | `msdk/manifest/groups/lvgl.json` |
| Module `LVGL`, header `lvgl.h`; `#error` on the other architectures | `msdk/contract/contract.json` |
| `lv_conf.h`: picks the heavy configuration with at least 512 KB of flash and 128 KB of RAM, otherwise the light one, as CMake does | `msdk/compat/lv_conf.h` |
| `MSDK_CFG_LVGL_CONF_HEADER`: names the project's own `lv_conf.h` | `msdk/compat/lv_conf.h` |
| `check_targets.py` compares LVGL with CMake | `msdk/tests/targets/` |
| 6 config tests (84 in all) | `msdk/tests/config/run_config_tests.py` |

LVGL's sources are not changed.

**What NECTO has to do:** today NECTO copies LVGL (8.3.5 or 9.4.0) into every LVGL project and builds it there. It can now do one of two things:

- **Turn the module `LVGL` on** and add the group. The project then uses the SDK's LVGL 9.4.0 and needs no copy.
- **Leave the module off** and keep adding the project's copy, for example for LVGL 8.3.5. `lvgl_common.h` works in both cases. NECTO then still chooses between the light and the heavy `lv_conf.h` itself.

NECTO changes `LV_USE_OS` in the copied `lv_conf.h` for FreeRTOS projects. With the module on, such a project needs its own `lv_conf.h`, named by `MSDK_CFG_LVGL_CONF_HEADER`.

### Verification

Only a small number of devices was run here. The full runs are in `HANDOFF.md`.

- **Same code as today's CMake build:** two STM32F407ZG devices, STM32F103RB (light configuration), PIC32MZ2048EFH144, GD32VF103VBT6, R5F526T8ADFL and R7FA4M2AD3CFP compile the same sources to the same code. So does PIC18F47K42, which has no LVGL.
- **One full LVGL comparison serves many devices.** LVGL depends only on the compiler flags and `lv_conf.h`. `check_targets.py` compares the list of sources and every setting of `lv_conf.h` on each device, and the 459 sources once for each combination of flags and settings. Otherwise the full run would take days.
- **Compilers:** all 459 sources and a file that includes `mikrosdk.h` compile with Clang (Cortex-M33), GCC for RISC-V and GCC for RX, and with GCC for ARM and XC32 in the links below.
- **Links:** an LVGL program links on PIC32MX795F512L with its real MikroC.Core (470 KB of flash, 72 KB of RAM, without optimization). `tests/lvgl/lvgl_button_grid` was linked without MikroC.Core on the STM32F407ZG and TM4C129XNCZAD MCU cards with a 5" display: only MikroC.Core's delay and clock functions are missing. On TM4C129XNCZAD it was also linked with USB, Ethernet, the file system, the LCD and the basic modules on, and with a project's own `lv_conf.h`.
- **The checks notice mistakes:** on a copy of the SDK, a source missing from the group, a wrong memory limit and `code` left empty each made `check_targets.py` fail.
- **Nothing was run on hardware.**

### Findings

36. **LVGL no longer needs the packaging step for `code`.** LVGL names variables `code`, which the SDK defines as empty. `lv_conf.h` now leaves the name alone for LVGL's own files, so the repository's LVGL compiles as it is. An application still must not name its own variables `code`, as today: event handlers copied from LVGL's documentation often do. The release step does no harm and is still needed for NECTO's copies and for CycloneTCP (finding 31).
37. **LVGL is large.** There is no minimum memory check, as today: LVGL's own heap is 64 KB in both configurations, so on smaller MCUs the linker reports that memory is full. A project can lower `LV_MEM_SIZE` in its own `lv_conf.h`.
38. **The LVGL test `lvgl_button` is disabled today** because it was written for LVGL 8 (`tests/lvgl/CMakeLists.txt`).
