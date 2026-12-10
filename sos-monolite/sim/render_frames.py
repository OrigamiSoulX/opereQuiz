"""Trasforma i fotogrammi del banco di prova in un'animazione del monolite visto di fronte.

    python3 render_frames.py frames.bin uscita.mp4 [uscita.gif]

Ogni fotogramma: 630 LED x 3 byte (RGB) + 1 byte UV, 30 fotogrammi al secondo.
Sul fronte del monolite si vedono 2 delle 4 strisce (al 30% e al 70% della larghezza),
attenuate e sfumate dal plexiglass fumé; l'anello sotto la base illumina il pavimento.
"""
import subprocess
import sys
import tempfile
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

STRISCE, LED_STRISCIA, LED_ANELLO = 4, 120, 150
N = STRISCE * LED_STRISCIA + LED_ANELLO
DIM = N * 3 + 1
W, H = 480, 760
SCALA = 2.4                      # pixel per cm
MW, MH, SOLLEVATO = int(100 * SCALA), int(225 * SCALA), int(8 * SCALA)
PAVIMENTO = H - 70
X0, Y1 = (W - MW) // 2, PAVIMENTO - SOLLEVATO
Y0 = Y1 - MH
TRASMISSIONE = 0.45              # quanta luce passa il plexiglass fumé (da verificare sul campione)


def sfondo():
    img = Image.new("RGB", (W, H), (5, 5, 9))
    d = ImageDraw.Draw(img)
    rng = np.random.default_rng(3)
    for _ in range(160):
        x, y = rng.integers(0, W), rng.integers(0, PAVIMENTO - 40)
        v = int(rng.integers(60, 200))
        d.point((int(x), int(y)), fill=(v, v, v))
    d.rectangle([0, PAVIMENTO, W, H], fill=(10, 10, 14))
    return img


def fotogramma(base, dati, t):
    led = np.frombuffer(dati[: N * 3], dtype=np.uint8).reshape(N, 3).astype(np.float32)
    uv = dati[N * 3]
    img = base.copy()
    luce = np.zeros((H, W, 3), np.float32)

    # anello sotto la base: alone sul pavimento
    anello = led[STRISCE * LED_STRISCIA:].mean(axis=0)
    alone = Image.new("L", (W, H), 0)
    ImageDraw.Draw(alone).ellipse([X0 - 60, PAVIMENTO - 14, X0 + MW + 60, PAVIMENTO + 26], fill=255)
    alone = np.asarray(alone.filter(ImageFilter.GaussianBlur(22)), np.float32)[..., None] / 255
    luce += alone * anello * 1.6

    # strisce viste attraverso il fronte
    corpo = np.zeros((H, W, 3), np.float32)
    for s, fx in ((0, 0.30), (1, 0.70)):
        col = led[s * LED_STRISCIA:(s + 1) * LED_STRISCIA][::-1]           # 0 = in basso
        col = np.repeat(col, int(np.ceil(MH / LED_STRISCIA)), axis=0)[:MH]
        x = X0 + int(MW * fx)
        corpo[Y0:Y1, x - 3:x + 3] += col[:, None, :]
    # UV: bagliore viola diffuso sui bordi fluorescenti
    corpo[Y0:Y1, X0:X0 + 3] += np.array([60, 0, 140], np.float32) * uv / 255
    corpo[Y0:Y1, X0 + MW - 3:X0 + MW] += np.array([60, 0, 140], np.float32) * uv / 255
    sfumato = np.stack([np.asarray(Image.fromarray(np.clip(corpo[..., c], 0, 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(9)), np.float32) for c in range(3)], -1)
    nitido = np.stack([np.asarray(Image.fromarray(np.clip(corpo[..., c], 0, 255).astype(np.uint8)).filter(ImageFilter.GaussianBlur(2)), np.float32) for c in range(3)], -1)
    luce_corpo = (sfumato * 3.2 + nitido * 0.6) * TRASMISSIONE

    # il monolite: lastra nera lucida
    d = ImageDraw.Draw(img)
    d.rectangle([X0, Y0, X0 + MW, Y1], fill=(8, 8, 11), outline=(30, 30, 38))
    d.rectangle([X0 + MW // 2 - 50, Y1, X0 + MW // 2 + 50, PAVIMENTO], fill=(3, 3, 5))   # zoccolo arretrato
    out = np.asarray(img, np.float32)
    maschera = np.zeros((H, W, 1), np.float32)
    maschera[Y0:Y1, X0:X0 + MW] = 1
    out = out + luce + luce_corpo * maschera
    # bagliore fuori dalla cima durante il lancio
    cima = led[[LED_STRISCIA - 1, 2 * LED_STRISCIA - 1]].mean(axis=0)
    if cima.max() > 10:
        fascio = Image.new("L", (W, H), 0)
        ImageDraw.Draw(fascio).rectangle([X0 + 20, 0, X0 + MW - 20, Y0], fill=255)
        fascio = np.asarray(fascio.filter(ImageFilter.GaussianBlur(30)), np.float32)[..., None] / 255
        grad = np.linspace(0.15, 0.9, H)[:, None, None]
        out += fascio * grad * cima * 0.9
    img = Image.fromarray(np.clip(out, 0, 255).astype(np.uint8))
    d = ImageDraw.Draw(img)
    d.text((16, 16), f"S.O.S. simulazione  t = {t:4.1f} s", fill=(150, 150, 165))
    d.text((16, 32), f"UV {uv * 100 // 255:3d}%", fill=(150, 120, 200))
    return img


def main():
    sorgente, mp4 = Path(sys.argv[1]), Path(sys.argv[2])
    gif = Path(sys.argv[3]) if len(sys.argv) > 3 else None
    dati = sorgente.read_bytes()
    n = len(dati) // DIM
    base = sfondo()
    with tempfile.TemporaryDirectory() as cartella:
        for i in range(n):
            fotogramma(base, dati[i * DIM:(i + 1) * DIM], i / 30).save(f"{cartella}/f{i:04d}.png")
        subprocess.run(["ffmpeg", "-loglevel", "error", "-y", "-framerate", "30", "-i", f"{cartella}/f%04d.png",
                        "-pix_fmt", "yuv420p", "-vcodec", "libx264", str(mp4)], check=True)
        if gif:
            subprocess.run(["ffmpeg", "-loglevel", "error", "-y", "-framerate", "30", "-i", f"{cartella}/f%04d.png",
                            "-vf", "fps=15,scale=320:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse",
                            str(gif)], check=True)
    print(f"{n} fotogrammi -> {mp4}" + (f", {gif}" if gif else ""))


if __name__ == "__main__":
    main()
