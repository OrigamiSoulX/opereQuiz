// Generato da genera_pagina.py a partire da telecomando.html: non modificare a mano.
#pragma once
#include <pgmspace.h>
static const char PAGINA_TELECOMANDO[] PROGMEM = R"pagina(<!doctype html>
<html lang="it">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#050507">
<title>S.O.S.</title>
<style>
:root{--viola:#B266FF;--testo:#ECECF1;--quieto:#9C9CAB;--linea:rgba(255,255,255,.16)}
*{box-sizing:border-box}
html,body{margin:0;background:#050507;color:var(--testo);font-family:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;-webkit-tap-highlight-color:transparent}
main{min-height:100svh;max-width:460px;margin:0 auto;padding:28px 24px calc(28px + env(safe-area-inset-bottom));display:flex;flex-direction:column;gap:22px}
.mono{font-family:ui-monospace,"SF Mono",Menlo,Consolas,monospace}
header{display:flex;justify-content:space-between;align-items:center}
.marchio{font-size:14px;letter-spacing:.35em}
.stato{font-size:12px;color:var(--quieto);display:flex;align-items:center;gap:8px}
.punto{width:7px;height:7px;border-radius:50%;background:var(--viola);animation:respiro 3s ease-in-out infinite}
@keyframes respiro{0%,100%{opacity:.25}50%{opacity:1}}
.lastra{align-self:center;width:44px;height:99px;background:#09090c;border:1px solid var(--linea);position:relative;overflow:hidden;margin:6px 0 2px}
.lastra::after{content:"";position:absolute;left:0;right:0;bottom:0;height:0;background:linear-gradient(to top,var(--viola),transparent);transition:height .4s}
.lastra.carica::after{height:30%;transition:height 1.5s}
.lastra.lancio::after{height:100%;animation:sale .8s linear infinite}
@keyframes sale{from{transform:translateY(100%)}to{transform:translateY(-100%)}}
h1{margin:0;font-size:30px;line-height:1.12;font-weight:500;letter-spacing:-.01em}
p{margin:0;font-size:16px;line-height:1.55;color:#C4C4CF}
label{display:block;font-size:13px;color:var(--quieto);margin-bottom:6px}
textarea,input[type=text],input[type=email]{width:100%;background:rgba(255,255,255,.04);border:1px solid var(--linea);color:var(--testo);font:inherit;font-size:16px;padding:12px 14px;border-radius:0}
textarea{min-height:150px;resize:vertical;line-height:1.55}
textarea:focus,input:focus{outline:1px solid var(--viola);outline-offset:0;border-color:var(--viola)}
.riga{display:flex;gap:12px}.riga>div{flex:1;min-width:0}
.conta{text-align:right;font-size:12px;color:var(--quieto);margin-top:6px}
.consenso{display:flex;gap:12px;align-items:flex-start;font-size:14px;line-height:1.45;color:#C4C4CF}
.consenso input{width:22px;height:22px;margin:0;flex:none;accent-color:#B266FF}
a{color:var(--testo)}
.lancia{position:relative;width:100%;min-height:64px;border:1px solid var(--viola);background:transparent;color:var(--testo);font:inherit;font-size:17px;font-weight:600;letter-spacing:.06em;overflow:hidden;cursor:pointer;touch-action:none;user-select:none;-webkit-user-select:none}
.lancia .riempi{position:absolute;inset:0;background:var(--viola);transform:scaleX(0);transform-origin:left}
.lancia span{position:relative}
.lancia:disabled{opacity:.35;cursor:not-allowed}
.aiuto{font-size:13px;color:var(--quieto);text-align:center;min-height:18px}
.errore{color:#FF9B8A}
.nascosto{display:none!important}
.grande{font-size:40px;letter-spacing:.08em}
.morse{font-size:24px;letter-spacing:.25em;color:var(--viola)}
.oro{border-top:1px solid var(--linea);padding-top:20px;display:flex;flex-direction:column;gap:12px}
.bottone{display:flex;align-items:center;justify-content:center;min-height:52px;border:1px solid var(--linea);color:var(--testo);text-decoration:none;font-size:15px;background:transparent;font-family:inherit;cursor:pointer;width:100%}
</style>
</head>
<body>
<main>
  <header>
    <div class="marchio mono">S.O.S.</div>
    <div class="stato mono"><span class="punto" aria-hidden="true"></span><span id="stato">il monolite ascolta</span></div>
  </header>
  <div class="lastra" id="lastra" aria-hidden="true"></div>

  <form id="modulo" novalidate>
    <div style="display:flex;flex-direction:column;gap:20px">
      <h1>Affida un messaggio al monolite.</h1>
      <p>Viaggerà per sempre nello spazio su un'onda elettromagnetica. Nessuno potrà cancellarlo.</p>
      <div>
        <label for="testo">Il tuo messaggio</label>
        <textarea id="testo" maxlength="280" required placeholder="Cosa vuoi dire all'universo?"></textarea>
        <div class="conta mono"><span id="conta">0</span> / 280</div>
      </div>
      <div class="riga">
        <div><label for="nome">Nome</label><input id="nome" type="text" autocomplete="given-name" required></div>
        <div><label for="email">Email</label><input id="email" type="email" autocomplete="email" inputmode="email" required></div>
      </div>
      <label class="consenso"><input id="consenso" type="checkbox" required><span>Acconsento all'invio del messaggio a Vito Lecci per il lancio. <a href="/privacy">Privacy</a></span></label>
      <button class="lancia" id="lancia" type="button" disabled><div class="riempi" id="riempi"></div><span id="etichetta">Tieni premuto per lanciare</span></button>
      <div class="aiuto" id="aiuto" role="status" aria-live="polite"></div>
    </div>
  </form>

  <section id="dopo" class="nascosto" aria-live="polite" style="display:flex;flex-direction:column;gap:20px">
    <div class="grande mono">S.O.S.</div>
    <div class="morse mono" aria-hidden="true">··· ––– ···</div>
    <h1 id="titoloDopo">Guarda il monolite.</h1>
    <p id="testoDopo">Il tuo messaggio sta partendo.</p>
    <div class="oro">
      <p>Vuoi lanciare anche una foto o la tua voce, con certificato di invio? Il contributo lo scegli tu.</p>
      <a class="bottone" href="https://vitolecci.it/messaggi-nello-spazio/">Chiedi a Vito</a>
      <button class="bottone" id="altro" type="button">Affida un altro messaggio</button>
    </div>
  </section>
</main>
<script>
(function(){
  var $ = function(id){ return document.getElementById(id); };
  var TEMPO_CARICA = 1500; // ms: come la carica del monolite
  var testo = $('testo'), nome = $('nome'), email = $('email'), consenso = $('consenso');
  var bottone = $('lancia'), riempi = $('riempi'), aiuto = $('aiuto'), lastra = $('lastra');
  var inizio = 0, anim = 0, inviato = false;

  function valido(){
    return testo.value.trim().length > 0 && nome.value.trim().length > 0 &&
      /.+@.+\..+/.test(email.value) && consenso.checked;
  }
  function aggiorna(){ $('conta').textContent = testo.value.length; bottone.disabled = !valido(); }
  [testo, nome, email, consenso].forEach(function(el){ el.addEventListener('input', aggiorna); el.addEventListener('change', aggiorna); });

  function frame(){
    var k = Math.min(1, (Date.now() - inizio) / TEMPO_CARICA);
    riempi.style.transform = 'scaleX(' + k + ')';
    if (k >= 1) { fine(true); return; }
    anim = requestAnimationFrame(frame);
  }
  function premi(e){
    if (bottone.disabled || inviato || inizio) return;
    if (e && e.preventDefault) e.preventDefault();
    inizio = Date.now(); aiuto.textContent = 'Carica…'; lastra.className = 'lastra carica';
    if (navigator.vibrate) navigator.vibrate(30);
    anim = requestAnimationFrame(frame);
  }
  function rilascia(){ if (inizio && !inviato) fine(false); }
  function fine(completo){
    cancelAnimationFrame(anim);
    if (!completo) {
      inizio = 0; riempi.style.transform = 'scaleX(0)'; lastra.className = 'lastra';
      aiuto.textContent = 'Tieni premuto finché la barra è piena.';
      return;
    }
    inviato = true; invia();
  }
  bottone.addEventListener('pointerdown', premi);
  ['pointerup','pointerleave','pointercancel'].forEach(function(t){ bottone.addEventListener(t, rilascia); });
  bottone.addEventListener('keydown', function(e){ if ((e.key === ' ' || e.key === 'Enter') && !e.repeat) premi(e); });
  bottone.addEventListener('keyup', function(e){ if (e.key === ' ' || e.key === 'Enter') rilascia(); });
  bottone.addEventListener('contextmenu', function(e){ e.preventDefault(); });

  function invia(){
    $('etichetta').textContent = 'Lancio…';
    var dati = JSON.stringify({ testo: testo.value.trim(), nome: nome.value.trim(), email: email.value.trim(), consenso: true });
    fetch('/api/messaggio', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: dati })
      .then(function(r){ return r.json().then(function(j){ if (!r.ok) throw new Error(j.errore || 'errore'); return j; }); })
      .then(function(j){
        $('modulo').classList.add('nascosto'); $('dopo').classList.remove('nascosto');
        $('titoloDopo').textContent = j.coda > 0 ? 'Il monolite ti ha messo in fila.' : 'Guarda il monolite.';
        $('testoDopo').textContent = j.coda > 0 ? 'Prima di te partono ' + j.coda + ' messaggi. Resta a guardare.' : 'Il tuo messaggio sta partendo.';
        if (navigator.vibrate) navigator.vibrate([120,120,120,120,120,360,360,120,360,120,360,360,120,120,120,120,120]);
        segui();
      })
      .catch(function(err){
        inviato = false; inizio = 0; riempi.style.transform = 'scaleX(0)'; lastra.className = 'lastra';
        $('etichetta').textContent = 'Tieni premuto per lanciare';
        aiuto.innerHTML = ''; var s = document.createElement('span'); s.className = 'errore';
        s.textContent = 'Il monolite non ha risposto (' + err.message + '). Riprova.'; aiuto.appendChild(s);
      });
  }

  var testiFase = { riposo: 'il monolite ascolta', carica: 'carica…', lancio: 'lancio in corso', scia: 'il segnale è partito' };
  var visto = false, timer = 0;
  function segui(){
    clearInterval(timer);
    timer = setInterval(function(){
      fetch('/api/stato').then(function(r){ return r.json(); }).then(function(s){
        $('stato').textContent = testiFase[s.fase] || s.fase;
        lastra.className = 'lastra' + (s.fase === 'carica' ? ' carica' : s.fase === 'lancio' ? ' lancio' : '');
        if (s.fase === 'lancio') visto = true;
        if (visto && s.fase === 'riposo') {
          clearInterval(timer);
          $('titoloDopo').textContent = 'Il monolite custodisce il tuo messaggio.';
          $('testoDopo').textContent = 'Partirà davvero nello spazio nella notte del lancio, dalla parabola di 2,4 metri del Parco Astronomico Sidereus.';
        }
      }).catch(function(){});
    }, 400);
  }
  $('altro').addEventListener('click', function(){
    inviato = false; inizio = 0; visto = false; testo.value = ''; riempi.style.transform = 'scaleX(0)';
    $('etichetta').textContent = 'Tieni premuto per lanciare'; aiuto.textContent = '';
    $('dopo').classList.add('nascosto'); $('modulo').classList.remove('nascosto'); aggiorna(); testo.focus();
  });
  aggiorna();
})();
</script>
</body>
</html>
)pagina";
