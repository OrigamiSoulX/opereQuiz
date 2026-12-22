# Nel segno di una parola ogni goccia è girata di un angolo aureo rispetto a quella dentro, come i semi di un girasole.
# Costruisce "SOS Onda", il font della lingua di onde. Uso: python3 dati/font_onda.py   (serve: pip install fonttools brotli)
# Ogni carattere vale un byte. I suoi otto bit sono otto onde sul bordo di una goccia (da 2 a 9 creste).
# Una parola è un segno solo: la prima lettera sta al centro, le altre le crescono intorno. Lo fa il font da solo (regola "calt").
import math,os
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen
from fontTools.feaLib.builder import addOpenTypeFeaturesFromString
WAVE=[.2,.17,.15,.13,.11,.06,.05,.05];UPM=1000;CY=340;W=960;NEST=9;PTS=48
CH=''.join(map(chr,range(33,127)))+'àèéìòùÀÈÉÌÒÙ’–·«»'
val=lambda c:{'’':0x27,'–':0x2D}.get(c,ord(c)&255)                     # accenti: valore Latin-1, un byte solo
def curve(b,R,amp=1,rot=0):
    # punto e normale; le onde sono rinforzate quanto la curva del font le smorza
    n=amp*math.sqrt(sum(WAVE[k]**2 for k in range(8) if b>>k&1));q=1+1.5*n;o=[]
    for i in range(PTS):
        a=i/PTS*2*math.pi;r=1.;d=0.;z=a+rot
        for k in range(8):
            if b>>k&1:
                m=k+2;w=amp*WAVE[k]*4/(3+math.cos(2*math.pi*m/PTS));r+=w*math.cos(m*z+k*1.9);d-=w*m*math.sin(m*z+k*1.9)
        r*=R/q;d*=R/q;tx,ty=d*math.cos(a)-r*math.sin(a),d*math.sin(a)+r*math.cos(a);L=math.hypot(tx,ty);o.append((r*math.cos(a),r*math.sin(a),ty/L,-tx/L))
    return o
def ring(p,b,R,s,cx,amp=1,rot=0):
    c=curve(b,R,amp,rot);f=lambda z:[(round(cx+x+u*z),round(CY-(y+v*z))) for x,y,u,v in c]
    p.qCurveTo(*f(s/2),None);p.closePath();p.qCurveTo(*f(-s/2)[::-1],None);p.closePath()
def dot(p,r,cx):
    p.qCurveTo(*[(round(cx+r*1.08*math.cos(i*math.pi/4)),round(CY-r*1.08*math.sin(i*math.pi/4))) for i in range(8)],None);p.closePath()
def at(p,r,x,y):
    p.qCurveTo(*[(round(x+r*1.08*math.cos(i*math.pi/4)),round(y-r*1.08*math.sin(i*math.pi/4))) for i in range(8)],None);p.closePath()
def system(p,b,cx):
    ring(p,b,430,46,cx);dot(p,52,cx);ring(p,0,205,14,cx)                    # il bordo che vibra, il nucleo, l'orbita
    for k in range(8):
        if b>>k&1:a=-math.pi/2+k*math.pi/4;at(p,40,cx+205*math.cos(a),CY-205*math.sin(a))
def orbit(p,b,k,cx):                                                       # nel segno di una parola: un'orbita con il suo pianeta
    R=84+k*50;ring(p,b,R,17,cx,.55,k*2.39996);c=curve(b,R,.55,k*2.39996)[(b*7+k*11)%PTS];at(p,30,cx+c[0],CY-c[1])
name=lambda c:'u%04X'%ord(c)
order=['.notdef','space'];G={};M={}
def add(n,w,f):
    p=TTGlyphPen(None);f(p);G[n]=p.glyph();M[n]=(w,0)
    if n not in order:order.append(n)
add('.notdef',W,lambda p:dot(p,90,W/2));add('space',260,lambda p:None)
for c in CH:add(name(c),W,lambda p:system(p,val(c),W/2))   # la lettera da sola: goccia, nucleo, orbita e un pianeta per ogni bit acceso
for k in range(NEST):
    for c in CH:add(name(c)+'.%d'%(k+1),0 if k else W,lambda p:orbit(p,val(c),k,-W/2 if k else W/2))
fb=FontBuilder(UPM,isTTF=True);fb.setupGlyphOrder(order);cm={32:'space',160:'space',**{ord(c):name(c) for c in CH}};fb.setupCharacterMap(cm);fb.setupGlyf(G)
g=fb.font['glyf'];fb.setupHorizontalMetrics({n:(M[n][0],getattr(g[n],'xMin',0) if g[n].numberOfContours else 0) for n in order})
fb.setupHorizontalHeader(ascent=860,descent=-180);fb.setupOS2(sTypoAscender=860,sTypoDescender=-180,usWinAscent=900,usWinDescent=220,sxHeight=500,sCapHeight=700,achVendID='SOS ')
fb.setupNameTable({'familyName':'SOS Onda','styleName':'Regular','uniqueFontIdentifier':'SOS Onda 1.0','fullName':'SOS Onda','psName':'SOSOnda-Regular','version':'Version 1.0','description':"L'alfabeto di onde dell'opera S.O.S. - Don't Panic: ogni lettera e' una goccia che vibra, ogni parola un segno solo."});fb.setupPost()
cls=lambda s:'['+' '.join(name(c)+s for c in CH)+']'
fea='@B='+cls('')+';\n'+''.join(f'@S{k}={cls("."+str(k))};\n' for k in range(1,NEST+1))
fea+='lookup nido {\n'+''.join(f"  sub @S{k} @B' by @S{k+1};\n" for k in range(1,NEST))+"  sub @B' by @S1;\n} nido;\nfeature calt { lookup nido; } calt;\n"
addOpenTypeFeaturesFromString(fb.font,fea)
here=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','caratteri');fb.save(here+'/SOS-Onda.ttf');fb.font.flavor='woff2';fb.font.save(here+'/sos-onda.woff2')
print(len(order),'segni',*[(f,os.path.getsize(here+'/'+f)//1024) for f in('SOS-Onda.ttf','sos-onda.woff2')],'KB')
