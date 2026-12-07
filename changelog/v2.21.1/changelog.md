<p align="center">
  <img src="http://www.mikroe.com/img/designs/beta/logo_small.png?raw=true" alt="MikroElektronika"/>
</p>

---

**[BACK TO MAIN FILE](../../changelog.md)**

---

# `v2.21.1`

+ released: 2026-12-15

## Changes

- [`v2.21.1`](#v2211)
  - [Changes](#changes)
    - [New features](#new-features)
      - [mikroSDK](#mikrosdk)

### New features

#### mikroSDK

+ **Software Bill of Materials (SBOM)**
  + Every mikroSDK release now ships an SBOM listing all third-party code included in the SDK, with versions, licenses, suppliers and SHA-256 hashes.
  + Two formats are attached to each GitHub release:
    + `mikrosdk-<version>.cdx.json` - CycloneDX 1.6, for vulnerability scanning tools
    + `mikrosdk-<version>.spdx.json` - SPDX 2.3, for license compliance
  + The SBOM is signed with a GitHub artifact attestation tied to `mikrosdk.7z`; verify it with `gh attestation verify mikrosdk.7z --repo MikroElektronika/mikrosdk_v2`.
  + Covered components: LVGL (with its bundled libraries), TinyUSB, CycloneTCP (with the bundled CMSIS, STM32 HAL, NXP and TivaWare code) and FatFs.
  + Key changes:
    + `sbom/components.yaml` - inventory of third-party components; versions are read directly from the sources
    + `scripts/sbom/generate_sbom.py` - generates and validates both SBOM formats
    + Release workflows generate, upload and attest the SBOM automatically
    + New `SBOM Inventory Check` workflow runs on every pull request and fails if third-party code is added or changed without updating the inventory

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
