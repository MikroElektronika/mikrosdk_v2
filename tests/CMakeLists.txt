## ./tests/CMakeLists.txt
set(tftTests TRUE)
if (${_MSDK_BOARD_NAME_} MATCHES "(^CLICKER(.+)$|^(.+)CLICKER$|^(.+)CURIOSITY(.+)$|^FLIP_AND_CLICK_PIC32MZ$|^GENERIC_BOARD$|^BOARD_PICPLC16_V7$|^(.+)_V7_(.+)$|^(.+)V7$|^BOARD_FLOWPAW$|^BOARD_QUAIL$|^BOARD_MICROMOD(.+))")
    set(tftTests FALSE)
elseif (${MSDK_BUILD_TFT_MODULES} STREQUAL "FALSE")
    set(tftTests FALSE)
endif()

set(clickTests TRUE)
if (${_MSDK_BOARD_NAME_} MATCHES "(^GENERIC_BOARD$)")
    set(clickTests FALSE)
endif()

set(tftJigTest TRUE)
if (${_MSDK_BOARD_NAME_} MATCHES "^MIKROMEDIA(.+)$")
    set(tftJigTest FALSE)
endif()

add_subdirectory(gpio)
add_subdirectory(button_simulation)

## 8K Flash and 2K RAM minimum for this test.
memory_sdk_test_check(memory_issue 8192 2048)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(adc)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"adc\" test.")
endif()

## 8K Flash and 2K RAM minimum for this test.
memory_sdk_test_check(memory_issue 8192 2048)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(i2c)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"i2c\" test.")
endif()

## 8K Flash and 4K RAM minimum for this test.
memory_sdk_test_check(memory_issue 8192 4096)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(pwm)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"pwm\" test.")
endif()

## 8K Flash and 2K RAM minimum for this test.
memory_sdk_test_check(memory_issue 8192 2048)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(spi)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"spi\" test.")
endif()

## 8K Flash and 2K RAM minimum for this test.
memory_sdk_test_check(memory_issue 8192 2048)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(spi_ethernet)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"spi_ethernet\" test.")
endif()

## 16K Flash and 8K RAM minimum for this test (two LAN8651 instances).
memory_sdk_test_check(memory_issue 16384 8192)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(spi_ethernet_two_wire)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"spi_ethernet_two_wire\" test.")
endif()

## Network layer (lwIP) web server and clients: MIKROSDK_NET_STACK=LWIP (the default),
## 128K Flash and 64K RAM minimum (lwIP takes ~57K Flash and 18-48K RAM, see middleware/net/README.md).
if (TARGET MikroSDK.Net)
    memory_sdk_test_check(memory_issue 131072 65536)
    if (${memory_issue} STREQUAL "FALSE")
        add_subdirectory(net_web_server)
        add_subdirectory(net_client)
    else()
        message(INFO ": ${MCU_NAME} does not have enough memory for the \"net_web_server\" and \"net_client\" tests.")
    endif()
endif()

## 8K Flash and 4K RAM minimum for this test.
memory_sdk_test_check(memory_issue 8192 4096)

if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(uart)
else()
    message(INFO ": ${MCU_NAME} does not have enough memory for \"uart\" test.")
endif()

if (NOT _MSDK_DIP_SOCKET_TYPE_)
    if (_HAS_MIKROBUS_)
        if (${_HAS_MIKROBUS_} STREQUAL TRUE)
            add_subdirectory(mikrobus)
        endif()
    endif()
endif()

if (${_MSDK_BOARD_NAME_} MATCHES "CLICKER")
    add_subdirectory(clicker_buttons)
endif()

## Initial mikroSDK 2.9.0 release shall only
## have TinyUSB and CycloneTCP for GNU C compilers.
## In this case all ARM and RISC-V MCUs.
## Support for other architectures is coming
## in a future release.
if(${TOOLCHAIN_LANGUAGE} STREQUAL "GNU")
    ## USB
    check_usb_components(has_usb has_usb_interrupts usb_module_list)
    if((${has_usb} STREQUAL "true") AND (${has_usb_interrupts} STREQUAL "true"))
        check_usb_requirements(memory_requirements_passed)
        if(${memory_requirements_passed} STREQUAL "true")
            add_subdirectory(usb)
        endif()
    endif()
endif()

## ETH (CycloneTCP tests, only with MIKROSDK_NET_STACK=CYCLONETCP; net_client replaces both)
if((${TOOLCHAIN_ID} STREQUAL "gcc_arm_none_eabi" OR ${TOOLCHAIN_ID} STREQUAL "mchp_xc32") AND
   NOT (MIKROSDK_NET_STACK STREQUAL "LWIP"))
    check_eth_components(has_eth eth_module_list)
    if(${has_eth} STREQUAL "true")
        check_eth_requirements(memory_requirements_passed)
        if(${memory_requirements_passed} STREQUAL "true")
            add_subdirectory(ethernet)
        endif()
    endif()
endif()

## 12K Flash and 2K RAM minimum for this test.
memory_sdk_test_check(memory_issue 12288 2048)

find_package(MikroSDK.Driver.CAN)
if(MikroSDK.Driver.CAN\_FOUND)
    if (${memory_issue} STREQUAL "FALSE")
        add_subdirectory(can)
    else()
        message(INFO ": ${MCU_NAME} does not have enough memory for \"can\" test.")
    endif()
endif()

add_subdirectory(one_wire)

add_subdirectory(lcd)

## 12K Flash and 4K RAM minimum for this test.
memory_sdk_test_check(memory_issue 12288 4096)
if (${memory_issue} STREQUAL "FALSE")
    add_subdirectory(glcd)
endif()

if (_MSDK_TFT_BOARD_)
    ## MikroE GL
    find_package(MikroSDK.GraphicLibrary)
    if (MikroSDK.GraphicLibrary\_FOUND)
        find_package(Components.TftBoard8)
        if (Components.TftBoard8\_FOUND)
            add_subdirectory(gl)
        endif()
    endif()
    ## LVGL
    if(${TOOLCHAIN_LANGUAGE} STREQUAL "GNU")
        add_subdirectory(lvgl)
    endif()
endif()

if (clickTests)
    add_subdirectory(clicks)
endif()

if (tftTests)
    if(tftJigTest)
        add_subdirectory(tft_jig)
    endif()
endif()

## 12K Flash and 2K RAM minimum for this test.
memory_sdk_test_check(memory_issue 12288 2048)

find_package(MikroSDK.Driver.DMA)
if(MikroSDK.Driver.DMA\_FOUND)
    if (${memory_issue} STREQUAL "FALSE")
        add_subdirectory(dma)
    else()
        message(INFO ": ${MCU_NAME} does not have enough memory for \"dma\" test.")
    endif()
endif()

check_rtc(has_rtc)
if(${has_rtc} STREQUAL "true")
    add_subdirectory(rtc)
endif()

memory_test_check(enough_memory)
if(${enough_memory} STREQUAL "true")
    add_subdirectory(file_system)
endif()

add_subdirectory(sprint)

add_subdirectory(conversions)

## Display tests need the Graphic Library
if(${MSDK_BUILD_TFT_MODULES})
    add_subdirectory(st7789)
    add_subdirectory(gc9107)
    add_subdirectory(st7525i)
    add_subdirectory(ssd1312)
    add_subdirectory(uc1609c)
    add_subdirectory(sh1107)
    add_subdirectory(st7796)
    add_subdirectory(st7735s)

    ## LVGL (XC16 has no LVGL)
    if((${TOOLCHAIN_LANGUAGE} STREQUAL "GNU") AND NOT(${TOOLCHAIN_ID} STREQUAL "mchp_xc16"))
        add_subdirectory(st7789_lvgl)
        add_subdirectory(st7525i_lvgl)
        add_subdirectory(ssd1312_lvgl)
        add_subdirectory(uc1609c_lvgl)
        add_subdirectory(sh1107_lvgl)
        add_subdirectory(st7796_lvgl)
        add_subdirectory(st7735s_lvgl)
    endif()
endif()

## 16K Flash and 4K RAM minimum for this test.
memory_sdk_test_check(memory_issue 16384 4096)

find_package(MikroSDK.Trace)
if(MikroSDK.Trace\_FOUND)
    if (${memory_issue} STREQUAL "FALSE")
        add_subdirectory(trace)
    else()
        message(INFO ": ${MCU_NAME} does not have enough memory for \"trace\" test.")
    endif()
endif()
