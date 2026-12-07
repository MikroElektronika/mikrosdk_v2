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
  + Covered components: LVGL (with its bundled libraries), TinyUSB, CycloneTCP (with the bundled CMSIS, STM32 HAL, NXP and TivaWare code) and FatFs.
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

### NEW HARDWARE

> NOTE:
>> If any new hardware was added to current version, it will be listed here.

Support added for following hardware:
    - [New features](#new-features)
      - [mikroSDK](#mikrosdk)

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

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
