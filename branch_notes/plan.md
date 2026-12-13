> **Temporary copy, to be deleted with `branch_notes/` before merging.** The plan as approved at the start of the work; it is not kept up to date. `HANDOFF.md` has the current state and the decisions made since.

# mikroSDK v2: compile the SDK with the user project, configured by headers

## Context

Today, creating a setup in NECTO Studio runs CMake on mikroSDK and builds it into about 60 prebuilt static-library packages. The project then links them.

The aim is to stop building the SDK at setup time:
- configuration comes from macros in headers, not from CMake;
- the SDK compiles together with the user project;
- the design must stay compatible with a future MISRA C:2012 rollout.

Constraints already decided:
- **Compilers:** every supported compiler except mikroC (mikroC comes in a later iteration).
- **Configuration source:** NECTO generates the config macros; users can override them in a separate section that takes precedence.
- **Compatibility:** no backward compatibility (major release).
- **NECTO repo:** not modified here.
- **MikroC.Core** (mcu.h, delays.h, preinit.h, core_header.h, linker scripts, startup, compiler flags): out of scope; stays external.

Design choices confirmed:
- **Build boundary:** one fixed SDK file list per target, with no configure logic.
- **SDK sources:** every `.c` file guards its own body with `#if`.
- **Per-MCU data:** a script in the SDK generates profile headers, and the generated headers are committed.

---

## 1. How it works today

| Area | Current mechanism | Where |
|---|---|---|
| Inputs | NECTO combines the database's `sdk_config` JSON from Devices, Packages, Boards and Displays into `set(... CACHE)` lines in the generated `toolchain.cmake`, and adds about 20 `-D` arguments (`MCU_FLASH`, `FLATTEN_ME`, `MIKROBUS_POSITION_*`, ...) | NECTO `common/cmake_utils/src/cmake_utils.cpp:270-774`, `core/src/setup/setup_manager.cpp:1050-1174` |
| Architecture / vendor / module selection | About 650 regular expressions on `MCU_NAME` (architecture, vendor, CAN/DMA/RTC support, implementation variant) | `cmake/utils.cmake` (`find_chip_architecture`, `set_module_support`, `find_cortex`, `find_mcu_header_path`), plus about 300 per-module `CMakeLists.txt` files under `targets/` |
| Per-MCU headers | Chosen by **include path**: `mcu_definitions/<ARCH>/<MCU+pkg>/` (3,617 folders) | `targets/arm/mikroe/common/CMakeLists.txt` |
| Per-family code | CMake picks a `.c` file, e.g. `implementation_1/hal_ll_gpio_port.c`, and defines `__hal_ll_gpio_subset_N__` | e.g. `targets/arm/mikroe/stm32/src/gpio/CMakeLists.txt` |
| Boards | 831 `board.cmake` files choose a board folder by include path | `bsp/board/CMakeLists.txt` |
| Generated files | Written **into the source tree** at configure time: `flatten_me.h`, `tusb_config.h`, `usb_isr_routines.c/.h`, `eth_driver.h`, `lcd_controllers.h`, dsPIC `hal_ll_core_macros.h`, `ips_lvgl_mikrobus.h` | `cmake/*.cmake.in`, `usbUtils`, `ethUtils`, `flattenUtils`, `dsPicUtils`, `lcdUtils`, `ipsMikrobus` |
| `-D` macros | Defined per library and passed on to everything that links it: MCU name, family `STM32F4xx`, `__cortex_m4__`, `MACRO_USAGE_*`, `DRV_TO_HAL`, `*_CMAKE` values, TFT/touch, `code=` | `cmake/utils.cmake:85-114`, `cmake/layers.cmake` |
| Output | About 234 static libraries, each with a `*Config.cmake`; the project `find_package`s them one by one | `cmake/ExportConfig.cmake.in`, `mikrosdk_install()` |
| Compiler-specific code | `__MIKROC__`, `__GNUC__`, `__XC8__`, `__XC16__`, `__XC32__` branches; 10 files use mikroC-only `#pragma` with no guard | `targets/*/mikroe/common/include/assembly.h`, `hal_ll_core_defines.h` |
| MISRA | cppcheck 2.16 MISRA add-on; build macros are faked in `.github/misra/defines.txt` | `.github/workflows/misraCheck.yaml` |

Scale: 2,297 chips listed (about 3,600 MCU+package folders), 831 boards, about 1,530 `.c` and about 13,800 `.h` files. There is no CI job in this repo that compiles the SDK.

---

## 2. Feasibility

**Feasible, but not as a single header full of `#ifdef`s alone.** It needs four supporting pieces:

1. **Pre-computed per-MCU profiles.** The C preprocessor can't match strings, so the roughly 650 `MCU_NAME` regular expressions must be evaluated offline into data.
2. **A fixed SDK file list per target.** The ~1.5k sources and per-vendor include folders still have to reach the compiler, and folders contain headers with the same name (`hal_ll_gpio.h` exists for every vendor).
3. **Configuration in headers, not in `main.c`.** A `#define` in `main.c` is only seen by `main.c`. Every SDK `.c` file is compiled separately and must see the same configuration, so it has to live in config headers that every file includes.
4. **Module-enable macros.** Static libraries currently link only the objects that are used. When compiled as plain objects, interrupt handlers (e.g. every `UARTx_IRQHandler`) are referenced from the vector table and always get linked. Unused modules must be switched off with macros, or code size grows.

### Main risks

| Risk | Impact | Mitigation |
|---|---|---|
| Porting ~650 regular expressions plus per-module CMake logic to the generator | Wrong peripheral or variant on some MCUs | Equivalence test: compare the old build's `compile_commands.json` (defines + sources) with the new profile for **every** MCU |
| Code size growth (interrupt handlers, no archive selection) | Projects stop fitting into flash on small PIC/AVR | `MSDK_CFG_USE_<MODULE>` guards generated from the Library Manager selection; require `-ffunction-sections`/`--gc-sections` (check XC16) |
| Same-named headers across vendors | Wrong header picked | Fixed file list per vendor target; per-MCU headers reached by computed `#include` |
| Making module-local macros global (`MACRO_USAGE_*`, the `*_subset_*` macros) | Behaviour changes in shared headers | Check each macro; rename to the `MSDK_*` naming scheme |
| Third-party code (LVGL, TinyUSB, CycloneTCP, FatFs) can't be edited freely | Guarding every file isn't practical | Optional groups in the file list (decision 1 below) |
| Coordination with NECTO | Blocks an end-to-end build | Write the config contract and file-list format first, and hand them over in Phase 0 |
| mikroC later: its preprocessor support for computed `#include` is unknown | May block the mikroC iteration | Check early with a 5-line test; keep a fallback (section 7) |

---

## 3. Recommended design

### 3.1 Files in the user project (NECTO creates them)

```
<project>/config/
  msdk_user_config.h      // user section; NECTO creates it empty once and never overwrites it
  msdk_necto_config.h     // generated on every setup change
```
NECTO adds `<project>/config` to the include path.

### 3.2 SDK main header and include order

```c
/* mikrosdk.h: the only SDK header the user needs */
#ifndef MIKROSDK_H
#define MIKROSDK_H
#include "msdk_user_config.h"     /* 1. user section: included first, so it wins  */
#include "msdk_necto_config.h"    /* 2. generated: every define inside #ifndef      */
#include "msdk_mcu_profile.h"     /* 3. SDK: computed include of the MCU profile    */
#include "msdk_defaults.h"        /* 4. SDK: #ifndef defaults for everything left    */
#include "msdk_config_check.h"    /* 5. SDK: #error on missing or invalid values     */
#include "msdk_compiler.h"        /* 6. SDK: code=, weak, IRQ and pragma abstraction */
#if (MSDK_CFG_USE_GPIO == 1)
#include "drv_digital_out.h"
/* ... */
#endif
/* ... per-module includes ... */
#endif
```

**How precedence works:** the user section is included first, and every generated or default value is wrapped like this:
```c
#ifndef MSDK_CFG_TFT_WIDTH
#define MSDK_CFG_TFT_WIDTH (480U)
#endif
```
- There is no `#undef` or redefinition, so the design is compatible with MISRA Rule 20.5.
- Every SDK `.c` file starts with `#include "mikrosdk.h"`, or a smaller `msdk_config.h` with steps 1–6 only, so every file sees the same configuration.

### 3.3 Configuration contract (draft)

| Macro | Set by | Required? | Example / meaning |
|---|---|---|---|
| `MSDK_CFG_MCU_PROFILE` | NECTO | yes | `"targets/arm/mikroe/common/include/mcu_definitions/STM32/STM32F407ZGTx/msdk_profile.h"`: a string literal used in a computed `#include`, which Rule 20.3 allows after macro expansion |
| `MSDK_CFG_BOARD_HEADER` | NECTO | yes, unless no board | path to the board folder's header (replaces 831 `board.cmake` files) |
| `MSDK_CFG_TFT_*`, `MSDK_CFG_TP_*` | NECTO (Displays table) | if a display is selected | width, height, controller, rotation |
| `MSDK_CFG_MIKROBUS_POSITION_<CLICK>` | NECTO | optional | replaces the `-D` arguments from `mikroeUtilsClicks.cmake` |
| `MSDK_CFG_USE_<MODULE>` (GPIO, UART, SPI, I2C, ADC, PWM, CAN, DMA, RTC, ONEWIRE, USB, ETH, LVGL, LOG, ...) | NECTO (from the Library Manager) | default 0 | turns each module on or off |
| `MSDK_CFG_LOG_INTERFACE`, `MSDK_CFG_FLATTEN_LEVEL`, `MSDK_CFG_DRV_TO_HAL` | NECTO, user can override | defaults | replace `LOG_INTERFACE`, `FLATTEN_ME*`, `DRV_TO_HAL` |
| Profile-provided values: `MSDK_MCU_ARCH_*`, `MSDK_MCU_VENDOR_*`, `MSDK_MCU_FAMILY_STM32F4XX`, `MSDK_MCU_CORE_CM4`, `MSDK_MCU_HAS_CAN/DMA/RTC/USB/ETH`, `MSDK_IMPL_GPIO=2`, `MSDK_ADC_RESOLUTION_DEFAULT`, `MSDK_MCU_FLASH`, `MSDK_MCU_RAM`, USB ISR name, ETH MAC driver | generated profile | — | everything CMake derives today |

**Rules:**
- Every macro tested in `#if` always has a defined value, set by the defaults header (Rule 20.9).
- Boolean macros are 0 or 1 and tested as `== 1`.
- No names with a leading `_` or `__` (Rules 21.1 and 21.2), so `__cortex_m4__`, `_MSDK_BOARD_NAME_` and similar are renamed.
- If the user enables a module the MCU doesn't have (e.g. `MSDK_CFG_USE_CAN` on a chip without CAN), the build stops with an `#error`.

### 3.4 Per-MCU profiles (owned by the SDK)

- **Generator:** a new `scripts/profile_gen/` Python tool. It reads the database (`Devices`, `Packages`, `DeviceToPackage`) and a Python port of the regex logic in `cmake/utils.cmake`, the per-module CMake files under `targets/`, `cmake/usbUtils.cmake`, `cmake/ethUtils.cmake` and `cmake/errata.cmake`.
- **Output:** one `msdk_profile.h` per MCU+package, committed next to the existing `mcu_definitions.h` in the same folder. The profile `#include`s its sibling files (`mcu_definitions.h`, `mcu_reg_addresses.h`, `can_definitions.h`, `dma_definitions.h`) by plain quoted name, which resolves relative to the profile's own folder. That replaces the per-MCU include path.
- **Boards:** the same generator writes a board header from each `board.cmake`.
- **Equivalence test:** for every MCU, build once with today's CMake and save `compile_commands.json`. The test compares that file's `-D` set and source list with what the new profile and guards select.

### 3.5 Sources: each file guards itself, plus a fixed file list

- Every SDK `.c` file follows this pattern:
  ```c
  #include "msdk_config.h"   /* outside the guard, so the file is never an empty translation unit (ISO C) */
  #if (MSDK_MCU_VENDOR_STM32 == 1) && (MSDK_CFG_USE_GPIO == 1) && (MSDK_IMPL_GPIO == 1)
  /* ... body ... */
  #endif
  ```
  This replaces the CMake choice of `implementation_N/subimplementation_M`.
- **Fixed file list:** a new `manifest/<arch>_<vendor>.json` (e.g. `arm_stm32.json`, about 15 files) lists the include folders and `.c` files. It is static: no logic and no MCU names. NECTO picks the file by the profile's `MSDK_HAL_LL_TARGET` key, which also goes in the database, and adds every entry.
- **Dispatcher headers:** a few `hal_ll_*.h` headers (about 20) in a common folder that `#include` the right vendor header under `#if MSDK_MCU_VENDOR_*`. They are needed only where a vendor's headers must be reached from shared code.

### 3.6 Turning generated files into static files

Each configure-time output becomes a committed header selected by profile macros:
- `flatten_me.h`: becomes a static `#if` on `MSDK_CFG_FLATTEN_LEVEL`.
- `tusb_config.h`, `usb_isr_routines.c/.h`: `CFG_TUSB_MCU` and the interrupt name come from profile macros.
- `eth_driver.h`: the MAC driver comes from the profile.
- `lcd_controllers.h`: becomes a fixed file.
- dsPIC `hal_ll_core_macros.h`: replaced by profile values.
- `ips_lvgl_mikrobus.h`: driven by `MSDK_CFG_MIKROBUS_POSITION_*`.
- LVGL heavy/light config: chosen with `#if` on `MSDK_MCU_FLASH` and `MSDK_MCU_RAM`.

### 3.7 Compiler abstraction (`msdk_compiler.h`)

This header centralises compiler-specific handling. It covers:
- `code=` (currently passed by CMake);
- `__weak`;
- the IRQ markers `MARK_AS_IRQ_HANDLER` and `MIKROC_IV`;
- the dsPIC interrupt attribute and the RX `.rvectors` attribute;
- inline `asm`.

The 10 files with unguarded mikroC-only `#pragma`s get `#if defined(__MIKROC__)` guards, ready for the mikroC iteration.

The `-fms-extensions` flag is now a project flag requirement (MikroC.Core/NECTO), except on XC8.

### 3.8 What NECTO must do (the NECTO team implements it; described only)

1. Stop the SDK build and package install. Drop the `find_package(MikroSDK.*)` lines for the SDK. MikroC.Core is unchanged.
2. Generate `msdk_necto_config.h` from the database keys it already gathers (`MCU_NAME` → `MSDK_CFG_MCU_PROFILE` path, board, display, mikroBUS positions, log, flatten) and from the modules selected in the Library Manager (`MSDK_CFG_USE_*`).
3. Create `msdk_user_config.h` once and never overwrite it.
4. Add the SDK include roots, the `config/` folder and the matching manifest's sources to the project target.
5. Keep the compiler flags, plus `-ffunction-sections` and `--gc-sections`.
6. Small issues noticed along the way:
   - the SDK source path ignores the selected SDK version (`cmake_sdk_builder.cpp:156`);
   - the database key `HAS_MIKROBUS` doesn't match the `-D` flag `_HAS_MIKROBUS_`;
   - `Compilers.sdk_config` is never applied.

---

## 4. Breaking changes (for the major-release notes)

- **Packages removed:** no `MikroSDK.*` CMake packages or prebuilt `.a` files; projects include `mikrosdk.h` and compile the SDK sources.
- **Macro renames:** every configuration macro is renamed to `MSDK_CFG_*` / `MSDK_MCU_*`. Removed: `__cortex_m*__`, `STM32F4xx`-style family macros, `_MSDK_*`, `*_CMAKE`, `MACRO_USAGE_*`, `__hal_ll_*_subset_*__`, `DRV_TO_HAL` (now `MSDK_CFG_DRV_TO_HAL`), `FLATTEN_ME*`, `code=`.
- **Modules off by default:** a module must be enabled (`MSDK_CFG_USE_*`) to be compiled.
- **Config location:** configuration goes in `config/msdk_user_config.h`; `-D` and CMake cache overrides no longer apply.
- **Folders:** generated files are now committed static headers; the per-MCU folders gain `msdk_profile.h`.
- **`cmake/` folder:** the SDK's `cmake/` helpers and `ExportConfig` are removed; tests and deploy builds move to the new model.

---

## 5. Implementation phases (rough effort, 1 engineer)

| Phase | Content | Effort |
|---|---|---|
| **0. Contract + spike** | Freeze the macro contract and the manifest format, and hand them to NECTO. Make one working vertical slice: STM32F407ZG / GCC ARM, GPIO + UART, built with a plain hand-written CMake project. Test computed `#include` on every compiler in scope. | 2–3 wk |
| **1. Infrastructure** | `mikrosdk.h`, `msdk_config.h` chain, `msdk_defaults.h`, `msdk_config_check.h`, `msdk_compiler.h`, naming rules, manifest schema. | 2 wk |
| **2. Profile generator** | Port the regex and CMake logic to Python, generate the profile and board headers, write the `compile_commands.json` equivalence test for all MCUs. | 4–6 wk |
| **3. targets/ layer** | Guards + dispatcher headers + manifests, in this order: ARM STM32 → other ARM vendors → PIC32 → dsPIC/PIC24 → PIC18 → AVR → RISC-V → RX. | 8–11 wk |
| **4. Upper layers** | drv, hal, api, components, middleware, bsp, platform: move to `MSDK_CFG_*`, turn the generated files into static headers. | 3–4 wk |
| **5. Third-party** | LVGL, TinyUSB, CycloneTCP, FatFs through groups or wrappers. | 2–3 wk |
| **6. Tests, CI, MISRA, docs** | Convert `tests/`, add a CI build matrix (representative MCU per architecture × compiler), feed the real config headers to the cppcheck MISRA workflow instead of `defines.txt`, write a migration guide. | 2–3 wk |
| **Total** | | **~23–32 engineer-weeks** |

**Deferred to the mikroC iteration:**
- mikroC custom CMake language/linker integration;
- checking computed `#include` and `#if` limits on mikroC;
- `.mcl` / `.emcl` handling;
- the mikroC-only `#pragma` paths.

---

## 6. Verification

1. **Equivalence:** the generator test diffs the old `compile_commands.json` (defines + selected sources) against the new profile and guard results for every MCU+package. It fails on any difference.
2. **Build matrix:** build a template project for representative MCUs on GCC ARM, Clang ARM, RISC-V GCC/Clang, XC8, XC16, XC32 and RX GCC.
3. **Size:** compare `.map` / flash / RAM against the same project built on today's prebuilt SDK. Target: within ±2 %, with no unused interrupt handlers linked.
4. **Hardware:** run the existing `tests/` examples (GPIO, UART, SPI, I2C, ADC, PWM, CAN, DMA, USB, ETH, LVGL) on the board families already covered.
5. **MISRA:** cppcheck MISRA on the new tree using the real config headers; no new findings from Rules 20.x, 21.1 or 21.2.
6. **Overrides:** a test project that sets a value in `msdk_user_config.h` and confirms it beats the generated one, and that an invalid combination stops with `#error`.

---

## 7. Open decisions for you

1. **Third-party groups:** list LVGL, TinyUSB, CycloneTCP and FatFs as optional groups in the file list that NECTO adds when `MSDK_CFG_USE_*` is on (recommended), or add a guarded wrapper `.c` per library.
2. **Module enable defaults:** default every module to off and have NECTO enable them from the Library Manager selection (recommended, for code size), or default everything that is supported to on.
3. **Repo size:** about 3,600 committed profile headers plus board headers. The alternative is to generate them at SDK release time.
4. **File-list format:** JSON (easy for NECTO to read; recommended) or a static `.cmake` include file.
5. **FLATTEN_ME:** keep it as `MSDK_CFG_FLATTEN_LEVEL`, or remove it in this major release.
6. **mikroC fallback:** if mikroC can't do computed `#include`, NECTO would instead add the single per-MCU folder to the include path. Is that acceptable for the mikroC iteration?
