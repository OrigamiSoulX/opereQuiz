# QR code dell'opera, in PNG e SVG. Uso: python3 qr.py <indirizzo> <file senza estensione>
import sys,segno
q=segno.make(sys.argv[1],error='q',micro=False);q.save(sys.argv[2]+'.png',scale=max(1,1400//(q.symbol_size()[0])),border=4);q.save(sys.argv[2]+'.svg',scale=10,border=4)
