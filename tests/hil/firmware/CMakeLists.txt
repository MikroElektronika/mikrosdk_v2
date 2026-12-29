cmake_minimum_required(VERSION 3.19)
if(NOT TOOLCHAIN_LANGUAGE OR TOOLCHAIN_LANGUAGE STREQUAL "MikroC")
    project(hil_firmware LANGUAGES MikroC)
else()
    project(hil_firmware LANGUAGES C ASM)
endif()

add_executable(hil_firmware
    main.c
    hil.h
    hil_port.h
)

find_package(MikroC.Core REQUIRED)
target_link_libraries(hil_firmware PUBLIC MikroC.Core)
foreach(package Board Driver.GPIO.In Driver.GPIO.Out Driver.ADC Driver.PWM
                Driver.UART Driver.SPI.Master Driver.I2C.Master Driver.OneWire)
    find_package(MikroSDK.${package} REQUIRED)
    target_link_libraries(hil_firmware PUBLIC MikroSDK.${package})
endforeach()
target_include_directories(hil_firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${HIL_PROFILE_DIR})

## Outside of NECTO Studio, startup file and linker script of GCC are given by tools/builder.py.
if(HIL_STARTUP)
    target_sources(hil_firmware PRIVATE ${HIL_STARTUP})
    target_link_options(hil_firmware PRIVATE -T${HIL_LINKER})
endif()
