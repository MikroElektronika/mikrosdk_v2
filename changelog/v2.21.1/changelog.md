<p align="center">
  <img src="http://www.mikroe.com/img/designs/beta/logo_small.png?raw=true" alt="MikroElektronika"/>
</p>

---

**[BACK TO MAIN FILE](../../changelog.md)**

---

# `v2.21.1`

+ released: 2026-12-22

## Changes

- [`v2.21.1`](#v2211)
  - [Changes](#changes)
    - [RENESAS](#renesas)
    - [ETHERNET](#ethernet)
    - [Improvements](#improvements)
      - [mikroSDK](#mikrosdk)
      - [SBOM](#sbom)
    - [Fixes](#fixes)
    - [NEW HARDWARE](#new-hardware)

### RENESAS

**USB support added!**

USB support through the third-party [tinyUSB](https://github.com/hathach/tinyusb) driver is now available for Renesas RA MCUs with USBFS module.

+ RA2 MCUs
  + RA2A1, RA2L2
+ RA4 MCUs
  + RA4E1, RA4E2, RA4L1, RA4M1, RA4M2, RA4M3, RA4W1
+ RA6 MCUs
  + RA6E1, RA6E2, RA6M1, RA6M2, RA6M3, RA6M4, RA6M5, RA6T3
+ RA8 MCUs
  + RA8D1, RA8E1, RA8E2, RA8M1, RA8T1
  + RA8D2, RA8M2, RA8P1, RA8T2 (single core only)

### ETHERNET

**New network layer on lwIP!**

Ethernet is now built on the third-party [lwIP](https://savannah.nongnu.org/projects/lwip/) 2.2.1 stack (BSD-3-Clause) behind a new mikroSDK network API, `MikroSDK.Net`. Applications include only mikroSDK headers (`net_api.h`), never lwIP headers. The same API works for on-chip Ethernet MACs and SPI Ethernet Clicks.

+ **Protocols**
  + IPv4 with DHCP or a static address, DNS, TCP client and server sockets, UDP sockets
  + HTTP/1.1 client (`net_http.h`) and server with routes, query/form parameters and streamed responses (`net_http_server.h`)
  + SNTP client (`net_sntp.h`), MQTT 3.1.1 client with QoS 0 and 1 (`net_mqtt.h`), FTP client in passive binary mode (`net_ftp.h`), mDNS/DNS-SD responder (`net_mdns.h`)
+ **No RTOS or timer interrupt needed**
  + Call `net_poll()` from the main loop; functions with a timeout keep polling while they wait.
  + The default time source is the new `platform/systime` library (millisecond time from the core cycle counter on Cortex-M3 and newer, PIC32 and RISC-V).
+ **Drivers**
  + STM32F107, F2x7, F4x7/F4x9, F74x-F77x - `MikroSDK.Net.Stm32`
  + PIC32MX 6xx/7xx and PIC32MZ EF - `MikroSDK.Net.Pic32`
  + NXP Kinetis MK60/61/63/64/65/66 and MKV58 - `MikroSDK.Net.Kinetis`
  + TI TM4C129 with its integrated PHY - `MikroSDK.Net.Tm4c`
  + SPI Ethernet Clicks (ENC28J60, LAN9250, LAN8651, W5500, W6100) through their existing `eth_transport` libraries - `MikroSDK.Net.EthTransport`
  + The on-chip drivers set up the pins, the PHY and its reference clock as wired on MikroE boards and MCU cards.
+ **Memory**
  + Buffer sizes are chosen from the MCU's RAM when mikroSDK is configured (`MIKROSDK_NET_PROFILE`): about 18 KB, 31 KB or 48 KB of RAM, plus 15-19 KB for an on-chip driver's DMA buffers, and about 57 KB of Flash with the HTTP server and mDNS.
  + Built with GCC for ARM and XC32, on MCUs with at least 32 KB of RAM (48 KB for the on-chip drivers).
+ **Examples**
  + `tests/net_web_server` - web server with a status API and the `mikrosdk.local` mDNS name
  + `tests/net_client` - HTTP, FTP, SNTP and MQTT against public servers; replaces the CycloneTCP `test_http_client` and `test_ftp_client`

> **Breaking change - CycloneTCP is no longer the default.**
>
> + lwIP is now the default (`MIKROSDK_NET_STACK=LWIP`). CycloneTCP and `hw_eth` can still be selected with `-DMIKROSDK_NET_STACK=CYCLONETCP` until **31 March 2027**, after which they are removed.
> + CycloneTCP is GPL-2.0-or-later. A project that selects it must now define `GPL_LICENSE_TERMS_ACCEPTED` itself, or the build stops with an error.
> + IPv6 and TLS (HTTPS, MQTTS, FTPS) are not available on lwIP yet; projects that need them can stay on CycloneTCP until the end of **March 2027**.
> + See `middleware/net/MIGRATION.md` for moving a CycloneTCP or SPI Click Ethernet project to the new API.

### Improvements

#### mikroSDK

+ **Faster SPI Master chip select**
  + `spi_master_select_device()` and `spi_master_deselect_device()` (and `hal_spi_master_select_device()` / `hal_spi_master_deselect_device()`) no longer reconfigure the chip select pin on every call.
  + The pin is configured as a digital output the first time it is used and kept; it is reconfigured only when a different chip select pin is passed in. Selecting or deselecting a device is now a single pin write.
  + The API is unchanged; Click libraries and applications need no changes.
+ **Optional MISO pin for SPI Master on RX MCUs**
  + The MISO pin can now be set to `HAL_PIN_NC` for write-only devices, the same as on all other architectures.
  + Only SCK and MOSI are then checked against the pin maps and configured; before, opening an SPI module without a MISO pin failed with a wrong pins error.

#### SBOM

+ **Software Bill of Materials (SBOM)**
  + Every mikroSDK release now ships an SBOM listing all third-party code included in the SDK, with versions, licenses, suppliers and SHA-256 hashes.
  + Two formats are attached to each GitHub release and packed inside `mikrosdk.7z` (`sbom/` folder):
    + `mikrosdk-<version>.cdx.json` - CycloneDX 1.6, for vulnerability scanning tools
    + `mikrosdk-<version>.spdx.json` - SPDX 2.3, for license compliance
  + The SBOM is signed with a GitHub artifact attestation tied to `mikrosdk.7z`; verify it with `gh attestation verify mikrosdk.7z --repo MikroElektronika/mikrosdk_v2`.
  + Covered components: LVGL (with its bundled libraries), TinyUSB, lwIP, CycloneTCP (with the bundled CMSIS, STM32 HAL, NXP and TivaWare code) and FatFs.
  + Key changes:
    + `sbom/components.yaml` - inventory of third-party components; versions are read directly from the sources
    + `scripts/sbom/generate_sbom.py` - generates and validates both SBOM formats
    + `scripts/package.py` generates the SBOM right before packing `mikrosdk.7z` and uploads it as release assets; release workflows attest it
    + New `SBOM Inventory Check` workflow runs on every pull request and fails if third-party code is added or changed without updating the inventory
    + The same workflow scans the SBOM for known vulnerabilities (Grype) on every pull request and weekly, and shows a report in the run summary; vulnerabilities do not fail the check
    + New `Add SBOM To Release` workflow adds an SBOM to an already published release, generated from its `mikrosdk.7z`; optionally packs it into `mikrosdk.7z` as well

### Fixes

+ Fixed SPI Master chip select handling of `HAL_PIN_NC`
  + A not connected chip select pin is now ignored before any GPIO is touched; before, the pin was configured first, which on STM32 read past the end of the GPIO port table and wrote to an invalid address
  + The HAL now checks against `HAL_PIN_NC` instead of a hard-coded `0xFFFF`, which never matched on targets with 32-bit pin names (PIC32, AVR)
+ Fixed I2C Master handling of a slave NACK, so address probing works on all targets
  + A NACK on the address or a data byte now ends the transfer with a STOP and returns an error right away, also when the timeout is set to 0
    + Before, the bus could stay blocked after a NACK on STM32 (F1, F2, F4, L1), GD32V, dsPIC33/PIC24, PIC18, megaAVR, XMEGA, Nuvoton and Renesas RA, and `write_then_read` to an absent device blocked it on Tiva
    + Transfers to an absent device that wrongly returned success (Kinetis and SAM writes, PIC and PIC32 reads, Renesas RA reads, ATmega bit-bang) or only failed after the full timeout (STM32 F0/F3/F7/G/H/L4, SAM reads) now return an error
  + Failed transfers that time out after the START condition also release the bus
  + Closing and reopening the module now resets the I2C peripheral where it did not before, so a stuck module recovers
  + GD32V transfers now honour the configured timeout, and reads no longer send a second START before the address
+ Fixed the UART build for MAX32690 in the TQFN68 package
  + `UART_MODULE_3` had the same value as `UART_MODULE_2`, so `hal_ll_uart.c` failed with `duplicate case value` errors

### NEW HARDWARE

> NOTE:
>> If any new hardware was added to current version, it will be listed here.

Support added for following hardware:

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
+ **[2027-11-09](./new_hw/2027-11-09.md)**
+ **[2027-11-10](./new_hw/2027-11-10.md)**
+ **[2027-11-11](./new_hw/2027-11-11.md)**
+ **[2027-11-12](./new_hw/2027-11-12.md)**
+ **[2027-11-15](./new_hw/2027-11-15.md)**
+ **[2027-11-16](./new_hw/2027-11-16.md)**
+ **[2027-11-17](./new_hw/2027-11-17.md)**
+ **[2027-11-18](./new_hw/2027-11-18.md)**
+ **[2027-11-19](./new_hw/2027-11-19.md)**
+ **[2027-11-22](./new_hw/2027-11-22.md)**
+ **[2027-11-23](./new_hw/2027-11-23.md)**
+ **[2027-11-24](./new_hw/2027-11-24.md)**
+ **[2027-11-25](./new_hw/2027-11-25.md)**
+ **[2027-11-26](./new_hw/2027-11-26.md)**
+ **[2027-11-29](./new_hw/2027-11-29.md)**
+ **[2027-11-30](./new_hw/2027-11-30.md)**
+ **[2027-12-01](./new_hw/2027-12-01.md)**
+ **[2027-12-02](./new_hw/2027-12-02.md)**
+ **[2027-12-03](./new_hw/2027-12-03.md)**
+ **[2027-12-06](./new_hw/2027-12-06.md)**
+ **[2027-12-07](./new_hw/2027-12-07.md)**
+ **[2027-12-08](./new_hw/2027-12-08.md)**
+ **[2027-12-09](./new_hw/2027-12-09.md)**
+ **[2027-12-10](./new_hw/2027-12-10.md)**
+ **[2027-12-13](./new_hw/2027-12-13.md)**
+ **[2027-12-14](./new_hw/2027-12-14.md)**
+ **[2027-12-15](./new_hw/2027-12-15.md)**
+ **[2027-12-16](./new_hw/2027-12-16.md)**
+ **[2027-12-17](./new_hw/2027-12-17.md)**
+ **[2027-12-20](./new_hw/2027-12-20.md)**
+ **[2027-12-21](./new_hw/2027-12-21.md)**
+ **[2027-12-22](./new_hw/2027-12-22.md)**
+ **[2027-12-23](./new_hw/2027-12-23.md)**
+ **[2027-12-24](./new_hw/2027-12-24.md)**
+ **[2027-12-27](./new_hw/2027-12-27.md)**
+ **[2027-12-28](./new_hw/2027-12-28.md)**
+ **[2027-12-29](./new_hw/2027-12-29.md)**
+ **[2027-12-30](./new_hw/2027-12-30.md)**
+ **[2027-12-31](./new_hw/2027-12-31.md)**
+ **[2028-01-03](./new_hw/2028-01-03.md)**
+ **[2028-01-04](./new_hw/2028-01-04.md)**
+ **[2028-01-05](./new_hw/2028-01-05.md)**
+ **[2028-01-06](./new_hw/2028-01-06.md)**
+ **[2028-01-07](./new_hw/2028-01-07.md)**
+ **[2028-01-10](./new_hw/2028-01-10.md)**
+ **[2028-01-11](./new_hw/2028-01-11.md)**
+ **[2028-01-12](./new_hw/2028-01-12.md)**
+ **[2028-01-13](./new_hw/2028-01-13.md)**
+ **[2028-01-14](./new_hw/2028-01-14.md)**
+ **[2028-01-17](./new_hw/2028-01-17.md)**
+ **[2028-01-18](./new_hw/2028-01-18.md)**
+ **[2028-01-19](./new_hw/2028-01-19.md)**
+ **[2028-01-20](./new_hw/2028-01-20.md)**
+ **[2028-01-21](./new_hw/2028-01-21.md)**
+ **[2028-01-24](./new_hw/2028-01-24.md)**
+ **[2028-01-25](./new_hw/2028-01-25.md)**
+ **[2028-01-26](./new_hw/2028-01-26.md)**
+ **[2028-01-27](./new_hw/2028-01-27.md)**
+ **[2028-01-28](./new_hw/2028-01-28.md)**
+ **[2028-01-31](./new_hw/2028-01-31.md)**
+ **[2028-02-01](./new_hw/2028-02-01.md)**
+ **[2028-02-02](./new_hw/2028-02-02.md)**
+ **[2028-02-03](./new_hw/2028-02-03.md)**
+ **[2028-02-04](./new_hw/2028-02-04.md)**
+ **[2028-02-07](./new_hw/2028-02-07.md)**
+ **[2028-02-08](./new_hw/2028-02-08.md)**
+ **[2028-02-09](./new_hw/2028-02-09.md)**
+ **[2028-02-10](./new_hw/2028-02-10.md)**
+ **[2028-02-11](./new_hw/2028-02-11.md)**
+ **[2028-02-14](./new_hw/2028-02-14.md)**
+ **[2028-02-15](./new_hw/2028-02-15.md)**
+ **[2028-02-16](./new_hw/2028-02-16.md)**
+ **[2028-02-17](./new_hw/2028-02-17.md)**
+ **[2028-02-18](./new_hw/2028-02-18.md)**
+ **[2028-02-21](./new_hw/2028-02-21.md)**
+ **[2028-02-22](./new_hw/2028-02-22.md)**
+ **[2028-02-23](./new_hw/2028-02-23.md)**
+ **[2028-02-24](./new_hw/2028-02-24.md)**
+ **[2028-02-25](./new_hw/2028-02-25.md)**
+ **[2028-02-28](./new_hw/2028-02-28.md)**
+ **[2028-02-29](./new_hw/2028-02-29.md)**
+ **[2028-03-01](./new_hw/2028-03-01.md)**
+ **[2028-03-02](./new_hw/2028-03-02.md)**
+ **[2028-03-03](./new_hw/2028-03-03.md)**
+ **[2028-03-06](./new_hw/2028-03-06.md)**
+ **[2028-03-07](./new_hw/2028-03-07.md)**
+ **[2028-03-08](./new_hw/2028-03-08.md)**
+ **[2028-03-09](./new_hw/2028-03-09.md)**
+ **[2028-03-10](./new_hw/2028-03-10.md)**
+ **[2028-03-13](./new_hw/2028-03-13.md)**
+ **[2028-03-14](./new_hw/2028-03-14.md)**
+ **[2028-03-15](./new_hw/2028-03-15.md)**
+ **[2028-03-16](./new_hw/2028-03-16.md)**
+ **[2028-03-17](./new_hw/2028-03-17.md)**
+ **[2028-03-20](./new_hw/2028-03-20.md)**
+ **[2028-03-21](./new_hw/2028-03-21.md)**
+ **[2028-03-22](./new_hw/2028-03-22.md)**
+ **[2028-03-23](./new_hw/2028-03-23.md)**
+ **[2028-03-24](./new_hw/2028-03-24.md)**
+ **[2028-03-27](./new_hw/2028-03-27.md)**
+ **[2028-03-28](./new_hw/2028-03-28.md)**
+ **[2028-03-29](./new_hw/2028-03-29.md)**
+ **[2028-03-30](./new_hw/2028-03-30.md)**
+ **[2028-03-31](./new_hw/2028-03-31.md)**
+ **[2028-04-03](./new_hw/2028-04-03.md)**
+ **[2028-04-04](./new_hw/2028-04-04.md)**
+ **[2028-04-05](./new_hw/2028-04-05.md)**
+ **[2028-04-06](./new_hw/2028-04-06.md)**
+ **[2028-04-07](./new_hw/2028-04-07.md)**
+ **[2028-04-10](./new_hw/2028-04-10.md)**
+ **[2028-04-11](./new_hw/2028-04-11.md)**
+ **[2028-04-12](./new_hw/2028-04-12.md)**
+ **[2028-04-13](./new_hw/2028-04-13.md)**
+ **[2028-04-14](./new_hw/2028-04-14.md)**
+ **[2028-04-17](./new_hw/2028-04-17.md)**
+ **[2028-04-18](./new_hw/2028-04-18.md)**
+ **[2028-04-19](./new_hw/2028-04-19.md)**
+ **[2028-04-20](./new_hw/2028-04-20.md)**
+ **[2028-04-21](./new_hw/2028-04-21.md)**
+ **[2028-04-24](./new_hw/2028-04-24.md)**
+ **[2028-04-25](./new_hw/2028-04-25.md)**
+ **[2028-04-26](./new_hw/2028-04-26.md)**
+ **[2028-04-27](./new_hw/2028-04-27.md)**
+ **[2028-04-28](./new_hw/2028-04-28.md)**
+ **[2028-05-01](./new_hw/2028-05-01.md)**
+ **[2028-05-02](./new_hw/2028-05-02.md)**

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
