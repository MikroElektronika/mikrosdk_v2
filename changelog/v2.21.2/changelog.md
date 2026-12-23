<p align="center">
  <img src="http://www.mikroe.com/img/designs/beta/logo_small.png?raw=true" alt="MikroElektronika"/>
</p>

---

**[BACK TO MAIN FILE](../../changelog.md)**

---

# `v2.21.2`

+ released: 2027-01-05

## Changes

- [`v2.21.2`](#v2212)
  - [Changes](#changes)
    - [USB](#usb)
    - [ETHERNET](#ethernet)
    - [DISPLAYS](#displays)
    - [Fixes](#fixes)
    - [NEW HARDWARE](#new-hardware)

### USB

**USB support extended!**

USB support through the third-party [tinyUSB](https://github.com/hathach/tinyusb) driver is now available for more MCUs.

+ Microchip SAM E70, S70, V70 and V71 MCUs
+ Microchip PIC24EP GU and dsPIC33EP MU MCUs
+ More Microchip PIC24FJ GB, PIC32MX and PIC32MZ MCUs, including the PIC32MZ EC family
+ ADI MAX32690

### ETHERNET

**Renesas RA on-chip Ethernet added to `MikroSDK.Net`!**

The lwIP-based network layer introduced in `v2.21.1` now has a driver for the on-chip Ethernet controller (ETHERC with EDMAC, RMII) of Renesas RA MCUs - `MikroSDK.Net.Renesas`.

+ RA6 MCUs
  + RA6M2, RA6M3, RA6E1, RA6M4, RA6M5
+ RA8 MCUs
  + RA8M1, RA8D1, RA8E1, RA8T1

### DISPLAYS

**New display drivers added!**

Display drivers for more controllers are now available. All of them work with the mikroSDK Graphic Library and with LVGL.

| Controller | Display type | Interface | Tested resolution |
| :-----------: | :-----------: | :-----------: | :-----------: |
| **GC9107** | Color IPS | SPI | 128x115 |
| **ST7735S** | Color TFT | SPI | 128x128, 128x160 |
| **ST7796** | Color TFT | SPI | 320x480 |
| **SH1107** | Monochrome OLED | SPI | 128x128 |
| **SSD1312** | Monochrome OLED | I2C | 64x128 |
| **ST7525I** | Monochrome LCD | SPI | 192x64 |
| **UC1609C** | Monochrome LCD | SPI | 192x64 |

+ **ST7789**
  + The existing driver can now also be used with standalone SPI display modules (`st7789_gl.h`), tested with 240x240 and 240x320 modules
+ **IPS Display Clicks**
  + Added support for IPS Display 3 Click (GC9107, round 128x115 display)
  + Display pins can now be set one by one with `IPS_<SIGNAL>_PIN` (`CS`, `RST`, `DC`, `SCK`, `MISO`, `MOSI`, `BCK`), through CMake or in the project; pins that are not set still come from the selected mikroBUS socket
  + Fixed the mikroBUS socket selection for IPS Display Click (first variant) being ignored in setups that provide it as `MIKROBUS_POSITION_IPSDISPLAY1`
+ **Tests**
  + Added Graphic Library tests for all of these drivers, and LVGL tests for all except GC9107, which works with the existing `tests/lvgl` examples

### Fixes

+ Fixed I2C Master handling of a slave NACK on AI-generated STM32 targets (C0, G0, G4, L4+)
  + A NACK now ends the transfer with a STOP and returns an error right away, also with the timeout set to 0

### NEW HARDWARE

> NOTE:
>> If any new hardware was added to current version, it will be listed here.

Support added for following hardware:

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
