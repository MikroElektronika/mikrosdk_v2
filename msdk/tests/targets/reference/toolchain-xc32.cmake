## Toolchain for the PIC32 reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only needs a working C compiler to write
## compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC  - xc32-gcc executable (Microchip XC32)
##   MSDK_TEST_CPU - -mprocessor value: the MCU name without "PIC", e.g. 32MX795F512L
##   MSDK_TEST_DFP - optional: unpacked family pack of the device
##                   (XC32 v5 and newer ship without PIC32MX/MZ device files)
##
## The flags are NECTO's xc32Toolchain.cmake template without its debug-only
## -D__DEBUG and -fframe-base-loclist.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU MSDK_TEST_DFP)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
## Implicit declarations: the stub MikroC.Core's delays.h is empty, in both builds.
add_compile_options(-mprocessor=${MSDK_TEST_CPU} -ffunction-sections -fdata-sections -mlong-calls
    -Wno-implicit-function-declaration)
if(MSDK_TEST_DFP)
    add_compile_options("-mdfp=${MSDK_TEST_DFP}")
endif()

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
