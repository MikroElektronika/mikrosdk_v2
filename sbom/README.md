# mikroSDK SBOM

Every mikroSDK release publishes a Software Bill of Materials, both as standalone release assets
and inside `mikrosdk.7z` (`mikroSDK_v2/src/sbom/`):

| File | Format | Typical use |
|---|---|---|
| `mikrosdk-<version>.cdx.json` | CycloneDX 1.6 | Vulnerability scanning (Dependency-Track, Grype, ...) |
| `mikrosdk-<version>.spdx.json` | SPDX 2.3 | License compliance |

Both files are attested with GitHub artifact attestations against `mikrosdk.7z`. To verify:

```sh
gh attestation verify mikrosdk.7z --repo MikroElektronika/mikrosdk_v2
```

## How it works

mikroSDK vendors its third-party code (no package manager), so the inventory is kept in
[`components.yaml`](components.yaml). [`scripts/sbom/generate_sbom.py`](../scripts/sbom/generate_sbom.py):

- reads each component's version from its sources (`version_from` regexes),
- hashes each component directory and the shipped release archives,
- writes the CycloneDX and SPDX documents and validates them against their specifications.

| Workflow | What it does |
|---|---|
| `release.yaml` / `reReleasePackagesKeepDates.yaml` | `package.py` generates the SBOM into `sbom/` after its in-place edits and right before packing `mikrosdk.7z`, then uploads it as release assets; the workflow attests it |
| `sbomCheck.yaml` (every PR) | Runs `--check` and fails if the inventory no longer matches the repository |

`--check` fails when:

- a `version_from` pattern no longer matches (e.g. a version macro was renamed),
- a new directory appears under one of the `thirdparty_roots` without a component or `first_party` entry,
- a non-MikroE copyright/SPDX notice appears outside the listed component paths.

## Updating a component

Bumping LVGL, TinyUSB, CycloneTCP, ... usually needs **no YAML change** - the version is read from
the source. Run the check to confirm:

```sh
pip install -r scripts/sbom/requirements.txt
python scripts/sbom/generate_sbom.py --check
```

Edit `components.yaml` when:

- **adding a library** - add an entry under `components` (or under the parent's `components` if it
  is bundled inside another library) with `supplier`, `path`, `license` (SPDX expression),
  `copyright` and a version. Prefer `version_from` over a literal `version`.
- **the licence changes** - update `license`. For licences not on the
  [SPDX list](https://spdx.org/licenses/), use `LicenseRef-<Name>` and define it in `license_refs`.
- **adding MikroE glue code** inside a third-party root - list it in `first_party`.

## Local generation

```sh
python scripts/sbom/generate_sbom.py --out-dir sbom_out --validate
```

Optional `--archive <file>` arguments add archive SHA-256 hashes. Each archive is mapped to a
component by its `archive:` field.

## Migrating from PR #866 (lwIP)

PR #866 (CycloneTCP → lwIP) brings its own `scripts/sbom.py` + `thirdparty/components.json`
(CycloneDX 1.5). This pipeline replaces it. When rebasing #866:

- remove `scripts/sbom.py`, `thirdparty/components.json` and its SBOM steps in `release.yaml`
  (`sbom.cdx.json` is superseded by `mikrosdk-<version>.cdx.json` / `.spdx.json`),
- add lwIP to `components.yaml`: version 2.2.1, `BSD-3-Clause`,
  purl `pkg:github/lwip-tcpip/lwip@STABLE-2_2_1_RELEASE`, path `thirdparty/ethernet/lwip/src`,
  and a `modified` note (`code` → `_code` rename by `scripts/import_lwip.py`); the upstream
  commit can be taken from `thirdparty/ethernet/lwip/UPSTREAM.json`,
- add the CycloneTCP license/README/config files from #866 to the CycloneTCP entry, and note
  that it is only built with `MIKROSDK_NET_STACK=CYCLONETCP` (removed 31 Dec 2026),
- optionally port the `THIRD_PARTY_NOTICES.md` consistency check into `--check`.
