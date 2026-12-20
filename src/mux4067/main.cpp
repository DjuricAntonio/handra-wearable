// Test 7: mux analogico CD74HC4067 (HW-178) sull'ADC dell'ESP32-S3.
// Da fare dopo aver saldato i pin dell'HW-178.
// Ogni canale Cx ha il suo partitore: 3V3 -- sensore -- Cx -- R fissa -- GND
// Atteso: un valore in mV per canale; cambia solo quello del sensore toccato.
#include "board.h"

const uint8_t N_CH = 10;  // canali letti: C0..C9 (5 flex + 5 FSR)

void muxSelect(uint8_t ch) {
  digitalWrite(PIN_MUX_S0, ch & 1);
  digitalWrite(PIN_MUX_S1, (ch >> 1) & 1);
  digitalWrite(PIN_MUX_S2, (ch >> 2) & 1);
  digitalWrite(PIN_MUX_S3, (ch >> 3) & 1);
}

void setup() {
  serialStart();
  boardLedInit();
  for (int p : {PIN_MUX_S0, PIN_MUX_S1, PIN_MUX_S2, PIN_MUX_S3}) pinMode(p, OUTPUT);
  analogSetAttenuation(ADC_11db);  // ingresso 0-3.1 V circa
  Serial.print("t_ms");
  for (uint8_t c = 0; c < N_CH; c++) Serial.printf(",c%u_mv", c);
  Serial.println();
}

void loop() {
  static uint32_t next = 0;
  if (millis() < next) return;
  next = millis() + 100;
  Serial.print(millis());
  for (uint8_t c = 0; c < N_CH; c++) {
    muxSelect(c);
    delayMicroseconds(20);
    analogReadMilliVolts(PIN_MUX_SIG);  // prima lettura scartata
    Serial.printf(",%lu", (unsigned long)analogReadMilliVolts(PIN_MUX_SIG));
  }
  Serial.println();
}
