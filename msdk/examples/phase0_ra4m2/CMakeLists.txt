## Phase 0 spike: a user project that compiles mikroSDK from source.
##
## This stands in for the project NECTO generates. It knows nothing about
## MCUs: it adds the SDK files listed in the manifest, the project's config/
## folder, and the unchanged MikroC.Core package (core headers, lib_core,
## startup file, linker script). All SDK selection happens in headers.
##
## Cache variables (see README.md in this folder):
##   MIKROC_CORE_PREFIX - required: folder holding lib/cmake/MikroC.Core (a NECTO setup's Debug/ or Release/)
##   MSDK_LINKER_SCRIPT - required: MCU linker script from the core package
##   MSDK_STARTUP_FILE  - optional: only for cores that ship an assembly
##                        startup (.s/.S). A C startup is already in lib_core.
cmake_minimum_required(VERSION 3.19)

project(phase0_ra4m2 LANGUAGES C)

set(MSDK_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../.." CACHE PATH "mikroSDK root")
set(MSDK_MANIFEST "arm_renesas" CACHE STRING "SDK file list in msdk/manifest/ (from the MCU profile's target)")
set(MSDK_STARTUP_FILE "" CACHE FILEPATH "Assembly startup file, if the core package has one")
get_filename_component(MSDK_ROOT "${MSDK_ROOT}" ABSOLUTE)

if(MSDK_STARTUP_FILE)
    enable_language(ASM)
endif()

foreach(var MIKROC_CORE_PREFIX MSDK_LINKER_SCRIPT)
    if(NOT DEFINED ${var})
        message(FATAL_ERROR "Set -D${var}=... (see README.md)")
    endif()
endforeach()

## --- SDK file list: static, no logic -----------------------------------
file(READ "${MSDK_ROOT}/msdk/manifest/${MSDK_MANIFEST}.json" manifest)
string(JSON manifest_version GET "${manifest}" manifest_version)
if(NOT manifest_version EQUAL 1)
    message(FATAL_ERROR "Unsupported manifest_version ${manifest_version}")
endif()

set(msdk_include_dirs "")
string(JSON count LENGTH "${manifest}" include_dirs)
math(EXPR last "${count} - 1")
foreach(i RANGE ${last})
    string(JSON dir GET "${manifest}" include_dirs ${i})
    list(APPEND msdk_include_dirs "${MSDK_ROOT}/${dir}")
endforeach()

set(msdk_sources "")
string(JSON count LENGTH "${manifest}" sources)
math(EXPR last "${count} - 1")
foreach(i RANGE ${last})
    string(JSON src GET "${manifest}" sources ${i})
    list(APPEND msdk_sources "${MSDK_ROOT}/${src}")
endforeach()

## Optional groups: added only when their module is on (NECTO knows the selected
## modules; here they are passed in, e.g. -DMSDK_MODULES=FILE_SYSTEM).
set(MSDK_MODULES "" CACHE STRING "Modules that are on and may need a group of files")
string(JSON count ERROR_VARIABLE no_groups LENGTH "${manifest}" groups)
if(NOT no_groups AND count GREATER 0)
    math(EXPR last "${count} - 1")
    foreach(i RANGE ${last})
        string(JSON name GET "${manifest}" groups ${i})
        file(READ "${MSDK_ROOT}/msdk/manifest/groups/${name}.json" group)
        string(JSON module GET "${group}" module)
        if(module IN_LIST MSDK_MODULES)
            foreach(key include_dirs sources)
                string(JSON n LENGTH "${group}" ${key})
                if(n GREATER 0)
                    math(EXPR end "${n} - 1")
                    foreach(j RANGE ${end})
                        string(JSON path GET "${group}" ${key} ${j})
                        list(APPEND msdk_${key} "${MSDK_ROOT}/${path}")
                    endforeach()
                endif()
            endforeach()
        endif()
    endforeach()
endif()

## --- MikroC.Core: external, unchanged ----------------------------------
list(APPEND CMAKE_PREFIX_PATH "${MIKROC_CORE_PREFIX}/lib/cmake")
find_package(MikroC.Core REQUIRED)

## --- The application --------------------------------------------------
add_executable(${PROJECT_NAME}
    main.c
    ${msdk_sources}
    ${MSDK_STARTUP_FILE}
)
set_target_properties(${PROJECT_NAME} PROPERTIES C_STANDARD 99 SUFFIX ".elf")

## The project's config/ folder comes first: it holds msdk_user_config.h and
## msdk_necto_config.h, which every SDK source includes via msdk_config.h.
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/config"
    ${msdk_include_dirs}
)

target_link_libraries(${PROJECT_NAME} PRIVATE MikroC.Core)
target_link_options(${PROJECT_NAME} PRIVATE
    "-T${MSDK_LINKER_SCRIPT}"
    "-Wl,-Map=${PROJECT_NAME}.map"
)
