# S.O.S. – il monolite che lancia messaggi nello spazio

Installazione per i [Messaggi nello Spazio](https://vitolecci.it/messaggi-nello-spazio/) di Vito Lecci:
un monolite nero (25 × 100 × 225 cm) raccoglie i messaggi dei visitatori dal telefono e li
"lancia" con un getto di luce viola. Poi partono davvero dalla parabola del Parco Astronomico Sidereus.

## Cartelle

| Percorso | Cosa contiene |
| --- | --- |
| `firmware/sos_monolite/` | firmware ESP32: `sos_monolite.ino`, motore luci `effetti.h`, `config.h`, pagina incorporata `pagina.h` |
| `firmware/telecomando.html` | la pagina che si apre sul telefono (NFC, Wi-Fi "S.O.S." o QR) |
| `firmware/genera_pagina.py` | copia il telecomando dentro `pagina.h` |
| `firmware/genera_suoni.py` | crea `0001.wav` (rombo) e `0002.wav` (Morse) per la microSD del DFPlayer |
| `sim/` | banco di prova: motore luci compilato sul computer, server che imita l'ESP32, monolite virtuale |
| `media/` | video e immagini della simulazione, suoni |

## Provare in simulazione

```sh
cd sim
g++ -std=c++17 -O2 -pthread -I../firmware/sos_monolite test_effetti.cpp -o test_effetti
./test_effetti                                   # 17 controlli sul motore luci
./test_effetti --frames frames.bin && python3 render_frames.py frames.bin lancio.mp4
node banco/server.js ./test_effetti 8080         # poi apri http://localhost:8080/banco
node banco/prova_e2e.js ./test_effetti uscita    # 13 controlli dal telefono al monolite (serve Playwright)
```

## Caricare sull'ESP32

1. Arduino IDE con il core ESP32 3.x; librerie FastLED e DFRobotDFPlayerMini.
2. Compilare `config.h` (rete del parco, `SERVER_URL`).
3. `python3 firmware/genera_pagina.py` dopo ogni modifica al telecomando.
4. Caricare `firmware/sos_monolite/sos_monolite.ino` su una ESP32-DevKitC.

Il firmware non è ancora stato compilato per la scheda: la prima compilazione va fatta su un computer con Arduino IDE.
