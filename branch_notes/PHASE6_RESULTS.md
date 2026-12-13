# Phase 6 results: tests, CI, MISRA, docs

**Status:** in progress. The test programs, their CI job, the migration guide and the size comparison are done. The MISRA check and a build on hardware are not.

## Test programs

`tests/` holds 74 small programs (GPIO to LVGL, and 32 for Click boards). CMake builds them against the prebuilt SDK. They now also build the way a project uses the new SDK, each with only its own modules on.

### What was added

| Item | Where |
|---|---|
| Catalogue: modules, sources, include folders, memory, board and display each program needs | `msdk/tests/programs/programs.json` |
| `check_programs.py`: writes a project's `config/` folder for a device, compiles the program and the SDK sources that are on, and links them. `--catalogue` compares the catalogue with the CMake files of `tests/` | `msdk/tests/programs/` |
| CI job `programs`: five devices, with MikroC.Core's headers from the public core packages repository | `.github/workflows/msdkChecks.yaml` |
| The download of XC32 and XC8, shared by two CI jobs | `.github/actions/microchip-compiler/` |
| Guide for moving a project | `msdk/MIGRATION.md` |

Five programs used values that only CMake passed. They now take them from the MCU profile or the display settings when CMake does not pass them, so both builds work:

- `tests/gpio`: number of port pins;
- `tests/gl/ellipse`: the display's name. `msdk_legacy_map.h` now defines `_TFT_BOARD_` for every program, not only with `TOUCH_CONTROLLER` on;
- `tests/tft_jig`: the display controller;
- `tests/ethernet` (2 programs): the MCU's name, and whether it has a SysTick timer.

Several Click programs had a bug that is not new, now fixed: see findings 39 and 40.

### How to run

```sh
python msdk/tests/programs/check_programs.py --catalogue
python msdk/tests/programs/check_programs.py --cc <arm-none-eabi-gcc> --core <core_packages checkout> -k MCU_CARD_FOR_STM32_STM32F407ZG [-p uart] [-v]
```

`--core` gives the real MikroC.Core headers. Without it the USB programs are left out. The Ethernet programs need the release step for CycloneTCP first (Phase 5 finding 31). One device takes about 1 to 5 minutes on the home PC.

### Verification

Only one or two devices per architecture were run, on the home PC. The dsPIC, RX, PIC32 and RISC-V rows were run again after the link fixes of finding 48. "Links" means without startup code: nothing but MikroC.Core's own functions is missing, and nothing is defined twice.

| Device | Compiler | Result |
|---|---|---|
| STM32F407ZG MCU card | GCC for ARM 14.2 | 72 programs link |
| MK64FN1M0VDC12 MCU card | GCC for ARM 14.2 | 71 link |
| TM4C129XNCZAD MCU card | GCC for ARM 14.2 | 71 link |
| PIC32MX795F512L MCU card | XC32 | 70 link |
| dsPIC33EP512MU810 MCU card | XC16 | 53 link, `click_oledc` does not (finding 44) |
| GD32VF103VBT6 | GCC for RISC-V | 48 link |
| R5F526T8ADFL | GCC for RX, stub core headers | 35 link |
| PIC18F47K42 | XC8 | 53 compile; not linked, because XC8 links only whole programs with their startup code |

The other programs do not fit the device: no such module, too little memory, or no board with the pins they name. The three ARM runs and the PIC32 run include USB, Ethernet and the file system; the ARM ones also include LVGL.

- **The check notices mistakes:** on a copy of the SDK, a module missing from the catalogue, a driver missing from the manifest, a wrong source guard and a program missing from the catalogue each made `check_programs.py` fail.
- **Still the same code as today's CMake build:** `check_targets.py` finds no difference on the two STM32F407ZG devices. All 84 config tests pass.
- **The CI job has not run yet.** It uses other compiler versions than the home PC (Ubuntu's GCC for ARM, XC32 6.00, XC8 4.00).
- **Nothing was run on hardware.**

### Findings

39. **The SPI Click programs did not compile on RX.** Both builds use the same headers, so this is not new. `spi_specifics.h` included `mcu_definitions.h` before the types it uses. Fixed in `tests/clicks/test_specifics/spi_specifics.h`.
40. **`click_gsm_gps` called `str_cut_chr()` without a declaration.** GCC 14 stops on that. Fixed in `gsmgps.c`.
41. **`lvgl_button_grid` only works on ARM.** It uses the SysTick interrupt, and XC32 rejects the handler. CMake has no such limit for this program. The catalogue marks it as ARM only; a PIC32 and RISC-V version needs another timer.
42. **The UNI CLICKER board names an MCU pin for a button.** `BUTTON_4` is `GPIO_PG4` in `bsp/board/include/boards/clicker_uni/board.h`, while the other buttons use connector pins. With an MCU card whose MCU has no such pin, for example MK64 or PIC32MX795F512L, a program that uses the button does not compile. Both builds use this header, so this is not new. The right connector pin has to come from the board's schematic. The check builds the button test only with STM32 cards on this board.
43. **Many programs need a board that names its pins.** On generic boards and some evaluation boards, `USB_UART_TX` or `MIKROBUS_1` does not exist, and the user must fill the pins in, as today. The check skips these combinations (`pins` in the catalogue).
44. **`click_oledc` does not fit the data memory of dsPIC33EP512MU810.** The linker cannot place its image and the SDK's pin tables, with constants in data or in program memory. CMake already leaves `click_eink_290_inch` out on PIC24E and dsPIC33E, but not this one. It does not link with today's SDK either, so this is not new.

## Size

`msdk/tests/programs/compare_size.py` links each test program three times, with the same compiler and `-Os`:

| Link | Against |
|---|---|
| today | the static libraries that today's CMake files build for the device, board and display (`msdk/tests/targets/reference/`) |
| library | one static library made of the new build's SDK objects, in the project |
| objects | the same objects, linked one by one |

The program's own objects are the same in all three. MikroC.Core's library is not linked: its functions are set to address 0, and any other missing function fails the comparison. The 2 % target applies to flash (text + data) and RAM (data + bss) separately, and a growth of up to 16 bytes is not counted: the default linker scripts align the data section to 16 bytes.

```sh
python msdk/tests/programs/compare_size.py --cc <compiler> --core <core_packages checkout> -k <device> [-p <program>]
```

### Results

| Device | Compiler | Compared | Same size | Largest growth, library | Largest growth, objects |
|---|---|---|---|---|---|
| STM32F407ZG and TM4C129XNCZAD MCU cards | GCC for ARM 14.2 | 143 | 85 | +0.1 % | +7.4 % (`test_mikrobus_pwm`, TM4C) |
| PIC32MX795F512L MCU card | XC32 | 70 | 15 | +0.3 % | +77.8 % (`test_conversions`) |
| GD32VF103VBT6 | GCC for RISC-V | 48 | 8 | +1.2 % flash, +12 bytes data | +6.2 % (`test_default_adc`) |
| dsPIC33EP512MU810 MCU card | XC16 | 53 | 53 | 0 | +134 % (`test_conversions`) |

No program is more than 2 % larger when the SDK is a static library. `click_oledc` does not link on the dsPIC with either SDK (finding 44). XC8 and Clang are not compared: they do not link here.

### Findings

45. **The SDK must be a static library in the project, not a list of sources in the program.** Linked as loose objects, every enabled module is loaded, also when the program does not call it. `--gc-sections` removes the unused functions, but not what they pull from the compiler's library: the TIVA UART driver brings in libgcc's double-precision division, in one section with the multiplication (+461 bytes for a PWM program). XC16 and XC32 lose more (`test_conversions` +2.4 KB on dsPIC). With the same objects in a static library, the size is today's. NECTO should compile the manifest's sources into a static library target of the project (`add_library(... STATIC ...)`) and link the program with it. This changes point 4 of what NECTO must do in the plan.
46. **Small differences on RISC-V come from the order of the files.** The code is the same, but the linker shortens a call to 2 bytes only when the target is close, and the order of the objects changes the distances. The functions differ by 2 to 12 bytes either way.
47. **The reference build left LCD, GLCD and the file system out without a display.** In today's SDK they need only a board (and enough memory for the file system). Fixed in `msdk/tests/targets/reference/CMakeLists.txt`; `check_targets.py` is not affected, because it passes a board only with a display.
48. **Two link mistakes in `check_programs.py` hid errors on dsPIC and RX.** The entry point there is `_main`, not `main`, so the linker could drop the whole program. XC16 also drops the backslashes from the output path and wrote no file. Both are fixed. Links now run a second time with MikroC.Core's functions at address 0, so other errors (memory, heap) show too; on RX this needs the underscore the objects have, which the RX linker does not print, and the startup code's vector table `rvectors_start` counts as MikroC.Core's. The two Ethernet programs need a heap on XC32 (`heap` in the catalogue), as their CMake files set. After the fixes the results above are the same: dsPIC 53, RX 35, PIC32 70 and RISC-V 48 link.

## Left to do in Phase 6

- **MISRA:** the workflow and its settings (`.github/misra/`) are on `master`, not on this branch. They use made-up values (`defines.txt`) instead of a real configuration. The analysis script is in a private repository.
- **Hardware:** run the programs on boards.
