## Wrapper for the SDK's cmake/utils.cmake (reference build only).
##
## Every SDK CMakeLists.txt that runs include(utils) lands here first: load the
## real functions, then replace the two that install files. Package export
## and header install do not change compile commands.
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
