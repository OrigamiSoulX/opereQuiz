"""Estrae le stelle entro 4 parsec dal catalogo HYG v4.1 (astronexus/HYG-Database).

    python3 estrai_stelle.py hygdata_v41.csv > stelle.json

Ogni riga: [nome, ascensione retta in ore, declinazione in gradi, distanza in anni luce,
magnitudine apparente, tipo spettrale]. Niente è inventato: i numeri sono quelli del catalogo.
Due sole scelte fatte a mano, dichiarate qui:
  - Proxima Centauri: distanza 4,2465 anni luce (valore usato in tutta l'opera) al posto dei 4,227 del catalogo;
  - HIP 82724 è esclusa: nel catalogo non ha né nome né numero Gliese.
"""
import csv, json, sys

PARSEC_IN_ANNI_LUCE = 3.26156
# Nomi più conosciuti, presi dal campo Bayer dello stesso catalogo (Alp1Cen, Alp2Cen, 18Eps Eri)
NOMI = {"Rigil Kentaurus": "Alpha Centauri A", "Toliman": "Alpha Centauri B", "Ran": "Epsilon Eridani"}
BAYER = {"Gl 820A": "61 Cygni A", "Gl 820B": "61 Cygni B", "Gl 845": "Epsilon Indi", "Gl 71": "Tau Ceti"}

stelle = []
with open(sys.argv[1], newline="") as f:
    for r in csv.DictReader(f):
        try:
            d = float(r["dist"])
        except ValueError:
            continue
        if not 0 < d <= 4.0 or not (r["proper"] or r["gl"]):
            continue
        nome = NOMI.get(r["proper"], r["proper"]) or BAYER.get(r["gl"], r["gl"])
        al = 4.2465 if r["proper"] == "Proxima Centauri" else round(d * PARSEC_IN_ANNI_LUCE, 3)
        stelle.append([nome, round(float(r["ra"]), 3), round(float(r["dec"]), 2), al, float(r["mag"]), r["spect"].strip()])
stelle.sort(key=lambda s: (s[3], s[4]))
print("[\n" + ",\n".join(json.dumps(s, ensure_ascii=False) for s in stelle) + "\n]")
