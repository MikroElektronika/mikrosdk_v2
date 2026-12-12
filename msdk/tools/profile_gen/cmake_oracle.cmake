# CMake oracle: what does today's CMake build choose for one MCU?
#
# Runs the SDK's real targets/ CMakeLists.txt files in CMake script mode
# (cmake -P), with every build command replaced by a stub that records its
# arguments instead of creating a target. No toolchain, no MikroC.Core and no
# NECTO setup are needed, and nothing is written into the source tree
# (configure_file is a stub too).
#
# Output (OUT_FILE): one record per line, fields separated by a TAB:
#   LIB   <target> <kind> <source>...          add_library
#   DEF   <target> <definition>...             target_compile_definitions
#   INC   <target> <folder>...                 target_include_directories
#   LINK  <target> <library>...                target_link_libraries
#   GDEF  <definition>...                      add_compile_definitions
#   CFG   <destination>                        configure_file
#   VAR   <name> <value>                       selected variables at the end
# Paths are absolute, with forward slashes.
#
# Inputs (-D): SDK_ROOT, OUT_FILE, MCU_NAME, CORE_NAME, _MSDK_PACKAGE_NAME_,
# and any other key of the device's sdk_config (passed by oracle.py).
# ORACLE_SUBDIR selects the folders to run: targets (default), bsp (boards), or
# a list (check_displays.py).
#
# TRANSITIONAL: this exists only to verify msdk/tools/profile_gen against the
# CMake build. It is deleted together with the CMake build.

cmake_minimum_required(VERSION 3.11)

set(PROJECT_NAME_CUSTOM "MikroSDK")
set(MikroSDK_SOURCE_DIR "${SDK_ROOT}")
set(PROJECT_SOURCE_DIR "${SDK_ROOT}")
set(CMAKE_SOURCE_DIR "${SDK_ROOT}")
get_filename_component(CMAKE_BINARY_DIR "${OUT_FILE}" DIRECTORY)
set(CMAKE_INSTALL_PREFIX "${CMAKE_BINARY_DIR}/install")
list(APPEND CMAKE_MODULE_PATH "${SDK_ROOT}/cmake")
if(NOT DEFINED REDUCE_LAYER)
    set(REDUCE_LAYER true)
endif()
if(NOT DEFINED _MSDK_HAL_LOW_LEVEL_TARGET_)
    set(_MSDK_HAL_LOW_LEVEL_TARGET_ "mikroe")
endif()

file(WRITE "${OUT_FILE}" "")

function(oracle_emit kind)
    set(line "${kind}")
    foreach(a IN LISTS ARGN)
        string(REPLACE "\\" "/" a "${a}")
        string(APPEND line "\t${a}")
    endforeach()
    file(APPEND "${OUT_FILE}" "${line}\n")
endfunction()

function(oracle_abs out)
    set(res "")
    foreach(p IN LISTS ARGN)
        if(p MATCHES "^\\$<BUILD_INTERFACE:(.*)>$")
            set(p "${CMAKE_MATCH_1}")
        elseif(p MATCHES "^\\$<")
            continue()   # $<INSTALL_INTERFACE:...> and other generator expressions
        endif()
        if(NOT IS_ABSOLUTE "${p}")
            set(p "${CMAKE_CURRENT_SOURCE_DIR}/${p}")
        endif()
        get_filename_component(p "${p}" ABSOLUTE)
        list(APPEND res "${p}")
    endforeach()
    set(${out} "${res}" PARENT_SCOPE)
endfunction()

# ----------------------------------------------------------------- stubs

function(add_library name)
    set(args ${ARGN})
    list(LENGTH args n)
    if(n GREATER 0)
        list(GET args 0 kind)
    else()
        set(kind "STATIC")
    endif()
    if(kind STREQUAL "ALIAS")
        list(GET args 1 real)
        oracle_emit(ALIAS "${name}" "${real}")
        return()
    endif()
    if(kind MATCHES "^(STATIC|SHARED|OBJECT|INTERFACE|MODULE)$")
        list(REMOVE_AT args 0)
    else()
        set(kind "STATIC")
    endif()
    set(srcs "")
    foreach(s IN LISTS args)
        if(s MATCHES "\\.(c|s|S|asm)$")
            list(APPEND srcs "${s}")
        endif()
    endforeach()
    oracle_abs(abs ${srcs})
    oracle_emit(LIB "${name}" "${kind}" ${abs})
endfunction()

function(target_compile_definitions t)
    set(defs "")
    foreach(d IN LISTS ARGN)
        if(d MATCHES "^(PUBLIC|PRIVATE|INTERFACE)$" OR d STREQUAL "code=" OR d STREQUAL "MSDK_LEGACY_CMAKE_BUILD=1")
            continue()
        endif()
        list(APPEND defs "${d}")
    endforeach()
    oracle_emit(DEF "${t}" ${defs})
endfunction()

function(target_include_directories t)
    set(dirs "")
    foreach(d IN LISTS ARGN)
        if(d MATCHES "^(PUBLIC|PRIVATE|INTERFACE|AFTER|BEFORE|SYSTEM)$")
            continue()
        endif()
        list(APPEND dirs "${d}")
    endforeach()
    oracle_abs(abs ${dirs})
    oracle_emit(INC "${t}" ${abs})
endfunction()

function(target_link_libraries t)
    set(libs "")
    foreach(l IN LISTS ARGN)
        if(NOT l MATCHES "^(PUBLIC|PRIVATE|INTERFACE)$")
            list(APPEND libs "${l}")
        endif()
    endforeach()
    oracle_emit(LINK "${t}" ${libs})
endfunction()

function(add_compile_definitions)
    oracle_emit(GDEF ${ARGN})
endfunction()

function(configure_file src dst)
    oracle_emit(CFG "${dst}")
    # dspic_core_generate_macros() fills the template with MACRO_LIST: record the lines.
    if(dst MATCHES "hal_ll_core_macros\.h$" AND DEFINED MACRO_LIST)
        string(REPLACE "
" ";" lines "${MACRO_LIST}")
        oracle_emit(CFGLINES ${lines})
    endif()
endfunction()

function(add_subdirectory dir)
    if(NOT IS_ABSOLUTE "${dir}")
        set(dir "${CMAKE_CURRENT_SOURCE_DIR}/${dir}")
    endif()
    get_filename_component(dir "${dir}" ABSOLUTE)
    set(CMAKE_CURRENT_SOURCE_DIR "${dir}")
    set(CMAKE_CURRENT_BINARY_DIR "${CMAKE_BINARY_DIR}/sub")
    include("${dir}/CMakeLists.txt")
endfunction()

function(get_target_property out)
    set(${out} "${out}-NOTFOUND" PARENT_SCOPE)
endfunction()
function(get_directory_property out)
    set(${out} "" PARENT_SCOPE)
endfunction()

foreach(cmd project find_package install set_target_properties set_property target_sources
            target_compile_options target_link_options add_compile_options add_dependencies
            include_directories link_directories execute_process enable_language
            write_basic_package_version_file configure_package_config_file add_custom_target
            add_custom_command add_executable)
    # A function that does nothing, under each of these names.
    cmake_language(EVAL CODE "function(${cmd})\nendfunction()")
endforeach()

# ------------------------------------------------------------------ run

# utils.cmake loads CMakePackageConfigHelpers, which defines these two again,
# and the SDK includes utils.cmake more than once. A macro (not a function, so
# the included file still sets variables in the caller's scope) re-applies the
# stubs after every include.
macro(oracle_restub)
    foreach(oracle_cmd write_basic_package_version_file configure_package_config_file)
        cmake_language(EVAL CODE "function(${oracle_cmd})
endfunction()")
    endforeach()
endmacro()
macro(include)
    _include(${ARGV})
    oracle_restub()
endmacro()

include(utils)

set(CMAKE_CURRENT_SOURCE_DIR "${SDK_ROOT}")
if(NOT DEFINED ORACLE_SUBDIR)
    set(ORACLE_SUBDIR targets)
endif()
foreach(oracle_dir IN LISTS ORACLE_SUBDIR)
    add_subdirectory(${oracle_dir})
endforeach()

foreach(v MCU_NAME CORE_NAME _MSDK_PACKAGE_NAME_)
    oracle_emit(VAR "${v}" "${${v}}")
endforeach()
oracle_emit(END)
