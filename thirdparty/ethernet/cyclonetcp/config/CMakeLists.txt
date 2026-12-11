## ./thirdparty/ethernet/cyclonetcp/config/CMakeLists.txt
cmake_minimum_required(VERSION 3.17)

## The active driver header (eth_driver.h) is generated for the selected MCU, so it goes to the build directory,
## never to the source tree: builds for different MCUs can run in parallel on the same SDK source tree.
set(ETH_GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)

## Get current MCU specific source files.
ethernet_get_device_lib_files(source_list_device header_list_device)

## Get current MCU specific include directories
ethernet_get_device_lib_include_directories(include_directories_private "PRIVATE")
ethernet_get_device_lib_include_directories(include_directories_interface "INTERFACE")

## Set active driver header.
set_active_driver(${ETH_GENERATED_DIR} eth_driver.h)

mikrosdk_add_library(lib_cyclone_tcp_config MikroSDK.Ethernet.CycloneTCP.Config
    ${ETH_GENERATED_DIR}/eth_driver.h
    ./net_config.h
    ./os_port_config.h
    ${source_list_device}
    ${header_list_device}
)

target_compile_options(lib_cyclone_tcp_config PRIVATE
    -Wimplicit-function-declaration
    -Wno-error=implicit-function-declaration
)

## Get additional PLDs if needed.
get_plds(additional_plds)

## Append MikroE MikroSDK macro if this project is built.
if(DEFINED CMAKE_PROJECT_NAME)
    if(${CMAKE_PROJECT_NAME} STREQUAL "MikroSDK")
        list(APPEND ethernet_module_list "__PROJECT_MIKROSDK_MIKROE__")
        ## NOTE - MikroE implementation doesn't use an OS.
        list(APPEND ethernet_module_list "NET_RTOS_SUPPORT=DISABLED")
        ## CycloneTCP is GPL-2.0-or-later and refuses to compile unless
        ## GPL_LICENSE_TERMS_ACCEPTED is defined. It is defined PRIVATE, only to
        ## build this library: it is NOT passed on to projects that link it, so
        ## every project using Ethernet must accept the GPL itself (see
        ## thirdparty/ethernet/cyclonetcp/README.md). Do not make it PUBLIC.
        target_compile_definitions(lib_cyclone_tcp_config PRIVATE GPL_LICENSE_TERMS_ACCEPTED)
    endif()
endif()

# Check if the selected setup has an adequate PHY chip.
if(NOT _MSDK_ETH_PHY_CHIP_)
    ## If it doesn't, set it as NULL.
    set(_MSDK_ETH_PHY_CHIP_ "NULL")
endif()

message(INFO ":_MSDK_ETH_PHY_CHIP_ expands to \"${_MSDK_ETH_PHY_CHIP_}\".")

## Apply Ethernet module PLDs.
target_compile_definitions(lib_cyclone_tcp_config
    PUBLIC
        ${additional_plds}
        ${ethernet_module_list}
        "ETHERNET_PHY_CHIP=${_MSDK_ETH_PHY_CHIP_}"
)

## Link MikroE Core library.
target_link_libraries(lib_cyclone_tcp_config PUBLIC
    MikroC.Core
)

## Include search paths.
target_include_directories(lib_cyclone_tcp_config
    PRIVATE
        ## Generated driver header first (an older SDK version may have left one in the source tree).
        ${ETH_GENERATED_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}
        ## Generic root cmake file path included.
        ${include_directories_private}
    INTERFACE
        $<BUILD_INTERFACE:${ETH_GENERATED_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        ## Generic root cmake file path included.
        ${include_directories_interface}
        ## Install interface.
        $<INSTALL_INTERFACE:include/thirdparty/ethernet/cyclonetcp/lib>
        $<INSTALL_INTERFACE:include/thirdparty/ethernet/cyclonetcp/lib/config>
)

mikrosdk_install(MikroSDK.Ethernet.CycloneTCP.Config)

ethernet_get_header_list(header_list "MIKROE_CONFIG")
ethernet_install_headers("${header_list}" ${CMAKE_INSTALL_PREFIX}/include/thirdparty/ethernet/cyclonetcp/lib/config)

###################################################################################################
## Only for TIVA MCUs
###################################################################################################
ethernet_get_ti_headers(header_list "DRIVERLIB")
ethernet_install_headers("${header_list}" ${CMAKE_INSTALL_PREFIX}/include/thirdparty/ethernet/cyclonetcp/lib/driverlib)

ethernet_get_ti_headers(header_list "INC")
ethernet_install_headers("${header_list}" ${CMAKE_INSTALL_PREFIX}/include/thirdparty/ethernet/cyclonetcp/lib/inc)
###################################################################################################

ethernet_install_legacy_headers(${CMAKE_INSTALL_PREFIX}/include/thirdparty/ethernet/cyclonetcp/lib/config/Legacy)

add_library(MikroSDK.Ethernet.CycloneTCP.Config ALIAS lib_cyclone_tcp_config)
