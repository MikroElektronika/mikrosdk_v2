## ./cmake/mikrosdkProject.cmake
#############################################################################
## Builds mikroSDK as part of an application project, from the SDK sources,
## instead of linking a prebuilt SDK installation.
##
## The SDK sources are not copied: they are used from MIKROSDK_SOURCE_DIR and
## only built into the application's build tree (${CMAKE_BINARY_DIR}/mikrosdk).
## Files the SDK generates for the selected MCU/board go to that build tree as
## well, so the same sources can be shared by any number of projects.
##
## Every SDK library keeps its name (e.g. MikroSDK.Driver.GPIO.Out) and gets a
## package config in ${CMAKE_BINARY_DIR}/mikrosdk_packages, so the existing
##     find_package(MikroSDK.Driver.GPIO.Out REQUIRED)
##     target_link_libraries(<app> PUBLIC MikroSDK.Driver.GPIO.Out)
## calls of the application and of Click libraries work unchanged. The SDK is
## added with EXCLUDE_FROM_ALL, so only the libraries the application links
## are built.
##
## Usage, either:
##  - pass -DCMAKE_PROJECT_INCLUDE=<sdk>/cmake/mikrosdkProject.cmake and
##    -DMIKROSDK_SOURCE_DIR=<sdk> when configuring the application (NECTO
##    Studio does this); the SDK is then added right after the application's
##    top-level project() call, or
##  - include this file after project() in the application's CMakeLists.txt
##    and call mikrosdk_add_to_project().
## Both may be combined: the SDK is added only once.
##
## Single core MCUs only: both cores of a dual core MCU would need their own
## copy of every SDK target, under the same names. For those, NECTO Studio
## builds and installs the SDK once per core, as a separate CMake build.
#############################################################################
include_guard(GLOBAL)

function(mikrosdk_add_to_project)
    get_property(_added GLOBAL PROPERTY MSDK_ADDED_TO_PROJECT)
    if(_added)
        return()
    endif()

    if(NOT MIKROSDK_SOURCE_DIR)
        message(FATAL_ERROR "mikroSDK: MIKROSDK_SOURCE_DIR is not set.")
    endif()
    if(NOT EXISTS ${MIKROSDK_SOURCE_DIR}/CMakeLists.txt)
        message(FATAL_ERROR "mikroSDK: no SDK sources in MIKROSDK_SOURCE_DIR (${MIKROSDK_SOURCE_DIR}).")
    endif()
    if(MCU_IS_DUALCORE)
        message(FATAL_ERROR "mikroSDK: building the SDK as part of the project is not supported for dual core MCUs.")
    endif()

    set_property(GLOBAL PROPERTY MSDK_ADDED_TO_PROJECT TRUE)

    ## Read by the SDK (cmake/utils.cmake).
    set(MSDK_IN_PROJECT TRUE)
    set(MSDK_PACKAGES_DIR ${CMAKE_BINARY_DIR}/mikrosdk_packages)

    ## Package configs of an earlier configure may name libraries that do not
    ## exist for the current MCU/board anymore.
    file(REMOVE_RECURSE ${MSDK_PACKAGES_DIR})

    message(STATUS "mikroSDK: building from ${MIKROSDK_SOURCE_DIR}")
    add_subdirectory(${MIKROSDK_SOURCE_DIR} ${CMAKE_BINARY_DIR}/mikrosdk EXCLUDE_FROM_ALL)
endfunction()

## Included as CMAKE_PROJECT_INCLUDE: add the SDK to the top-level project.
## The include guard above keeps the project() calls of the SDK itself and of
## Click libraries from getting here. Nothing to add when the SDK is the
## top-level project itself.
if(MIKROSDK_SOURCE_DIR AND (CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR))
    get_filename_component(_msdkSourceDir ${MIKROSDK_SOURCE_DIR} REALPATH)
    get_filename_component(_topSourceDir ${CMAKE_SOURCE_DIR} REALPATH)
    if(NOT (_msdkSourceDir STREQUAL _topSourceDir))
        mikrosdk_add_to_project()
    endif()
    unset(_msdkSourceDir)
    unset(_topSourceDir)
endif()
