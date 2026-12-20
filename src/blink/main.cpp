// Test 1: la scheda e' viva. Lampeggia il LED e stampa i dati del chip.
// Atteso: LED che lampeggia + righe "[blink]" ogni secondo nel monitor.
#include <WiFi.h>
#include "board.h"

String mac;

void setup() {
  serialStart();
  boardLedInit();
  WiFi.mode(WIFI_STA);
  mac = WiFi.macAddress();
}

void loop() {
  static uint32_t n = 0;
  boardLed(true, 0, 24, 0);
  delay(200);
  boardLed(false);
  delay(800);
  Serial.printf("[blink] %s  n=%lu  chip=%s rev%d  core=%d  flash=%luMB  psram=%luKB  MAC=%s\n",
                BOARD_NAME, (unsigned long)n++, ESP.getChipModel(), ESP.getChipRevision(),
                ESP.getChipCores(), (unsigned long)(ESP.getFlashChipSize() / (1024 * 1024)),
                (unsigned long)(ESP.getPsramSize() / 1024), mac.c_str());
}
