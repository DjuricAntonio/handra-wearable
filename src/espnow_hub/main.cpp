// Test 9a: hub ESP-NOW sull'S3. Riceve i ping dei nodi C3 e li rimanda indietro.
// Atteso: ogni secondo una riga per nodo con pacchetti ricevuti e persi.
#include "board.h"
#include "espnow_packet.h"

QueueHandle_t q;
struct Stat { uint32_t rx = 0, lost = 0, lastSeq = 0; bool seen = false; };
Stat stats[256];

void onRecv(const uint8_t *mac, const uint8_t *data, int len) {
  if (len != sizeof(Ping)) return;
  Ping p;
  memcpy(&p, data, sizeof(p));
  if (p.magic != PING_MAGIC) return;
  xQueueSendFromISR(q, &p, nullptr);
}

void setup() {
  serialStart();
  boardLedInit();
  q = xQueueCreate(64, sizeof(Ping));
  if (!espnowStart()) { Serial.println("[hub] errore init ESP-NOW"); while (true) delay(1000); }
  esp_now_register_recv_cb(onRecv);
  Serial.printf("[hub] in ascolto sul canale %u, MAC %s\n", ESPNOW_CHANNEL, WiFi.macAddress().c_str());
}

void loop() {
  Ping p;
  while (xQueueReceive(q, &p, 0) == pdTRUE) {
    esp_now_send(BROADCAST, (uint8_t *)&p, sizeof(p));  // eco per misurare il round-trip
    Stat &s = stats[p.node_id];
    if (s.seen && p.seq > s.lastSeq + 1) s.lost += p.seq - s.lastSeq - 1;
    s.lastSeq = p.seq;
    s.seen = true;
    s.rx++;
    boardLed(true, 0, 0, 24);
  }
  static uint32_t next = 0;
  if (millis() >= next) {
    next = millis() + 1000;
    boardLed(false);
    for (int i = 0; i < 256; i++) {
      Stat &s = stats[i];
      if (!s.seen) continue;
      float loss = 100.0 * s.lost / max<uint32_t>(1, s.rx + s.lost);
      Serial.printf("[hub] nodo %02X  ricevuti=%lu  persi=%lu (%.1f%%)  ultimo seq=%lu\n", i,
                    (unsigned long)s.rx, (unsigned long)s.lost, loss, (unsigned long)s.lastSeq);
    }
  }
}
