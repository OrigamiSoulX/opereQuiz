# Prepara immagini/corpi/atlante.webp: i corpi celesti che si incontrano nel viaggio. 5 colonne x 4 righe, celle da 256 pixel.
#   python3 dati/corpi.py <cartella con le immagini 001.webp ... 657.webp>
# Le foto sono NASA (vedi immagini/elenco.json). Il buco nero non è una foto: è calcolato qui, seguendo i raggi di luce
# curvati dalla gravità (metrica di Schwarzschild) intorno a un disco di gas caldo.
import sys,os,cv2,numpy as np
SRC=sys.argv[1];C=256
#      nome, immagine, raggio del corpo nel ritaglio (pixel su 480), bordo morbido
L=[('terra',471,177),('luna',480,177),('sole',519,205),('mercurio',494,177),('venere',500,166),('marte',530,168),('giove',538,182),('saturno',484,236),('urano',486,170),('nettuno',543,176),
   ('elica',587,226),('manubrio',613,226),('anello',569,226),('gatto',592,226),('laguna',629,226),('granchio',577,226),('cassiopea',572,222),('m83',627,226)]
def ritaglio(i,r):
    a=cv2.imread(f'{SRC}/{i:03d}.webp')[280:760].astype(np.float32)/255;y,x=np.mgrid[:480,:480]-239.5;d=np.hypot(x,y)
    m=np.clip((r-d)/(5 if r<200 else 60),0,1);m=m*m*(3-2*m);return cv2.resize(a*m[...,None],(C,C),interpolation=cv2.INTER_AREA)
def buco(n=512,inc=80):
    s=np.linspace(-11,11,n);X,Y=np.meshgrid(s,-s);t=np.radians(90-inc);D=30.
    f=np.array([0,-np.sin(t),-np.cos(t)]);up=np.array([0,np.cos(t),-np.sin(t)]);p=(-f*D)[None]+X.ravel()[:,None]*np.array([1.,0,0])+Y.ravel()[:,None]*up;v=np.repeat(f[None],len(p),0)
    h2=(np.cross(p,v)**2).sum(1);col=np.zeros((len(p),3));al=np.ones(len(p));vivo=np.ones(len(p),bool);dt=.06
    for _ in range(1100):
        r=np.linalg.norm(p,axis=1);a=-1.5*h2[:,None]*p/r[:,None]**5;st=np.where(vivo,dt*np.clip(r/4,.4,4),0)[:,None];v2=v+a*st;q=p+v2*st
        cr=(p[:,1]*q[:,1]<0)&vivo;k=np.where(cr)[0]
        if len(k):
            w=p[k,1]/(p[k,1]-q[k,1]);c=p[k]+(q[k]-p[k])*w[:,None];R=np.hypot(c[:,0],c[:,2]);g=(R>2.6)&(R<9.5);k=k[g];R=R[g];c=c[g]
            dop=1+.55*(-c[:,0]/R)*np.sqrt(3/R);b=np.exp(-(R-2.6)/2.6)*dop**3*(.72+.28*np.sin(R*7.3+np.sin(R*3)));T=np.clip(b,0,1.4)
            col[k]+=(al[k]*1.5)[:,None]*np.stack([T**2.1,T**1.25*.74,T**.62*.9],1);al[k]*=.35
        p,v=q,v2;vivo&=(np.linalg.norm(p,axis=1)>1.02)&(np.linalg.norm(p,axis=1)<34)
    o=np.clip(col,0,1).reshape(n,n,3)[...,::1];return cv2.resize(o.astype(np.float32),(C,C),interpolation=cv2.INTER_AREA)
celle=[ritaglio(i,r) for _,i,r in L]+[buco()];celle+=[np.zeros((C,C,3),np.float32)]*(20-len(celle))
o=np.vstack([np.hstack(celle[r*5:r*5+5]) for r in range(4)]);p=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','immagini','corpi','atlante.webp')
cv2.imwrite(p,(o*255).round().astype(np.uint8),[cv2.IMWRITE_WEBP_QUALITY,84]);print(p,os.path.getsize(p)//1024,'KB')
