## Toolchain for the PIC18 reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only writes compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC  - xc8-cc executable (Microchip XC8)
##   MSDK_TEST_CPU - -mcpu value: the MCU name without "PIC", e.g. 18F47K42
##   MSDK_TEST_DFP - optional: xc8 folder of the device's unpacked family pack
##                   (XC8 v4 ships without PIC18 device files)
##
## The flags are NECTO's xc8Toolchain.cmake template without its debug-only
## -D__DEBUG and the memory summary.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU MSDK_TEST_DFP)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
## CMake does not know XC8: name it as NECTO does. CMake's compiler test needs
## NECTO's Platform/XC8.cmake (XC8 writes .p1 files, not .obj), so skip it:
## the checker runs the compiler itself.
set(CMAKE_C_COMPILER_ID "XC8CC")
set(CMAKE_C_COMPILER_ID_RUN 1)
set(CMAKE_C_COMPILER_WORKS TRUE)
add_compile_options(-mcpu=${MSDK_TEST_CPU})
if(MSDK_TEST_DFP)
    add_compile_options("-mdfp=${MSDK_TEST_DFP}")
endif()

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
