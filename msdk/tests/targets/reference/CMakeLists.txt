## Reference build for msdk/tests/targets/check_targets.py.
##
## Configures only the converted layers of today's CMake build (HAL_LL, ARM
## core, HAL, DRV, platform, LOG, display stack), with the SDK's own
## cmake/utils.cmake functions, so CMake writes the exact compile commands it
## uses today (CMAKE_EXPORT_COMPILE_COMMANDS). Nothing is compiled.
##
## The full SDK configure also needs flash/RAM limits and more NECTO inputs that
## do not change these layers; this project skips them.
##
## Required cache variables: MSDK_ROOT, MCU_NAME, CORE_NAME and the device's
## sdk_config values (_MSDK_HAL_LOW_LEVEL_TARGET_, _MSDK_PACKAGE_NAME_, ...).
## The display stack needs the board's and the display's sdk_config values too
## (_MSDK_BOARD_NAME_, _MSDK_TFT_BOARD_, ...); without a display it is left out, as
## NECTO does (MSDK_BUILD_TFT_MODULES).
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
if(DEFINED _MSDK_TFT_BOARD_)
    set(MSDK_BUILD_TFT_MODULES TRUE)
else()
    set(MSDK_BUILD_TFT_MODULES FALSE)
endif()
add_subdirectory("${MSDK_ROOT}/api" api)
## generic_pointer.h: used by the PIC18 and AVR SPI low level.
add_subdirectory("${MSDK_ROOT}/bsp/generic" bsp_generic)
## The board package, and what needs it: in today's build they are always
## configured, and NECTO always has a board.
if(DEFINED _MSDK_BOARD_NAME_)
    add_subdirectory("${MSDK_ROOT}/bsp/board" bsp_board)
    add_subdirectory("${MSDK_ROOT}/middleware/lcd" middleware/lcd)
    add_subdirectory("${MSDK_ROOT}/middleware/glcd" middleware/glcd)
    memory_test_check(enough_memory)
    if(enough_memory STREQUAL "true")
        add_subdirectory("${MSDK_ROOT}/middleware/filesystem" middleware/filesystem)
        add_subdirectory("${MSDK_ROOT}/middleware/physical_drive" middleware/physical_drive)
    endif()
endif()
if(MSDK_BUILD_TFT_MODULES)
    ## The display parts of components/CMakeLists.txt and middleware/CMakeLists.txt
    ## (the rest of those folders is not converted yet).
    if(${_MSDK_TFT_BOARD_} MATCHES "^TFT_BOARD_EASY$")
        set(display_dirs components/tft7 middleware/ili9341 middleware/tp_mikroe)
    else()
        if(${_MSDK_TFT_BOARD_} MATCHES "^IPS_DISPLAY_[12]_CLICK$")
            set(display_dirs components/ips)
        else()
            set(display_dirs components/tft8)
        endif()
        list(APPEND display_dirs middleware/ssd1963 middleware/ft5xx6 middleware/stmpe811
            middleware/tsc2003 middleware/st7789)
        if(NOT(${TOOLCHAIN_ID} STREQUAL "mikrocavr"))
            list(APPEND display_dirs middleware/ft800)
        endif()
    endif()
    foreach(dir IN LISTS display_dirs ITEMS middleware/touch_controller)
        add_subdirectory("${MSDK_ROOT}/${dir}" ${dir})
    endforeach()
endif()
## SPI Ethernet: needs no board.
add_subdirectory("${MSDK_ROOT}/middleware/ethernet" middleware/ethernet)
add_subdirectory("${MSDK_ROOT}/components/ethernet" components/ethernet)
## USB with TinyUSB: needs no board. middleware/hw and thirdparty/usb test the same things.
check_usb_components(has_usb has_usb_interrupts usb_module_list)
if((TOOLCHAIN_LANGUAGE STREQUAL "GNU") AND (has_usb STREQUAL "true"))
    check_usb_requirements(enough_memory)
    if(enough_memory STREQUAL "true")
        add_subdirectory("${MSDK_ROOT}/middleware/hw/hw_usb" middleware/hw/hw_usb)
        ## __PROJECT_MIKROSDK_MIKROE__ is set when CMAKE_PROJECT_NAME is MikroSDK, as it is here.
        add_subdirectory("${MSDK_ROOT}/thirdparty/usb/tinyusb" thirdparty/usb/tinyusb)
        ## The generated files are in the build folder (see cmake/utils.cmake).
        foreach(property SOURCES INCLUDE_DIRECTORIES INTERFACE_INCLUDE_DIRECTORIES)
            get_target_property(value lib_tinyusb ${property})
            foreach(dir config:usb_config isr/src:usb_isr isr/include:usb_isr)
                string(REPLACE ":" ";" dir "${dir}")
                list(GET dir 0 from)
                list(GET dir 1 to)
                string(REPLACE "${MSDK_ROOT}/thirdparty/usb/tinyusb/${from}" "${CMAKE_BINARY_DIR}/${to}" value "${value}")
            endforeach()
            set_target_properties(lib_tinyusb PROPERTIES ${property} "${value}")
        endforeach()
        set_property(DIRECTORY "${MSDK_ROOT}/thirdparty/usb/tinyusb" PROPERTY
            COMPILE_DEFINITIONS "CFG_TUSB_CONFIG_FILE=${CMAKE_BINARY_DIR}/usb_config/")
    endif()
endif()
## Ethernet MAC with CycloneTCP. middleware/hw and thirdparty test the same things,
## except that today NECTO offers it for GCC and XC32 only. check_targets.py compares with Clang.
if(TOOLCHAIN_ID MATCHES "^(gcc_arm_none_eabi|clang-llvm|mchp_xc32)$")
    check_eth_components(has_eth eth_module_list)
    if(has_eth STREQUAL "true")
        check_eth_requirements(enough_memory)
    endif()
    if((has_eth STREQUAL "true") AND (enough_memory STREQUAL "true"))
        if(NOT DEFINED _MSDK_BOARD_NAME_)
            set(_MSDK_BOARD_NAME_ "NONE")  # NECTO always has a board; hw_eth tests its name
        endif()
        add_subdirectory("${MSDK_ROOT}/middleware/hw/hw_eth" middleware/hw/hw_eth)
        add_subdirectory("${MSDK_ROOT}/thirdparty/ethernet" thirdparty/ethernet)
        ## The generated eth_driver.h is in the build folder (see cmake/utils.cmake).
        get_target_property(value lib_cyclone_tcp_config SOURCES)
        list(REMOVE_ITEM value "./eth_driver.h")
        set_target_properties(lib_cyclone_tcp_config PROPERTIES SOURCES "${value}")
        target_include_directories(lib_cyclone_tcp_config BEFORE PUBLIC "${CMAKE_BINARY_DIR}/eth_config")
        ## hw_eth.h, eth_driver.h and the PHY chip are used by the application only.
        add_library(eth_user STATIC "${CMAKE_CURRENT_LIST_DIR}/eth_user.c")
        target_link_libraries(eth_user PRIVATE MikroSDK.Ethernet.CycloneTCP)
        get_target_property(std lib_cyclone_tcp C_STANDARD)
        if(std)
            set_target_properties(eth_user PROPERTIES C_STANDARD ${std})
        endif()
    endif()
endif()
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

## lvgl_common.h is compiled into the LVGL port, which comes later: a file that
## includes it stands in for that. CMake adds the library for GNU toolchains only.
if(TARGET MikroSDK.LVGL.Common)
    add_library(lvgl_common_user STATIC "${CMAKE_CURRENT_LIST_DIR}/lvgl_common_user.c")
    target_link_libraries(lvgl_common_user PRIVATE MikroSDK.LVGL.Common)
    get_target_property(std lib_hal_gpio C_STANDARD)
    if(std)
        set_target_properties(lvgl_common_user PROPERTIES C_STANDARD ${std})
    endif()
endif()

## LVGL: thirdparty/CMakeLists.txt tests the same things. NECTO's TOOLCHAIN_LANGUAGE
## is XC8 for XC8 and MikroC for AVR, which have no LVGL.
if(MSDK_BUILD_TFT_MODULES AND (TOOLCHAIN_LANGUAGE STREQUAL "GNU")
   AND NOT (TOOLCHAIN_ID MATCHES "^(mchp_xc16|mchp_xc8|mikrocavr)$"))
    set(BUILD_LVGL_FROM_NECTO TRUE)  # only skips the install
    add_subdirectory("${MSDK_ROOT}/thirdparty/lvgl" thirdparty/lvgl)
    ## What an application sees of LVGL and its configuration.
    add_library(lvgl_user STATIC "${CMAKE_CURRENT_LIST_DIR}/lvgl_user.c")
    target_link_libraries(lvgl_user PRIVATE MikroSDK.LVGL)
    get_target_property(std lvgl C_STANDARD)
    if(std)
        set_target_properties(lvgl_user PROPERTIES C_STANDARD ${std})
    endif()
endif()

## hal/interface names the vendor include folders as ${CMAKE_SOURCE_DIR}/targets/...,
## which in this project is this folder: point them at the SDK instead.
get_target_property(hal_interface_incs lib_hal_interface INTERFACE_INCLUDE_DIRECTORIES)
string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/" "${MSDK_ROOT}/" hal_interface_incs "${hal_interface_incs}")
set_target_properties(lib_hal_interface PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${hal_interface_incs}")
