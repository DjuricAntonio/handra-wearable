// Test 10: modulo EMG (clone "Muscle Sensor V3": pin +VS, GND, -VS, SIG).
// Questo modulo NON da' il segnale grezzo: SIG e' gia' l'inviluppo
// (raddrizzato e filtrato), da ~0 V a riposo fino a quasi +VS col muscolo
// contratto. Per questo basta campionarlo a 200 Hz.
//
// ALIMENTAZIONE: doppia, +VS e -VS rispetto a GND. Con una sola batteria 9 V:
//   +VS = pin 5V del C3,  GND = GND del C3 + polo (+) della batteria,
//   -VS = polo (-) della batteria (-9 V).
// SICUREZZA: SIG puo' arrivare quasi a +VS (+5 V, o +9 V con due batterie). Va SEMPRE nel partitore
//   SIG -- 22k -- (GPIO3) -- 10k -- GND     (9 V diventano ~2,8 V)
// Con gli elettrodi addosso il portatile va a batteria, alimentatore staccato.
//
// Atteso: a muscolo rilassato "sig_v" vicino a 0; stringendo il pugno sale
// in modo netto e torna giu' quando rilassi.
#include "board.h"

const uint8_t N_EMG = 1;            // canali attivi (1-4), pin in board.h
const float DIV = (22.0 + 10.0) / 10.0;  // inverso del partitore 22k/10k
const uint32_t PERIOD_MS = 5;       // 200 Hz

void setup() {
  serialStart();
  boardLedInit();
  analogSetAttenuation(ADC_11db);
  Serial.print("t_ms");
  for (uint8_t i = 0; i < N_EMG; i++) Serial.printf(",pin%u_mv,sig%u_v", i, i);
  Serial.println();
}

void loop() {
  static uint32_t next = 0;
  if (millis() < next) return;
  next = millis() + PERIOD_MS;
  Serial.print(millis());
  float maxV = 0;
  for (uint8_t i = 0; i < N_EMG; i++) {
    uint32_t mv = analogReadMilliVolts(PIN_EMG[i]);
    float sig = mv / 1000.0 * DIV;
    if (sig > maxV) maxV = sig;
    Serial.printf(",%lu,%.3f", (unsigned long)mv, sig);
  }
  Serial.println();
  boardLed(maxV > 1.0, 24, 0, 0);  // LED acceso quando il muscolo si contrae
}
