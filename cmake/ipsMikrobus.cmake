#############################################################################
## Macro to generate IPS LVGL mikroBUS selection header file.
## Usage:
##   ips_lvgl_mikrobus_selection(<fileDestination> <fileName> [MIKROBUS_x])
## Pins set through IPS_<SIGNAL>_PIN variables are written as well.
## If no mikroBUS is passed, DISPLAY_SPI_MIKROBUS is left undefined and
## the default (MIKROBUS_1) from lvgl_common.h is used.
#############################################################################
macro(ips_lvgl_mikrobus_selection fileDestination fileName)
    # Cannot use ARGN directly with list() command,
    # so copy it to a variable first.
    set(extra_args ${ARGN})

    set(IPS_LVGL_MIKROBUS_DEFINE "")

    # Did we get the optional mikroBUS argument?
    list(LENGTH extra_args extra_count)
    if(${extra_count} GREATER 0)
        list(GET extra_args 0 _mikrobus_display)
        if(NOT "${_mikrobus_display}" STREQUAL "")
            string(APPEND IPS_LVGL_MIKROBUS_DEFINE "#ifndef DISPLAY_SPI_MIKROBUS\n#define DISPLAY_SPI_MIKROBUS ${_mikrobus_display}\n#endif\n")
        endif()
    endif()

    # Pins set one by one (e.g. -DIPS_CS_PIN=GPIO_PB3) take precedence over
    # the mikroBUS socket. Pins left unset still come from the socket.
    # Everything is under #ifndef, so a value the project defines wins.
    foreach(_ips_signal CS RST DC SCK MISO MOSI BCK)
        if(NOT "${IPS_${_ips_signal}_PIN}" STREQUAL "")
            string(APPEND IPS_LVGL_MIKROBUS_DEFINE "#ifndef IPS_${_ips_signal}_PIN\n#define IPS_${_ips_signal}_PIN ${IPS_${_ips_signal}_PIN}\n#endif\n")
            message("IPS ${_ips_signal} pin: ${IPS_${_ips_signal}_PIN}")
        endif()
    endforeach()

    # Generate output file with adequate name and mikroBUS define.
    configure_file(${PROJECT_SOURCE_DIR}/cmake/ipsLvglMikrobus.cmake.in ${CMAKE_BINARY_DIR}/generated/${fileName} @ONLY)

    message("IPS LVGL mikroBUS selection: ${_mikrobus_display}")
endmacro()
