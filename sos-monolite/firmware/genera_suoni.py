"""Crea i suoni per la microSD del DFPlayer (cartella principale della scheda):

    0001.wav  carica e accensione, 3,7 s: tre respiri cupi, un attimo di silenzio,
              poi il rombo che sale accelerando e lo schiocco del lampo
    0002.wav  la firma, 2 s: 96 impulsi a 60 al secondo che si allontanano,
              lo stesso ritmo dei bit di luce che salgono lungo il monolite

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
# tempi uguali a effetti.h
T_RESPIRI, T_CARICA, T_ACCENSIONE, T_LAMPO = 2.0, 2.35, 0.9, 0.15
BIT_AL_SEC, FIRMA_BIT, T_FIRMA = 60, 96, 2.0
PICCHI = (0.30, 0.55, 0.90)


def scrivi(percorso, campioni):
    with wave.open(str(percorso), "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(FREQ)
        w.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, s)) * 32000)) for s in campioni))


def rombo():
    """Tre respiri, presa di fiato, accensione che accelera, schiocco."""
    random.seed(7)
    durata = T_CARICA + T_ACCENSIONE + T_LAMPO + 0.3
    n, basso, fase, out = int(durata * FREQ), 0.0, 0.0, []
    for i in range(n):
        t = i / FREQ
        basso += (random.uniform(-1, 1) - basso) * 0.02            # rumore filtrato: rombo cupo
        if t < T_RESPIRI:                                           # respiri: sin^2, sempre piu' forti
            k = int(t * 3 / T_RESPIRI); x = t * 3 / T_RESPIRI - k
            vol, freq = PICCHI[k] * math.sin(math.pi * x) ** 2, 40
        elif t < T_CARICA:                                          # presa di fiato: quasi silenzio
            vol, freq = 0.02, 40
        elif t < T_CARICA + T_ACCENSIONE:                           # accensione: sale come il fronte di luce
            x = (t - T_CARICA) / T_ACCENSIONE
            vol, freq = 0.35 + 0.65 * x ** 2.2, 40 + 120 * x ** 2.2
        else:                                                       # schiocco del lampo e coda
            x = (t - T_CARICA - T_ACCENSIONE) / (T_LAMPO + 0.3)
            vol, freq = max(0.0, 1 - x) ** 3, 160
        fase += 2 * math.pi * freq / FREQ
        schiocco = random.uniform(-1, 1) * 0.9 * max(0.0, 1 - (t - T_CARICA - T_ACCENSIONE) / 0.05) if t >= T_CARICA + T_ACCENSIONE else 0
        out.append((basso * 3.0 + 0.35 * math.sin(fase)) * vol * 0.8 + schiocco)
    return out


def firma():
    """96 impulsi brevi a 60 al secondo, che salgono di tono e si allontanano."""
    random.seed(1969)
    out, periodo = [], int(FREQ / BIT_AL_SEC)
    for b in range(FIRMA_BIT):
        uno = random.random() < 0.5                                 # ritmo fisso: il vero contenuto e' nella luce
        lontano = 1 - b / FIRMA_BIT
        f = 1200 + 600 * b / FIRMA_BIT
        for i in range(periodo):
            lungo = periodo * (0.45 if uno else 0.18)
            inv = min(1, i / 60, max(0.0, (lungo - i) / 60)) if i < lungo else 0
            out.append(0.45 * (1.0 if uno else 0.35) * lontano * inv * math.sin(2 * math.pi * f * i / FREQ))
    out += [0.0] * int((T_FIRMA - FIRMA_BIT / BIT_AL_SEC) * FREQ)  # silenzio mentre gli ultimi bit salgono
    return out


if __name__ == "__main__":
    uscita = Path(sys.argv[1] if len(sys.argv) > 1 else "suoni")
    uscita.mkdir(parents=True, exist_ok=True)
    scrivi(uscita / "0001.wav", rombo())
    scrivi(uscita / "0002.wav", firma())
    print(f"suoni scritti in {uscita}/")
