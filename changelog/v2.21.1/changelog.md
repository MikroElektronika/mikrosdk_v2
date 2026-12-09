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
    - [Improvements](#improvements)
      - [mikroSDK](#mikrosdk)
      - [SBOM](#sbom)
    - [Fixes](#fixes)
    - [NEW HARDWARE](#new-hardware)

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

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
