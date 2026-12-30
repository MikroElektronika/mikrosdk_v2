## ./targets/rl78/mikroe/renesas/src/spi_master/CMakeLists.txt
set(hal_ll_def_list "")
set(mcu_header_path ${MCU_NAME})

configure_family_name(hal_ll_def_list)

# BEGIN SPI
list(APPEND hal_ll_def_list "MACRO_USAGE_SPI")

set(spi_subimplementation "implementation_1/hal_ll_spi_master.c")
set(sau_subimplementation
    "../sau/implementation_1/hal_ll_sau.c"
    "../sau/implementation_1/hal_ll_sau_spi.c"
)
set(spi_pin_map "hal_ll_spi_master_pin_map/implementation_1")
# END SPI

mikrosdk_add_library(lib_hal_ll_spi_master MikroSDK.HalLowLevel.SPI.Master
    ${spi_subimplementation}
    ${sau_subimplementation}

    ../../include/hal_ll_target.h
    ../../include/pior/hal_ll_pior_defines.h
    #  BEGIN SPI
    ../../include/sau/hal_ll_sau.h
    ../../include/sau/hal_ll_sau_spi.h
    ../../include/spi_master/hal_ll_spi_master.h
    ../../include/spi_master/hal_ll_spi_master_hw_specifics.h
    ../../include/spi_master/${spi_pin_map}/hal_ll_spi_master_pin_map.h
    #  END SPI
)

target_compile_definitions(lib_hal_ll_spi_master PUBLIC
    ${hal_ll_def_list}
)

target_link_libraries(lib_hal_ll_spi_master PUBLIC
    MikroC.Core
    MikroSDK.HalLowLevelCore
    MikroSDK.HalLowLevelCommon
)

string(TOLOWER ${mcu_header_path} MCU_HEADER_PATH_LOWER)
target_include_directories(lib_hal_ll_spi_master
    PRIVATE
        ../../include
        ../../include/gpio
        ../../include/pior
    #  BEGIN SPI
        ../../include/sau
        ../../include/spi_master
        ../../include/spi_master/${spi_pin_map}
    #  END SPI
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/gpio>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/sau>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/spi_master>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/spi_master/${spi_pin_map}>
        $<INSTALL_INTERFACE:include/hal_ll_port>
        $<INSTALL_INTERFACE:include/${MCU_HEADER_PATH_LOWER}>
)

mikrosdk_install(MikroSDK.HalLowLevel.SPI.Master)
install_headers(${CMAKE_INSTALL_PREFIX}/include/hal_ll_port MikroSDK.HalLowLevel.SPI.Master ../../include/spi_master/hal_ll_spi_master.h)
