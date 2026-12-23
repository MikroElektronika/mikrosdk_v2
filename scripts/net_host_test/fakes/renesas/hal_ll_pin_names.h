/*
 * Host test only: the pin names of mikroSDK's Renesas hal_ll_pin_names.h the
 * Ethernet driver uses (GPIO_Pmn = m << 4 | n), as a package that has all of
 * them (e.g. R7FA6M3AH3CFC, R7FA8M1AHECBD).
 */
#ifndef FAKE_HAL_LL_PIN_NAMES_H
#define FAKE_HAL_LL_PIN_NAMES_H

#define GPIO_P401 (0x41)
#define GPIO_P402 (0x42)
#define GPIO_P405 (0x45)
#define GPIO_P406 (0x46)
#define GPIO_P700 (0x70)
#define GPIO_P701 (0x71)
#define GPIO_P702 (0x72)
#define GPIO_P703 (0x73)
#define GPIO_P704 (0x74)
#define GPIO_P705 (0x75)

#endif
