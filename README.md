# Handra – primi test su breadboard

Dieci piccoli programmi di prova per controllare che ogni scheda e ogni sensore
del wearable funzioni, prima di iniziare lo sviluppo vero. Niente Raspberry Pi
per ora: tutto va dal computer (Windows o Mac) via USB.

La scheda principale dei test è l'**ESP32-C3 SuperMini**. Ogni test esiste
anche per l'ESP32-S3 DevKitC-1 (environment `s3_…`), se più avanti lo prendi
come hub. Tutti i test compilano per entrambe le schede (verificato con
Arduino-ESP32 2.0.17, la versione che usa questo progetto). Quello che non posso verificare da qui è il
comportamento sulle tue schede: per quello ci sono i test.

L'inventario dell'hardware (cosa c'è, cosa è saldato, cosa manca) è in
[`docs/inventario.xlsx`](docs/inventario.xlsx).

---

## 1. Preparare il computer (una volta sola)

La guida grafica con gli schemi dei fili e questi stessi comandi, con un
selettore Windows/Mac, è un artefatto su Claude (chiedi il link ad Antonio).

### Windows (principale)

1. Installa [VS Code](https://code.visualstudio.com/) e, dentro VS Code,
   l'estensione **PlatformIO IDE** (icona Estensioni, cerca "PlatformIO").
2. Installa [Git per Windows](https://git-scm.com/download/win) e scarica il
   progetto (oppure "Code → Download ZIP" su GitHub):
   ```powershell
   cd ~
   git clone https://github.com/DjuricAntonio/handra-wearable
   ```
3. In VS Code: File → Apri cartella → `handra-wearable`. Dalla barra laterale di
   PlatformIO (icona a forma di alieno) scegli **New Terminal**: in quel
   terminale il comando `pio` funziona.
4. Per il logger in CSV (facoltativo): `py -m pip install pyserial`.

Driver: Windows 10 e 11 riconoscono la USB nativa del C3 senza installare
nulla; la scheda compare come **COM3**, **COM4**… (anche in Gestione
dispositivi → Porte).

### Mac

1. `brew install platformio` (oppure VS Code + PlatformIO IDE come su Windows).
   Sui Mac con chip M serve anche Rosetta, perché il compilatore del C3
   esiste solo per Intel: `softwareupdate --install-rosetta --agree-to-license`.
2. `cd ~/dev/handra-wearable` e `git pull`.
3. Logger (facoltativo): `python3 -m pip install --user pyserial`.

La scheda compare come `/dev/cu.usbmodem…`, senza driver.

Su entrambi: al primo `pio run` PlatformIO scarica il compilatore per ESP32
(qualche centinaio di MB, 2-5 minuti). Se una scheda non compare in
`pio device list`, il colpevole quasi sempre è un cavo USB-C solo-ricarica.

## 2. I comandi che userai sempre

Uguali su Windows e Mac:
```bash
pio device list                          # quali porte vede il computer
pio run -e c3_blink -t upload            # compila e carica il test
pio device monitor -e c3_blink           # guarda l'output (esci con Ctrl+C)
```

Con più schede collegate insieme indica la porta (`COM5` su Windows,
`/dev/cu.usbmodem1101` su Mac):
```bash
pio run -e c3_espnow_node -t upload --upload-port COM5
pio device monitor -e c3_espnow_node --port COM5
```

Se il caricamento fallisce con *Failed to connect / No serial data received*:
- **C3**: scollega, tieni premuto **BOOT** mentre ricolleghi la USB, rilascia,
  riprova. Dopo il caricamento premi **RST**. Serve quasi sempre solo la prima volta.
- **S3**: tieni premuto **BOOT**, premi e rilascia **RST**, rilascia BOOT, riprova.

Il monitor si apre sempre a 115200 baud. Per salvare l'output in CSV con l'ora
del computer (chiudi prima il monitor: la porta la può usare un programma alla volta):
```powershell
# Windows
py tools\serial_logger.py --list
py tools\serial_logger.py COM5 -o logs\bno055.csv
```
```bash
# Mac
python3 tools/serial_logger.py /dev/cu.usbmodem1101 -o logs/bno055.csv
```

---

## 3. Prima di accendere qualcosa (5 minuti, multimetro)

1. **Binari della breadboard**: le 830 punti spesso hanno i binari + e −
   interrotti a metà. Controlla la continuità da un capo all'altro; se sono
   interrotti fai un ponticello.
2. **Il C3 SuperMini** va a cavallo della scanalatura centrale, con la USB-C
   verso il bordo della breadboard. Pin saldati con la plastica nera sotto.
3. Collega **3V3** della scheda al binario rosso e **GND** al blu. Scheda
   scollegata: tra binario rosso e blu deve esserci resistenza alta (niente
   beep). Se fa beep c'è un corto: non alimentare.
4. **Tutti i sensori vanno a 3V3, mai a 5V** (unica eccezione: i moduli EMG, sezione 5) (gli ingressi
   dell'ESP32 reggono 3,3 V).
5. Etichetta le schede (C3-1…C3-5) con un pezzo di nastro e segna
   i risultati in `docs/registro-test.md`.

---

## 4. I test, in ordine

Lo schema dei collegamenti di ogni test è in [`docs/collegamenti.md`](docs/collegamenti.md).
I pin usati sono tutti in `include/board.h`: se colleghi diversamente, cambia lì.

| # | Environment | Hardware | Cosa provi | Quando è OK |
|---|---|---|---|---|
| 1 | `c3_blink` | ogni C3 | scheda, USB, caricamento | LED blu lampeggia; il monitor mostra chip `ESP32-C3`, flash 4 MB e MAC |
| 2 | `c3_i2c_scan` | C3 + un sensore I2C | cablaggio I2C | trova l'indirizzo del sensore collegato |
| 3 | `c3_bno055` | C3 + 1 BNO055 | ogni BNO055 (5 pz), uno alla volta | angoli che seguono la rotazione; `cal_sys` arriva a 3 |
| 4 | `c3_tca_bno055` | C3 + PCA9548A + 2-4 BNO055 | multiplexer, più IMU insieme | "canale N: BNO055 OK" per ogni IMU collegato |
| 5 | `c3_mpu6050` | C3 + 1 MPU-6050 | ogni MPU-6050 (3 pz) | fermo: `az` ≈ 1,0 g, gyro ≈ 0 |
| 6 | `c3_ads1115` | C3 + ADS1115 + 1 flex + 1 RFP-602 | ogni ADS1115 (3 pz) e i sensori del guanto | tensione e ohm cambiano piegando/premendo |
| 7 | `c3_mux4067` | C3 + HW-178 | **dopo aver saldato i pin dell'HW-178** | ogni canale cambia solo col suo sensore |
| 8 | `c3_sync` | C3 + LED + pulsante | evento di sincronizzazione | premi: LED acceso 200 ms e riga `SYNC,…` |
| 9 | `c3_espnow_hub` + `c3_espnow_node` | 2-4 C3 | radio tra nodi e hub | eco vicino al 100%, RTT di pochi ms, `persi` fermo |
| 10 | `c3_emg` | C3 + 1 modulo EMG + batteria 9 V | attivazione muscolare (inviluppo) | stringendo il pugno `sig_v` sale nettamente |

Pin del C3 usati dai test (tutti in `include/board.h`): I2C **SDA = GPIO6,
SCL = GPIO7**; LED a bordo GPIO8; sync LED GPIO10 e pulsante GPIO5; EMG GPIO3;
mux S0-S3 = GPIO10, 20, 21, 5 e SIG = GPIO0. Per l'S3 basta sostituire `c3_`
con `s3_` nel nome del test.

### Cosa guardare in ogni test

**1 – blink.** Fallo su tutti i C3. Annota il MAC di ognuno nel registro:
serve per ESP-NOW. Se il monitor resta vuoto, premi RST sulla scheda con il
monitor aperto.

**2 – scanner I2C.** Prova un sensore alla volta. Se trova 0 dispositivi:
SDA e SCL invertiti, GND mancante, o saldatura dei pin del modulo (ripassala
col multimetro in continuità dal pin al pad).

**3 – BNO055.** I cloni GY-BNO055 a volte sono a 0x29 invece che 0x28: il
programma prova entrambi. Per calibrare: 3 s fermo (giroscopio), un "8" lento
in aria (magnetometro), poi appoggialo su 6 facce diverse (accelerometro).
Annota per ogni pezzo se arriva a `cal_sys = 3` e se gli angoli derivano da
fermo: il pezzo peggiore diventa il ricambio.

**4 – PCA9548A** (è lo stesso chip del TCA9548A, stesso indirizzo 0x70). Parti da 2 BNO055 sui canali 0 e 1, poi aggiungi il 3° e il
4°. Con i cavi lunghi del braccio rifai questo test prima di cucire nulla.

**5 – MPU-6050.** Il programma stampa il WHO_AM_I: 0x68 è l'originale,
0x70/0x72/0x98 sono cloni (MPU-6500 e simili). Funzionano lo stesso, ma è
utile saperlo per la sensor fusion.

**6 – ADS1115.** Collegamento di ogni sensore: `3V3 → sensore → A0 → resistenza → GND`.
Resistenze: **47 kΩ per il flex**, **10 kΩ per l'RFP-602** (il sensore di pressione) (sono in `R_FIX`
nel codice). Il programma ricalcola la resistenza del sensore: confrontala con
le misure che avete già fatto col multimetro. Prova ognuno dei 3 ADS1115 con ADDR a
GND (0x48); per averne 3 sullo stesso bus, ADDR a GND, VDD e SDA → 0x48, 0x49, 0x4A.

**8 – sync.** LED 5 mm con resistenza 220-330 Ω. Inquadra il LED col telefono
e premi: è il segnale che userai per allineare video e sensori.

**9 – ESP-NOW.** Carica `c3_espnow_hub` su un C3 (al computer) e
`c3_espnow_node` su un altro C3. Il nodo può stare su un caricatore USB
qualsiasi o su un'altra porta del computer. Con più nodi, caricalo su 2-3 C3: l'hub
li conta separatamente. Apri due finestre del Terminale, un monitor per
scheda. Poi allontana il C3 di qualche metro e mettilo dietro il corpo: è la
situazione reale del braccio.

**10 – EMG.** Leggi prima la sezione sicurezza qui sotto.

---

## 5. Sicurezza EMG (obbligatorio)

- **I tuoi moduli** (rossi, pin `+VS GND -VS` e `SIG GND`) sono cloni del
  "Muscle Sensor V3": vogliono un'alimentazione **doppia**, +VS e −VS
  rispetto a GND. Con una sola batteria da 9 V: **+VS** dal pin **5V** del C3,
  **GND** del modulo al GND del C3 e al **+** della batteria, **−VS** al **−**
  della batteria (−9 V). Con due batterie in serie puoi invece fare ±9 V,
  con il punto centrale a GND.
- `SIG` non è il segnale grezzo ma l'**inviluppo** (già raddrizzato e
  filtrato) e può arrivare quasi a +VS (5-9 V). Al C3 ci va **solo attraverso il
  partitore** `SIG → 22 kΩ → GPIO3 → 10 kΩ → GND` (9 V diventano 2,8 V).
- Con gli elettrodi addosso il computer **deve essere un portatile a
  batteria**: stacca l'alimentatore. Con un PC fisso passa sempre
  dall'isolatore ADuM3160 (lato isolato all'ESP32). Niente monitor esterno
  né cavo di rete collegati nel frattempo.
- **Prima di collegare il partitore al C3**, misura col multimetro il punto
  centrale del partitore rispetto a GND mentre stringi forte il pugno: deve
  restare sotto 3,3 V.
- Elettrodi: due sul ventre del muscolo (flessori dell'avambraccio), a 2 cm
  l'uno dall'altro lungo le fibre; il terzo (riferimento) su una parte ossea,
  per esempio il gomito. Pelle pulita, elettrodi nuovi.
- Il cavo con il jack da 3,5 mm va nella presa del modulo; i 3 bottoni vanno
  sugli elettrodi (di solito: rosso e verde sul muscolo, giallo o nero sul
  riferimento).

---

## 6. Dopo i test: l'architettura finale

Nel wearable **niente batterie**: un power bank alimenta il Raspberry Pi 4
alla cintura, il Pi alimenta via USB il C3 hub, e il C3 alimenta a 3V3 tutti i
sensori, cablati sul bus I2C attraverso il PCA9548A. La batteria da 9 V serve
solo per provare l'EMG sulla breadboard: per il wearable un piccolo
convertitore 5 V → −5 V (modulo ICL7660 o DC-DC B0505) darà il −VS ai moduli
EMG prendendo il 5 V dalla USB. Il test ESP-NOW resta come prova facoltativa.

I passi naturali sono: un hub che legge insieme IMU + ADS1115 + sync e manda
tutto in un CSV unico; poi lo stesso dal Raspberry Pi (stesso
`serial_logger.py`, gira identico sul Pi); poi l'ADS1256 (va prima saldato)
per l'EMG a 24 bit, che però ha senso solo con un modulo EMG che dia il
segnale grezzo.

Il progetto ha un `CLAUDE.md`: apri Claude Code dentro questa cartella e può
leggere codice, compilare e caricare i test sulle schede collegate.
