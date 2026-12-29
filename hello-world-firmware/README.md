# Hello-world firmware

Small test programs that show the wing-reader's reader, LED and buzzer are working. They are for testing a new board, not for running a shop.

| Folder | Feather | Olimex | Bare ESP32-S3 | Choose it if |
|---|---|---|---|---|
| [`esphome/`](esphome/) | Yes | Yes | Yes | You use Home Assistant. **Start here.** |
| [`arduino/`](arduino/) | Yes | Yes | Yes | You want a quick USB test with no network |
| [`circuitpython/`](circuitpython/) | Yes | No | Yes | You prefer Python |

> [!WARNING]
> None of these has run on a finished board yet. If you test one, please [open an issue](https://github.com/Toolauth/wing-reader/issues) and tell us how it went.

## Before you start
1. Set the reader's switches to SPI: **1 OFF, 2 ON**.
2. Fit only one microcontroller.
3. On the non-ISO Olimex, **unplug Ethernet before you connect USB**.

## What should happen
| Test | Good result |
|---|---|
| Red and green LED | Each lights on its own |
| Buzzer | Plays a short tune, not one flat tone |
| Reader | Tapping a card shows its number, lights the green LED and plays the buzzer |

If something doesn't work, see [Troubleshooting](https://github.com/Toolauth/wing-reader/wiki/Troubleshooting). For the full pin list, see [Pins and Jumpers](https://github.com/Toolauth/wing-reader/wiki/Pins-and-Jumpers).
