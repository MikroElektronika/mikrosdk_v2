# Phase 5 results: third-party code

**Status:** the group format and the file system (FatFs) are done. Next: USB (TinyUSB), Ethernet MAC (CycloneTCP) and LVGL.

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
