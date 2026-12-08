## Clang for ARM, Cortex-M33 with FPU (CORE_NAME M33EF).
## Flags copied from the MikroC.Core package (cmake/coreUtils.cmake, set_flags,
## M33EF branch) so the result is comparable with today's NECTO builds.
## Pass -DCLANG_ROOT=<folder containing bin/clang.exe>.
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

if(NOT DEFINED CLANG_ROOT)
    message(FATAL_ERROR "Set -DCLANG_ROOT=<LLVM Embedded Toolchain for Arm folder>")
endif()
## CMake's compiler checks re-read this file in a scratch project.
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES CLANG_ROOT)
if(CMAKE_HOST_WIN32)
    set(host_exe_suffix ".exe")
else()
    set(host_exe_suffix "")
endif()
set(CMAKE_C_COMPILER "${CLANG_ROOT}/bin/clang${host_exe_suffix}")

set(MSDK_CORE_FLAGS
    -std=gnu99 -mcpu=cortex-m33 -mthumb -mfloat-abi=hard
    -ffunction-sections -fdata-sections -fno-common -fmessage-length=0
    -Wno-int-conversion -Wno-incompatible-function-pointer-types
)
add_compile_options(${MSDK_CORE_FLAGS})
add_link_options(${MSDK_CORE_FLAGS} --specs=nosys.specs -Wl,-gc-sections,--print-memory-usage)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
