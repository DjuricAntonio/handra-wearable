// Test 5: MPU-6050 (GY-521) letto a registri, cosi' funziona anche con i
// cloni che non rispondono come l'originale (WHO_AM_I diverso da 0x68).
// Atteso: fermo sul tavolo az ~ +1 g, ax e ay ~ 0, giroscopio ~ 0 deg/s.
#include <Wire.h>
#include "board.h"

uint8_t ADDR = 0x68;  // AD0 a GND; 0x69 se AD0 a 3V3

uint8_t readReg(uint8_t r) {
  Wire.beginTransmission(ADDR);
  Wire.write(r);
  Wire.endTransmission(false);
  Wire.requestFrom(ADDR, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0xFF;
}

void writeReg(uint8_t r, uint8_t v) {
  Wire.beginTransmission(ADDR);
  Wire.write(r);
  Wire.write(v);
  Wire.endTransmission();
}

void setup() {
  serialStart();
  boardLedInit();
  Wire.begin(PIN_SDA, PIN_SCL, 400000);
  Wire.beginTransmission(ADDR);
  if (Wire.endTransmission() != 0) ADDR = 0x69;
  uint8_t who = readReg(0x75);
  Serial.printf("[mpu] indirizzo 0x%02X  WHO_AM_I=0x%02X (0x68 originale, 0x70/0x72/0x74/0x98 cloni)\n", ADDR, who);
  writeReg(0x6B, 0x00);  // esci dallo sleep
  writeReg(0x1B, 0x00);  // giroscopio +-250 deg/s
  writeReg(0x1C, 0x00);  // accelerometro +-2 g
  writeReg(0x1A, 0x03);  // filtro passa basso ~44 Hz
  Serial.println("t_ms,ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,temp_c");
}

void loop() {
  static uint32_t next = 0;
  if (millis() < next) return;
  next = millis() + 50;
  Wire.beginTransmission(ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  if (Wire.requestFrom(ADDR, (uint8_t)14) != 14) {
    Serial.println("[mpu] lettura fallita");
    return;
  }
  int16_t v[7];
  for (int i = 0; i < 7; i++) v[i] = (Wire.read() << 8) | Wire.read();
  Serial.printf("%lu,%.3f,%.3f,%.3f,%.1f,%.1f,%.1f,%.1f\n", millis(),
                v[0] / 16384.0, v[1] / 16384.0, v[2] / 16384.0,
                v[4] / 131.0, v[5] / 131.0, v[6] / 131.0, v[3] / 340.0 + 36.53);
}
