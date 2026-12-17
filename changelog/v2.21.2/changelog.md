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
    - [ETHERNET](#ethernet)
    - [NEW HARDWARE](#new-hardware)

### ETHERNET

**Renesas RA on-chip Ethernet added to `MikroSDK.Net`!**

The lwIP-based network layer introduced in `v2.21.1` now has a driver for the on-chip Ethernet controller (ETHERC with EDMAC, RMII) of Renesas RA MCUs - `MikroSDK.Net.Renesas`.

+ RA6 MCUs
  + RA6M2, RA6M3, RA6E1, RA6M4, RA6M5
+ RA8 MCUs
  + RA8M1, RA8D1, RA8E1, RA8T1
+ The driver sets up the pins and the PHY as wired on the Renesas evaluation kits (EK-RA6M3, EK-RA6M4, EK-RA6M5, EK-RA8M1, EK-RA8D1); other boards pass their own pin setup.
+ Built for MCUs with at least 48 KB of RAM.

### NEW HARDWARE

> NOTE:
>> If any new hardware was added to current version, it will be listed here.

Support added for following hardware:

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
