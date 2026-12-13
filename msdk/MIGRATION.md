# Moving a project to the header-configured mikroSDK

Until now, NECTO built mikroSDK into libraries with CMake when you created a setup, and your project linked them. In the new version, the SDK's source files are compiled together with your project, and header files in the project configure them.

There is no compatibility mode: a project uses one version or the other. mikroC projects are not covered yet.

## In short

1. Remove the SDK's `find_package` and link lines from the project's `CMakeLists.txt`.
2. Turn on the modules the project uses. Every module is off by default.
3. Move SDK settings from CMake and compiler flags to `config/msdk_user_config.h`.
4. Replace the names that CMake used to define.

Driver calls such as `digital_out_init()`, `uart_open()` and `log_printf()` do not change. Neither do pin names or the `MIKROBUS()` macro.

## 1. CMake

Remove every line for `MikroSDK.*` and `Components.*`. Keep `MikroC.Core`.

```cmake
# Before
find_package(MikroSDK.Driver.UART REQUIRED)
find_package(MikroSDK.Log REQUIRED)
target_link_libraries(my_app PUBLIC MikroC.Core MikroSDK.Driver.UART MikroSDK.Log MikroSDK.Board)

# After
target_link_libraries(my_app PUBLIC MikroC.Core)
```

NECTO adds the SDK's include folders and sources to the project. A project built without NECTO must do this itself: see "What a project contains" in [README.md](README.md). Compile the SDK's sources into a static library of the project and link the program with it: linked one by one, they make the program larger.

The project must be compiled with `-ffunction-sections -fdata-sections` and linked with `-Wl,--gc-sections`, otherwise unused SDK functions stay in the program.

## 2. Modules

Each library is now a module, switched on with `MSDK_CFG_USE_<MODULE>`. NECTO writes these lines from the Library Manager selection.

| Library before | Module now |
|---|---|
| `MikroSDK.Driver.GPIO.In`, `.Out`, `.Port` | `GPIO` |
| `MikroSDK.Driver.UART` | `UART` |
| `MikroSDK.Driver.I2C.Master` | `I2C` |
| `MikroSDK.Driver.SPI.Master` | `SPI` |
| `MikroSDK.Driver.ADC`, `.PWM`, `.CAN`, `.DMA`, `.RTC` | `ADC`, `PWM`, `CAN`, `DMA`, `RTC` |
| `MikroSDK.Driver.OneWire` | `ONEWIRE` |
| `MikroSDK.Driver` (all drivers) | the modules above that the project uses |
| `MikroSDK.Log`, `.Conversions`, `.Sprint`, `.Trace` | `LOG`, `CONVERSIONS`, `SPRINT`, `TRACE` |
| `MikroSDK.Simulation.Button` | `SIM_BUTTON` |
| `MikroSDK.LCD`, `.GLCD` | `LCD`, `GLCD` |
| `MikroSDK.GraphicLibrary` | `GL` |
| `Components.TftBoard8` | `TFT8` |
| `MikroSDK.PhysicalDrive`, `.FileSystem` | `PHYSICAL_DRIVE`, `FILE_SYSTEM` |
| `MikroSDK.USB.Tiny` | `USB` |
| `MikroSDK.Ethernet.CycloneTCP` | `ETH` |
| `MikroSDK.Ethernet.Transport`, `.Spi`, `.Net`, `.LAN8651` (and the other chips) | `ETH_TRANSPORT`, `ETH_BUS_SPI`, `ETH_NET`, `LAN8651` (and the other chips) |
| `MikroSDK.LVGL` | `LVGL` |
| `MikroSDK.Board`, `.GenericPointer`, `.LVGL.Common` | no module: the headers are always available |

A module turns on the ones it needs, for example `LOG` turns on `UART`. Turn the modules `FILE_SYSTEM`, `USB`, `ETH` and `LVGL` on in NECTO, because NECTO must also add their files to the project.

If a module the MCU does not have is on, the build stops with an `#error` that names it. If a module is missing, the compiler reports an unknown function or the linker an undefined one, for example `undefined reference to 'uart_open'`.

`programs.json` in [tests/programs/](tests/programs/) lists the modules of every test program.

## 3. Settings

A project has two configuration files:

- `config/msdk_necto_config.h` is written by NECTO. Do not edit it: NECTO overwrites it.
- `config/msdk_user_config.h` is yours. NECTO creates it once. A value here wins over NECTO's.

```c
/* config/msdk_user_config.h */
#define MSDK_CFG_LOG_INTERFACE 1   /* print to NECTO's "Application output" instead of UART */
```

| Before | Now |
|---|---|
| `LOG_INTERFACE` in CMake | `MSDK_CFG_LOG_INTERFACE`: `0` = UART, `1` = "Application output" |
| `FLATTEN_ME`, `FLATTEN_ME_LEVEL` | `MSDK_CFG_FLATTEN_LEVEL`: `0` to `3` |
| `REDUCE_LAYER` | `MSDK_CFG_DRV_TO_HAL` (`REDUCE_LAYER=true` is `0`, the default) |
| `MIKROBUS_POSITION_*` for an IPS Display Click | `MSDK_CFG_TFT_MIKROBUS` |
| an edited `lv_conf.h` | your own file, named by `MSDK_CFG_LVGL_CONF_HEADER` |

**Do not configure the SDK with `#define` in `main.c`.** Each SDK file is compiled on its own and never sees `main.c`.

## 4. Source code

`#include "mikrosdk.h"` replaces the separate SDK headers: it includes the headers of every module that is on, and the board. Including `drv_uart.h`, `log.h` or `board.h` one by one still works.

Names that CMake used to pass to the compiler:

| Before | Now |
|---|---|
| the MCU's name as text, passed by the project's own `CMakeLists.txt` | `MSDK_MCU_NAME` |
| `STM32F4xx` and other family names, `__cortex_m4__` and other core names | `MSDK_MCU_VENDOR_STM32 == 1`, `MSDK_MCU_CORE_CM4 == 1` and similar |
| the display, passed by the project's own `CMakeLists.txt` from `_MSDK_TFT_BOARD_` | `MSDK_CFG_TFT_BOARD`, `MSDK_CFG_TFT_WIDTH`, `MSDK_CFG_TFT_HEIGHT` |
| `TFT_MAP_PINOUTS` set by the project | already defined for the selected display |

Every `MSDK_*` value is always defined, so test it with `#if (X == 1)`, not with `#ifdef`. The old family and core names still work for now through `msdk_legacy_map.h`, but that file will be removed.

Definitions your `CMakeLists.txt` adds for your own code can stay. For values that depend on the MCU, it is simpler to use the profile values above. The programs in `tests/gpio`, `tests/gl/ellipse` and `tests/ethernet` show how.

**Ethernet:** include `hw_eth.h` in exactly one source file and define a logger named `console`, as before. On PIC32, the linker still needs a heap (`-Wl,--defsym=_min_heap_size=16384`).

## If something goes wrong

| Message | Cause |
|---|---|
| `undefined reference to 'spi_master_open'` (or another SDK function) | Its module is off. |
| `MSDK_CFG_BOARD_HEADER is not defined` | The project includes `board.h`, but the setup has no board. |
| `undefined reference to 'sqrt'` or another math function | The math library is missing: add `-lm`. |
| a setting in `msdk_user_config.h` has no effect on one file | That file includes neither `mikrosdk.h` nor any SDK header. |
| `lvgl.h` or `tusb.h` not found | The module is on only in `msdk_user_config.h`. Turn it on in NECTO. |
