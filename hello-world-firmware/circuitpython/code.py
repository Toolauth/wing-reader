"""Wing-reader hardware test: PN532 reader (SPI), red/green LED and passive buzzer.

For the Adafruit ESP32-S3 Feather or the bare ESP32-S3-WROOM-1. Not for the Olimex.
Needs the adafruit_pn532 library.
"""

import time

import busio
import digitalio
import pwmio
from adafruit_pn532.spi import PN532_SPI
from microcontroller import pin

SCALE = (523, 587, 659, 698, 784, 880, 988, 1047)


def output(gpio, value=False):
    io = digitalio.DigitalInOut(gpio)
    io.switch_to_output(value=value)
    return io


red = output(pin.GPIO5)
green = output(pin.GPIO6)
buzzer = pwmio.PWMOut(pin.GPIO16, frequency=440, duty_cycle=0, variable_frequency=True)
reader_select = output(pin.GPIO14, True)
reader_reset = output(pin.GPIO15, True)  # RSTPD_N: resets the reader when low
spi = busio.SPI(pin.GPIO12, MOSI=pin.GPIO39, MISO=pin.GPIO38)


def beep(frequency, seconds):
    buzzer.frequency = frequency
    buzzer.duty_cycle = 0x8000
    time.sleep(seconds)
    buzzer.duty_cycle = 0  # keep the buzzer off when silent


def blink(led, name):
    print("LED:", name)
    led.value = True
    time.sleep(1)
    led.value = False


def find_reader():
    while True:
        try:
            found = PN532_SPI(spi, reader_select, reset=reader_reset)
            _, major, minor, _ = found.firmware_version
            found.SAM_configuration()
            print(f"Reader: found PN532, firmware {major}.{minor}. Tap a card.")
            return found
        except (RuntimeError, OSError) as error:
            print("Reader: NOT FOUND. Check its switches (1 OFF, 2 ON) and the joints on J7.", error)
            time.sleep(3)


time.sleep(2)  # time to open the serial console
print("\nWing-reader test")
blink(red, "red")
blink(green, "green")
print("Buzzer: scale")
for note in SCALE:
    beep(note, 0.15)

reader = find_reader()
while True:
    try:
        uid = reader.read_passive_target(timeout=0.5)
    except (RuntimeError, OSError) as error:
        print("Reader: error, trying again.", error)
        reader = find_reader()
        continue
    if uid is None:
        continue
    print("Card:", " ".join(f"{byte:02X}" for byte in uid))
    green.value = True
    for note in (1047, 1319, 1568):
        beep(note, 0.08)
    time.sleep(0.8)
    green.value = False
