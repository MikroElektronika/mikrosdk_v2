# Hardware test of mikroBUS peripherals

Checks a mikroSDK implementation on a real MCU, in the way click board drivers use it.
Use it for every newly added device. The firmware and the checks are the same for all devices: a device is one file in
`devices/`, and optionally one in `firmware/ports/`.

| Devices | Compilers | Program is loaded to | State |
|---|---|---|---|
| MSP432P401R | mikroC, GCC | Flash | Tested on hardware |
| CEC1302 | mikroC, GCC | Code RAM, the SPI flash of the card is not changed | Tested on hardware |
| 93 STM32, Kinetis and Tiva devices on UNI-DS v8 cards | mikroC, GCC | Flash | Firmware builds, not run on hardware yet |
| PIC, dsPIC, PIC32, AVR and RISC-V cards | | | Not supported yet |

## Run

1. Put the MCU card on the board, connect the debug probe and power the board. No click boards or wires are required.
2. Run `./run.sh` (or `python3 run.py`).

The device is recognized, the core, mikroSDK and test firmware are built and flashed, and the
report opens in a browser. **This replaces the program in the MCU flash**, except on MCUs without flash, where
a power cycle brings the original program back. It takes about a minute.

| Result | Exit code | Meaning |
|---|---|---|
| PASSED | 0 | Every setting which click drivers use was proven on every socket |
| FAILED | 1 | Something does not work, see "Failures" in the report |
| PASSED, NOT FULLY COVERED | 2 | Nothing failed, but some checks could not be done, see "Not covered" |
| ERROR | 3 | Build, probe or connection problem |

Devices of one family often have the same chip ID. The test then lists them, and `--device NAME` selects the right one.
`--detect` only shows what is connected.

Useful options: `--clean` (build everything again), `--compiler gcc` (instead of the compiler in the device file), `--groups spi,i2c`, `--device NAME`,
`--hex FILE` (firmware built in NECTO Studio), `--no-open`.

## Many cards

`python3 build_all.py` builds the firmware of all devices with all compilers in a few minutes, without hardware. After that,
`run.py` only has to load it. Firmware is built again when mikroSDK, the core package or the test changes.

## Full coverage

The MCU can not prove everything alone. The firmware finds these connections by itself:

| Not covered | What to do |
|---|---|
| GPIO input, UART RX, One Wire presence: "line is held by the board" | Turn off port LEDs, pull-up/pull-down switches and USB-UART switches of the board |
| UART RX pin | Wire TX to RX on the socket |
| SPI MISO pin | Wire MOSI to MISO on the socket |
| I2C data transfer: "no device on the bus" | Put any I2C click on the socket. It must allow a write of one byte (register 0) and a read. EEPROM click is proven, its data is not changed |
| I2C: "bus lines are low while idle" | Turn on I2C pull-up resistors of the board, or use an I2C click |

## What is tested

Speeds, modes and frequencies come from `click_profile.json`, which `tools/click_profile.py` extracts from
the click drivers. Run it again when new clicks bring new settings.

| Group | Checks |
|---|---|
| Clock | Delay functions against the clock of the PC |
| GPIO | High, low, toggle and input on all 12 pins, shorts between pins |
| ADC | High and low level, 14 bit when supported, two channels one after another |
| PWM | Every frequency, duty 0 to 100 %, stop, restart, two sockets at once |
| UART | Waveform (baud rate, parity, stop bits, data), interrupt, polling and blocking transfers |
| SPI | Waveform, idle level and data in all modes, bit rate, chip select, mode change on a shared bus |
| I2C | Address waveform, clock rate, missing device, transfers with every device found, bus held low by a device in the middle of a read and work after it is released |
| One Wire | Reset pulse, bit slots, bit order, presence detection |

When a device holds the I2C bus, a driver has to release it or report an error. If it only reports the error, the test releases the bus.

Limits: PWM above 1/40 of the core clock is only checked for activity. Peripherals outside of mikroBUS
(CAN, USB, Ethernet, TFT, RTC, DMA) are not tested. A click with its own timing demands still needs a test with that click.

## Add a device

For an Arm MCU card which is in the NECTO database, `python3 tools/make_devices.py` creates the file. A new STM32 family needs one line
in its table. `schematics.json` has the version of the newest schematic of each card. Set `"manual": true` in a file which must not be replaced.

Otherwise:

1. Copy a file in `devices/` and change it: MCU, clock, memory, `sdk_config` (the same as in the NECTO database),
   OpenOCD commands, chip ID and `"compiler": "mikroc"` or `"gcc"`.
2. Run the test. It works without any other change, but some checks need a signal on an input, and are then
   reported as not covered without a wire.
3. Optional: add `firmware/ports/<family>.h`, described in `firmware/hil_port.h`, so the MCU makes these signals itself.

An MCU without internal flash has `jtag_ram` instead of `openocd` in its file: USB vendor of the probe, JTAG speed,
IR length and IDCODE. The program is written to RAM through CMSIS-DAP (`tools/jtag_ram.py`) and only the core is reset.
The program which is in the MCU has to leave JTAG enabled. If the probe reports no answer on JTAG, turn the power off and on.

Paths of compilers and tools are in `tools.json`.

The complete firmware needs about 20 KB of RAM and 60 KB of flash. For smaller devices each group is a separate firmware with smaller buffers,
down to 16 KB of flash and 2 KB of RAM (`limits` in `tools/coverage.py`). The PC reads the results while the test runs, so their number is not limited by RAM.

Pins of the debug interface which are also on a socket are not tested, because the report is read through them.
