# Stima dei lampi: coppie di salti opposti di luminanza >= 10%, per zona, nell'arco di un secondo (criterio WCAG, senza strumento certificato)
import subprocess,sys,numpy as np
f=sys.argv[1];W,H=96,54
r=subprocess.run(['ffmpeg','-v','error','-i',f,'-vf',f'scale={W}:{H}:flags=area','-f','rawvideo','-pix_fmt','rgb24','-'],capture_output=True).stdout
v=np.frombuffer(r,np.uint8).reshape(-1,H,W,3)/255.;L=np.where(v<=.04045,v/12.92,((v+.055)/1.055)**2.4)@np.array([.2126,.7152,.0722]);n=len(L)
ext=L[0].copy();d=np.zeros((H,W),int);T=np.zeros((n,H,W),bool)
for i in range(1,n):
    x=L[i];up=(x-ext>=.1)&(ext<.8);dn=(ext-x>=.1)&(x<.8);nu=up&(d!=1);nd=dn&(d!=-1);T[i]=nu|nd;d=np.where(nu,1,np.where(nd,-1,d));m=nu|nd|((d==1)&(x>ext))|((d==-1)&(x<ext));ext=np.where(m,x,ext)
c=np.cumsum(T,0);w=np.concatenate([c[:30],c[30:]-c[:-30]]);area=(w>6).mean((1,2))   # più di 3 lampi = più di 6 salti
fo=slice(int(W*711/1920)+1,int(W*1209/1920));P=(w[:,:,fo]>6).mean((1,2));i=P.argmax();print('fotogrammi',n,'- parte del telefono con piu di 3 lampi al secondo: %.1f%% al secondo %.1f; fotogrammi sopra il 25%%: %d'%(P[i]*100,i/30,(P>.25).sum()));M=L[:,:,fo].mean((1,2));print('luce media massima',M.max().round(2))
