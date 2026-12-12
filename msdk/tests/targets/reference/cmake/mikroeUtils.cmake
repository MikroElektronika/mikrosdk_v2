## The one function the display stack uses from NECTO's CMake folder
## (cmake/mikroeUtilsCommon.cmake there), with the same body.
function(math_check_target _targetName)
    if(NOT ${TOOLCHAIN_LANGUAGE} MATCHES "MikroC|XC8")
        target_compile_definitions(${_targetName} PUBLIC
            PI=M_PI
            TWO_PI=M_TWOPI
        )
        target_link_libraries(${_targetName} PUBLIC m)
    endif()
endfunction()
