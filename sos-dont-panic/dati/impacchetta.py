# Raggruppa le immagini di immagini/ in 24 pacchetti (immagini/pacchi/NN.js). Online servono solo i pacchetti.
# L'immagine i va nel pacchetto i % 24: così ogni pacchetto copre tutto il racconto, dal microbo alla galassia.
#   python3 dati/impacchetta.py
import base64, glob, os, json
qui = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'immagini')
f = sorted(glob.glob(qui + '/*.webp')); P = 24
os.makedirs(qui + '/pacchi', exist_ok=True)
for k in range(P):
    d = {i: base64.b64encode(open(f[i], 'rb').read()).decode() for i in range(k, len(f), P)}
    open(f'{qui}/pacchi/{k + 1:02d}.js', 'w').write('SOS_IMG(' + json.dumps(d, separators=(',', ':')) + ')')
print(len(f), 'immagini in', P, 'pacchetti')
