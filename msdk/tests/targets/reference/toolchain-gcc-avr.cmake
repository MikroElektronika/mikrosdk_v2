## Toolchain for the AVR reference build (msdk/tests/targets/check_targets.py).
## Nothing is compiled: CMake only writes compile_commands.json. Both builds in the comparison use these flags.
##
##   MSDK_TEST_CC  - avr-gcc executable
##   MSDK_TEST_CPU - -mmcu value: an architecture (avr5, avr51), not a device.
##                   The SDK does not use avr-gcc's device headers, and older
##                   avr-gcc versions do not know every device.
##
## NECTO builds AVR only with mikroC, which is out of scope here. avr-gcc stands
## in for it: the check compares what the SDK selects and preprocesses.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES MSDK_TEST_CC MSDK_TEST_CPU)

set(CMAKE_C_COMPILER "${MSDK_TEST_CC}")
add_compile_options(-mmcu=${MSDK_TEST_CPU} -std=gnu99)

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE NEVER)
