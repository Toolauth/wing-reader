# Arduino test

Tests the reader, LED and buzzer, and prints the results over USB. It doesn't use Wi-Fi or Ethernet.

## Run it
1. In the Arduino IDE, install **esp32 by Espressif Systems**, version 3 or newer, from Boards Manager.
2. Install **Adafruit PN532** from Library Manager. Say yes to its other libraries.
3. Open `wing_reader_test/wing_reader_test.ino`.
4. Choose your board:

   | Your microcontroller | Board to choose |
   |---|---|
   | Feather | Adafruit Feather ESP32-S3 No PSRAM |
   | Olimex | OLIMEX ESP32-POE or OLIMEX ESP32-POE-ISO |
   | Bare module | ESP32S3 Dev Module, with **USB CDC On Boot** set to **Enabled** |

5. Upload, then open the Serial Monitor at **115200**.

At startup, the red LED lights, then the green LED, then the buzzer plays a scale. After that, tap a card to see its number.

The sketch picks the right pins from the board you choose.

It compiles for all three boards with version 3.3.5 of the esp32 package.
