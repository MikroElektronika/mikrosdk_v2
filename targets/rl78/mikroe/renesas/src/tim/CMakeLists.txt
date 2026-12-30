## ./targets/rl78/mikroe/renesas/src/tim/CMakeLists.txt
set(hal_ll_def_list "")
set(mcu_header_path ${MCU_NAME})

configure_family_name(hal_ll_def_list)

# BEGIN TIM
list(APPEND hal_ll_def_list "MACRO_USAGE_TIM")
set(tim_subimplementation "implementation_1/hal_ll_tim.c")
set(tim_pin_map "hal_ll_tim_pin_map/implementation_1")
set(tau_subimplementation "../tau/implementation_1/hal_ll_tau.c")
# Timer KB, RL78/G21 doesn't have it.
set(tkb_subimplementation "")
if (${MCU_NAME} MATCHES "^R7F10[01].+$")
    set(tkb_subimplementation "../tkb/implementation_1/hal_ll_tkb.c")
endif()
# END TIM

mikrosdk_add_library(lib_hal_ll_tim MikroSDK.HalLowLevel.TIM
    ${tim_subimplementation}
    ${tau_subimplementation}
    ${tkb_subimplementation}

    ../../include/hal_ll_target.h
    ../../include/pior/hal_ll_pior_defines.h
    #  BEGIN TIM
    ../../include/tau/hal_ll_tau.h
    ../../include/tkb/hal_ll_tkb.h
    ../../include/tim/hal_ll_tim.h
    ../../include/tim/hal_ll_tim_hw_specifics.h
    ../../include/tim/${tim_pin_map}/hal_ll_tim_pin_map.h
    #  END TIM
)

target_compile_definitions(lib_hal_ll_tim PUBLIC
    ${hal_ll_def_list}
)

target_link_libraries(lib_hal_ll_tim PUBLIC
    MikroC.Core
    MikroSDK.HalLowLevelCore
    MikroSDK.HalLowLevelCommon
)

string(TOLOWER ${mcu_header_path} MCU_HEADER_PATH_LOWER)
target_include_directories(lib_hal_ll_tim
    PRIVATE
        ../../include
        ../../include/gpio
        ../../include/pior
    #  BEGIN TIM
        ../../include/tau
        ../../include/tkb
        ../../include/tim
        ../../include/tim/${tim_pin_map}
    #  END TIM
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/gpio>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/tau>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/tkb>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/tim>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../../include/tim/${tim_pin_map}>
        $<INSTALL_INTERFACE:include/hal_ll_port>
        $<INSTALL_INTERFACE:include/${MCU_HEADER_PATH_LOWER}>
)

mikrosdk_install(MikroSDK.HalLowLevel.TIM)
install_headers(${CMAKE_INSTALL_PREFIX}/include/hal_ll_port MikroSDK.HalLowLevel.TIM ../../include/tim/hal_ll_tim.h)
