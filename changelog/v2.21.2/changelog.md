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
    - [Fixes](#fixes)
    - [NEW HARDWARE](#new-hardware)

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
