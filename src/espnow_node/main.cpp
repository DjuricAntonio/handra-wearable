// Test 9b: nodo ESP-NOW sul C3. Manda un ping a 50 Hz e misura il round-trip
// con l'eco dell'hub. Atteso: eco ~100%, RTT medio di qualche ms.
#include "board.h"
#include "espnow_packet.h"

const uint32_t PERIOD_MS = 20;  // 50 Hz
uint8_t myId;
volatile uint32_t echoes = 0, rttSum = 0, rttMax = 0;
uint32_t sent = 0;

void onRecv(const uint8_t *mac, const uint8_t *data, int len) {
  if (len != sizeof(Ping)) return;
  Ping p;
  memcpy(&p, data, sizeof(p));
  if (p.magic != PING_MAGIC || p.node_id != myId) return;
  uint32_t rtt = micros() - p.t_us;
  echoes++;
  rttSum += rtt;
  if (rtt > rttMax) rttMax = rtt;
}

void setup() {
  serialStart();
  boardLedInit();
  if (!espnowStart()) { Serial.println("[nodo] errore init ESP-NOW"); while (true) delay(1000); }
  uint8_t mac[6];
  WiFi.macAddress(mac);
  myId = mac[5];
  esp_now_register_recv_cb(onRecv);
  Serial.printf("[nodo] id %02X, MAC %s, canale %u\n", myId, WiFi.macAddress().c_str(), ESPNOW_CHANNEL);
}

void loop() {
  static uint32_t nextTx = 0, nextLog = 0;
  if (millis() >= nextTx) {
    nextTx = millis() + PERIOD_MS;
    Ping p{PING_MAGIC, myId, ++sent, (uint32_t)micros()};
    esp_now_send(BROADCAST, (uint8_t *)&p, sizeof(p));
  }
  if (millis() >= nextLog) {
    nextLog = millis() + 1000;
    uint32_t e = echoes, s = rttSum, m = rttMax;
    echoes = rttSum = rttMax = 0;
    uint32_t perSec = 1000 / PERIOD_MS;
    boardLed(e > 0);
    Serial.printf("[nodo] inviati/s=%lu  eco/s=%lu (%.0f%%)  RTT medio=%.2f ms  max=%.2f ms\n",
                  (unsigned long)perSec, (unsigned long)e, 100.0 * e / perSec,
                  e ? s / 1000.0 / e : 0.0, m / 1000.0);
  }
}
