## ./targets/rl78/mikroe/renesas/src/uart/CMakeLists.txt
set(hal_ll_def_list "")
set(mcu_header_path ${MCU_NAME})

configure_family_name(hal_ll_def_list)

# BEGIN UART
set(uart_subimplementation "implementation_1/hal_ll_uart.c")
set(sau_subimplementation
    "../sau/implementation_1/hal_ll_sau.c"
    "../sau/implementation_1/hal_ll_sau_uart.c"
)
set(uarta_subimplementation "../uarta/implementation_1/hal_ll_uarta.c")
set(uart_pin_map "hal_ll_uart_pin_map/implementation_1")
# END UART

mikrosdk_add_library(lib_hal_ll_uart MikroSDK.HalLowLevel.UART
    ${uart_subimplementation}
    ${sau_subimplementation}
    ${uarta_subimplementation}

    ../../include/hal_ll_target.h
    ../../include/pior/hal_ll_pior_defines.h
    #  BEGIN UART
    ../../include/sau/hal_ll_sau.h
    ../../include/sau/hal_ll_sau_uart.h
    ../../include/uarta/hal_ll_uarta.h
    ../../include/uart/hal_ll_uart.h
    ../../include/uart/hal_ll_uart_hw_specifics.h
    ../../include/uart/${uart_pin_map}/hal_ll_uart_pin_map.h
    #  END UART
)

target_compile_definitions(lib_hal_ll_uart PUBLIC
    ${hal_ll_def_list}
)

target_link_libraries(lib_hal_ll_uart PUBLIC
    MikroC.Core
    MikroSDK.HalLowLevelCore
    MikroSDK.HalLowLevelCommon
)

string(TOLOWER ${mcu_header_path} MCU_HEADER_PATH_LOWER)
target_include_directories(lib_hal_ll_uart
    PRIVATE
        ../../include
        ../../include/gpio
        ../../include/pior
    #  BEGIN UART
        ../../include/sau
        ../../include/uarta
        ../../include/uart
        ../../include/uart/${uart_pin_map}
    #  END UART
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/gpio>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/sau>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/uarta>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/uart>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/uart/${uart_pin_map}>
        $<INSTALL_INTERFACE:include/hal_ll_port>
        $<INSTALL_INTERFACE:include/${MCU_HEADER_PATH_LOWER}>
)

mikrosdk_install(MikroSDK.HalLowLevel.UART)
install_headers(${CMAKE_INSTALL_PREFIX}/include/hal_ll_port MikroSDK.HalLowLevel.UART ../../include/uart/hal_ll_uart.h)
