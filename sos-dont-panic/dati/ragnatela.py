"""Prepara dati/galassie.js: la ragnatela cosmica vera, da due cataloghi pubblici.

    python3 dati/ragnatela.py <cartella>

Nella cartella servono:
  h.tdat      2MASS Redshift Survey (Huchra e altri 2012), tutto il cielo:
              https://heasarc.gsfc.nasa.gov/FTP/heasarc/dbase/tdat_files/heasarc_twomassrsc.tdat.gz (decompresso)
  a..d.csv    Sloan Digital Sky Survey DR18, da skyserver.sdss.org, tabella SpecPhoto: ra, dec, z delle galassie
              con class='GALAXY', zWarning=0, petroMag_r<17.77 e 0.004 < z < 0.16 (una parte, scelta con objid modulo 2, 3, 3, 4)

Scelte dichiarate:
  - la distanza viene dalla velocita' con cui ogni galassia si allontana (H0 = 70, materia 30%): e' una stima
  - si tiene una fetta spessa circa 60 milioni di parsec intorno all'equatore celeste: tutte insieme coprirebbero i fili
  - negli ammassi le velocita' interne allungano le galassie verso di noi ("dita di Dio"): qui sono riaccorciate
  - il colore non e' quello delle galassie: dice quanto e' affollata la zona. I fili uniscono galassie vicine (albero minimo)
Ogni galassia: x, y, z in megaparsec (uint16, da -750 a 750), affollamento (uint8), galassia a cui e' legata (uint16; 65535 = nessuna).
"""
import base64,csv,os,sys
import numpy as np
from scipy.spatial import cKDTree
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import minimum_spanning_tree,breadth_first_order,connected_components
D=sys.argv[1];C=299792.458;S=750.;rng=np.random.default_rng(7)
zz=np.linspace(0,.2,4001);E=1/np.sqrt(.3*(1+zz)**3+.7);chi=np.concatenate([[0],np.cumsum((E[1:]+E[:-1])/2)*(zz[1]-zz[0])])*C/70
A=[];on=False
for l in open(D+'/h.tdat',errors='ignore'):
    if on:
        f=l.split('|')
        if len(f)>25 and f[24].strip() and float(f[24])>350:A.append((float(f[1]),float(f[2]),float(f[24])/C,0))
    elif l.startswith('<DATA>'):on=True
for k in 'abcd':
    for r in list(csv.reader(open(f'{D}/{k}.csv')))[2:]:A.append((float(r[0]),float(r[1]),float(r[2]),1))
A=np.array(A);r,de=np.radians(A[:,0]),np.radians(A[:,1]);u=np.stack([np.cos(de)*np.cos(r),np.cos(de)*np.sin(r),np.sin(de)],1);src=A[:,3].astype(int)
d=np.interp(A[:,2],zz,chi)
# dita di Dio: gruppi vicini di lato (1 Mpc) e in velocita' (8 Mpc); la profondita' si riduce alla larghezza
ok=d<330;I=np.where(ok)[0];T=cKDTree(u[I]*d[I,None]);p=T.query_pairs(8,output_type='ndarray');a,b=I[p[:,0]],I[p[:,1]]
m=(d[a]+d[b])/2;tr=np.linalg.norm(u[a]-u[b],axis=1)*m;g=(tr<.55+.0018*m)&(abs(d[a]-d[b])<8);a,b=a[g],b[g]
_,L=connected_components(coo_matrix((np.ones(len(a)),(a,b)),shape=(len(d),)*2),directed=False)
n=np.bincount(L)
for q in np.where(n>=6)[0]:
    k=np.where(L==q)[0];c=d[k].mean();w=np.linalg.norm((u[k]-u[k].mean(0))*c,axis=1).std()+.3;s=d[k].std()
    if s>w:d[k]=c+(d[k]-c)*w/s
P=u*d[:,None]
# affollamento: distanza dalla sesta vicina, corretta per il fatto che da lontano si vedono solo le galassie piu' luminose
sl=(src==1);dn=np.zeros(len(P))
for q in(0,1):
    k=np.where(src==q)[0];h=cKDTree(P[k]).query(P[k],7)[0][:,6];o=np.argsort(d[k]);med=np.empty(len(k));w=1200
    hs=h[o];med[o]=np.array([np.median(hs[max(0,i-w):i+w]) for i in range(0,len(k),50)]).repeat(50)[:len(k)];dn[k]=np.log2(med/np.maximum(h,.05))
AMM=[(12.51,12.4,16.5),(12.99,27.98,99),(3.33,41.5,73),(16.25,-60.9,68)]        # Vergine, Chioma, Perseo, Norma: si tengono anche fuori dalla fetta
keep=(d>1.5)&(((src==0)&((d<28)|((abs(P[:,2])<30)&(d<330))))|((src==1)&(d>45)&(abs(P[:,2])<30)))
for ra,dec,dd in AMM:
    c=np.array([np.cos(np.radians(dec))*np.cos(ra*np.pi/12),np.cos(np.radians(dec))*np.sin(ra*np.pi/12),np.sin(np.radians(dec))])*dd;keep|=(np.linalg.norm(P-c,axis=1)<9)&(src==0)
# dove Sloan ha troppi punti ne toglie un po', prima le galassie isolate
pr=np.clip(1.25-.9*np.exp(-(d/170)**2)+.25*np.clip(dn,-1,2),.12,1);keep&=(src==0)|(rng.random(len(d))<pr)
K=np.where(keep)[0];Q=P[K];dn=dn[K];dk=d[K];N=len(K);assert N<65535,N
dd,nn=cKDTree(Q).query(Q,10);i=np.repeat(np.arange(N),9);M=minimum_spanning_tree(coo_matrix((dd[:,1:].ravel()+1e-6,(i,nn[:,1:].ravel())),shape=(N,N)).tocsr());M=(M+M.T).tocsr()
par=np.full(N,65535);seen=np.zeros(N,bool)
for i in range(N):
    if not seen[i]:
        o,pp=breadth_first_order(M,i,directed=False);seen[o]=True;par[o[1:]]=pp[o[1:]]
lung=np.where(par<65535,np.linalg.norm(Q-Q[np.minimum(par,N-1)],axis=1),0);par[lung>3+.022*dk]=65535
c=np.clip((dn+1.6)/4.2,0,1)
rec=np.zeros(N,dtype=[('p','<u2',3),('c','u1'),('g','<u2')]);rec['p']=np.round((Q/S*.5+.5)*65535);rec['c']=np.round(c*255);rec['g']=par
np.savez(D+'/ragnatela.npz',Q=Q,c=c,par=par)
o=os.path.join(os.path.dirname(os.path.abspath(__file__)),'galassie.js')
open(o,'w').write("self.SOS_GALASSIE='"+base64.b64encode(rec.tobytes()).decode()+"';dispatchEvent(new Event('sos-galassie'));\n")
print(N,'galassie,',int((par<65535).sum()),'fili,',os.path.getsize(o)//1024,'KB; dimensione record',rec.dtype.itemsize)
