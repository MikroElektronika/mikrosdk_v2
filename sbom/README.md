# mikroSDK SBOM

Every mikroSDK release comes with a **Software Bill of Materials (SBOM)**: a list of all
third-party software included in the SDK, with versions, licenses, suppliers and SHA-256 hashes.

## Where to find it

- **In the installed SDK:** the `sbom/` folder of mikroSDK.
- **On GitHub:** as assets of each [mikroSDK release](https://github.com/MikroElektronika/mikrosdk_v2/releases).

| File | Format | Use it for |
|---|---|---|
| `SBOM_mikroSDK_v<version>.cdx.json` | CycloneDX 1.6 | Vulnerability scanning |
| `SBOM_mikroSDK_v<version>.spdx.json` | SPDX 2.3 | License compliance |

Both files describe the same content; use whichever format your tools support.

## What it covers

| Component | License |
|---|---|
| LVGL, including the libraries it bundles | MIT (bundled libraries vary) |
| TinyUSB | MIT |
| CycloneTCP, with its bundled Arm CMSIS, ST, NXP and TI vendor code | GPL-2.0-or-later (vendor code: Apache-2.0 / BSD-3-Clause) |
| FatFs | FatFs license (BSD-style) |

mikroSDK itself is licensed under LGPL-3.0 or the MIKROE commercial license.
Exact versions and the license of every bundled library are listed in the SBOM files.

> **Note:** CycloneTCP is licensed under the GPL. Firmware that uses the CycloneTCP
> Ethernet stack is subject to the GPL terms.

## Using the SBOM

Check the SDK for known vulnerabilities with any SBOM-aware scanner, for example
[Grype](https://github.com/anchore/grype):

```sh
grype sbom:SBOM_mikroSDK_v<version>.cdx.json
```

Or import the CycloneDX file into [OWASP Dependency-Track](https://dependencytrack.org) to be
notified about new vulnerabilities over time.

## SBOM of a firmware

The SBOM lists everything the SDK ships. A firmware usually contains only part of it. For each
third-party component, the CycloneDX file names the libraries it is compiled into
(`mikrosdk:library`) and, where a library also holds other code, its source files
(`mikrosdk:source-file`). NECTO Studio uses them to list only the components a project links.

## Verifying authenticity

The SBOM is signed together with the release package. After downloading `mikrosdk.7z` from a
release, verify it with the [GitHub CLI](https://cli.github.com):

```sh
gh attestation verify mikrosdk.7z --repo MikroElektronika/mikrosdk_v2
```

---

*For maintainers:* the SBOM is generated from [`components.yaml`](components.yaml) by
`scripts/sbom/generate_sbom.py` during each release. After adding or updating third-party code, run
`python scripts/sbom/generate_sbom.py --check`. To add an SBOM to an already published release, run
the *Add SBOM To Release* workflow.
