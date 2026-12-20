// Test 2: scanner I2C. Elenca gli indirizzi che rispondono, ogni 3 s.
// Atteso: BNO055 = 0x28 o 0x29, MPU-6050 = 0x68 o 0x69, ADS1115 = 0x48-0x4B,
// TCA9548A = 0x70. Se non trova nulla: SDA/SCL invertiti, manca GND o 3V3.
#include <Wire.h>
#include "board.h"

const char *guess(uint8_t a) {
  switch (a) {
    case 0x28: case 0x29: return "BNO055";
    case 0x68: case 0x69: return "MPU-6050";
    case 0x48: return "ADS1115 (ADDR a GND)";
    case 0x49: return "ADS1115 (ADDR a VDD)";
    case 0x4A: return "ADS1115 (ADDR a SDA)";
    case 0x4B: return "ADS1115 (ADDR a SCL)";
    case 0x70: case 0x71: case 0x72: case 0x73:
    case 0x74: case 0x75: case 0x76: case 0x77: return "TCA9548A (o altro)";
    default: return "?";
  }
}

void setup() {
  serialStart();
  boardLedInit();
  Wire.begin(PIN_SDA, PIN_SCL, 100000);
  Serial.printf("[i2c] %s  SDA=%d SCL=%d  100 kHz\n", BOARD_NAME, PIN_SDA, PIN_SCL);
}

void loop() {
  int found = 0;
  boardLed(true);
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("[i2c]   0x%02X  %s\n", a, guess(a));
      found++;
    }
  }
  boardLed(false);
  Serial.printf("[i2c] trovati %d dispositivi\n\n", found);
  delay(3000);
}
