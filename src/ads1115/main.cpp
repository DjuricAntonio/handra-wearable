// Test 6: ADS1115 con flex sensor e sensore di pressione (RFP-602) in partitore.
// Collegamento di ogni sensore:  3V3 -- sensore -- (Ax) -- R fissa -- GND
// Atteso: la tensione e la resistenza calcolata cambiano piegando il flex o
// premendo l'FSR. RFP-602 a riposo: tensione ~0 (resistenza "aperta").
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include "board.h"

const float VCC = 3.3;
// Resistenza fissa (ohm) di ogni canale A0..A3. 0 = canale non usato.
const float R_FIX[4] = {47000, 10000, 0, 0};  // A0 = flex, A1 = FSR
const char *NAME[4] = {"flex", "fsr", "a2", "a3"};

Adafruit_ADS1115 ads;

void setup() {
  serialStart();
  boardLedInit();
  Wire.begin(PIN_SDA, PIN_SCL, 400000);
  uint8_t found = 0;
  for (uint8_t a = 0x48; a <= 0x4B; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("[ads] ADS1115 a 0x%02X\n", a);
      if (!found) found = a;
    }
  }
  if (!found || !ads.begin(found, &Wire)) {
    Serial.println("[ads] nessun ADS1115: VDD a 3V3, GND, SDA, SCL, ADDR a GND");
    while (true) delay(1000);
  }
  ads.setGain(GAIN_ONE);  // fondo scala +-4.096 V: copre 0-3.3 V
  Serial.printf("[ads] uso 0x%02X\n", found);
  Serial.println("t_ms,ch,nome,volt,ohm");
}

void loop() {
  static uint32_t next = 0;
  if (millis() < next) return;
  next = millis() + 100;
  for (uint8_t ch = 0; ch < 4; ch++) {
    if (R_FIX[ch] == 0) continue;
    float v = ads.computeVolts(ads.readADC_SingleEnded(ch));
    float r = (v > 0.01) ? R_FIX[ch] * (VCC / v - 1.0) : INFINITY;
    Serial.printf("%lu,A%u,%s,%.4f,%.0f\n", millis(), ch, NAME[ch], v, r);
  }
}
