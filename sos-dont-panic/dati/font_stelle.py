# Costruisce "SOS Stelle": ogni lettera è una costellazione, punti di luce uniti da fili, come la ragnatela cosmica del finale.
#   python3 dati/font_stelle.py      (serve: pip install fonttools brotli scikit-image pillow)
# Lo scheletro delle lettere viene da Major Mono (licenza SIL OFL): si assottiglia ogni lettera fino alla linea di mezzo, si tengono
# le punte, gli incroci e le curve, e lì nasce una stella. Come opera derivata, SOS Stelle è sotto la stessa licenza OFL.
# Scrive due font: sos-stelle (fili e stelle) e sos-stelle-luci (solo le stelle, per poterle colorare a parte).
import io,math,os,tempfile
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from skimage.morphology import skeletonize
from fontTools.ttLib import TTFont
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','caratteri');PX=420;W=740
src=TTFont(os.path.join(D,'major-mono.woff2'));src.flavor=None;t=os.path.join(tempfile.mkdtemp(),'m.ttf');src.save(t);F=ImageFont.truetype(t,PX)
CH=[chr(c) for c in src.getBestCmap() if c>32 and c not in(0xa0,0xad)]
rnd=lambda a,b:abs(math.sin(a*127.1+b*311.7)*43758.5453)%1
def rdp(p,e):
    if len(p)<3:return p
    a,b=np.array(p[0],float),np.array(p[-1],float);q=np.array(p,float);d=b-a;L=np.hypot(*d)
    h=np.abs((q[:,0]-a[0])*d[1]-(q[:,1]-a[1])*d[0])/L if L>1e-6 else np.hypot(*(q-a).T)
    i=int(h.argmax());return rdp(p[:i+1],e)[:-1]+rdp(p[i:],e) if h[i]>e else [p[0],p[-1]]
def grafo(ch):
    im=Image.new('L',(PX,int(PX*1.5)));ImageDraw.Draw(im).text((40,PX*1.12),ch,font=F,fill=255,anchor='ls');m=np.array(im)>127
    sk=skeletonize(m);P={(x,y) for y,x in zip(*np.where(sk))};N8=[(1,0),(-1,0),(0,1),(0,-1),(1,1),(1,-1),(-1,1),(-1,-1)]
    def nb(p):
        o=[(p[0]+a,p[1]+b) for a,b in N8 if (p[0]+a,p[1]+b) in P]        # le diagonali solo se non c'è già un passo dritto
        return [q for q in o if abs(q[0]-p[0])+abs(q[1]-p[1])==1 or not((p[0],q[1]) in P or (q[0],p[1]) in P)]
    deg={p:len(nb(p)) for p in P};key={p for p in P if deg[p]!=2};seen=set();paths=[]
    def go(a,b):
        path=[a,b]
        while path[-1] not in key and path[-1]!=a:
            n=[q for q in nb(path[-1]) if q!=path[-2]]
            if not n:break
            path.append(n[0])
        return path
    for a in sorted(key):
        if deg[a]==0:paths.append([a])
        for b in nb(a):
            if (a,b) in seen:continue
            p=go(a,b);seen.add((p[0],p[1]));seen.add((p[-1],p[-2]));paths.append(p)
    done={q for p in paths for q in p}
    while P-done:                                                          # anelli chiusi, come la O
        a=min(P-done,key=lambda q:(q[1],q[0]));p=go(a,nb(a)[0]);p=p if p[-1]==a else p+[a];done|=set(p);paths.append(p)
    U=1000/PX;c=lambda q:((q[0]-40)*U,(PX*1.12-q[1])*U);nodes=[];edges=set()
    def nodo(q):
        for i,n in enumerate(nodes):
            if math.hypot(n[0]-q[0],n[1]-q[1])<(96 if len(P)>150 else 40):return i
        nodes.append(q);return len(nodes)-1
    for p in paths:
        if len(p)>1 and len(p)*U<50 and {deg[p[0]]>2,deg[p[-1]]>2}=={True,False}:continue   # barbe dello scheletro
        if p[0]==p[-1] and len(p)>3:h=len(p)//2;r=rdp(p[:h+1],13)[:-1]+rdp(p[h:],13)
        else:r=rdp(p,11)
        r=[c(q) for q in r];s=[r[0]]
        for a,b in zip(r,r[1:]):
            n=max(1,round(math.hypot(a[0]-b[0],a[1]-b[1])/265))
            s+=[(a[0]+(b[0]-a[0])*k/n,a[1]+(b[1]-a[1])*k/n) for k in range(1,n+1)]
        ids=[nodo(q) for q in s]
        for a,b in zip(ids,ids[1:]):
            if a!=b:edges.add((min(a,b),max(a,b)))
    return nodes,sorted(edges)
def cerchio(p,x,y,r):
    k=r*math.tan(math.pi/8);v=[(r*math.cos(i*math.pi/4),r*math.sin(i*math.pi/4)) for i in range(8)];o=r/math.cos(math.pi/8)
    p.moveTo((round(x+v[0][0]),round(y+v[0][1])))
    for i in range(1,9):                                                   # senso orario, come vogliono i TrueType
        a=-(i-.5)*math.pi/4;b=-i*math.pi/4;p.qCurveTo((round(x+o*math.cos(a)),round(y+o*math.sin(a))),(round(x+r*math.cos(b)),round(y+r*math.sin(b))))
    p.closePath()
def filo(p,a,b,w):
    dx,dy=b[0]-a[0],b[1]-a[1];L=math.hypot(dx,dy) or 1;nx,ny=-dy/L*w/2,dx/L*w/2
    p.moveTo((round(a[0]+nx),round(a[1]+ny)));p.lineTo((round(b[0]+nx),round(b[1]+ny)));p.lineTo((round(b[0]-nx),round(b[1]-ny)));p.lineTo((round(a[0]-nx),round(a[1]-ny)));p.closePath()
def glifo(ch,fili):
    up=ch.isalpha() and ch.upper()==ch and ch.lower()!=ch and len(ch.lower())==1 and ch.lower() in CH;n,e=grafo(ch.lower() if up else ch)
    if up:n=[(W/2+(x-W/2)*1.12,y*1.16) for x,y in n]                       # le maiuscole: stesse forme, più grandi, stelle più forti
    p=TTGlyphPen(None);dg=[0]*len(n)
    for a,b in e:
        dg[a]+=1;dg[b]+=1
        if fili:filo(p,n[a],n[b],30 if up else 26)
    for i,(x,y) in enumerate(n):
        r=(25+46*rnd(i+1,ord(ch))**2.2)*(1.22 if dg[i]!=2 else 1)*(1.2 if up else 1);cerchio(p,x,y,max(r,54) if len(n)<3 else r)
    return p.glyph()
def font(nome,file,fili):
    names=['.notdef','space']+[f'u{ord(c):04X}' for c in CH];fb=FontBuilder(1000,isTTF=True);fb.setupGlyphOrder(names)
    cm={ord(c):f'u{ord(c):04X}' for c in CH};cm[32]=cm[0xa0]='space';fb.setupCharacterMap(cm);v=TTGlyphPen(None).glyph()
    G={'.notdef':v,'space':v};G.update({f'u{ord(c):04X}':glifo(c,fili) for c in CH});fb.setupGlyf(G)
    fb.setupHorizontalMetrics({n:(W,G[n].xMin if hasattr(G[n],'xMin') else 0) for n in names});h=src['hhea'];fb.setupHorizontalHeader(ascent=h.ascent,descent=h.descent,lineGap=h.lineGap)
    o=src['OS/2'];fb.setupOS2(sTypoAscender=o.sTypoAscender,sTypoDescender=o.sTypoDescender,sTypoLineGap=o.sTypoLineGap,usWinAscent=o.usWinAscent,usWinDescent=o.usWinDescent,sCapHeight=696,sxHeight=696)
    fb.setupNameTable({'familyName':nome,'styleName':'Regular','copyright':'Derived from Major Mono Display, Copyright 2018 The Major Mono Project Authors (https://github.com/googlefonts/majormono)','licenseDescription':'SIL Open Font License, Version 1.1','licenseInfoURL':'https://openfontlicense.org'})
    fb.setupPost(isFixedPitch=1);f=os.path.join(D,file);fb.font.flavor='woff2';fb.save(f);print(file,len(CH),'segni',os.path.getsize(f)//1024,'KB')
if __name__=='__main__':font('SOS Stelle','sos-stelle.woff2',True);font('SOS Stelle Luci','sos-stelle-luci.woff2',False)
