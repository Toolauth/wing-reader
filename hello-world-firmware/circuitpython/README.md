# CircuitPython test

Tests the reader, LED and buzzer, and prints the results over USB. It works with the **Feather and bare ESP32-S3**, not the Olimex.

## Run it
1. Install [CircuitPython](https://circuitpython.org/downloads) on your board. For the Feather, choose **Feather ESP32-S3 No PSRAM**. For the bare module, choose an ESP32-S3-DevKitC-1 build that matches its memory.
2. Install the reader library with [circup](https://github.com/adafruit/circup):
   ```bash
   circup install adafruit_pn532
   ```
3. Copy `code.py` onto the `CIRCUITPY` drive.
4. Open the serial console in an editor such as [Thonny](https://thonny.org/).

At startup, the red LED lights, then the green LED, then the buzzer plays a scale. After that, tap a card to see its number.

This was tested on a computer with Adafruit's reader library and a simulated reader.
