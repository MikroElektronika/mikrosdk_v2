#############################################################################
## Function used to get adequate LCD library source/header relative paths.
#############################################################################
function(lcd_generate_driver_list list_out_src list_out_hdr)
    set(list_local_src "")
    set(list_local_hdr "")

    ## Append all controller source/header relative paths.
    list(APPEND list_local_src "src/drivers/controller/hd44780_lcd_controller.c")
    list(APPEND list_local_hdr "include/drivers/controller/hd44780_lcd_controller.h")

    set(${list_out_src} ${list_local_src} PARENT_SCOPE)
    set(${list_out_hdr} ${list_local_hdr} PARENT_SCOPE)
endfunction()

#############################################################################
## Macro used to install adequate LCD library headers.
#############################################################################
macro(lcd_install_headers list_in destination)
    install(
        FILES
            ${list_in}
        DESTINATION
            ${destination}
    )
endmacro()
