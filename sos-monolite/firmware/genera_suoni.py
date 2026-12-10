"""Crea i suoni per la microSD del DFPlayer (cartella principale della scheda):

    0001.wav  rombo della carica, 1,5 s, cresce e si spegne nel lancio
    0002.wav  S.O.S. in Morse a 880 Hz, unità di 120 ms: stesso ritmo della luce

    python3 genera_suoni.py <cartella di uscita>

Il DFPlayer legge anche i WAV; se si preferisce l'MP3 basta convertirli
mantenendo i nomi (0001.mp3, 0002.mp3).
"""
import math
import random
import struct
import sys
import wave
from pathlib import Path

FREQ = 44100
UNITA = 0.120
MORSE = [1, 0, 1, 0, 1, 0, 0, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1, 0, 1]


def scrivi(percorso, campioni):
    with wave.open(str(percorso), "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(FREQ)
        w.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, s)) * 32000)) for s in campioni))


def rombo(durata=2.2):
    random.seed(7)
    n, basso, out = int(durata * FREQ), 0.0, []
    for i in range(n):
        t = i / FREQ
        basso += (random.uniform(-1, 1) - basso) * 0.02            # rumore filtrato: rombo cupo
        busto = min(1, t / 1.5) ** 2 if t < 1.5 else max(0, 1 - (t - 1.5) / 0.7)
        out.append((basso * 3.0 + 0.25 * math.sin(2 * math.pi * (38 + 30 * min(1, t / 1.5)) * t)) * busto * 0.8)
    return out


def morse():
    out = []
    for u in MORSE:
        for i in range(int(UNITA * FREQ)):
            inviluppo = min(1, i / 220, (UNITA * FREQ - i) / 220)  # bordi morbidi, niente "click"
            out.append(0.5 * math.sin(2 * math.pi * 880 * i / FREQ) * inviluppo if u else 0.0)
    return out


if __name__ == "__main__":
    uscita = Path(sys.argv[1] if len(sys.argv) > 1 else "suoni")
    uscita.mkdir(parents=True, exist_ok=True)
    scrivi(uscita / "0001.wav", rombo())
    scrivi(uscita / "0002.wav", morse())
    print(f"suoni scritti in {uscita}/")
