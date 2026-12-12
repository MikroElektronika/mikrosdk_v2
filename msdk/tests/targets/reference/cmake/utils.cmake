## Wrapper for the SDK's cmake/utils.cmake (reference build only).
##
## Every SDK CMakeLists.txt that runs include(utils) lands here first: load the
## real functions, then replace the two that install files. Package export
## and header install do not change compile commands.
## Once is enough (it only defines functions), and loading it again would undo
## the replacements.
include_guard(GLOBAL)
include("${MSDK_ROOT}/cmake/utils.cmake")

function(mikrosdk_install)
endfunction()

function(install_headers)
endfunction()

## cmake/flattenUtils.cmake writes flatten_me.h into the source tree, with the
## same content for every device (no flattening). Parallel configures would
## write it at the same time, so only the first one writes it
## (check_targets.py configures one device before the others).
## The body is cmake/flattenUtils.cmake's.
macro(flatten_code_level_selection fileDestination fileList)
    set(extra_args ${ARGN})
    list(LENGTH extra_args extra_count)
    if((${extra_count} GREATER 0) AND (NOT EXISTS "${fileDestination}/${fileList}"))
        set(MACRO_LIST1 "")
        set(MACRO_LIST2 "")
        list(GET extra_args 0 FLATTEN_ME)
        list(GET extra_args 1 FLATTEN_LEVEL)
        if(${FLATTEN_ME} STREQUAL "false")
            string(APPEND MACRO_LIST1 "#undef FLATTEN_ME\n")
        else()
            string(APPEND MACRO_LIST1 "#define FLATTEN_ME\n\n")
            string(APPEND MACRO_LIST2 "// Flatten level selection.\n")
            string(APPEND MACRO_LIST2 "#define FLATTEN_ME_LEVEL ${FLATTEN_LEVEL}\n")
        endif()
        configure_file(${MSDK_ROOT}/cmake/InstallHeadersFlatten.cmake.in ${fileDestination}/${fileList})
    endif()
endmacro()

## cmake/usbUtils.cmake writes tusb_config.h and usb_isr_routines.c/.h into the
## source tree, different for each device. Write them into the build folder
## instead; CMakeLists.txt points lib_tinyusb there. Calling the SDK's macro by
## its old name with a leading underscore is how CMake reaches a replaced one.
macro(usb_generate_config fileDestination fileList)
    _usb_generate_config("${CMAKE_BINARY_DIR}/usb_config" "${fileList}" ${ARGN})
endmacro()
macro(usb_generate_isr_source fileDestination fileList)
    _usb_generate_isr_source("${CMAKE_BINARY_DIR}/usb_isr" "${fileList}")
endmacro()
macro(usb_generate_isr_header fileDestination fileList)
    _usb_generate_isr_header("${CMAKE_BINARY_DIR}/usb_isr" "${fileList}")
endmacro()

## cmake/ethUtils.cmake writes eth_driver.h into the source tree: the same as above.
function(set_active_driver fileDestination fileList)
    _set_active_driver("${CMAKE_BINARY_DIR}/eth_config" "${fileList}")
endfunction()

## cmake/dsPicUtils.cmake writes the dsPIC core's hal_ll_core_macros.h into
## the source tree (targets/pic_16bit/mikroe/core/include), with values that
## differ per device. Parallel configures would overwrite each other, so this
## build writes it into its own build folder instead, which comes first on the
## include path of every target (include_directories(BEFORE) in the directory
## that adds targets/). The body is cmake/dsPicUtils.cmake's, apart from the
## destination.
macro(dspic_core_generate_macros fileDestination fileList)
    set(extra_args ${ARGN})
    list(LENGTH extra_args extra_count)
    if(${extra_count} GREATER 0)
        set(MACRO_LIST "")
        foreach(ARGUMENT ${extra_args})
            string(APPEND MACRO_LIST "#define ${ARGUMENT}\n")
        endforeach()
        configure_file(${MSDK_ROOT}/cmake/InstallHeadersCore.cmake.in ${MSDK_DSPIC_CORE_MACROS_DIR}/${fileList})
    endif()
endmacro()
