## Toolchain for the reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only needs a working C compiler to write
## compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC      - clang executable (any clang with the ARM backend)
##   MSDK_TEST_CPU     - -mcpu value, e.g. cortex-m4
##   MSDK_TEST_SYSROOT - optional: C library headers for arm-none-eabi, e.g.
##                       /usr/lib/arm-none-eabi (Debian/Ubuntu libnewlib-arm-none-eabi).
##                       Not needed with the LLVM Embedded Toolchain for Arm.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU MSDK_TEST_SYSROOT)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
set(CMAKE_C_COMPILER_TARGET arm-none-eabi)
if(MSDK_TEST_SYSROOT)
    add_compile_options("--sysroot=${MSDK_TEST_SYSROOT}")
endif()
## -Wno-int-conversion and -Wno-incompatible-function-pointer-types: as in
## NECTO's core flags. Implicit declarations: the stub MikroC.Core's delays.h
## is empty, in both builds.
add_compile_options(-mcpu=${MSDK_TEST_CPU} -mthumb -mfloat-abi=soft -std=gnu99
    -ffunction-sections -fdata-sections -fno-common
    -Wno-int-conversion -Wno-incompatible-function-pointer-types
    -Wno-implicit-function-declaration -Wno-error=implicit-function-declaration)

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
