// Prova automatica di "S.O.S. – Don't Panic" su telefoni simulati.
//   node prova.js <cartella di uscita> [parte 1-5]   (senza la parte: tutte, una dopo l'altra)
// Avvia un piccolo server locale, apre la pagina con Chromium e controlla il percorso completo.
const { chromium, devices } = require('playwright');
const http = require('http'), fs = require('fs'), path = require('path');

const out = process.argv[2] || 'uscita', parte = process.argv[3];
const fai = n => !parte || +parte === n;
fs.mkdirSync(out, { recursive: true });
const radice = path.join(__dirname, '..');
const tipi = { '.html': 'text/html; charset=utf-8', '.woff2': 'font/woff2', '.js': 'text/javascript; charset=utf-8', '.jpg': 'image/jpeg', '.webp': 'image/webp', '.mp3': 'audio/mpeg' };
const server = http.createServer((req, res) => {
  const f = path.join(radice, req.url === '/' ? 'index.html' : path.normalize(req.url.split('?')[0]).replace(/^(\.\.[\/\\])+/, ''));
  fs.readFile(f, (err, dati) => {
    if (err) { res.writeHead(404); return res.end(); }
    res.writeHead(200, { 'Content-Type': tipi[path.extname(f)] || 'application/octet-stream' }); res.end(dati);
  });
});

let ok = 0, ko = 0;
const controlla = (cond, testo) => { cond ? ok++ : ko++; console.log(`  ${cond ? 'ok    ' : 'ERRORE'} ${testo}`); };
const scritta = (p, sel) => p.evaluate(s => { const e = document.querySelector(s); return e.dataset.t ?? e.textContent; }, sel);
const goccia = async (p, k) => { const b = await p.locator('#kb').boundingBox(), pos = JSON.parse(await p.getAttribute('#kb', 'data-k'))[k]; await p.mouse.click(b.x + pos[0], b.y + pos[1]); };
const stato = p => p.evaluate(() => document.getElementById('slab').dataset.state);
const aspetta = (p, s, ms = 60000) => p.waitForFunction(x => document.getElementById('slab').dataset.state === x, s, { timeout: ms });

// La pupilla tenuta premuta lancia il grido
const lancia = async p => { const b = await p.locator('#kb').boundingBox(), c = JSON.parse(await p.getAttribute('#kb', 'data-k'))[' ']; await p.mouse.move(b.x + c[0], b.y + c[1]); await p.mouse.down(); await p.waitForFunction(() => document.getElementById('slab').dataset.state === 'transmit', null, { timeout: 8000 }).catch(() => {}); await p.mouse.up(); };
async function apri(browser, url, opz, { senzaVibrazione = false, soglia, prima } = {}) {
  const ctx = await browser.newContext(opz);
  await ctx.addInitScript(sv => {
    window.__vib = [];
    if (sv) { try { delete Navigator.prototype.vibrate; } catch (e) {} }
    else Navigator.prototype.vibrate = function (p) { window.__vib.push(p); return true; };
  }, senzaVibrazione);
  if (prima) await ctx.addInitScript(prima);
  const page = await ctx.newPage();
  const errori = [], esterne = [];
  page.on('console', m => { if (m.type() === 'error') errori.push(m.text()); });
  page.on('pageerror', e => errori.push(String(e)));
  page.on('request', r => { if (!r.url().startsWith(url)) esterne.push(r.url()); });
  await page.goto(url);
  await page.waitForTimeout(400);
  const avviso = await page.textContent('#gateWarn');
  if (soglia) { await page.locator(soglia).first().click(); await page.waitForTimeout(300); }
  return { avviso,  ctx, page, errori, esterne };
}
async function tieniPremuto(page, ms) {
  const b = await page.locator('#slab').boundingBox();
  await page.mouse.move(b.x + b.width / 2, b.y + b.height * 0.45);
  await page.mouse.down(); await page.waitForTimeout(ms); await page.mouse.up();
}
// Registra la luce del Morse fotogramma per fotogramma
const registraLuce = page => page.evaluate(() => {
  window.__luce = []; const s = document.getElementById('slab');
  (function giro() { window.__luce.push([parseFloat(s.dataset.mt) || performance.now(), parseFloat(getComputedStyle(s).getPropertyValue('--m')) || 0]); if (s.dataset.state === 'transmit' || window.__luce.length < 30) requestAnimationFrame(giro); })();
});
function lampi(luce) {
  const salite = []; let su = false, max = 0;
  for (const [t, m] of luce) { max = Math.max(max, m); if (!su && m > 0.5) { su = true; salite.push(t); } else if (su && m < 0.2) su = false; }
  let minimo = Infinity; for (let i = 1; i < salite.length; i++) minimo = Math.min(minimo, salite[i] - salite[i - 1]);
  let salto = 0; for (let i = 1; i < luce.length; i++) { const dt = luce[i][0] - luce[i - 1][0]; if (dt > 4 && dt < 60) salto = Math.max(salto, Math.abs(luce[i][1] - luce[i - 1][1]) / dt); }
  return { quanti: salite.length, minimo, max, salto };
}

(async () => {
  await new Promise(r => server.listen(0, r));
  const url = `http://localhost:${server.address().port}/`;
  const browser = await chromium.launch({ args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist'] });
  const campo = p => p.evaluate(() => parseFloat(document.getElementById('slab').dataset.field));

  let t, p;
  if (fai(1)) {
  console.log('1. Telefono Android, in italiano');
  const video = { dir: out, size: { width: 412, height: 915 } };
  t = await apri(browser, url, { ...devices['Pixel 7'], locale: 'it-IT', recordVideo: video });
  p = t.page;
  controlla(await p.evaluate(() => +document.getElementById('slab').dataset.bolle >= 100 && +document.getElementById('slab').dataset.universi >= 8), 'la schiuma riempie lo schermo: almeno cento bolle, con universi diversi dentro');
  controlla(await p.evaluate(() => { const [bx, by, br] = document.getElementById('slab').dataset.avviso.split(',').map(Number), b = { x: bx, y: by, r: br }, S = document.getElementById('slab').getBoundingClientRect(), q = document.getElementById('gateWarn').getBoundingClientRect(); const x = S.left + (b.x + .5) * S.width, y = S.top + S.height / 2 + b.y * S.width, m = Math.max(...[q.left + 20, q.right - 20].flatMap(X => [q.top, q.bottom].map(Y => Math.hypot(X - x, Y - y)))); return m <= b.r * S.width; }), 'l\'avviso sulla luce sta tutto dentro la sua bolla vuota');
  controlla(t.avviso.includes('fotosensibile') && await p.isVisible('#gateWarn') && await p.locator('#gate button').count() === 1, 'all\'apertura c\'è solo l\'avviso sulla luce: niente da accettare, solo la versione calma da scegliere');
  controlla(await p.evaluate(async () => { await document.fonts.ready; const c = document.createElement('canvas').getContext('2d'); await document.fonts.load('40px "SOS Onda"'); c.font = '40px "SOS Onda"'; return c.measureText('universo').width === c.measureText('u').width && c.measureText('sos sos').width > c.measureText('sos').width; }), 'il font SOS Onda è caricato: una parola intera diventa un segno solo');
  controlla(await stato(p) === 'idle', 'si apre nero, a riposo');
  controlla((await scritta(p, '#hintMain')) === 'Tieni premuto', 'invito in italiano');
  controlla((await p.textContent('#note')).includes('Prototipo'), 'la riga in basso dice "Prototipo"');
  controlla(await p.evaluate(() => document.getElementById('slab').dataset.gl) === '1', 'il 3D (WebGL) si avvia');
  await p.waitForFunction(() => document.getElementById('slab').dataset.stars !== '0', null, { timeout: 15000 });
  controlla(await p.evaluate(() => document.getElementById('slab').dataset.stars) === '109400', 'caricate 109.400 stelle vere dal catalogo');
  await p.waitForFunction(() => document.getElementById('slab').dataset.corpi === '1', null, { timeout: 8000 }).catch(() => {});
  controlla(await p.evaluate(() => { const d = document.getElementById('slab').dataset; return d.corpi === '1' && !d.waveErr && !d.dustErr && !d.matErr && !d.kbErr && !d.foamErr && !d.corpiErr; }), 'schiuma, bolla, polvere, pianeti e buco nero: tutti i programmi grafici partono');
  await p.waitForTimeout(1200);
  await p.screenshot({ path: path.join(out, '1-riposo.png') });
  await tieniPremuto(p, 200);
  controlla(await stato(p) === 'idle', 'un tocco breve non sveglia il monolite (parte un\'onda)');
  await p.waitForTimeout(1600);
  const b = await p.locator('#slab').boundingBox();
  await p.mouse.move(b.x + b.width / 2, b.y + b.height * 0.45); await p.mouse.down(); await p.waitForTimeout(900);
  await p.screenshot({ path: path.join(out, '2-premuto.png') });
  await p.waitForTimeout(500); await p.mouse.up();
  controlla(await stato(p) === 'compose', 'tenendo premuto 1,2 secondi il monolite si sveglia');
  const vib1 = await p.evaluate(() => window.__vib);
  controlla(vib1.some(v => Array.isArray(v) && v.length > 10), 'il telefono vibra a battiti mentre tieni premuto');
  controlla(await p.getAttribute('#cry', 'inputmode') === 'none' && await p.isVisible('#kb'), 'compare la nostra tastiera, il buco nero; quella del telefono resta chiusa');
  controlla(!await p.isVisible('#lang') && !await p.isVisible('#info') && !await p.isVisible('#gate') && await p.evaluate(() => !document.getElementById('cry').placeholder && !document.getElementById('dec').textContent), 'mentre si scrive, sopra non c\'è scritto nulla');
  { const b = await p.locator('#kb').boundingBox(), c = JSON.parse(await p.getAttribute('#kb', 'data-k'))[' ']; await p.mouse.move(b.x + c[0], b.y + c[1]); await p.mouse.down(); await p.waitForTimeout(1500); await p.mouse.up(); }
  controlla(await stato(p) === 'compose' && await p.inputValue('#cry') === '', 'senza testo la pupilla tenuta premuta non lancia nulla');
  for (const k of ['c', 'i', 'a', 'o', ' ', 'u', 'n', 'i', 'v', 'e', 'r', 's', 'o']) await goccia(p, k);
  controlla((await p.inputValue('#cry')) === 'Ciao universo', `toccando le lettere intorno al buco nero compare il testo, con la maiuscola iniziale (${await p.inputValue('#cry')})`);
  const inSegni = await p.evaluate(() => document.querySelectorAll('#dec .x').length); await p.waitForTimeout(1200);
  controlla(await p.evaluate(() => { const v = document.getElementById('cry').value.replace(/\s/g, ''), l = [...document.querySelectorAll('#dec .l')]; return document.fonts.check('25px "SOS Stelle"') && document.fonts.check('25px "SOS Luci"') && l.length === v.length && +document.getElementById('slab').dataset.nodi > 2000 && new Set(l.map(e => getComputedStyle(e).color)).size > 4; }), 'ogni lettera scritta è una costellazione del suo colore, sopra una ragnatela di migliaia di punti');
  controlla(inSegni > 0 && await p.evaluate(() => !document.querySelector('#dec .x') && document.getElementById('dec').textContent === document.getElementById('cry').value), `ogni lettera nasce nella lingua aliena e poi si decifra (${inSegni} ancora in segni)`);
  controlla(await p.evaluate(() => +document.getElementById('slab').dataset.note > 3), 'mentre le immagini si caricano suona la melodia');
  await goccia(p, '⌫');
  controlla((await p.inputValue('#cry')) === 'Ciao univers', 'la freccia cancella una lettera');
  await p.waitForTimeout(400);
  const proposte = JSON.parse(await p.getAttribute('#kb', 'data-sug'));
  controlla(proposte.length > 0 && proposte[0].startsWith('univers'), `la tastiera propone le parole (${proposte.join(', ')})`);
  await goccia(p, 's0');
  controlla((await p.inputValue('#cry')) === 'Ciao ' + proposte[0] + ' ', `toccando una proposta la parola si completa (${await p.inputValue('#cry')})`);
  await p.waitForTimeout(500);
  await p.screenshot({ path: path.join(out, '3a-tastiera.png') });
  await p.fill('#cry', 'x'.repeat(200));
  controlla((await p.inputValue('#cry')).length === 140, 'il grido si ferma a 140 caratteri');
  const posto = await p.evaluate(() => { const s = document.getElementById('slab').getBoundingClientRect(), k = document.getElementById('kb').getBoundingClientRect(), c = document.getElementById('cry').getBoundingClientRect(), e = JSON.parse(document.getElementById('kb').dataset.k)[' ']; return { dx: Math.abs(k.left + e[0] - s.left - s.width / 2), dy: Math.abs(k.top + e[1] - s.top - s.height / 2), spazio: k.top - c.bottom }; });
  controlla(posto.dx < 2 && posto.dy < 2, 'il buco nero è al centro esatto, dove si aprono le immagini');
  controlla(posto.spazio >= 0, 'anche un grido di 140 caratteri resta sopra la tastiera');
  const grido = 'C\'è qualcuno? Qui va tutto bene, ma non del tutto.';
  await p.fill('#cry', grido);
  const nb = Buffer.byteLength(grido, 'utf8');
  await p.waitForTimeout(1200);
  await p.screenshot({ path: path.join(out, '3-scrivi.png') });
  await p.evaluate(() => { window.__vib = []; });
  await lancia(p);
  await registraLuce(p);
  await p.waitForFunction(() => document.getElementById('slab').dataset.img > 25 && parseFloat(getComputedStyle(document.getElementById('slab')).getPropertyValue('--m')) > .97, null, { timeout: 60000 });
  await p.screenshot({ path: path.join(out, '4-fiamma.png') });
  await p.waitForFunction(() => parseFloat(getComputedStyle(document.getElementById('slab')).getPropertyValue('--m')) < .03, null, { timeout: 8000 });
  await p.screenshot({ path: path.join(out, '4b-buio.png') });
  await aspetta(p, 'journey');
  const viste = await p.evaluate(() => +document.getElementById('slab').dataset.img);
  controlla(viste >= 120, `le immagini corrono: ${viste} diverse in un solo grido`);
  const lampiZona = await p.evaluate(() => parseFloat(document.getElementById('slab').dataset.lampi));
  controlla(lampiZona < .15, `prima di trasmettere l'opera misura i propri tagli: zona oltre 3 lampi al secondo ${(lampiZona * 100).toFixed(0)}% (limite 25%)`);
  const l = lampi(await p.evaluate(() => window.__luce));
  controlla(l.quanti === 27, `la luce fa 27 impulsi: S.O.S. tre volte (${l.quanti})`);
  controlla(l.minimo >= 334, `mai 3 lampi al secondo: tra due lampi passano almeno ${Math.round(l.minimo)} ms (${(1000 / l.minimo).toFixed(1)} al secondo)`);
  controlla(l.salto <= 1 / 60, `la luce sale e scende morbida: per accendersi del tutto impiega almeno ${Math.round(1 / l.salto)} ms`);
  const morse = (await p.evaluate(() => window.__vib)).find(v => Array.isArray(v) && v.length === 53);
  controlla(!!morse && morse.filter((_, i) => i % 2 === 0).join() === Array(3).fill('250,250,250,750,750,750,250,250,250').join(), 'la vibrazione è S.O.S. in Morse, tre volte');
  const c0 = await campo(p);
  await p.waitForTimeout(1400);
  await p.screenshot({ path: path.join(out, '5-luna.png') });
  const kmDi = () => p.evaluate(() => parseInt(document.getElementById('slab').dataset.km, 10));
  const km1 = await kmDi(); await p.waitForTimeout(1000); const km2 = await kmDi();
  controlla(km2 - km1 > 200000 && km2 - km1 < 400000, `accanto al centro, i km del grido salgono di circa 299.792 al secondo (${km1} → ${km2})`);
  controlla((await scritta(p, '#poemLine')).startsWith('Lo sguardo corre') && await p.evaluate(() => document.getElementById('poemLine').classList.contains('show')), 'la prima frase compare al centro');
  const anno = new Date(Date.now() + 4.2465 * 365.25 * 864e5).getFullYear(), anno2 = new Date(Date.now() + 2 * 4.2465 * 365.25 * 864e5).getFullYear();
  await p.waitForTimeout(3600); await p.screenshot({ path: path.join(out, '6-sistema-solare.png') });
  await p.waitForTimeout(2600);
  controlla((await scritta(p, '#poemLine')).includes(String(anno)), `seconda frase: anno in cui sarà lontano quanto Proxima, ${anno}`);
  await p.screenshot({ path: path.join(out, '7-vuoto.png') });
  // La terza frase arriva 6 s dopo la seconda: la aspetto, invece di contare sul tempo degli scatti
  await p.waitForTimeout(3600);
  await p.waitForFunction(y => (document.getElementById('poemLine').dataset.t || '').includes(y), String(anno2), { timeout: 5000 }).catch(() => {});
  controlla((await scritta(p, '#poemLine')).includes(String(anno2)), `terza frase: anno minimo per una risposta, ${anno2}`);
  await p.screenshot({ path: path.join(out, '8-stelle-vicine.png') });
  await aspetta(p, 'readout', 28000);
  const c1 = await campo(p);
  controlla(c0 < -7 && c1 > 8, `lo sguardo si allontana da pochi secondi luce alla ragnatela cosmica (${(10 ** c0 * 3.26156 * 31557600).toFixed(1)} secondi luce → ${Math.round(10 ** c1 * 3.26156 / 1e6)} milioni di anni luce)`);
  controlla(await p.evaluate(() => document.getElementById('slab').dataset.galassie) === '44782', 'la ragnatela è fatta di 44.782 galassie vere (2MASS e Sloan)');
  await p.waitForTimeout(2000);
  controlla((await scritta(p, '#poemBig')) === '0,4% – 47%' && (await scritta(p, '#poemLine')).includes('nella galassia'), 'le possibilità, prima frase: che nella galassia ci sia qualcun altro, tra 0,4% e 47%');
  await p.screenshot({ path: path.join(out, '9-possibilita.png') });
  await p.waitForTimeout(4600);
  controlla((await scritta(p, '#poemBig')) === 'quasi 0' && (await scritta(p, '#poemLine')).includes('nessuno può dire zero'), 'seconda frase: che senta proprio te, quasi 0');
  await p.screenshot({ path: path.join(out, '9b-quasi-zero.png') });
  await p.waitForFunction(() => document.getElementById('poemBig').textContent === "DON'T PANIC", null, { timeout: 9000 });
  controlla(!(await p.evaluate(() => document.getElementById('poemLine').classList.contains('show'))), 'il titolo arriva da solo, senza sottotitolo');
  controlla((await scritta(p, '#poemBig')) === "DON'T PANIC" && await p.evaluate(() => document.getElementById('poemBig').classList.contains('show')), 'alla fine, al centro, DON\'T PANIC');
  await p.screenshot({ path: path.join(out, '10-dont-panic.png') });
  await p.waitForFunction(() => document.getElementById('poemBig').textContent !== "DON'T PANIC", null, { timeout: 9000 }).catch(() => {}); await p.waitForTimeout(700);
  controlla((await scritta(p, '#poemBig')) === 'NIENTE PANICO', `il titolo cambia lingua da solo, senza sottotitolo (${await scritta(p, '#poemBig')})`);
  await p.waitForTimeout(19500);
  controlla(await p.evaluate(() => !document.getElementById('poemBig').classList.contains('show') && !document.getElementById('poemLine').classList.contains('show')), 'poi le frasi svaniscono e resta solo il cielo');
  await p.screenshot({ path: path.join(out, '10b-solo-cielo.png') });
  await p.click('#badge'); await p.waitForTimeout(500);
  controlla(await p.isVisible('#cert') && await p.evaluate(() => document.getElementById('certImg').naturalWidth) === 1080, 'l\'attestato compare sullo schermo: si può tenere premuto o fotografare');
  await p.screenshot({ path: path.join(out, '11-attestato.png') });
  const [scarico] = await Promise.all([p.waitForEvent('download', { timeout: 8000 }), p.click('#certSave')]);
  await scarico.saveAs(path.join(out, 'attestato.png'));
  controlla(fs.statSync(path.join(out, 'attestato.png')).size > 20000 && await p.evaluate(() => document.getElementById('slab').dataset.badge) === String(nb), '"Salva" consegna l\'immagine, con un arco per ogni byte del grido');
  await p.click('#certClose');
  await p.click('#again'); await aspetta(p, 'idle', 4000);
  controlla(await stato(p) === 'idle', '"Un altro grido" riporta al monolite, con la transizione a goccia');
  await p.reload(); await p.waitForTimeout(900);
  controlla(await p.evaluate(() => JSON.parse(localStorage.getItem('sos-proto-v1')).length === 1), 'dopo aver ricaricato la pagina il grido c\'è ancora');
  await p.click('#lang');
  controlla((await scritta(p, '#hintMain')) === 'Press and hold' && (await p.textContent('#note')).includes('Prototype'), 'il pulsante EN cambia tutti i testi in inglese');
  await p.click('#info');
  controlla(await p.isVisible('#about') && (await p.textContent('#aboutBody')).includes('prototype'), 'la scheda informazioni spiega che è un prototipo');
  await p.click('#closeAbout');
  controlla(t.errori.length === 0, `nessun errore nella pagina ${t.errori.join(' | ')}`);
  controlla(t.esterne.length === 0, `nessuna risorsa esterna: la pagina funziona da sola ${t.esterne.join(' ')}`);
  await t.ctx.close();

  }
  if (fai(2)) {
  console.log('2. iPhone simulato: niente vibrazione, lingua inglese, schermo piccolo');
  t = await apri(browser, url, { ...devices['iPhone SE'], locale: 'en-GB' }, { senzaVibrazione: true }); p = t.page;
  controlla((await scritta(p, '#hintMain')) === 'Press and hold', 'su un telefono non italiano parte in inglese');
  await tieniPremuto(p, 1400);
  controlla(await stato(p) === 'compose', 'senza vibrazione il gesto funziona lo stesso');
  await p.fill('#cry', 'Is anybody out there? '.repeat(7).slice(0, 140));
  await p.screenshot({ path: path.join(out, '12-iphone-scrivi-en.png') });
  await lancia(p); await aspetta(p, 'readout', 90000); await p.waitForTimeout(3000);
  const dentro = await p.evaluate(() => {
    const s = document.getElementById('slab').getBoundingClientRect(), n = document.getElementById('note').getBoundingClientRect();
    const r = [...document.querySelectorAll('#poem > *, #after > *')].map(e => e.getBoundingClientRect());
    return r.every(x => x.left >= s.left - 1 && x.right <= s.right + 1 && x.bottom <= n.top + 2);
  });
  controlla(dentro, 'su uno schermo piccolo (320 × 568) frasi e comandi stanno dentro lo schermo');
  await p.screenshot({ path: path.join(out, '13-iphone-piccolo-en.png') });
  controlla(t.errori.length === 0, `nessun errore nella pagina ${t.errori.join(' | ')}`);
  await t.ctx.close();

  }
  if (fai(3)) {
    // Il colore, in una pagina sua: ogni scatto ferma la pagina e disturberebbe impulsi e frasi. Alcune foto sono in bianco e nero per davvero:
    // su due versioni circa la metà dei momenti supera 0.25, quindi si guarda tutta la trasmissione e ne servono almeno tre
    const p = (await apri(browser, url, { ...devices['Pixel 7'], deviceScaleFactor: 1, locale: 'it-IT' })).page;
    await p.waitForTimeout(600); await tieniPremuto(p, 1500); await p.waitForTimeout(900); await p.fill('#cry', 'Ciao universo'); await lancia(p);
    const S = []; await p.waitForFunction(() => document.getElementById('slab').dataset.img > 5, null, { timeout: 60000 });
    while (await p.getAttribute('#slab', 'data-state') === 'transmit') {
      const foto = (await p.screenshot()).toString('base64');
      const v = await p.evaluate(async b64 => { const im = new Image(); im.src = 'data:image/png;base64,' + b64; await im.decode(); const c = document.createElement('canvas'); c.width = c.height = 24; const x = c.getContext('2d'); x.drawImage(im, 0, 0, 24, 24); const d = x.getImageData(0, 0, 24, 24).data; let s = 0, l = 0; for (let i = 0; i < d.length; i += 4) { const mx = Math.max(d[i], d[i + 1], d[i + 2]), mn = Math.min(d[i], d[i + 1], d[i + 2]); s += mx ? (mx - mn) / mx : 0; l += mx; } return l / 576 > 90 ? s / 576 : null; }, foto);
      if (v !== null) S.push(v); await p.waitForTimeout(250);
    }
    const colorati = S.filter(v => v > .25).length;
    controlla(colorati >= 3, `la trasmissione è a colori, non in bianco e nero (${colorati} momenti su ${S.length} con saturazione sopra 0.25)`);
    await p.context().close();
  }
  if (fai(3)) {
  console.log('3. "Riduci movimento" attivo');
  t = await apri(browser, url, { ...devices['Pixel 7'], locale: 'it-IT', reducedMotion: 'reduce' }); p = t.page;
  await tieniPremuto(p, 1400);
  await p.fill('#cry', 'Piano, per favore.');
  await lancia(p); await registraLuce(p); await aspetta(p, 'journey');
  const lc = lampi(await p.evaluate(() => window.__luce));
  controlla(lc.quanti <= 1 && lc.max <= 0.51, `la luce non lampeggia: si accende una volta sola, piano (impulsi ${lc.quanti}, massimo ${lc.max.toFixed(2)})`);
  controlla(await campo(p) > 2.4, 'lo sguardo non vola: il cielo intero compare subito');
  await aspetta(p, 'readout', 12000); await p.waitForTimeout(1200);
  controlla(await p.evaluate(() => document.getElementById('poemBig').classList.contains('show')), 'le frasi compaiono lo stesso, senza animazioni');
  await t.ctx.close();

  }
  if (fai(4)) {
  console.log('4. Tastiera');
  t = await apri(browser, url, { viewport: { width: 1280, height: 800 }, locale: 'it-IT' }); p = t.page;
  await p.focus('#slab'); await p.keyboard.press('Enter');
  controlla(await stato(p) === 'compose', 'con Invio il monolite si sveglia anche senza toccare');
  await p.waitForTimeout(800);
  await p.screenshot({ path: path.join(out, '14-computer.png') });
  await p.keyboard.type('Ciao'); await p.waitForTimeout(200);
  controlla((await p.inputValue('#cry')) === 'Ciao', 'con una tastiera fisica si scrive lo stesso');
  for (let i = 0; i < 4; i++) await goccia(p, '⌫');
  await goccia(p, '⌫'); await aspetta(p, 'idle', 4000);
  controlla(await stato(p) === 'idle', 'cancellando oltre il vuoto si torna al monolite');
  await t.ctx.close();

  }
  if (fai(5)) {
  console.log('5. Torcia (finta: registra gli ordini) e versione calma');
  const finta = () => {
    window.__torcia = []; window.__fermata = 0;
    MediaDevices.prototype.getSupportedConstraints = () => ({ torch: true });
    MediaDevices.prototype.getUserMedia = async () => { const tr = { getCapabilities: () => ({ torch: true }), applyConstraints: async c => { window.__torcia.push([performance.now(), c.advanced[0].torch]); }, stop: () => { window.__fermata++; } }; return { getVideoTracks: () => [tr] }; };
  };
  t = await apri(browser, url, { ...devices['Pixel 7'], locale: 'it-IT' }, { prima: finta }); p = t.page;
  controlla(await scritta(p, '#torch') === 'Torcia: sì', 'la torcia è già scelta appena si apre la pagina'); await p.waitForTimeout(2200);
  controlla(await p.evaluate(() => window.__torcia.length >= 2 && window.__torcia[0][1] === true), 'il browser chiede il permesso da solo, senza toccare niente, e la torcia si accende un istante');
  controlla(await scritta(p, '#torch') === 'Torcia: sì' && await p.evaluate(() => window.__fermata) === 1, 'la torcia resta scelta; la fotocamera intanto è spenta');
  await tieniPremuto(p, 1400); await p.fill('#cry', 'Luce'); await p.evaluate(() => { window.__torcia = []; }); await lancia(p); await aspetta(p, 'journey');
  const tor = await p.evaluate(() => window.__torcia), acc = tor.filter(x => x[1]);
  controlla(acc.length === 27, `la torcia fa i 27 impulsi di S.O.S. (${acc.length})`);
  controlla(Math.min(...acc.slice(1).map((x, i) => x[0] - acc[i][0])) > 334, 'anche la torcia resta sotto i 3 lampi al secondo');
  controlla(!tor[tor.length - 1][1] && await p.evaluate(() => window.__fermata) === 2, 'alla fine la torcia è spenta e la fotocamera chiusa');
  controlla(t.errori.length === 0, `nessun errore nella pagina ${t.errori.join(' | ')}`);
  await t.ctx.close();
  t = await apri(browser, url, { ...devices['Pixel 7'], locale: 'it-IT' }, { soglia: '#gateCalm' }); p = t.page;
  await tieniPremuto(p, 1400); await p.fill('#cry', 'Piano'); await lancia(p); await registraLuce(p); await aspetta(p, 'journey');
  const lq = lampi(await p.evaluate(() => window.__luce));
  controlla(lq.quanti <= 1 && lq.max <= 0.51 && !await p.getAttribute('#slab', 'data-img'), 'la versione calma: una luce sola, niente lampi, niente immagini veloci');
  await t.ctx.close();

  }

  await browser.close(); server.close();
  console.log(`\nRisultato: ${ok} controlli superati, ${ko} falliti`);
  process.exit(ko ? 1 : 0);
})();
