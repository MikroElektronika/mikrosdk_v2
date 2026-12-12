## Toolchain for the RX reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only writes compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC      - rx-elf-gcc (GCC for Renesas RX), or any clang with the
##                       ARM backend as a stand-in preprocessor
##   MSDK_TEST_CPU     - -misa value, e.g. v3
##   MSDK_TEST_SYSROOT - clang only, optional: C library headers (see toolchain-clang-arm.cmake)
##
## clang cannot compile RX code. It is there for CI, where rx-elf-gcc is not
## available: the RX sources test no compiler macros, so selection and
## preprocessed text can be compared with any 32-bit compiler.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR rx)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU MSDK_TEST_SYSROOT)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
if(MSDK_TEST_CC MATCHES "clang")
    set(CMAKE_C_COMPILER_TARGET arm-none-eabi)
    if(MSDK_TEST_SYSROOT)
        add_compile_options("--sysroot=${MSDK_TEST_SYSROOT}")
    endif()
    add_compile_options(-mcpu=cortex-m4 -mthumb -mfloat-abi=soft)
else()
    add_compile_options(-misa=${MSDK_TEST_CPU})
endif()
## Implicit declarations and pointer conversions: errors in GCC 14. The
## stub MikroC.Core's delays.h is empty, in both builds.
add_compile_options(-std=gnu99 -ffunction-sections -fdata-sections -fno-common
    -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-function-declaration)

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
