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

+ Fixed remaining I2C Master issues after the v2.21.1 NACK fix
  + A NACK now ends the transfer with a STOP and returns an error right away on AI-generated STM32 targets (C0, G0, G4, L4+), where it used to block the bus
  + Renesas RX SCI and RSCI in I2C mode reset the module after a failed transfer, so a timeout no longer leaves the bus held
  + STM32 transfers longer than 255 bytes now work on all families except F1, F2, F4 and L1
  + Renesas RA RIIC reads no longer leave the module sending NACK on every following read byte
  + Reading 0 bytes on Kinetis and SAM returns an error instead of touching the bus
  + Toshiba transfers with the timeout set to 0 no longer fail right away
  + AVR bit-bang I2C timeouts now fire, and AVR register access no longer gets optimized away
  + The dsPIC33/PIC24 default timeout no longer overflows to a smaller value

### NEW HARDWARE

> NOTE:
>> If any new hardware was added to current version, it will be listed here.

Support added for following hardware:

---

**[BACK TO MAIN FILE](../../changelog.md)**

---
