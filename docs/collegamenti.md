# Collegamenti dei test (ESP32-C3 SuperMini)

Regole per tutti i test:
- Sensori alimentati da **3V3** del C3, mai da 5V.
- Un **GND comune** per tutto.
- Collega con la USB **scollegata**; ricontrolla; poi collega la USB.
- Pin del C3 da non usare per i sensori: 2, 8, 9 (avvio), 18-19 (USB).

Pin del SuperMini usati: `GPIO0 1 3 4 5 6 7 10 20 21`, `3V3`, `GND`.

## Test 2-3: un sensore I2C (BNO055 o MPU-6050)

| Modulo | C3 |
|---|---|
| VIN / VCC | 3V3 |
| GND | GND |
| SDA | GPIO6 |
| SCL | GPIO7 |

BNO055 (GY-BNO055): PS0 e PS1 a GND o lasciati come sono (sul modulo sono già
a GND = modo I2C). ADR a GND → 0x28; ADR a 3V3 → 0x29.
MPU-6050 (GY-521): AD0 a GND o libero → 0x68. XDA, XCL, INT non servono.

## Test 4: PCA9548A (= TCA9548A) + più BNO055

| PCA9548A | C3 |
|---|---|
| VIN | 3V3 |
| GND | GND |
| SDA | GPIO6 |
| SCL | GPIO7 |
| A0, A1, A2 | GND (o liberi) → indirizzo 0x70 |

Ogni BNO055: VIN → 3V3, GND → GND, SDA → **SDx**, SCL → **SCx** del TCA, con
x = 0, 1, 2, 3. Lo stesso indirizzo (0x28) su canali diversi va bene: è
proprio il motivo per cui usiamo il TCA.

## Test 6: ADS1115 + flex + FSR

| ADS1115 | C3 |
|---|---|
| VDD | 3V3 |
| GND | GND |
| SCL | GPIO7 |
| SDA | GPIO6 |
| ADDR | GND → 0x48 |

Partitore per ogni sensore (uno per ingresso):

```
3V3 ──[ sensore ]──┬── A0 (A1 …)
                   │
                [ R fissa ]
                   │
GND ───────────────┘
```

- A0: flex 2,2" con **47 kΩ** (giallo-viola-arancio)
- A1: RFP-602 (pressione) con **10 kΩ** (marrone-nero-arancio)

Se usi altri valori cambia `R_FIX` in `src/ads1115/main.cpp`.

## Test 7: HW-178 (CD74HC4067), dopo la saldatura

| HW-178 | C3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| EN | GND (attivo basso) |
| S0 | GPIO10 |
| S1 | GPIO20 |
| S2 | GPIO21 |
| S3 | GPIO5 |
| SIG | GPIO0 |

C0…C9: un partitore come nel test 6 su ognuno (5 flex + 5 FSR).

## Test 8: sync

- GPIO10 → resistenza 220-330 Ω → gamba lunga del LED; gamba corta → GND.
- Pulsante tattile a cavallo della scanalatura: un lato a GPIO5, l'altro a GND.
  (Il pull-up è interno, non serve resistenza.)

## Test 9: ESP-NOW

Nessun filo: due C3, ognuno con la sua USB (computer o caricatore).

## Test 10: EMG (modulo rosso con jack, pin +VS GND -VS / SIG GND)

```
C3 5V ──────────────────────── +VS del modulo
C3 GND ──┬──────────────────── GND del modulo
         └── (+) batteria 9 V
             (−) batteria 9 V ─ −VS del modulo   (−9 V)

SIG del modulo ── 22 kΩ ──┬── GPIO3 del C3
                          │
                        10 kΩ
                          │
                         GND
```

- Misura il punto GPIO3 col multimetro (pugno stretto) prima di collegarlo: < 3,3 V.
- Il modulo NON va alimentato dal 3V3 del C3: +VS viene dal pin 5V.
- Portatile a batteria, alimentatore staccato. Vedi la sezione sicurezza del README.
