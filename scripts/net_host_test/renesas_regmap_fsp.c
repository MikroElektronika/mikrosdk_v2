/* Renesas side of the RA register map check (see renesas_regmap.h): the FSP
 * device header, given as FSP_DEVICE_HEADER by CMakeLists.txt, with the group
 * define (NET_RENESAS_*) for the write protect register. */
#include <stddef.h>
#include <stdint.h>
#include FSP_DEVICE_HEADER
#include "renesas_regmap.h"

#define FSP( name, ours, fsp ) ( uint32_t )( fsp ),
const uint32_t regmap_st[] = { REGMAP( FSP ) };    /* same symbol as the STM32 check: shared main */
