# What do today's cmake/usbUtils.cmake and cmake/ethUtils.cmake generate for an MCU?
#
# Runs the real functions in CMake script mode, once per line of MCU_LIST, and
# writes the generated files to OUT/<MCU>/. OUT/<MCU>/has.txt says whether CMake
# builds USB and Ethernet for the MCU, OUT/<MCU>/usb.txt which usb_hw.h folder
# and which TinyUSB device drivers it uses. Run by check_generated.py.
#
# TRANSITIONAL: deleted together with the CMake build.
#
# Inputs (-D): SDK_ROOT, MCU_LIST (file, one "MCU_NAME CORE_NAME" per line), OUT.

cmake_minimum_required(VERSION 3.17)

set(PROJECT_SOURCE_DIR "${SDK_ROOT}")
set(CMAKE_SOURCE_DIR "${SDK_ROOT}")
set(TOOLCHAIN_LANGUAGE "GNU")
set(TOOLCHAIN_ID "gcc_arm_none_eabi")
list(APPEND CMAKE_MODULE_PATH "${SDK_ROOT}/cmake")
include(utils)

function(generate MCU_NAME CORE_NAME OSC)
    set(dir "${OUT}/${MCU_NAME}")
    check_usb_components(has_usb has_usb_interrupts usb_modules)
    check_eth_components(has_eth eth_modules)
    file(WRITE "${dir}/has.txt" "${has_usb} ${has_eth} ${usb_modules}")
    if(has_usb STREQUAL "true")
        usb_get_mcu_opt(opt)
        usb_generate_config("${dir}" tusb_config.h ${opt})
        usb_generate_isr_source("${dir}" usb_isr_routines.c)
        usb_generate_isr_header("${dir}" usb_isr_routines.h)
        usb_set_init_sequence(usb_hw)
        usb_get_device_lib_files(drivers headers)
        string(REGEX REPLACE "[^;]*/lib/portable/" "" drivers "${drivers}")
        file(WRITE "${dir}/usb.txt" "${usb_hw} ${drivers}")
    endif()
    if(has_eth STREQUAL "true")
        set_active_driver("${dir}" eth_driver.h)
    endif()
endfunction()

file(STRINGS "${MCU_LIST}" mcus)
foreach(mcu IN LISTS mcus)
    string(REPLACE " " ";" mcu "${mcu}")
    list(GET mcu 0 name)
    list(GET mcu 1 core)
    generate("${name}" "${core}" 48)
endforeach()
