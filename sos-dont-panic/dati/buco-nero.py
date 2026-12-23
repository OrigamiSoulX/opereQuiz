# Fori a gocce del "buco nero": QR chiaro su nero, faccia 80 x 80 mm. Uso: python3 buco-nero.py <indirizzo> <file.svg>
import sys,cv2,numpy as np,segno,zxingcpp
P,Q=40,3                                   # punti per modulo, bordo nero in moduli
m=np.array([list(map(int,r)) for r in segno.make(sys.argv[1],error='m',micro=False,boost_error=False).matrix],np.float32);m=np.pad(m,Q)
g=(cv2.GaussianBlur(np.kron(m,np.ones((P,P),np.float32)),(0,0),.27*P)>.5).astype(np.float32)   # i moduli vicini si fondono
y,x=np.mgrid[0:P,0:P]+.5;d=((x-P/2)**2+(y-P/2)**2<=(P*.45)**2).astype(np.float32)               # quelli soli restano tondi
u=(np.maximum(g,np.kron(m,d))*255).astype('uint8');k=80/u.shape[0];D=''
for c in cv2.findContours(u,cv2.RETR_CCOMP,cv2.CHAIN_APPROX_NONE)[0]:
    c=cv2.approxPolyDP(c,1.1,True)[:,0,:]
    if len(c)>3:D+='M'+'L'.join(f'{(a+.5)*k:.2f},{(b+.5)*k:.2f}' for a,b in c)+'Z'
open(sys.argv[2],'w').write(f'<svg xmlns="http://www.w3.org/2000/svg" width="80mm" height="80mm" viewBox="0 0 80 80"><path fill="#000" fill-rule="evenodd" d="{D}"/></svg>')
r=zxingcpp.read_barcodes(cv2.resize(u,None,fx=.25,fy=.25,interpolation=cv2.INTER_AREA));print('letto:',[t.text for t in r])
