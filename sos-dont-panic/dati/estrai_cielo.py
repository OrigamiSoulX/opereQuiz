"""Prepara i dati del cielo in 3D dal catalogo HYG v4.1 (astronexus/HYG-Database).

    python3 estrai_cielo.py hygdata_v41.csv

Scrive:
  stelle.js    tutte le stelle con distanza nota (109.400), 8 byte ciascuna:
               ascensione retta (uint16), declinazione (uint16), log10 della distanza in parsec (uint16),
               magnitudine assoluta (uint8), indice di colore B-V (uint8)
  nomi.json    le stelle con un nome da mostrare: le 31 entro 4 parsec e le più luminose del cielo
               (magnitudine apparente sotto 1,6): [nome, ascensione retta in ore, declinazione in gradi,
               distanza in anni luce, magnitudine apparente]
Niente è inventato: i numeri sono quelli del catalogo. Scelte fatte a mano, come in estrai_stelle.py:
Proxima Centauri a 4,2465 anni luce; HIP 82724 esclusa; tre nomi resi più riconoscibili.
"""
import base64, csv, json, math, struct, sys

AL = 3.26156
NOMI = {"Rigil Kentaurus": "Alpha Centauri", "Toliman": "Alpha Centauri B", "Ran": "Epsilon Eridani"}
BAYER = {"Gl 820A": "61 Cygni", "Gl 845": "Epsilon Indi", "Gl 71": "Tau Ceti"}
out, nomi = bytearray(), []
with open(sys.argv[1], newline="") as f:
    for r in csv.DictReader(f):
        try:
            d, ra, dec, am, mag = float(r["dist"]), float(r["ra"]), float(r["dec"]), float(r["absmag"]), float(r["mag"])
        except ValueError:
            continue
        if not 0 < d < 100000:      # 100000 = distanza sconosciuta nel catalogo; 0 = il Sole
            continue
        try:
            ci = float(r["ci"])
        except ValueError:
            ci = 0.65
        out += struct.pack("<HHHBB", min(65535, int(ra / 24 * 65536)), min(65535, int((dec + 90) / 180 * 65535)),
                           min(65535, max(0, int((math.log10(d) + 0.5) / 5 * 65535))),
                           min(255, max(0, int((am + 10) * 8))), min(255, max(0, int((ci + 0.5) * 100))))
        nome = NOMI.get(r["proper"], r["proper"]) or BAYER.get(r["gl"], "")
        if nome and nome != "Alpha Centauri B" and (d <= 4.0 or mag < 1.6):
            al = 4.2465 if nome == "Proxima Centauri" else round(d * AL, 2 if d < 30 else 0)
            nomi.append([nome, round(ra, 3), round(dec, 2), al, mag])
nomi.sort(key=lambda s: s[3])
open("stelle.js", "w").write("// 109.400 stelle del catalogo HYG v4.1, 8 byte ciascuna, in base64. Vedi estrai_cielo.py.\nself.SOS_STELLE=\""
                            + base64.b64encode(bytes(out)).decode() + "\";dispatchEvent(new Event('sos-stelle'));\n")
open("nomi.json", "w").write("[\n" + ",\n".join(json.dumps(s, ensure_ascii=False) for s in nomi) + "\n]\n")
print(len(out) // 8, "stelle,", len(nomi), "nomi")
