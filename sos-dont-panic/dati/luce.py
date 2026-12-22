# Prepara le foto della trasmissione: allineate sul cerchio, nitide fino ai bordi, chiare. Nessun filtro colore: si tocca solo la luce.
# Serve scelte.json (percorsi degli originali e posizione del cerchio): gli originali non sono nel repository, pesano troppo.
# Uso: Q=48 T=.40 SG=34 F1=.45 python3 luce.py <cartella> 1
import cv2,json,numpy as np,os,sys,concurrent.futures as cf
cv2.setNumThreads(1)
lin=lambda v:np.where(v<=.04045,v/12.92,((v+.055)/1.055)**2.4)
srgb=lambda v:np.where(v<=.0031308,v*12.92,1.055*np.clip(v,0,None)**(1/2.4)-.055)
ss=lambda a,b,v:(lambda t:t*t*(3-2*t))(np.clip((v-a)/(b-a),0,1))
def hsl(h,s,l):
    import colorsys;r,g,b=colorsys.hls_to_rgb((h%360)/360,l,s);return np.array([b,g,r],np.float32)
def fill(im,m):
    # riempie con dolcezza ciò che la foto non ha (piramide che si restringe e si riallarga)
    A=[im*m[...,None]];M=[m]
    while min(A[-1].shape[:2])>3:A.append(cv2.pyrDown(A[-1]));M.append(cv2.pyrDown(M[-1]))
    o=A[-1]/np.maximum(M[-1],1e-3)[...,None]
    for a,k in zip(A[-2::-1],M[-2::-1]):
        o=cv2.pyrUp(o,dstsize=(a.shape[1],a.shape[0]));w=np.clip(k,0,1)[...,None];o=o*(1-w)+a/np.maximum(k,1e-3)[...,None]*w
    return o
W,H,R=480,1040,173;CX,CY=W/2,H/2;Q=int(os.environ.get('Q',58));T=float(os.environ.get('T',.5));SG=float(os.environ.get('SG',34));F1=float(os.environ.get('F1',.7));F2=float(os.environ.get('F2',.6))
yy,xx=np.mgrid[0:H,0:W].astype(np.float32);DD=np.hypot(xx-CX,yy-CY);K3=np.array([.114,.587,.299],np.float32);KL=np.array([.0722,.7152,.2126],np.float32)
TG=T*(1+.12*(1-ss(R*.9,R*1.5,DD)))
def one(a):
    n,x,N,out=a
    im=None
    for q in(x['hi'],x['f']):
        im=cv2.imread(q) if os.path.exists(q) else None
        if im is not None:break
    if im is None:return None
    im=im.astype(np.float32)/255;h,w=im.shape[:2]
    if x.get('iride'):cx,cy=w/2,h/2;k=max(W/w,min(H/h,1.9*W/w))         # niente oblò: la foto intera riempie lo schermo
    else:cx,cy,r=x['cx']*w,x['cy']*h,x['r']*min(w,h);k=R/r
    if k<.6:
        f=k/.98;im=cv2.resize(im,None,fx=f,fy=f,interpolation=cv2.INTER_AREA);cx*=f;cy*=f;k/=f;h,w=im.shape[:2]
    # dove la foto finisce continua a specchio: resta nitida fino ai bordi
    M=np.float32([[k,0,CX-cx*k],[0,k,CY-cy*k]]);b=max(3,int(.04*min(h,w)));G=cv2.cvtColor(im,cv2.COLOR_BGR2GRAY)
    liscio=max(G[:b].std(),G[-b:].std(),G[:,:b].std(),G[:,-b:].std())<.09
    if liscio:                                                           # sfondo liscio (cielo, muro, vuoto): continua dal bordo
        o=cv2.warpAffine(im,M,(W,H),flags=cv2.INTER_CUBIC,borderMode=cv2.BORDER_REPLICATE);m=cv2.warpAffine(np.ones((h,w),np.float32),M,(W,H))
        m=cv2.GaussianBlur(cv2.erode((m>.99).astype(np.float32),np.ones((9,9)),borderValue=1),(0,0),3)*(m>0);o=np.clip(o,0,1);o=o*m[...,None]+cv2.GaussianBlur(o,(0,0),22,borderType=cv2.BORDER_REPLICATE)*(1-m[...,None])
    else:o=cv2.warpAffine(im,M,(W,H),flags=cv2.INTER_CUBIC,borderMode=cv2.BORDER_REFLECT_101)
    o=np.clip(o,0,1)
    # Nessun filtro colore: chi è a colori resta com'era, chi è in bianco e nero resta in bianco e nero.
    # Tocco solo la luce, uguale sui tre canali: schiarisco le foto buie e pareggio un poco le zone
    L=lin(o);Yl=L@KL;low=cv2.GaussianBlur(Yl,(0,0),SG*1.6)
    gain=(1+(np.clip((T/(low+.02))**F1,.5,4.)-1)*np.clip(low/.03,0,1))*np.clip((T/(Yl.mean()+.02))**.35,.6,2.2);L=L*gain[...,None]
    Yl=L@KL;m=np.maximum(L.max(2),Yl);S2=np.where(m>.6,.6+.4*(1-np.exp(-(m-.6)/.4)),m);L=L*(S2/np.maximum(m,1e-4))[...,None]
    o=srgb(np.clip(L,0,1));o=np.clip(o+.4*(o-cv2.GaussianBlur(o,(0,0),1.1)),0,1)
    p=f'{out}/{n+1:03d}.webp';cv2.imwrite(p,(o*255+.5).astype(np.uint8),[cv2.IMWRITE_WEBP_QUALITY,Q]);return p
if __name__=='__main__':
    S=json.load(open('scelte.json'));out=sys.argv[1];step=int(sys.argv[2]);os.makedirs(out,exist_ok=True)
    J=[(i,x,len(S),out) for i,x in enumerate(S) if i%step==0]
    with cf.ProcessPoolExecutor(4) as ex:r=[p for p in ex.map(one,J,chunksize=4)]
    print('mancanti',r.count(None),'n',len(r),'KB medi',sum(os.path.getsize(p) for p in r if p)/1e3/len(r))
