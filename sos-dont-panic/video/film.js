// Gira il prototipo da solo. Lavora nella cartella SOS_OUT (fuori dal progetto).
// SOS_OUT=/tmp/v node film.js video 30 finale [millisecondi]   |   SOS_OUT=/tmp/v node film.js audio
const{chromium}=require('playwright');const http=require('http'),fs=require('fs'),path=require('path');
const MODO=process.argv[2],FPS=+process.argv[3]||30,DIR=process.env.SOS_OUT||'/tmp/sos-video',O=DIR+'/'+(process.argv[4]||'f')+'/';fs.mkdirSync(O,{recursive:true});
const root=path.join(__dirname,'..'),T={'.html':'text/html','.js':'text/javascript','.woff2':'font/woff2','.webp':'image/webp','.mp3':'audio/mpeg','.json':'application/json'};
const s=http.createServer((q,r)=>{const f=path.join(root,q.url==='/'?'index.html':q.url.split('?')[0]);fs.readFile(f,(e,d)=>{if(e){r.writeHead(404);return r.end()}r.writeHead(200,{'Content-Type':T[path.extname(f)]||'x','Content-Length':d.length});r.end(d)})});
// La stessa partitura per immagine e suono: [ms, tipo, tasto]
const P=[[4200,'tieni'],[5700,'lascia']];let t=7600;for(const k of 'is anyone there?'){P.push([t,'giu',k],[t+110,'su',k]);t+=k===' '?420:390}
t+=1100;P.push([t,'giu',' '],[t+1500,'su',' ']);const FINE=t+88500;
const W=430,H=932;
s.listen(0,async()=>{const b=await chromium.launch({args:['--use-gl=angle','--use-angle=swiftshader','--ignore-gpu-blocklist','--enable-unsafe-swiftshader','--autoplay-policy=no-user-gesture-required']});
 const c=await b.newContext({viewport:{width:W,height:H},deviceScaleFactor:1080/H,locale:'en-GB',hasTouch:true});const p=await c.newPage();p.on('pageerror',e=>console.log('ERR',e.message));
 await p.addInitScript(([P,MODO])=>{
  let sd=11;Math.random=()=>(sd=(sd*16807)%2147483647)/2147483647;Element.prototype.setPointerCapture=Element.prototype.releasePointerCapture=()=>{};navigator.vibrate=()=>true;Element.prototype.requestFullscreen=()=>Promise.resolve();
  const ev=(e,n,x,y)=>e.dispatchEvent(new PointerEvent(n,{bubbles:true,cancelable:true,pointerId:7,isPrimary:true,button:0,buttons:n==='pointerdown'?1:0,pointerType:'touch',clientX:x,clientY:y}));
  let te=null;window.__evento=([,k,q])=>{if(k==='tieni'){te=document.elementFromPoint(215,370);ev(te,'pointerdown',215,370)}else if(k==='lascia')ev(te,'pointerup',215,370);
   else{const e=document.getElementById('kb'),r=e.getBoundingClientRect(),K=JSON.parse(e.dataset.k),a=K[q]||K[q.toUpperCase()];if(!a){console.log('manca',q);return}ev(e,k==='giu'?'pointerdown':'pointerup',r.left+a[0],r.top+a[1])}};
  window.__log=[];window.__P=P.slice();const oss=now=>new MutationObserver(()=>{const v=document.getElementById('slab').dataset.state;if(__log.at(-1)?.[1]!==v)__log.push([Math.round(now()),v])}).observe(document.getElementById('slab'),{attributes:true,attributeFilter:['data-state']});
  if(MODO==='audio'){
   WebGLRenderingContext.prototype.drawArrays=()=>{};let D=null;const co=AudioNode.prototype.connect;
   const dest=ac=>D||(D=ac.createMediaStreamDestination());AudioNode.prototype.connect=function(d,...a){if(d===this.context.destination)co.call(this,dest(this.context));return co.call(this,d,...a)};
   const A=window.Audio,L=[];window.Audio=function(u){const a=new A(u);L.push(a);return a};
   window.__parti=()=>{const t0=performance.now();oss(()=>performance.now()-t0);P.forEach(e=>setTimeout(()=>__evento(e),e[0]));
    const id=setInterval(()=>{if(!D)return;L.forEach(a=>{if(!a.__s){a.__s=1;co.call(D.context.createMediaElementSource(a),D)}});if(!window.__r){__r=new MediaRecorder(D.stream,{mimeType:'audio/webm;codecs=opus',audioBitsPerSecond:256000});__pz=[];__r.ondataavailable=e=>__pz.push(e.data);__r.start(1000);window.__inizio=performance.now()-t0}},20)};
   window.__finisci=()=>new Promise(k=>{__r.onstop=async()=>{const f=new FileReader();f.onload=()=>k(f.result.split(',')[1]);f.readAsDataURL(new Blob(__pz))};__r.stop()});return}
  let off=null,fake=0,d0=0,q=[],ts=[],id=1e8,t0=0;const rn=performance.now.bind(performance),dn=Date.now,rr=requestAnimationFrame.bind(window),rs=setTimeout.bind(window),ri=setInterval.bind(window),rc=clearTimeout.bind(window);
  performance.now=()=>off?fake:rn();Date.now=()=>off?d0+fake-t0:dn();window.requestAnimationFrame=f=>off?(q.push(f),1):rr(f);
  const agg=(f,ms,rip,a)=>(ts.push({t:fake+ms,f:()=>f(...a),rip,ms,id:++id}),id);
  window.setTimeout=(f,ms,...a)=>off&&ms?agg(f,ms,0,a):rs(f,ms,...a);const iv=[];
  window.setInterval=(f,ms,...a)=>{if(off)return agg(f,ms,1,a);const o={t:0,f:()=>f(...a),rip:1,ms,id:++id};o.r=ri(o.f,ms);iv.push(o);return o.id};
  window.clearTimeout=window.clearInterval=i=>{if(i>=1e8){ts=ts.filter(x=>x.id!==i);const o=iv.find(x=>x.id===i);if(o)clearI(o)}else rc(i)};const clearI=o=>{rc(o.r);iv.splice(iv.indexOf(o),1)};
  const an=new Map();
  window.__ferma=()=>{fake=t0=rn();d0=dn();off=1;iv.forEach(o=>{rc(o.r);o.t=fake+o.ms;ts.push(o)});oss(()=>fake-t0)};
  window.__passo=(ms,E)=>{const fin=fake+ms;for(;;){const e=E[0]?t0+E[0][0]:1e18,n=ts.reduce((a,x)=>x.t<(a?a.t:1e18)?x:a,null),m=Math.min(e,n?n.t:1e18);if(m>fin)break;fake=Math.max(fake,m);if(e<=m)__evento(E.shift());else{if(n.rip)n.t+=n.ms;else ts.splice(ts.indexOf(n),1);try{n.f()}catch(x){}}}
   fake=fin;const k=q;q=[];k.forEach(f=>f(fake));
   for(const a of document.getAnimations()){const v=(an.get(a)??-ms)+ms;an.set(a,v);a.pause();const e=a.effect.getComputedTiming().endTime;if(v>=e)a.finish();else a.currentTime=v}}
 },[P,MODO]);
 await p.goto(`http://localhost:${s.address().port}/`);await p.waitForTimeout(MODO==='audio'?4000:9000);
 if(MODO==='audio'){await p.evaluate(()=>__parti());await p.waitForTimeout(FINE+300);const a=await p.evaluate(()=>__finisci());fs.writeFileSync(DIR+'/suono.webm',Buffer.from(a,'base64'));
  console.log(JSON.stringify(await p.evaluate(()=>({inizio:__inizio,log:__log}))),'fine',FINE);await b.close();return s.close()}
 await p.evaluate(()=>__ferma());const D=await c.newCDPSession(p),ms=1000/FPS,N=Math.round((+process.argv[5]||FINE)/ms),T0=Date.now();let j=0;
 for(let i=0;i<N;i++){await p.evaluate(ms=>__passo(ms,__P),ms);const r=await D.send('Page.captureScreenshot',{format:'jpeg',quality:93,clip:{x:0,y:0,width:W,height:H,scale:1080/H}});fs.writeFileSync(O+String(i).padStart(5,'0')+'.jpg',Buffer.from(r.data,'base64'))}
 console.log(N,'fotogrammi',(Date.now()-T0)/N|0,'ms l\'uno',await p.inputValue('#cry'),JSON.stringify(await p.evaluate(()=>__log)),await p.evaluate(()=>document.getElementById('slab').dataset.img));await b.close();s.close()});
