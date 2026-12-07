## ./targets/CMakeLists.txt
## Mikroe specific implementation necessities
if(${_MSDK_HAL_LOW_LEVEL_TARGET_} MATCHES "mikroe")
    find_chip_architecture(chip_architecture)
else()
    set(chip_architecture "__implementation_error__")
endif()

include(utils)

set(errata_include_list "")
errata_check(${MCU_NAME} errata_include_list)

message(STATUS "Errata definitions: ${errata_include_list}")

foreach(ERRATA ${errata_include_list})
    add_compile_definitions(${ERRATA})
endforeach()

## flatten_me.h depends on the project's flatten level, so it is generated to
## the build tree. Its path must be known before the targets below are added.
set(flatten_generated_include_dir ${MSDK_GENERATED_DIR}/targets/common/include)

## common_macros.h includes "flatten_me.h" by quotes, so a copy left next to it
## by older SDK versions would be picked up instead of the generated one.
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${chip_architecture}/${_MSDK_HAL_LOW_LEVEL_TARGET_}/common/include/flatten_me.h)
    message(WARNING "Stale ${CMAKE_CURRENT_SOURCE_DIR}/${chip_architecture}/${_MSDK_HAL_LOW_LEVEL_TARGET_}/common/include/flatten_me.h found. "
                    "It is generated to ${flatten_generated_include_dir} now and the old copy must be deleted, "
                    "otherwise it is used instead of the generated one.")
endif()

add_subdirectory(${chip_architecture}/${_MSDK_HAL_LOW_LEVEL_TARGET_})

## If flatten level is undefined, default to NONE.
if(NOT FLATTEN_ME_LEVEL)
    set(FLATTEN_ME_LEVEL "FLATTEN_ME_LEVEL_NONE")
    set(FLATTEN_ME "false")
endif()

## Generate header selecting flatten level, NONE by default.
flatten_code_level_selection(
    ${flatten_generated_include_dir} flatten_me.h
    ${FLATTEN_ME} ${FLATTEN_ME_LEVEL}
)
