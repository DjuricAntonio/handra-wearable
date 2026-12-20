// Pin e LED comuni ai test. Cambia qui se colleghi in modo diverso.
#pragma once
#include <Arduino.h>

#if defined(BOARD_HUB_S3)
  // ESP32-S3 DevKitC-1 N16R8
  #define BOARD_NAME   "ESP32-S3 hub"
  #define PIN_SDA      8
  #define PIN_SCL      9
  #define PIN_RGB      48   // LED RGB a bordo. Su alcuni cloni e' il 38.
  #define PIN_SYNC_LED 14   // LED 5 mm + resistenza 220-330 ohm verso GND
  #define PIN_SYNC_BTN 15   // pulsante verso GND (pull-up interno)
  #define PIN_MUX_S0   10
  #define PIN_MUX_S1   11
  #define PIN_MUX_S2   12
  #define PIN_MUX_S3   13
  #define PIN_MUX_SIG  2    // ADC1
  // Ingressi EMG: solo pin ADC1 (GPIO1-10), l'ADC2 non va insieme al Wi-Fi
  static const int PIN_EMG[4] = {4, 5, 6, 7};
  // Da NON usare: 0, 3, 45, 46 (strapping), 19-20 (USB), 26-37 (flash/PSRAM)
#elif defined(BOARD_NODE_C3)
  // ESP32-C3 SuperMini
  #define BOARD_NAME   "ESP32-C3"
  #define PIN_SDA      6
  #define PIN_SCL      7
  #define PIN_LED      8    // LED blu a bordo, acceso con LOW
  #define PIN_SYNC_LED 10   // LED 5 mm + resistenza 220-330 ohm verso GND
  #define PIN_SYNC_BTN 5    // pulsante verso GND (pull-up interno)
  #define PIN_MUX_S0   10
  #define PIN_MUX_S1   20
  #define PIN_MUX_S2   21
  #define PIN_MUX_S3   5
  #define PIN_MUX_SIG  0    // ADC1
  // Ingressi EMG: solo ADC1 (GPIO0-4), evitando il 2 (strapping)
  static const int PIN_EMG[4] = {3, 4, 1, 0};
  // 20 e 21 sono RX/TX della UART: liberi perche' la seriale passa dalla USB
  // Da NON usare: 2, 8, 9 (strapping), 18-19 (USB), 11-17 (flash)
#else
  #error "Scheda non definita: usa un environment s3_* o c3_*"
#endif

inline void boardLedInit() {
#if defined(BOARD_NODE_C3)
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH);
#endif
}

// r,g,b usati solo sull'S3 (LED RGB); sul C3 il LED e' solo acceso/spento
inline void boardLed(bool on, uint8_t r = 0, uint8_t g = 0, uint8_t b = 24) {
#if defined(BOARD_HUB_S3)
  if (on) neopixelWrite(PIN_RGB, r, g, b); else neopixelWrite(PIN_RGB, 0, 0, 0);
#else
  digitalWrite(PIN_LED, on ? LOW : HIGH);
#endif
}

// Sul C3 (USB nativa) aspetta che il monitor si colleghi, max 3 s
inline void serialStart(unsigned long baud = 115200) {
  Serial.begin(baud);
  unsigned long t0 = millis();
  while (!Serial && millis() - t0 < 3000) delay(10);
  delay(300);
}
