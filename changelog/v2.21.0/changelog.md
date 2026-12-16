<p align="center">
  <img src="http://www.mikroe.com/img/designs/beta/logo_small.png?raw=true" alt="MikroElektronika"/>
</p>

---

**[BACK TO MAIN FILE](../../changelog.md)**

---

# `v2.21.0`

+ released: 2026-12-08

## Changes

- [`v2.21.0`](#v2210)
  - [Changes](#changes)
    - [RENESAS](#renesas)
    - [STM32](#stm32)
    - [Improvements](#improvements)
    - [NEW HARDWARE](#new-hardware)

### RENESAS

**RX architecture supported!**

mikroSDK now supports Renesas RX MCUs, starting with the RX26T family.

**RX26T MCUs supported!**

**About the MCU:**

The RX26T is a 32-bit MCU family built around the RXv3 core, aimed at motor control and power conversion applications such as inverters, pumps, fans and industrial drives.

+ RXv3 CPU with single and double precision FPU, up to 120MHz
+ Trigonometric Function Unit (TFU) for accelerated motor control calculations
+ Up to 512KB Flash, 64KB SRAM and 16KB Data Flash
+ 2.7V to 5.5V operating voltage
+ Available in 48-pin, 64-pin, 80-pin and 100-pin packages

| **R5F526T8ADFL** | **R5F526TACDFM** | **R5F526TBCGFL** | **R5F526TFBDFP** |
| :-----------: | :-----------: | :-----------: | :-----------: |
| **R5F526T8ADFM** | **R5F526TACGFL** | **R5F526TBCGFM** | **R5F526TFBDND** |
| **R5F526T8AGFL** | **R5F526TACGFM** | **R5F526TBCGFN** | **R5F526TFBDNE** |
| **R5F526T8AGFM** | **R5F526TBADFL** | **R5F526TBCGFP** | **R5F526TFBGFL** |
| **R5F526T9ADFL** | **R5F526TBADFM** | **R5F526TBCGND** | **R5F526TFBGFM** |
| **R5F526T9ADFM** | **R5F526TBADFN** | **R5F526TBCGNE** | **R5F526TFBGFN** |
| **R5F526T9ADFN** | **R5F526TBADFP** | **R5F526TBDDFL** | **R5F526TFBGFP** |
| **R5F526T9ADFP** | **R5F526TBADND** | **R5F526TBDDFM** | **R5F526TFBGND** |
| **R5F526T9ADND** | **R5F526TBADNE** | **R5F526TBDDFN** | **R5F526TFBGNE** |
| **R5F526T9ADNE** | **R5F526TBAGFL** | **R5F526TBDDFP** | **R5F526TFCDFL** |
| **R5F526T9AGFL** | **R5F526TBAGFM** | **R5F526TBDDND** | **R5F526TFCDFM** |
| **R5F526T9AGFM** | **R5F526TBAGFN** | **R5F526TBDDNE** | **R5F526TFCDFN** |
| **R5F526T9AGFN** | **R5F526TBAGFP** | **R5F526TBDGFL** | **R5F526TFCDFP** |
| **R5F526T9AGFP** | **R5F526TBAGND** | **R5F526TBDGFM** | **R5F526TFCDND** |
| **R5F526T9AGND** | **R5F526TBAGNE** | **R5F526TBDGFN** | **R5F526TFCDNE** |
| **R5F526T9AGNE** | **R5F526TBBDFL** | **R5F526TBDGFP** | **R5F526TFCGFL** |
| **R5F526T9BDFL** | **R5F526TBBDFM** | **R5F526TBDGND** | **R5F526TFCGFM** |
| **R5F526T9BDFM** | **R5F526TBBDFN** | **R5F526TBDGNE** | **R5F526TFCGFN** |
| **R5F526T9BDFN** | **R5F526TBBDFP** | **R5F526TFADFL** | **R5F526TFCGFP** |
| **R5F526T9BDFP** | **R5F526TBBDND** | **R5F526TFADFM** | **R5F526TFCGND** |
| **R5F526T9BDND** | **R5F526TBBDNE** | **R5F526TFADFN** | **R5F526TFCGNE** |
| **R5F526T9BDNE** | **R5F526TBBGFL** | **R5F526TFADFP** | **R5F526TFDDFL** |
| **R5F526T9BGFL** | **R5F526TBBGFM** | **R5F526TFADND** | **R5F526TFDDFM** |
| **R5F526T9BGFM** | **R5F526TBBGFN** | **R5F526TFADNE** | **R5F526TFDDFN** |
| **R5F526T9BGFN** | **R5F526TBBGFP** | **R5F526TFAGFL** | **R5F526TFDDFP** |
| **R5F526T9BGFP** | **R5F526TBBGND** | **R5F526TFAGFM** | **R5F526TFDDND** |
| **R5F526T9BGND** | **R5F526TBBGNE** | **R5F526TFAGFN** | **R5F526TFDDNE** |
| **R5F526T9BGNE** | **R5F526TBCDFL** | **R5F526TFAGFP** | **R5F526TFDGFL** |
| **R5F526TAADFL** | **R5F526TBCDFM** | **R5F526TFAGND** | **R5F526TFDGFM** |
| **R5F526TAADFM** | **R5F526TBCDFN** | **R5F526TFAGNE** | **R5F526TFDGFN** |
| **R5F526TAAGFL** | **R5F526TBCDFP** | **R5F526TFBDFL** | **R5F526TFDGFP** |
| **R5F526TAAGFM** | **R5F526TBCDND** | **R5F526TFBDFM** | **R5F526TFDGND** |
| **R5F526TACDFL** | **R5F526TBCDNE** | **R5F526TFBDFN** | **R5F526TFDGNE** |

**Supported modules:**

+ ADC (Full module support)
+ SPI (Full module support)
+ UART (Full module support)
+ I2C (Full module support)
+ PWM (Full module support)
+ GPIO (Full module support)
+ 1-Wire (Full module support)

### STM32

**USB support extended!**

USB support through the third-party [tinyUSB](https://github.com/hathach/tinyusb) driver is now available for additional STM32 MCU families.

+ STM32G4 MCUs
+ STM32G0B1 and STM32G0C1 MCUs
+ STM32H74x and STM32H75x MCUs (USB OTG FS)
+ tinyUSB is now available for AI generated STM32 SDK setups as well

### Improvements

+ SPI master `MISO` pin is now optional
  + `HAL_PIN_NC` can be passed as the `MISO` pin when initializing an SPI master module, which allows write-only devices (e.g. displays) to be used without a `MISO` connection
  + Pin check in `hal_ll_spi_master_check_pins` is done in a single loop and matches only `SCK` and `MOSI` when `MISO` is not used
  + Implemented for all supported targets (ADI, GigaDevice, Nuvoton, NXP, Renesas, SAM, STM32, TIVA, Toshiba, AVR, dsPIC/PIC24, PIC18, PIC32)

### NEW HARDWARE

> NOTE:
>> If any new hardware was added to current version, it will be listed here.

Support added for following hardware:

+ **[2026-12-08](./new_hw/2026-12-08.md)**
+ **[2026-12-09](./new_hw/2026-12-09.md)**
+ **[2026-12-10](./new_hw/2026-12-10.md)**
+ **[2026-12-11](./new_hw/2026-12-11.md)**
+ **[2026-12-14](./new_hw/2026-12-14.md)**
+ **[2026-12-15](./new_hw/2026-12-15.md)**
+ **[2026-12-16](./new_hw/2026-12-16.md)**
+ **[2026-12-17](./new_hw/2026-12-17.md)**
+ **[2026-12-18](./new_hw/2026-12-18.md)**
+ **[2026-12-21](./new_hw/2026-12-21.md)**
+ **[2026-12-22](./new_hw/2026-12-22.md)**
+ **[2026-12-23](./new_hw/2026-12-23.md)**
+ **[2026-12-24](./new_hw/2026-12-24.md)**
+ **[2026-12-25](./new_hw/2026-12-25.md)**
+ **[2026-12-28](./new_hw/2026-12-28.md)**
+ **[2026-12-29](./new_hw/2026-12-29.md)**
+ **[2026-12-30](./new_hw/2026-12-30.md)**
+ **[2026-12-31](./new_hw/2026-12-31.md)**
+ **[2027-01-01](./new_hw/2027-01-01.md)**
+ **[2027-01-04](./new_hw/2027-01-04.md)**
+ **[2027-01-05](./new_hw/2027-01-05.md)**
+ **[2027-01-06](./new_hw/2027-01-06.md)**
+ **[2027-01-07](./new_hw/2027-01-07.md)**
+ **[2027-01-08](./new_hw/2027-01-08.md)**
+ **[2027-01-11](./new_hw/2027-01-11.md)**
+ **[2027-01-12](./new_hw/2027-01-12.md)**
+ **[2027-01-13](./new_hw/2027-01-13.md)**
+ **[2027-01-14](./new_hw/2027-01-14.md)**
+ **[2027-01-15](./new_hw/2027-01-15.md)**
+ **[2027-01-18](./new_hw/2027-01-18.md)**
+ **[2027-01-19](./new_hw/2027-01-19.md)**
+ **[2027-01-20](./new_hw/2027-01-20.md)**
+ **[2027-01-21](./new_hw/2027-01-21.md)**
+ **[2027-01-22](./new_hw/2027-01-22.md)**
+ **[2027-01-25](./new_hw/2027-01-25.md)**
+ **[2027-01-26](./new_hw/2027-01-26.md)**
+ **[2027-01-27](./new_hw/2027-01-27.md)**
+ **[2027-01-28](./new_hw/2027-01-28.md)**
+ **[2027-01-29](./new_hw/2027-01-29.md)**
+ **[2027-02-01](./new_hw/2027-02-01.md)**
+ **[2027-02-02](./new_hw/2027-02-02.md)**
+ **[2027-02-03](./new_hw/2027-02-03.md)**
+ **[2027-02-04](./new_hw/2027-02-04.md)**
+ **[2027-02-05](./new_hw/2027-02-05.md)**
+ **[2027-02-08](./new_hw/2027-02-08.md)**
+ **[2027-02-09](./new_hw/2027-02-09.md)**
+ **[2027-02-10](./new_hw/2027-02-10.md)**
+ **[2027-02-11](./new_hw/2027-02-11.md)**
+ **[2027-02-12](./new_hw/2027-02-12.md)**
+ **[2027-02-15](./new_hw/2027-02-15.md)**
+ **[2027-02-16](./new_hw/2027-02-16.md)**
+ **[2027-02-17](./new_hw/2027-02-17.md)**
+ **[2027-02-18](./new_hw/2027-02-18.md)**
+ **[2027-03-03](./new_hw/2027-03-03.md)**
+ **[2027-03-04](./new_hw/2027-03-04.md)**
+ **[2027-03-05](./new_hw/2027-03-05.md)**
+ **[2027-03-08](./new_hw/2027-03-08.md)**
+ **[2027-03-09](./new_hw/2027-03-09.md)**
+ **[2027-03-10](./new_hw/2027-03-10.md)**
+ **[2027-03-11](./new_hw/2027-03-11.md)**
+ **[2027-03-12](./new_hw/2027-03-12.md)**
+ **[2027-03-15](./new_hw/2027-03-15.md)**
+ **[2027-03-16](./new_hw/2027-03-16.md)**
+ **[2027-03-17](./new_hw/2027-03-17.md)**
+ **[2027-03-18](./new_hw/2027-03-18.md)**
+ **[2027-03-19](./new_hw/2027-03-19.md)**
+ **[2027-03-22](./new_hw/2027-03-22.md)**
+ **[2027-03-23](./new_hw/2027-03-23.md)**
+ **[2027-03-24](./new_hw/2027-03-24.md)**
+ **[2027-03-25](./new_hw/2027-03-25.md)**
+ **[2027-03-26](./new_hw/2027-03-26.md)**
+ **[2027-03-29](./new_hw/2027-03-29.md)**
+ **[2027-03-30](./new_hw/2027-03-30.md)**
+ **[2027-03-31](./new_hw/2027-03-31.md)**
+ **[2027-04-01](./new_hw/2027-04-01.md)**
+ **[2027-04-02](./new_hw/2027-04-02.md)**
+ **[2027-04-05](./new_hw/2027-04-05.md)**
+ **[2027-04-06](./new_hw/2027-04-06.md)**
+ **[2027-04-07](./new_hw/2027-04-07.md)**
+ **[2027-04-08](./new_hw/2027-04-08.md)**
+ **[2027-04-09](./new_hw/2027-04-09.md)**
+ **[2027-04-12](./new_hw/2027-04-12.md)**
+ **[2027-04-13](./new_hw/2027-04-13.md)**
+ **[2027-04-14](./new_hw/2027-04-14.md)**
+ **[2027-04-15](./new_hw/2027-04-15.md)**
+ **[2027-04-16](./new_hw/2027-04-16.md)**
+ **[2027-04-19](./new_hw/2027-04-19.md)**
+ **[2027-04-20](./new_hw/2027-04-20.md)**
+ **[2027-04-21](./new_hw/2027-04-21.md)**
+ **[2027-04-22](./new_hw/2027-04-22.md)**
+ **[2027-04-23](./new_hw/2027-04-23.md)**
+ **[2027-04-26](./new_hw/2027-04-26.md)**
+ **[2027-04-27](./new_hw/2027-04-27.md)**
+ **[2027-04-28](./new_hw/2027-04-28.md)**
+ **[2027-04-29](./new_hw/2027-04-29.md)**
+ **[2027-04-30](./new_hw/2027-04-30.md)**
+ **[2027-05-03](./new_hw/2027-05-03.md)**
+ **[2027-05-04](./new_hw/2027-05-04.md)**
+ **[2027-05-05](./new_hw/2027-05-05.md)**
+ **[2027-05-06](./new_hw/2027-05-06.md)**
+ **[2027-05-07](./new_hw/2027-05-07.md)**
+ **[2027-05-10](./new_hw/2027-05-10.md)**
+ **[2027-05-11](./new_hw/2027-05-11.md)**
+ **[2027-05-12](./new_hw/2027-05-12.md)**
+ **[2027-05-13](./new_hw/2027-05-13.md)**
+ **[2027-05-14](./new_hw/2027-05-14.md)**
+ **[2027-05-17](./new_hw/2027-05-17.md)**
+ **[2027-05-18](./new_hw/2027-05-18.md)**
+ **[2027-05-19](./new_hw/2027-05-19.md)**
+ **[2027-05-20](./new_hw/2027-05-20.md)**
+ **[2027-05-21](./new_hw/2027-05-21.md)**
+ **[2027-05-24](./new_hw/2027-05-24.md)**
+ **[2027-05-25](./new_hw/2027-05-25.md)**
+ **[2027-05-26](./new_hw/2027-05-26.md)**
+ **[2027-05-27](./new_hw/2027-05-27.md)**
+ **[2027-05-28](./new_hw/2027-05-28.md)**
+ **[2027-05-31](./new_hw/2027-05-31.md)**
+ **[2027-06-01](./new_hw/2027-06-01.md)**
+ **[2027-06-02](./new_hw/2027-06-02.md)**
+ **[2027-06-03](./new_hw/2027-06-03.md)**
+ **[2027-06-04](./new_hw/2027-06-04.md)**
+ **[2027-06-07](./new_hw/2027-06-07.md)**
+ **[2027-06-08](./new_hw/2027-06-08.md)**
+ **[2027-06-09](./new_hw/2027-06-09.md)**
+ **[2027-06-10](./new_hw/2027-06-10.md)**
+ **[2027-06-11](./new_hw/2027-06-11.md)**
+ **[2027-06-14](./new_hw/2027-06-14.md)**
+ **[2027-06-15](./new_hw/2027-06-15.md)**
+ **[2027-06-16](./new_hw/2027-06-16.md)**
+ **[2027-06-17](./new_hw/2027-06-17.md)**
+ **[2027-06-18](./new_hw/2027-06-18.md)**
+ **[2027-06-21](./new_hw/2027-06-21.md)**
+ **[2027-06-22](./new_hw/2027-06-22.md)**
+ **[2027-06-23](./new_hw/2027-06-23.md)**
+ **[2027-06-24](./new_hw/2027-06-24.md)**
+ **[2027-06-25](./new_hw/2027-06-25.md)**
+ **[2027-06-28](./new_hw/2027-06-28.md)**
+ **[2027-06-29](./new_hw/2027-06-29.md)**
+ **[2027-06-30](./new_hw/2027-06-30.md)**
+ **[2027-07-01](./new_hw/2027-07-01.md)**
+ **[2027-07-02](./new_hw/2027-07-02.md)**
+ **[2027-07-05](./new_hw/2027-07-05.md)**
+ **[2027-07-06](./new_hw/2027-07-06.md)**
+ **[2027-07-07](./new_hw/2027-07-07.md)**
+ **[2027-07-08](./new_hw/2027-07-08.md)**
+ **[2027-07-09](./new_hw/2027-07-09.md)**
+ **[2027-07-12](./new_hw/2027-07-12.md)**
+ **[2027-07-13](./new_hw/2027-07-13.md)**
+ **[2027-07-14](./new_hw/2027-07-14.md)**
+ **[2027-07-15](./new_hw/2027-07-15.md)**
+ **[2027-07-16](./new_hw/2027-07-16.md)**
+ **[2027-07-19](./new_hw/2027-07-19.md)**
+ **[2027-07-20](./new_hw/2027-07-20.md)**
+ **[2027-07-21](./new_hw/2027-07-21.md)**
+ **[2027-07-22](./new_hw/2027-07-22.md)**
+ **[2027-07-23](./new_hw/2027-07-23.md)**
+ **[2027-07-26](./new_hw/2027-07-26.md)**
+ **[2027-07-27](./new_hw/2027-07-27.md)**
+ **[2027-07-28](./new_hw/2027-07-28.md)**
+ **[2027-07-29](./new_hw/2027-07-29.md)**
+ **[2027-07-30](./new_hw/2027-07-30.md)**
+ **[2027-08-02](./new_hw/2027-08-02.md)**
+ **[2027-08-03](./new_hw/2027-08-03.md)**
+ **[2027-08-04](./new_hw/2027-08-04.md)**
+ **[2027-08-05](./new_hw/2027-08-05.md)**
+ **[2027-08-06](./new_hw/2027-08-06.md)**
+ **[2027-08-09](./new_hw/2027-08-09.md)**
+ **[2027-08-10](./new_hw/2027-08-10.md)**
+ **[2027-08-11](./new_hw/2027-08-11.md)**
+ **[2027-08-12](./new_hw/2027-08-12.md)**
+ **[2027-08-13](./new_hw/2027-08-13.md)**
+ **[2027-08-16](./new_hw/2027-08-16.md)**
+ **[2027-08-17](./new_hw/2027-08-17.md)**
+ **[2027-08-18](./new_hw/2027-08-18.md)**
+ **[2027-08-19](./new_hw/2027-08-19.md)**
+ **[2027-08-20](./new_hw/2027-08-20.md)**
+ **[2027-08-23](./new_hw/2027-08-23.md)**
+ **[2027-08-24](./new_hw/2027-08-24.md)**
+ **[2027-08-25](./new_hw/2027-08-25.md)**
+ **[2027-08-26](./new_hw/2027-08-26.md)**
+ **[2027-08-27](./new_hw/2027-08-27.md)**
+ **[2027-08-30](./new_hw/2027-08-30.md)**
+ **[2027-08-31](./new_hw/2027-08-31.md)**
+ **[2027-09-01](./new_hw/2027-09-01.md)**
+ **[2027-09-02](./new_hw/2027-09-02.md)**
+ **[2027-09-03](./new_hw/2027-09-03.md)**
+ **[2027-09-06](./new_hw/2027-09-06.md)**
+ **[2027-09-07](./new_hw/2027-09-07.md)**
+ **[2027-09-08](./new_hw/2027-09-08.md)**
+ **[2027-09-09](./new_hw/2027-09-09.md)**
+ **[2027-09-10](./new_hw/2027-09-10.md)**
+ **[2027-09-13](./new_hw/2027-09-13.md)**
+ **[2027-09-14](./new_hw/2027-09-14.md)**
+ **[2027-09-15](./new_hw/2027-09-15.md)**
+ **[2027-09-16](./new_hw/2027-09-16.md)**
+ **[2027-09-17](./new_hw/2027-09-17.md)**
+ **[2027-09-20](./new_hw/2027-09-20.md)**
+ **[2027-09-21](./new_hw/2027-09-21.md)**
+ **[2027-09-22](./new_hw/2027-09-22.md)**
+ **[2027-09-23](./new_hw/2027-09-23.md)**
+ **[2027-09-24](./new_hw/2027-09-24.md)**
+ **[2027-09-27](./new_hw/2027-09-27.md)**
+ **[2027-09-28](./new_hw/2027-09-28.md)**
+ **[2027-09-29](./new_hw/2027-09-29.md)**
+ **[2027-09-30](./new_hw/2027-09-30.md)**
+ **[2027-10-01](./new_hw/2027-10-01.md)**
+ **[2027-10-04](./new_hw/2027-10-04.md)**
+ **[2027-10-05](./new_hw/2027-10-05.md)**
+ **[2027-10-06](./new_hw/2027-10-06.md)**
+ **[2027-10-07](./new_hw/2027-10-07.md)**
+ **[2027-10-08](./new_hw/2027-10-08.md)**
+ **[2027-10-11](./new_hw/2027-10-11.md)**
+ **[2027-10-12](./new_hw/2027-10-12.md)**
+ **[2027-10-13](./new_hw/2027-10-13.md)**
+ **[2027-10-14](./new_hw/2027-10-14.md)**
+ **[2027-10-15](./new_hw/2027-10-15.md)**
+ **[2027-10-18](./new_hw/2027-10-18.md)**
+ **[2027-10-19](./new_hw/2027-10-19.md)**
+ **[2027-10-20](./new_hw/2027-10-20.md)**
+ **[2027-10-21](./new_hw/2027-10-21.md)**
+ **[2027-10-22](./new_hw/2027-10-22.md)**
+ **[2027-10-25](./new_hw/2027-10-25.md)**
+ **[2027-10-26](./new_hw/2027-10-26.md)**
+ **[2027-10-27](./new_hw/2027-10-27.md)**
+ **[2027-10-28](./new_hw/2027-10-28.md)**
+ **[2027-10-29](./new_hw/2027-10-29.md)**
+ **[2027-11-01](./new_hw/2027-11-01.md)**
+ **[2027-11-02](./new_hw/2027-11-02.md)**
+ **[2027-11-03](./new_hw/2027-11-03.md)**
+ **[2027-11-04](./new_hw/2027-11-04.md)**
+ **[2027-11-05](./new_hw/2027-11-05.md)**
+ **[2027-11-08](./new_hw/2027-11-08.md)**

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
