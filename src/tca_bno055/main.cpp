// Test 4: multiplexer TCA9548A / PCA9548A (sono equivalenti) con fino a 4 BNO055 (canali 0-3).
// Atteso: all'avvio l'elenco dei canali con un BNO055, poi una riga per
// lettura con il quaternione di ogni IMU trovato.
#include <Wire.h>
#include <Adafruit_BNO055.h>
#include "board.h"

const uint8_t TCA = 0x70;
const uint8_t N = 4;  // canali da provare
Adafruit_BNO055 *sens[N] = {nullptr};

void tcaSelect(uint8_t ch) {
  Wire.beginTransmission(TCA);
  Wire.write(1 << ch);
  Wire.endTransmission();
}

void setup() {
  serialStart();
  boardLedInit();
  Wire.begin(PIN_SDA, PIN_SCL, 100000);
  Wire.setTimeOut(50);
  Wire.beginTransmission(TCA);
  if (Wire.endTransmission() != 0) {
    Serial.println("[tca] TCA/PCA9548A non risponde a 0x70: controlla VIN, GND, SDA, SCL e A0-A2 a GND");
    while (true) delay(1000);
  }
  for (uint8_t ch = 0; ch < N; ch++) {
    tcaSelect(ch);
    for (uint8_t addr : {0x28, 0x29}) {
      auto *b = new Adafruit_BNO055(55 + ch, addr, &Wire);
      if (b->begin()) { sens[ch] = b; break; }
      delete b;
    }
    Serial.printf("[tca] canale %u: %s\n", ch, sens[ch] ? "BNO055 OK" : "vuoto");
  }
  Serial.println("t_ms,ch,qw,qx,qy,qz,cal_sys");
}

void loop() {
  static uint32_t next = 0;
  if (millis() < next) return;
  next = millis() + 100;
  for (uint8_t ch = 0; ch < N; ch++) {
    if (!sens[ch]) continue;
    tcaSelect(ch);
    imu::Quaternion q = sens[ch]->getQuat();
    uint8_t s, g, a, m;
    sens[ch]->getCalibration(&s, &g, &a, &m);
    Serial.printf("%lu,%u,%.4f,%.4f,%.4f,%.4f,%u\n", millis(), ch, q.w(), q.x(), q.y(), q.z(), s);
  }
}
