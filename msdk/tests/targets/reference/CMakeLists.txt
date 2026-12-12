## Reference build for msdk/tests/targets/check_targets.py.
##
## Configures only the converted layers of today's CMake build (HAL_LL, ARM
## core, HAL, DRV, platform, LOG), with the SDK's own
## cmake/utils.cmake functions, so CMake writes the exact compile commands it
## uses today (CMAKE_EXPORT_COMPILE_COMMANDS). Nothing is compiled.
##
## The full SDK configure also needs a board, a display, flash/RAM limits and
## more NECTO inputs that do not change these layers; this project
## skips them.
##
## Required cache variables: MSDK_ROOT, MCU_NAME, CORE_NAME and the device's
## sdk_config values (_MSDK_HAL_LOW_LEVEL_TARGET_, _MSDK_PACKAGE_NAME_, ...).
## MikroC.Core must be findable (a stub package is enough: only its include
## folder is used).
##
## TRANSITIONAL: deleted together with the CMake build.
cmake_minimum_required(VERSION 3.19)

project(MikroSDK LANGUAGES C)

if(NOT DEFINED MSDK_ROOT)
    message(FATAL_ERROR "Set -DMSDK_ROOT=<mikroSDK root>")
endif()
get_filename_component(MSDK_ROOT "${MSDK_ROOT}" ABSOLUTE)

## The SDK's CMake files expect to be the top-level project. Paths built from
## ${PROJECT_SOURCE_DIR} (flatten_me.h) work once it points at the SDK;
## CMAKE_SOURCE_DIR is reset in every directory, so hal/interface is fixed up
## after it is configured (below).
## mikrosdk_add_library() adds ${MikroSDK_SOURCE_DIR}/msdk/include.
set(PROJECT_SOURCE_DIR "${MSDK_ROOT}")
set(PROJECT_NAME_CUSTOM "MikroSDK")
set(MikroSDK_SOURCE_DIR "${MSDK_ROOT}")
if(NOT DEFINED REDUCE_LAYER)
    set(REDUCE_LAYER true)
endif()
## platform/CMakeLists.txt builds the trace for NECTO only, and its code only in
## a Debug build. The flags stay the same: -g would put paths in the objects.
set(IS_BARE_METAL FALSE)
set(IS_NECTO TRUE)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_C_FLAGS_DEBUG "")
if(NOT DEFINED TOOLCHAIN_LANGUAGE)
    set(TOOLCHAIN_LANGUAGE "GNU")
endif()

## The SDK's CMakeLists.txt leaves this out for XC8 (TOOLCHAIN_ID mchp_xc8).
if(NOT CMAKE_C_COMPILER_ID STREQUAL "XC8CC")
    add_compile_options("-fms-extensions")
endif()

find_package(MikroC.Core REQUIRED)

set(CMAKE_STATIC_LIBRARY_PREFIX "")
## cmake/utils.cmake here wraps the SDK's one (package install is skipped).
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake" "${MSDK_ROOT}/cmake")
include(utils)
include(GNUInstallDirs)

## dsPIC: hal_ll_core_macros.h is generated here, not in the source tree
## (see cmake/utils.cmake). Directory include folders come before the ones
## targets add, so every target finds this copy first.
set(MSDK_DSPIC_CORE_MACROS_DIR "${CMAKE_BINARY_DIR}/dspic_core_macros")
include_directories(BEFORE "${MSDK_DSPIC_CORE_MACROS_DIR}")

add_subdirectory("${MSDK_ROOT}/platform" platform)
add_subdirectory("${MSDK_ROOT}/api/log" api_log)
## generic_pointer.h: used by the PIC18 and AVR SPI low level.
add_subdirectory("${MSDK_ROOT}/bsp/generic" bsp_generic)
add_subdirectory("${MSDK_ROOT}/hal" hal)
add_subdirectory("${MSDK_ROOT}/drv" drv)
add_subdirectory("${MSDK_ROOT}/targets" targets)

## The trace wrappers are compiled into the application that links the trace.
if(TARGET MikroSDK.Trace)
    file(WRITE "${CMAKE_BINARY_DIR}/trace_user.c" "int trace_user;\n")
    add_library(trace_user STATIC "${CMAKE_BINARY_DIR}/trace_user.c")
    target_link_libraries(trace_user PRIVATE MikroSDK.Trace)
    ## As mikrosdk_add_library() does: same flags as the SDK's own libraries.
    get_target_property(std lib_hal_gpio C_STANDARD)
    if(std)
        set_target_properties(trace_user PROPERTIES C_STANDARD ${std})
    endif()
endif()

## hal/interface names the vendor include folders as ${CMAKE_SOURCE_DIR}/targets/...,
## which in this project is this folder: point them at the SDK instead.
get_target_property(hal_interface_incs lib_hal_interface INTERFACE_INCLUDE_DIRECTORIES)
string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "${MSDK_ROOT}/" hal_interface_incs "${hal_interface_incs}")
set_target_properties(lib_hal_interface PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${hal_interface_incs}")
