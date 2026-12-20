// Test 8: pulsante + LED di sincronizzazione (l'evento visibile in camera).
// Atteso: a ogni pressione il LED esterno e quello a bordo si accendono per
// 200 ms e il monitor stampa "SYNC,<t_ms>,<numero>".
#include "board.h"

void setup() {
  serialStart();
  boardLedInit();
  pinMode(PIN_SYNC_LED, OUTPUT);
  pinMode(PIN_SYNC_BTN, INPUT_PULLUP);
  Serial.printf("[sync] LED su GPIO%d, pulsante su GPIO%d\n", PIN_SYNC_LED, PIN_SYNC_BTN);
}

void loop() {
  static bool last = HIGH;
  static uint32_t count = 0, tOn = 0, tDebounce = 0;
  bool now = digitalRead(PIN_SYNC_BTN);
  if (now != last && millis() - tDebounce > 30) {
    tDebounce = millis();
    last = now;
    if (now == LOW) {
      tOn = millis();
      digitalWrite(PIN_SYNC_LED, HIGH);
      boardLed(true, 24, 0, 0);
      Serial.printf("SYNC,%lu,%lu\n", (unsigned long)tOn, (unsigned long)++count);
    }
  }
  if (tOn && millis() - tOn > 200) {
    tOn = 0;
    digitalWrite(PIN_SYNC_LED, LOW);
    boardLed(false);
  }
}
