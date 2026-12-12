## Toolchain for the dsPIC/PIC24 reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only needs a working C compiler to write
## compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC  - xc16-gcc executable (Microchip XC16)
##   MSDK_TEST_CPU - -mcpu value: the MCU name without "dsPIC" or "PIC",
##                   e.g. 33EP512MU810
##
## The flags are NECTO's xc16Toolchain.cmake template without its debug-only
## -D__DEBUG and -fframe-base-loclist, and without the linker flags.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
## Implicit declarations: the stub MikroC.Core's delays.h is empty, in both builds.
add_compile_options(-mcpu=${MSDK_TEST_CPU} -mconst-in-data -ffunction-sections -fdata-sections
    -Wno-implicit-function-declaration)

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
