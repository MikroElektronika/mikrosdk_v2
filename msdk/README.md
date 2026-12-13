# mikroSDK header configuration (`msdk/`)

**Status:** Phase 6 — the test programs of `tests/` build with the new SDK, and are no more than 2 % larger than with today's SDK when the SDK is a static library in the project (`branch_notes/PHASE6_RESULTS.md`); [MIGRATION.md](MIGRATION.md) tells how to move a project. Phase 4 — the HAL and DRV layers are converted for every target (`branch_notes/PHASE4_RESULTS.md`); so are platform, LOG, the display stack, and the LCD, GLCD, SD card and SPI Ethernet drivers; so are board support and the files CMake generates. Phase 5 (third-party code, `branch_notes/PHASE5_RESULTS.md`): done (the optional groups, the file system, USB, Ethernet and LVGL). Phase 3: the `targets/` layer is converted for every architecture: STM32, NXP Kinetis, TI Tiva C, Microchip SAM, Renesas RA, Toshiba, Nuvoton and Analog Devices, i.e. every ARM vendor, and PIC32, dsPIC/PIC24, PIC18, AVR, RISC-V and RX (core and every HAL_LL module, `manifest/arm_stm32.json`, `manifest/arm_nxp.json`, `manifest/arm_tiva.json`, `manifest/arm_sam.json`, `manifest/arm_renesas.json`, `manifest/arm_toshiba.json`, `manifest/arm_nuvoton.json`, `manifest/arm_adi.json`, `manifest/pic_32bit_pic32.json`, `manifest/pic_16bit_dspic.json`, `manifest/pic_8bit_pic18.json`, `manifest/avr_8bit_avr.json`, `manifest/riscv_gigadevice.json`, `manifest/rx_renesas.json`), proven to compile the same sources to the same code as today's CMake build for every device of those vendors (`branch_notes/PHASE3_RESULTS.md`). Earlier: generated profiles for every device with SDK support (4,742) and headers for every board (860), proven equal to today's CMake choices (Phase 2); Renesas RA4M2 (GPIO, UART) works end to end with Clang ARM (Phase 0).

This folder holds what lets a project compile mikroSDK from source, configured by C headers instead of a CMake build of the SDK. NECTO stops building and installing the SDK per setup. Instead, it generates one config header and adds a fixed list of SDK files to the project.

MikroC.Core (core headers, `lib_core`, startup, linker script, compiler flags) is unchanged and stays an external package.

## Folder layout

| Path | Contents |
|---|---|
| `contract/contract.json` | **The contract:** every architecture, vendor, core, module and option, with its legacy names. The single source of truth for the generated headers below. |
| `include/mikrosdk.h` | The only SDK header a project includes. *Generated.* |
| `include/msdk_config.h` | The configuration chain (include order below). |
| `include/msdk_defaults.h` | A default for every configuration macro. *Generated.* |
| `include/msdk_config_check.h` | `#error` on invalid, inconsistent or unsupported configuration. *Generated.* |
| `include/msdk_compiler.h` | `MSDK_COMPILER_*` identification, `MSDK_WEAK`, `MSDK_NOP()`. |
| `include/msdk_legacy_map.h` | **Transitional.** Maps `MSDK_*` to the macro names today's sources test. *Generated.* |
| `compat/` | Redirect headers that replace the per-MCU and board include folders (`mcu_definitions.h`, `board.h`, `mcu_card.h`, `shield.h`, ...), the headers CMake picks by display or option (`tp.h`, `lvgl_common.h`, `log.h`), and fixed versions of the files CMake generates (`flatten_me.h`, `ips_lvgl_mikrobus.h`, `tusb_config.h`, `usb_isr_routines.h`, `eth_driver.h`). `usb_hw.h` includes the one of the MCU. Only on the new build's include path. |
| `src/usb_isr_routines.c` | Default USB interrupt handler, a fixed version of the file CMake generates. In the group `usb`. |
| `src/usb_dcd_pic.c` | Picks between TinyUSB's two device drivers for PIC32MX and PIC24. In the group `usb`. |
| `src/eth_*.c` | Each includes the one CycloneTCP driver or vendor file the MCU needs. In the groups `ethernet`, `ethernet_stm32` and `ethernet_tiva`. |
| `profiles/<arch>/<vendor>/<uid>_<pins><package>[_<core>].h` | MCU profiles, one per device + package (+ core). *Generated.* `profiles/index.json` maps each device to its profile. |
| `boards/<board uid>.h` | Board headers, one per board. *Generated.* `boards/index.json` maps each board uid to its header. `boards/CUSTOM_BOARD.h` is for boards made with NECTO's custom board tool. |
| `tools/profile_gen/` | Profile and board generators, the Python port of the CMake rules, and the CMake oracle that proves the port (see `branch_notes/PHASE2_RESULTS.md`). `displays.json` holds every display and the boards it fits; `check_displays.py` compares the display settings with CMake, `check_generated.py` the USB and Ethernet files (see `branch_notes/PHASE4_RESULTS.md`). |
| `manifest/<target>.json` | Fixed list of SDK include folders and sources per HAL_LL target. |
| `manifest/groups/<group>.json` | Optional group: the files of a module that needs third-party code. Shared by all targets that offer it. A module can have several groups; NECTO adds each one its manifest lists. |
| `manifest/schema.json`, `manifest/groups/schema.json` | JSON Schemas of the two formats. |
| `tools/gen_contract.py` | Writes the generated headers from the contract; `--check` fails if one is out of date. |
| `tools/apply_source_guards.py` | Adds or checks the source guard in SDK `.c` files. |
| `tools/gen_pin_map_redirects.py` | Writes or checks the pin-map redirect headers in `targets/<arch>/mikroe/<vendor>/include/msdk_compat/`. |
| `tools/check_manifests.py` | Validates every manifest and group (schema, files exist, sources guarded). |
| `tests/config/run_config_tests.py` | Host tests of the configuration chain: precedence, defaults, every `#error`. |
| `tests/config/check_profiles.py` | Compiles the configuration chain once per MCU profile. |
| `tests/config/check_board_headers.py` | Checks each board header's selection for every board + device pair. |
| `tests/config/check_board_contents.py` | **Transitional.** Compares what the board's headers give a program (pins, mikroBUS sockets, declarations) with today's include folders, for every board + device pair. |
| `tests/targets/check_targets.py` | **Transitional.** For every device of a converted target: same `targets/`, HAL, DRV, platform, LOG, display, LCD, GLCD, SD card, SPI Ethernet, file system, USB, Ethernet and LVGL sources and same code as today's CMake build, with a board and display the device can have; a file that includes `mikrosdk.h` with every module on compiles. `tests/targets/reference/` is the CMake project it compares against. |
| `tests/programs/check_programs.py` | Builds the programs of `tests/` as a project does, each with only its own modules on, and links them. `programs.json` lists the modules, sources and needs of each. |
| `tests/programs/compare_size.py` | Compares each program's size with the same program built against today's CMake libraries. TRANSITIONAL. |
| `tools/compare_preprocessed.py` | Equivalence check: preprocessed output of two builds, file by file. |
| `examples/phase0_ra4m2/` | A project built the way NECTO will build it. |

## What a project contains

```
<project>/
  main.c                      #include "mikrosdk.h"
  config/
    msdk_user_config.h        user settings; NECTO creates it once, never overwrites
    msdk_necto_config.h       generated by NECTO on every setup or library change
```

NECTO's build of the project:

1. **Include folders.** `<project>/config` first, then every `include_dirs` entry of the manifest, in order, relative to the SDK root.
2. **Sources.** Every `sources` entry of the manifest, all of them, always. Each file decides from the configuration whether its body is compiled.
   **Optional groups.** For each name in the manifest's `groups`, read `msdk/manifest/groups/<name>.json`. If its `module` is on, add its `include_dirs` and `sources` after the manifest's; if not, skip it.
   **Recommended:** compile these sources into a static library target of the project (`add_library(... STATIC ...)`) and link the program with it, not as sources of the program itself. Linked as loose objects, enabled modules the program does not call still pull in code from the compiler's library; up to +134 % on small programs (`branch_notes/PHASE6_RESULTS.md`, finding 45; `branch_notes/HANDOFF.md`, decision 21).
3. **MikroC.Core.** `find_package(MikroC.Core)` as today. It provides the core headers, `lib_core.a` (with the C startup on cores that have one), `OSC_KHZ` and the other core defines.
4. **Flags.** The core flags as today. `-ffunction-sections -fdata-sections` and `-Wl,--gc-sections` are required: the SDK is no longer split into one archive per module, so unused functions must be removed by the linker.
5. **Linker script.** From the core package (`-T`), as today.

The manifest to use is the MCU's HAL_LL target (for example `arm_renesas`). It should be stored in the database next to the MCU, so NECTO needs no logic to pick it.

## Configuration order and precedence

`msdk_config.h` includes, in this order:

| # | File | Owner | Role |
|---|---|---|---|
| 1 | `msdk_user_config.h` | project / user | Overrides. Included first, so it wins. |
| 2 | `msdk_necto_config.h` | NECTO | The setup and the Library Manager selection. |
| 3 | `MSDK_CFG_MCU_PROFILE` | SDK | Per-MCU profile (computed `#include`). |
| 4 | `MSDK_CFG_BOARD_HEADER` | SDK | Per-board selection values, if a board is set (computed `#include`). |
| 5 | `msdk_defaults.h` | SDK | Defaults for everything still undefined. |
| 6 | `msdk_config_check.h` | SDK | Validation (`#error`). |
| 7 | `msdk_compiler.h` | SDK | Compiler identification and helpers. |
| 8 | `msdk_legacy_map.h` | SDK | Transitional legacy names. |

Every value in files 2–5 is written as:

```c
#ifndef MSDK_CFG_X
#define MSDK_CFG_X (value)
#endif
```

A value set earlier is never redefined, and no `#undef` is needed (MISRA C:2012 Rule 20.5).

> **Configure in `msdk_user_config.h`, never with `#define` in `main.c`.** Each SDK source file is compiled on its own and only sees what `msdk_config.h` includes.

## Macro contract v1

The contract is defined in `contract/contract.json`. To change it, edit that file and run `python msdk/tools/gen_contract.py`; never edit the generated headers by hand.

### Rules

- **Always defined.** Every macro tested in `#if` has a value after `msdk_defaults.h` (Rule 20.9).
- **Boolean switches** are `0`/`1` and are tested as `(X == 1)`.
- **Prefixes.** `MSDK_CFG_*` is configuration (NECTO or user). `MSDK_MCU_*` and `MSDK_IMPL_*` come from the profile. `MSDK_COMPILER_*` comes from the SDK. No leading underscores (Rules 21.1 and 21.2).
- **Inline assembly and compiler extensions** go only through `msdk_compiler.h` (MISRA C:2012 Directive 4.3).
- **Paths** are string literals relative to the SDK root, used with computed `#include` (Rule 20.3 allows this after macro expansion).

### Set by NECTO in `msdk_necto_config.h` (user may override)

| Macro | Required | Value | Source in NECTO today |
|---|---|---|---|
| `MSDK_CFG_MCU_PROFILE` | yes | `"msdk/profiles/..."` from `msdk/profiles/index.json` | `Devices.uid` + package uid (+ core) |
| `MSDK_CFG_BOARD_HEADER` | if a board is selected | `"msdk/boards/<board uid>.h"` from `msdk/boards/index.json` | `Boards.uid` |
| `MSDK_CFG_MCU_CLOCK_MHZ` | when `USB` is on | MCU clock in MHz, a plain number | `OSC` |
| `MSDK_CFG_CUSTOM_BOARD_HEADER` | for boards made with the custom board tool, with `MSDK_CFG_BOARD_HEADER` set to `"msdk/boards/CUSTOM_BOARD.h"` | path of the board's own `board.h`: absolute, or relative to `config/` | `<application data>/custom_board/<name>/` (today `__MSDK_CUSTOM_BOARD_INCLUDES__`) |
| `MSDK_CFG_SHIELD_HEADER` | for shield boards without a shield in the database | `"bsp/board/include/shields/<shield>/shield.h"` | the shield selection (`_MSDK_SHIELD_`) |
| `MSDK_CFG_USE_<MODULE>` | no (default `0`) | `0`/`1` | Library Manager selection |
| `MSDK_CFG_FLATTEN_LEVEL` | no (default `0`) | `0`–`3` | `sdk.flatten_level` |
| `MSDK_CFG_DRV_TO_HAL` | no (default `0`) | `0`/`1` | `REDUCE_LAYER` (true → 0) |

`<MODULE>` is one of `GPIO`, `UART`, `I2C`, `SPI`, `ADC`, `PWM`, `ONEWIRE`, `CAN`, `DMA`, `RTC`, `RING`.

`RING` defaults to `1` when `UART` is `1`.

### Platform modules

These are switched like the driver modules, with `MSDK_CFG_USE_<ID>`:

| ID | Header | Notes |
|---|---|---|
| `CONVERSIONS` | `conversions.h` | |
| `SPRINT` | `sprint.h` | turns `CONVERSIONS` on |
| `SIM_BUTTON` | `simulation_button.h` | turns `GPIO` on |
| `LOG` | `log.h` | `MSDK_CFG_LOG_INTERFACE`: `0` = UART (turns `UART` on), `1` = standard output, NECTO's "Application output" |
| `TRACE` | `trace.h` | ARM, RISC-V and PIC32 only. Turn it on in Debug builds; with it off, `trace.h` turns its calls into no-ops, so code that uses it still compiles |

### Displays

NECTO writes these when the setup has a display. Each comes from one key of the display's `sdk_config`; the text-to-number tables are in `contract/contract.json` (`display_boards`, `touch_panels`, `touch_controllers`).

| Macro | Value | Display `sdk_config` key |
|---|---|---|
| `MSDK_CFG_TFT_BOARD` | `0` = no display, `1`–`13` from `display_boards` | `_MSDK_TFT_BOARD_` |
| `MSDK_CFG_TFT_WIDTH`, `MSDK_CFG_TFT_HEIGHT` | pixels | `_MSDK_TFT_WIDTH_`, `_MSDK_TFT_HEIGHT_` |
| `MSDK_CFG_TFT_MIKROBUS` | mikroBUS socket of an IPS Display Click (default `1`) | — (the socket the user picks) |
| `MSDK_CFG_TP_TYPE` | `0` = none, `1` = FT5xx6, `2` = STMPE811, `3` = TSC2003, `4` = resistive on the MCU's ADC, `5` = ST7789 (no touch) | `_MSDK_TFT_TP_` |
| `MSDK_CFG_TP_CONTROLLER` | FT5xx6 variant: `1`–`4`, else `0` | `_MSDK_TFT_TP_CONTROLLER_` |
| `MSDK_CFG_TP_ROTATE` | `0`, `90`, `180`, `270` | `_MSDK_TFT_TP_ROTATE_` |

The display value decides which modules can be on. Each is switched with `MSDK_CFG_USE_<ID>`, and turns on what it needs:

| Display | Modules |
|---|---|
| any, or none | `GL` (graphics), `TP` (touch panel), `VTFT` |
| EasyTFT (`1`) | `TFT7`, `ILI9341`, `TP_MIKROE` |
| TFT boards and built-in displays (`2`–`11`) | `TFT8` |
| IPS Display Clicks (`12`, `13`) | `IPS` |
| all except EasyTFT | drivers `SSD1963`, `ST7789`, `FT800` (not on AVR), `FT5XX6`, `STMPE811`, `TSC2003` |
| any display | `TOUCH_CONTROLLER`, which turns on the display's own drivers. For most projects this is the only display module to switch on |

A module that does not fit the display stops the build with `#error`.

With `GL` on, NECTO must link the math library (`link_libraries` in `contract/contract.json`, i.e. `-lm`), except with mikroC and XC8.

### Other drivers

| ID | Header | Notes |
|---|---|---|
| `PLOT` | `plot.h` | header only |
| `LCD` | `lcd.h` | character LCD (HD44780); needs a board |
| `GLCD` | `glcd.h` | needs a board and the math library (`-lm`, except with XC8) |
| `PHYSICAL_DRIVE` | `physical_drive.h`, `sdspi_physical_drive.h` | SD card over SPI; needs an MCU with at least 64 KB of flash and 3 KB of RAM |
| `FILE_SYSTEM` | `file_system.h`, `file.h`, `dir.h`, `fatfs.h` | files and folders on an SD card, with FatFs; turns `PHYSICAL_DRIVE` on and needs the same memory. Has a group of files, so turn it on in NECTO, not only in `msdk_user_config.h` |
| `USB` | `tusb.h` | USB device, with TinyUSB; needs an MCU with a supported USB port, 10 KB of flash and 3 KB of RAM, and `MSDK_CFG_MCU_CLOCK_MHZ`. Has a group of files, so turn it on in NECTO, not only in `msdk_user_config.h` |
| `ETH` | `core/net.h`, `eth_driver.h`, `drivers/phy/lan8720_driver.h` | Ethernet module of the MCU, with CycloneTCP (GPL or commercial licence); turns `LOG` on; needs 10 KB of flash and 3 KB of RAM, on PIC32 300 KB and 48 KB. The application defines a logger named `console` and includes `hw_eth.h` in one source file. Has groups of files, so turn it on in NECTO, not only in `msdk_user_config.h` |
| `LVGL` | `lvgl.h` | LVGL 9.4.0; ARM, PIC32, RISC-V and RX only. `lvgl_common.h` (include it yourself, in the display port) has the display routines. Has a group of files, so turn it on in NECTO, not only in `msdk_user_config.h`; leave it off in a project with its own copy of LVGL |
| `ENC28J60`, `LAN8651`, `LAN9250`, `W5500`, `W6100` | `<chip>.h` | SPI Ethernet chips; each turns on `ETH_BUS_SPI` and `ETH_TRANSPORT` |
| `ETH_NET` | `eth_net.h` | packet helpers for any of these chips |

`mikrosdk_version.h` and `mikrobus.h` need no module: include them directly.

### Trace linker options

The trace needs linker options, which headers cannot set. When `TRACE` is on, NECTO passes `-Wl,--wrap=<name>` for each name in `linker_wrap` and `-Wl,--undefined=<name>` for each name in `linker_undefined` (both in the module's entry in `contract/contract.json`). Wrapping a driver function that is not linked is harmless, so the list does not depend on the enabled modules.

### Other user options

| Macro | Default | Meaning |
|---|---|---|
| `MSDK_CFG_RING_ASSERT` | `0` | Assert on popping an empty ring buffer. This assert has never been compiled in the CMake build; see `platform/ring/lib/src/ring.c`. |
| `MSDK_CFG_LVGL_CONF_HEADER` | not defined | Path of the project's own LVGL configuration, e.g. `"my_lv_conf.h"` in `config/`. Without it the SDK picks the light or the heavy one by memory size. |

### Set by the MCU profile

| Macro | Value |
|---|---|
| `MSDK_PROFILE_VERSION` | `1` |
| `MSDK_MCU_NAME` | `MCU_NAME`, e.g. `"R7FA4M2AD3CFP"` |
| `MSDK_MCU_ARCH_<ID>` | exactly one is `1` (IDs in `contract.json`) |
| `MSDK_MCU_VENDOR_<ID>` | exactly one is `1`, and it must belong to the architecture |
| `MSDK_MCU_CORE_<ID>` | exactly one is `1`, and it must belong to the architecture |
| `MSDK_MCU_HAS_FPU` | `0`/`1` (database cores `M4EF`, `M33EF`, `MICROAPTIV_FP`) |
| `MSDK_MCU_FLASH_SIZE`, `MSDK_MCU_RAM_SIZE` | bytes (database `Devices.flash` / `ram`) |
| `MSDK_MCU_HAS_<MODULE>` | `0`/`1` (replaces `set_module_support()`) |
| `MSDK_IMPL_<X>`, `MSDK_SUBIMPL_<X>` | implementation / sub-implementation variant, `0` = none (replaces the `implementation_N` / `subimplementation_M` selection in CMake) |
| `MSDK_MCU_DEFINITIONS_HEADER`, `MSDK_MCU_REG_ADDRESSES_HEADER`, and where present `MSDK_MCU_CAN_DEFINITIONS_HEADER`, `MSDK_MCU_DMA_DEFINITIONS_HEADER`, `MSDK_PPS_CONNECTION_DEFS_HEADER`, `MSDK_MCU_CARD_HEADER` | paths of the MCU's existing per-MCU headers |
| `MSDK_MCU_DIP_SOCKET` | DIP socket pin count on DIP-socket boards, `0` = none |
| `MSDK_MCU_ADC_RESOLUTION` | default ADC resolution of the HAL and DRV layers in bits: `10` or `12`, `0` = not set (replaces `set_resolution()`) |
| `MSDK_MCU_CARD_TFT_BUS`, `MSDK_MCU_CARD_NO_TFT` | how the MCU card wires the TFT connector: bus width `8` or `16`; `1` = the card has no TFT pins |
| `MSDK_MCU_HAS_USB`; with it `MSDK_USB_TUSB_MCU`, `MSDK_USB_ISR`, `MSDK_USB_HW_HEADER`, `MSDK_USB_ISR_ATTRIBUTE` | `0`/`1`: USB device port; TinyUSB's MCU option, the interrupt handler's name, the header with the USB clock and pin setup, and the handler's attribute where the compiler needs one |
| `MSDK_USB_PIC32MX460_DRIVER`, `MSDK_USB_HXTAL_HZ` | `1` = the PIC32MX needs TinyUSB's other driver; crystal frequency in Hz for USB on GD32VF103, `0` = 8 MHz |
| `MSDK_MCU_HAS_ETH`; with it `MSDK_ETH_DRIVER`, `MSDK_ETH_DRIVER_HEADER` | `0`/`1`: Ethernet MAC; CycloneTCP's driver and its header |
| `MSDK_ETH_DRIVER_SOURCE`, `MSDK_ETH_HW_HEADER`, `MSDK_ETH_STM32_FAMILY`, `MSDK_ETH_FSL_HEADER`, `MSDK_MCU_CARD_ETH_PHY` | the driver's source; the header with the Ethernet pin setup; STM32 family `1`, `2`, `4` or `7`, `0` = not an STM32; NXP's device header; the PHY chip on the MCU card |

The board header only holds selection values: `MSDK_BOARD_HAS_MCU_CARD`, `_DIP_SOCKET`, `_PIM_SOCKET`, `_SHIELD`, `_MIKROBUS`, the paths of the board's headers, how the board wires displays (`MSDK_BOARD_TFT7_BUS`, `_TFT8_BUS`, `_TP_WIRING`), its Ethernet PHY chip and pin setup (`MSDK_BOARD_ETH_PHY`, `_ETH_HW_HEADER`), and the MCU card and DIP socket picked from the profile values above. `msdk_config.h` includes it, so every SDK source sees it. The pin names come from the board's own `board.h`, which `mikrosdk.h` includes at its end (it needs the HAL).

## Manifest format v1

```json
{
    "manifest_version": 1,
    "target": "arm_renesas",
    "description": "...",
    "include_dirs": [ "msdk/include", "msdk/compat", "...", "." ],
    "sources": [ "targets/arm/mikroe/renesas/src/gpio/hal_ll_gpio.c", "..." ],
    "groups": [ "file_system" ]
}
```

- Paths are relative to the SDK root and use forward slashes.
- `include_dirs` order matters: `msdk/compat` and the vendor `msdk_compat` folders come before any folder that may hold a file of the same name.
- `"."` (the SDK root) must be present so the computed includes resolve.
- `include_dirs` and `sources` have no conditions. `groups` (optional) names the groups the target offers.

### Groups

A group holds the files of one module that needs third-party code. Third-party sources have no source guard, so NECTO adds a group only when its module is on:

```json
{
    "manifest_version": 1,
    "group": "file_system",
    "module": "FILE_SYSTEM",
    "description": "...",
    "third_party": [ "middleware/filesystem/fat/FatFs" ],
    "include_dirs": [ "middleware/filesystem/include", "..." ],
    "sources": [ "middleware/filesystem/src/file_system.c", "middleware/filesystem/fat/FatFs/ff.c", "..." ]
}
```

- `module`: add the group when `MSDK_CFG_USE_<module>` is 1.
- `third_party`: folders whose sources stay unmodified and have no guard. Every other source has one. NECTO does not need this key.
- No other module may turn a group's module on (`requires` in the contract), because NECTO would not see it.

**Check before a commit:** run `python msdk/tools/check_manifests.py`.

## Source guard

Every manifest source, and every source of a group outside its `third_party` folders, starts and ends like this (`tools/apply_source_guards.py` holds the condition per file):

```c
#include "msdk_config.h"
#if (MSDK_LEGACY_CMAKE_BUILD == 1) || (<condition>) /* MSDK_SOURCE_GUARD */
... original source ...
#endif /* MSDK_SOURCE_GUARD */
```

- **Guard off:** the file compiles to an empty object. It still contains `<stdint.h>` declarations, because ISO C forbids an empty translation unit.
- **Old CMake build:** `cmake/utils.cmake` defines `MSDK_LEGACY_CMAKE_BUILD=1` for every SDK library, so the guard always passes and that build keeps working unchanged during the migration.
- **Check before a commit:** run `python msdk/tools/apply_source_guards.py --check`.

## Compiler helpers (`msdk_compiler.h`)

| Macro | Meaning |
|---|---|
| `MSDK_COMPILER_<MIKROC\|XC8\|XC16\|XC32\|CLANG\|GCC>` | Exactly one is `1`. Test these, not `__GNUC__`, `__XC8__` and the like. |
| `MSDK_WEAK` | Weak symbol. **Empty on XC8:** XC8 accepts the attribute but ignores it, so a weak function cannot be overridden there (as today). |
| `MSDK_NOP()` | One `nop` instruction. Verified on Clang ARM, XC8, XC16 and XC32. |

Interrupt handler decoration stays in the per-architecture `hal_ll_core_defines.h`: it differs per architecture, not per compiler.

mikroC-only pragmas (`funcall`, `ReentrancyCheck`, `SetIvAsVector`) are wrapped in `#if defined(__MIKROC_AI__) || defined(__MIKROC__)`.

## Checks

CI (`.github/workflows/msdkChecks.yaml`) runs these on every pull request that touches C sources or `msdk/`. Run them locally before pushing:

```sh
python msdk/tools/gen_contract.py --check
python msdk/tools/apply_source_guards.py --check
python msdk/tools/gen_pin_map_redirects.py --check
python msdk/tools/check_manifests.py
python msdk/tests/programs/check_programs.py --catalogue
python msdk/tests/config/run_config_tests.py --cc gcc --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tools/profile_gen/generate_profiles.py --check
python msdk/tools/profile_gen/generate_boards.py --check
python msdk/tests/config/check_profiles.py --cc gcc --cflags="-Wall -Wextra -Werror -Wundef"
python msdk/tests/config/check_board_headers.py --cc gcc --cflags="-Wall -Wextra -Werror -Wundef"
```

The `equivalence` job also runs the CMake oracle and compares it with the Python port (`branch_notes/PHASE2_RESULTS.md`, "How to run"), and runs `tests/config/check_board_contents.py`. The `targets` job runs `tests/targets/check_targets.py` for every converted target (`branch_notes/PHASE3_RESULTS.md`, "How to run"). The `programs` job runs `tests/programs/check_programs.py` for five devices (`branch_notes/PHASE6_RESULTS.md`).

`-Wundef` makes a macro tested in `#if` without being defined an error (Rule 20.9). Any C99 compiler works for the configuration tests; pass a cross compiler with its target flags, e.g. `--cc clang --cflags="--target=arm-none-eabi -Wundef"`.

## Transitional parts (removed once every source uses `MSDK_*` names)

- **`include/msdk_legacy_map.h`** defines `code`, vendor and core names (`RENESAS`/`renesas`, `__cortex_m33__`), `MACRO_USAGE_*`, the board's `MikroSDKDriver*` names and `DRV_TO_HAL` from the new configuration, as the CMake `-D` flags did.
- **The profile's "legacy" section** defines every other `-D` definition the CMake build passes to the HAL_LL libraries (MCU and family names such as `R7FA4M2AD3CFP`, `RA4M2`, variant macros, and the dsPIC core macros).
- **`tools/profile_gen/` oracle scripts** (`cmake_oracle.cmake`, `oracle.py`, `board_oracle.py`, `check_rules.py`, `check_boards.py`, `check_displays.py`, `check_generated.py`, `cmake_generated.cmake`) exist only to prove the port against the CMake build.
- **`tests/config/check_board_contents.py`** and **`tests/targets/`** compare converted targets with the CMake build.
- **`MSDK_LEGACY_CMAKE_BUILD`** stays until the CMake build of the SDK is deleted.

These carry reserved identifiers (MISRA C:2012 Rules 21.1 and 21.2) and go away in Phases 3–4.
