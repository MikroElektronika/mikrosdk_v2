## ./thirdparty/CMakeLists.txt
if(${TOOLCHAIN_LANGUAGE} MATCHES "^(GNU|XC16)$")
    if(NOT AI_GENERATED_SDK)
        if(NOT BUILD_LVGL_FROM_NECTO)
            if(NOT(${TOOLCHAIN_ID} STREQUAL "mchp_xc16"))
                if(${MSDK_BUILD_TFT_MODULES})
                    add_subdirectory(lvgl)
                endif()
            endif()
        endif()
    endif()
    ## USB support is decided per MCU in usbUtils.cmake (check_usb_components),
    ## so it is built for AI generated SDK setups as well.
    add_subdirectory(usb)
endif()

## CycloneTCP for on-chip MACs (with MIKROSDK_NET_STACK=LWIP, lwIP is built
## by middleware/net from thirdparty/ethernet/lwip instead).
if((${TOOLCHAIN_ID} STREQUAL "gcc_arm_none_eabi" OR ${TOOLCHAIN_ID} STREQUAL "mchp_xc32") AND
   NOT (MIKROSDK_NET_STACK STREQUAL "LWIP"))
    if(NOT AI_GENERATED_SDK)
        check_eth_components(has_eth eth_module_list)
        if(${has_eth} STREQUAL "true")
            check_eth_requirements(memory_requirements_passed)
            if(${memory_requirements_passed} STREQUAL "true")
                add_subdirectory(ethernet)
            else()
                message(WARNING "${MCU_NAME} does not have enough memory for CycloneTCP")
            endif()
        endif()
    endif()
endif()
