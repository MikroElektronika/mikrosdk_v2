# Phase 0 example: Clicker 4 for RA4M2, built from source

Blinks `LED_1` and prints a counter on the mikroBUS 1 UART (P409 TX, P408 RX, 115200 baud). The SDK is compiled with the project and configured only by `config/msdk_necto_config.h` and `config/msdk_user_config.h`. No SDK CMake runs.

## What you need

- **Clang:** NECTO's Clang for ARM (LLVM Embedded Toolchain for Arm 18).
- **Ninja:** e.g. `C:/MikroElektronika/NECTOStudio/bin/ninja.exe`.
- **CMake 3.19 or newer:** e.g. NECTO's `packages/CMake`.
- **A NECTO setup for R7FA4M2AD3CFP with Clang.** Only its MikroC.Core package (`Debug/lib/cmake/MikroC.Core`, `lib_core.a`, `include/core`) and its linker script are used. The SDK libraries in the setup are not.

## Build

```sh
cmake -G Ninja \
  -DCMAKE_MAKE_PROGRAM=<ninja.exe> \
  -DCMAKE_TOOLCHAIN_FILE=<sdk>/msdk/examples/phase0_ra4m2/toolchain-clang-arm-m33ef.cmake \
  -DCLANG_ROOT=<NECTOStudio7>/packages/compilers/clang/clang \
  -DCMAKE_BUILD_TYPE=MinSizeRel \
  -DMIKROC_CORE_PREFIX=<NECTOStudio7>/setups/<setup-uuid>/Debug \
  -DMSDK_LINKER_SCRIPT=<NECTOStudio7>/setups/<setup-uuid>/FileLinker/r7fa4m2ad3cfp.ld \
  -S <sdk>/msdk/examples/phase0_ra4m2 -B build
cmake --build build
```

The output is `build/phase0_ra4m2.elf`.

## Try the configuration

- **Override a generated value:** add `#define MSDK_CFG_FLATTEN_LEVEL (1)` to `config/msdk_user_config.h`. It wins over the NECTO value.
- **Ask for something the MCU lacks:** add `#define MSDK_CFG_USE_CAN (1)`. The build stops with: `MSDK_CFG_USE_CAN is 1, but the selected MCU has no supported CAN module.`
