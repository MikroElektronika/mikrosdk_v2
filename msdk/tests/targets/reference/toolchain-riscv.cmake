## Toolchain for the RISC-V reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only writes compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC      - riscv32-unknown-elf-gcc / riscv-none-embed-gcc, or a
##                       clang with the RISC-V backend
##   MSDK_TEST_CPU     - -march value, e.g. rv32imac
##   MSDK_TEST_SYSROOT - clang only: C library headers for RISC-V, e.g. the
##                       riscv-none-embed folder of the GCC package
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv32)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU MSDK_TEST_SYSROOT)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
if(MSDK_TEST_CC MATCHES "clang")
    set(CMAKE_C_COMPILER_TARGET riscv32-unknown-elf)
    add_compile_options("--sysroot=${MSDK_TEST_SYSROOT}" -Wno-int-conversion
        -Wno-incompatible-function-pointer-types)
endif()
## Implicit declarations: the stub MikroC.Core's delays.h is empty, in both builds.
add_compile_options(-march=${MSDK_TEST_CPU} -mabi=ilp32 -std=gnu99
    -ffunction-sections -fdata-sections -fno-common
    -Wno-implicit-function-declaration)

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
