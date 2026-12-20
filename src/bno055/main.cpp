// Test 3: un BNO055. Quaternione, angoli e stato di calibrazione a 20 Hz.
// Atteso: cal_sys sale a 3 muovendo il sensore (fermo, poi a 8 lento, poi
// appoggiato su 6 facce). Gli angoli seguono la rotazione della scheda.
#include <Wire.h>
#include <Adafruit_BNO055.h>
#include "board.h"

Adafruit_BNO055 bno28(55, 0x28, &Wire);
Adafruit_BNO055 bno29(56, 0x29, &Wire);
Adafruit_BNO055 *bno = nullptr;

void setup() {
  serialStart();
  boardLedInit();
  Wire.begin(PIN_SDA, PIN_SCL, 100000);
  Wire.setTimeOut(50);  // il BNO055 allunga il clock (clock stretching)
  while (!bno) {
    if (bno28.begin()) bno = &bno28;
    else if (bno29.begin()) bno = &bno29;
    else {
      Serial.println("[bno] nessun BNO055 a 0x28/0x29: controlla cavi, poi esegui s3_i2c_scan");
      delay(2000);
    }
  }
  // bno->setExtCrystalUse(true);  // solo se il modulo ha il quarzo da 32 kHz
  Serial.printf("[bno] trovato a 0x%02X\n", bno == &bno28 ? 0x28 : 0x29);
  Serial.println("t_ms,qw,qx,qy,qz,heading,roll,pitch,cal_sys,cal_gyr,cal_acc,cal_mag");
}

void loop() {
  static uint32_t next = 0;
  if (millis() < next) return;
  next = millis() + 50;
  imu::Quaternion q = bno->getQuat();
  sensors_event_t e;
  bno->getEvent(&e);
  uint8_t s, g, a, m;
  bno->getCalibration(&s, &g, &a, &m);
  boardLed(s == 3, 0, 24, 0);
  Serial.printf("%lu,%.4f,%.4f,%.4f,%.4f,%.1f,%.1f,%.1f,%u,%u,%u,%u\n", millis(),
                q.w(), q.x(), q.y(), q.z(), e.orientation.x, e.orientation.y,
                e.orientation.z, s, g, a, m);
}
