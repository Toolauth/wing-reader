# ESPHome test

| File | What it is |
|---|---|
| `feather.yaml` | Adafruit ESP32-S3 Feather, on Wi-Fi |
| `olimex.yaml` | Olimex ESP32-POE or POE-ISO, on Ethernet |
| `bare-esp32s3.yaml` | Bare ESP32-S3-WROOM-1 module, on Wi-Fi |
| `common.yaml` | The tests, shared by all three. Don't install this one by itself. |
| `secrets.yaml.example` | Template for your Wi-Fi name and password |

## Run it
1. Copy `common.yaml` and the file for your board into your ESPHome folder.
2. For Wi-Fi, add `wifi_ssid` and `wifi_password` to your `secrets.yaml`. The Olimex doesn't need them.
3. Install over USB the first time:
   ```bash
   esphome run feather.yaml
   ```
4. Tap a card, and watch the log for its number.
5. In Home Assistant, use the buttons to test the red LED, green LED and buzzer.

## Good to know
- **Feather with PSRAM:** `feather.yaml` is for the No PSRAM version. For the other one, change `board:` to `adafruit_feather_esp32s3`.
- **Bare module:** set `flash_size` to match yours. N4 is 4MB, N8 is 8MB and N16 is 16MB.
- **"Strapping pin" warnings are expected.** They are for GPIO3 on the Feather and bare module, and GPIO5 and GPIO12 on the Olimex.
- **I2C:** the Feather and bare module list any I2C devices in the log at startup. Finding none is normal if nothing is plugged into J11.
- **No passwords are set** for Home Assistant or wireless updates, to keep the test simple. Add them before you use this on a shared network.

These files pass ESPHome 2026.12.2's configuration check. They haven't been compiled yet.
