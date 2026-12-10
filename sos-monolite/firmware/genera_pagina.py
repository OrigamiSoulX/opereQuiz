"""Copia telecomando.html dentro sos_monolite/pagina.h, così l'ESP32 la serve dalla sua memoria.

    python3 genera_pagina.py
"""
from pathlib import Path

qui = Path(__file__).parent
html = (qui / "telecomando.html").read_text(encoding="utf-8")
assert ")pagina\"" not in html, "il testo contiene il delimitatore della stringa grezza"
destinazione = qui / "sos_monolite" / "pagina.h"
destinazione.write_text(
    "// Generato da genera_pagina.py a partire da telecomando.html: non modificare a mano.\n"
    "#pragma once\n#include <pgmspace.h>\n"
    f"static const char PAGINA_TELECOMANDO[] PROGMEM = R\"pagina({html})pagina\";\n",
    encoding="utf-8",
)
print(f"{destinazione} scritto ({len(html.encode('utf-8'))} byte di pagina)")
