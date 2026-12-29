# Toolauth Wing-Reader

An RFID card reader board for the [Toolauth](https://github.com/Toolauth) project. A member taps their badge, the board asks the server whether they are allowed to use the tool, and a light and a buzzer give the answer.

It is a low-voltage board (5V and 3.3V only). It reads cards and shows the result. Other Toolauth boards, such as [wing-combo](https://github.com/Toolauth/wing-combo), switch the power to tools.

> [!WARNING]
> **v1.4.4 is a prototype design.** It has passed design checks, but no boards have been built or tested yet. Order a small batch first.

![Map of the front and back of the board, with each connector labelled](docs/img/board-map.svg)

## Pick one microcontroller

One board design fits three options. **Fit only one at a time.**

| Option | Network | Power | Good for |
|---|---|---|---|
| [Adafruit ESP32-S3 Feather](https://www.adafruit.com/product/5323) | Wi-Fi | USB-C, such as from a 5V POE splitter | Easy to swap and program |
| [Olimex ESP32-POE-ISO](https://www.olimex.com/Products/IoT/ESP32/ESP32-POE-ISO/open-source-hardware) or ESP32-POE | Ethernet | POE | The most reliable connection |
| Bare ESP32-S3-WROOM-1 module | Wi-Fi | On-board USB-C | The thinnest build |

The Feather and Olimex plug into sockets, so you can replace one without rewiring the box. The [wiki](https://github.com/Toolauth/wing-reader/wiki/Choose-Your-Microcontroller) compares them in more detail.

## What's on the board

- **RFID reader:** an Elechouse PN532 V3 or V4 solders to the back, or connects by cable.
- **Status light and buzzer:** one red/green LED and a passive buzzer that can play tunes.
- **Buttons:** holes for optional boot, reset and enable buttons.
- **Room to add more:** four spare pins and an I2C connector. The Olimex can use only one of the spare pins, and not the I2C.

## Get started

1. **Open the design.** You need [KiCad](https://www.kicad.org/) 10 or newer. Open `wing-reader.kicad_pro`.
2. **Order boards.** The small parts are placed at the factory. See [Ordering Boards](https://github.com/Toolauth/wing-reader/wiki/Ordering-Boards).
3. **Solder the rest.** Sockets, reader, LED and buzzer go on by hand. See the [Assembly Guide](https://github.com/Toolauth/wing-reader/wiki/Assembly-Guide).
4. **Test it.** Load a test program from [`hello-world-firmware/`](hello-world-firmware/). It checks the reader, LED and buzzer.

## What's in this repo

| Path | Contents |
|---|---|
| `wing-reader.kicad_*` | The KiCad project, main schematic page and circuit board |
| `*.kicad_sch` | The other schematic pages, one per section |
| `esp32s3_wing_reader.yaml` | ESPHome pin settings for the bare ESP32-S3 module |
| `hello-world-firmware/` | Test programs for ESPHome, Arduino and CircuitPython |
| `odd-parts/` | Parts that aren't in the standard KiCad libraries |
| `geometry/` | Outlines and logos, drawn in [Inkscape](https://inkscape.org/) |
| `docs/` | Images and supporting files |
| `production/` | Files for the board factory |

## Firmware and servers

The board is designed for [ESPHome](https://esphome.io/) and [Home Assistant](https://www.home-assistant.io/), so everything can run on your own network. Nothing in the hardware requires them, and any firmware for the ESP32 can work.

## Where it came from

This board began as a version of [wing-combo](https://github.com/Toolauth/wing-combo) and is now its own design. It was made at and for [MakeHaven](https://www.makehaven.org/), a nonprofit makerspace in New Haven, Connecticut, USA.

## License

Hardware is under the CERN Open Hardware Licence v2, Strongly Reciprocal. Software and firmware are under the GPLv3. See [LICENSE](LICENSE).
