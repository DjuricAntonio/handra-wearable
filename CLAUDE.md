# Handra – test su breadboard

Progetto PlatformIO (Arduino-ESP32 core 2.0.17 via `espressif32@6.9.0`) con un
programma di prova per ogni sensore del wearable Handra. Lingua: italiano.

- Ogni test è una cartella in `src/<test>/main.cpp` e un environment in
  `platformio.ini` (`c3_<test>` per ESP32-C3 SuperMini, `s3_<test>` per
  ESP32-S3 DevKitC-1 N16R8). `build_src_filter` sceglie la cartella.
- Pin e LED in `include/board.h` (macro `BOARD_NODE_C3` / `BOARD_HUB_S3`).
- Scheda principale: ESP32-C3 SuperMini (5 pz; l'S3 non è stato acquistato).
- Inventario (20 dic 2026): 5 BNO055, 3 MPU-6050, 2 PCA9548A, 3 ADS1115, ADS1256 e
  HW-178 non saldati, 5 flex, 6 RFP-602, 4 EMG clone Muscle Sensor V3 (±VS,
  SIG = inviluppo, fino a +9 V: partitore 22k/10k obbligatorio), Raspberry Pi 4.
- Comandi: `pio run -e c3_<test> -t upload`, `pio device monitor -e c3_<test>`,
  `pio device list`. Con più schede: `--upload-port` / `--port`.
- `tools/serial_logger.py`: salva la seriale in CSV con timestamp del computer.
- Output dei test: righe CSV, con intestazione stampata all'avvio.
- Sensori sempre a 3V3. Test EMG solo con il portatile a batteria (sicurezza).
- Architettura finale cablata, senza batterie: power bank → Raspberry Pi 4 → USB →
  C3 hub → sensori a 3V3 (I2C via PCA9548A). Batteria 9 V solo per test EMG su
  breadboard; nel wearable −VS da convertitore 5 V → −5 V (ICL7660/B0505).
- Computer: Windows principale, Mac secondario. Porte: COMx / /dev/cu.usbmodem*.
- Registro dei risultati: `docs/registro-test.md`. Inventario: `docs/inventario.xlsx`
  (aggiornalo quando arriva o si rompe un pezzo).
