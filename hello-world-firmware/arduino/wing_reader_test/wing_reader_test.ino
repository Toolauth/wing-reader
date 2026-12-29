// Wing-reader hardware test: PN532 reader (SPI), red/green LED and passive buzzer.
// Needs the esp32 boards package, version 3 or newer, and the Adafruit PN532 library.

#include <SPI.h>
#include <Adafruit_PN532.h>

#if CONFIG_IDF_TARGET_ESP32S3    // Adafruit ESP32-S3 Feather, or bare ESP32-S3-WROOM-1
  const int PIN_SCK = 12, PIN_PICO = 39, PIN_POCI = 38, PIN_CS = 14;
  const int PIN_RSTPD_N = 15;    // resets the reader when low
  const int PIN_LED_RED = 5, PIN_LED_GRN = 6;
  const int PIN_BUZZ = 16;
#elif CONFIG_IDF_TARGET_ESP32    // Olimex ESP32-POE or ESP32-POE-ISO
  const int PIN_SCK = 13, PIN_PICO = 16, PIN_POCI = 34, PIN_CS = 4;
  const int PIN_RSTPD_N = 14;    // resets the reader when low
  const int PIN_LED_RED = 32, PIN_LED_GRN = 33;
  const int PIN_BUZZ = 5;
#else
  #error "Choose an ESP32-S3 board (Feather or bare module) or an Olimex ESP32-POE."
#endif

Adafruit_PN532 reader(PIN_CS, &SPI);
bool readerFound = false;

void beep(int frequency, int ms) {
  tone(PIN_BUZZ, frequency);
  delay(ms);
  noTone(PIN_BUZZ);
  digitalWrite(PIN_BUZZ, LOW);    // keep the buzzer off when silent
}

void blink(int pin, const char *name) {
  Serial.printf("LED: %s\n", name);
  digitalWrite(pin, HIGH);
  delay(1000);
  digitalWrite(pin, LOW);
}

bool findReader() {
  digitalWrite(PIN_RSTPD_N, LOW);
  delay(100);
  digitalWrite(PIN_RSTPD_N, HIGH);
  delay(100);
  reader.begin();
  uint32_t version = reader.getFirmwareVersion();
  if (!version) {
    Serial.println("Reader: NOT FOUND. Check its switches (1 OFF, 2 ON) and the joints on J7.");
    return false;
  }
  Serial.printf("Reader: found PN5%02X, firmware %d.%d. Tap a card.\n",
                (unsigned)(version >> 24) & 0xFF, (int)(version >> 16) & 0xFF, (int)(version >> 8) & 0xFF);
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_LED_GRN, OUTPUT);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_RSTPD_N, OUTPUT);
  digitalWrite(PIN_BUZZ, LOW);
  delay(2000);    // time to open the Serial Monitor
  Serial.println("\nWing-reader test");

  blink(PIN_LED_RED, "red");
  blink(PIN_LED_GRN, "green");

  Serial.println("Buzzer: scale");
  for (int note : {523, 587, 659, 698, 784, 880, 988, 1047}) beep(note, 150);

  SPI.begin(PIN_SCK, PIN_POCI, PIN_PICO, PIN_CS);
  readerFound = findReader();
}

void loop() {
  if (!readerFound) {
    delay(3000);
    readerFound = findReader();
    return;
  }

  uint8_t uid[10];
  uint8_t length = 0;
  if (!reader.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &length, 500)) return;

  Serial.print("Card:");
  for (uint8_t i = 0; i < length; i++) Serial.printf(" %02X", uid[i]);
  Serial.println();

  digitalWrite(PIN_LED_GRN, HIGH);
  beep(1047, 80);
  beep(1319, 80);
  beep(1568, 80);
  delay(800);
  digitalWrite(PIN_LED_GRN, LOW);
}
