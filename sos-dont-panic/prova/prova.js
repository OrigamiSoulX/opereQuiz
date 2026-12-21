// Prova automatica di "S.O.S. – Don't Panic" su telefoni simulati.
//   node prova.js <cartella di uscita>
// Avvia un piccolo server locale, apre la pagina con Chromium e controlla il percorso completo.
const { chromium, devices } = require('playwright');
const http = require('http'), fs = require('fs'), path = require('path');

const out = process.argv[2] || 'uscita';
fs.mkdirSync(out, { recursive: true });
const radice = path.join(__dirname, '..');
const tipi = { '.html': 'text/html; charset=utf-8', '.woff2': 'font/woff2' };
const server = http.createServer((req, res) => {
  const f = path.join(radice, req.url === '/' ? 'index.html' : path.normalize(req.url.split('?')[0]).replace(/^(\.\.[\/\\])+/, ''));
  fs.readFile(f, (err, dati) => {
    if (err) { res.writeHead(404); return res.end(); }
    res.writeHead(200, { 'Content-Type': tipi[path.extname(f)] || 'application/octet-stream' }); res.end(dati);
  });
});

let ok = 0, ko = 0;
const controlla = (cond, testo) => { cond ? ok++ : ko++; console.log(`  ${cond ? 'ok    ' : 'ERRORE'} ${testo}`); };
const stato = p => p.evaluate(() => document.getElementById('slab').dataset.state);
const aspetta = (p, s, ms = 15000) => p.waitForFunction(x => document.getElementById('slab').dataset.state === x, s, { timeout: ms });

async function apri(browser, url, opz, { senzaVibrazione = false } = {}) {
  const ctx = await browser.newContext(opz);
  await ctx.addInitScript(sv => {
    window.__vib = [];
    if (sv) { try { delete Navigator.prototype.vibrate; } catch (e) {} }
    else Navigator.prototype.vibrate = function (p) { window.__vib.push(p); return true; };
  }, senzaVibrazione);
  const page = await ctx.newPage();
  const errori = [], esterne = [];
  page.on('console', m => { if (m.type() === 'error') errori.push(m.text()); });
  page.on('pageerror', e => errori.push(String(e)));
  page.on('request', r => { if (!r.url().startsWith(url)) esterne.push(r.url()); });
  await page.goto(url);
  await page.waitForTimeout(400);
  return { ctx, page, errori, esterne };
}
async function tieniPremuto(page, ms) {
  const b = await page.locator('#slab').boundingBox();
  await page.mouse.move(b.x + b.width / 2, b.y + b.height * 0.45);
  await page.mouse.down(); await page.waitForTimeout(ms); await page.mouse.up();
}
// Registra la luce del Morse fotogramma per fotogramma
const registraLuce = page => page.evaluate(() => {
  window.__luce = []; const s = document.getElementById('slab');
  (function giro() { window.__luce.push([performance.now(), parseFloat(getComputedStyle(s).getPropertyValue('--m')) || 0]); if (s.dataset.state === 'transmit' || window.__luce.length < 30) requestAnimationFrame(giro); })();
});
function lampi(luce) {
  const salite = []; let su = false, max = 0;
  for (const [t, m] of luce) { max = Math.max(max, m); if (!su && m > 0.5) { su = true; salite.push(t); } else if (su && m < 0.2) su = false; }
  let minimo = Infinity; for (let i = 1; i < salite.length; i++) minimo = Math.min(minimo, salite[i] - salite[i - 1]);
  let salto = 0; for (let i = 1; i < luce.length; i++) if (luce[i][0] - luce[i - 1][0] < 40) salto = Math.max(salto, Math.abs(luce[i][1] - luce[i - 1][1]));
  return { quanti: salite.length, minimo, max, salto };
}

(async () => {
  await new Promise(r => server.listen(0, r));
  const url = `http://localhost:${server.address().port}/`;
  const browser = await chromium.launch();

  console.log('1. Telefono Android, in italiano');
  const video = { dir: out, size: { width: 412, height: 915 } };
  let t = await apri(browser, url, { ...devices['Pixel 7'], locale: 'it-IT', recordVideo: video });
  let p = t.page;
  controlla(await stato(p) === 'idle', 'si apre nero, a riposo');
  controlla((await p.textContent('#hintMain')) === 'Tieni premuto il monolite', 'invito in italiano');
  controlla((await p.textContent('#note')).includes('Prototipo'), 'la riga in basso dice "Prototipo"');
  await p.screenshot({ path: path.join(out, '1-riposo.png') });
  await tieniPremuto(p, 250);
  controlla(await stato(p) === 'idle', 'un tocco breve non sveglia il monolite');
  const b = await p.locator('#slab').boundingBox();
  await p.mouse.move(b.x + b.width / 2, b.y + b.height * 0.45); await p.mouse.down(); await p.waitForTimeout(800);
  await p.screenshot({ path: path.join(out, '2-premuto.png') });
  await p.waitForTimeout(600); await p.mouse.up();
  controlla(await stato(p) === 'compose', 'tenendo premuto 1,2 secondi il monolite si sveglia');
  const vib1 = await p.evaluate(() => window.__vib);
  controlla(vib1.length >= 2 && Array.isArray(vib1[0]) && vib1[0].length > 10, 'il telefono vibra a battiti mentre tieni premuto');
  controlla(await p.isDisabled('#send'), 'senza testo il pulsante Trasmetti è spento');
  await p.fill('#cry', 'x'.repeat(200));
  controlla((await p.inputValue('#cry')).length === 140, 'il grido si ferma a 140 caratteri');
  const grido = 'C\'è qualcuno? Qui va tutto bene, ma non del tutto.';
  await p.fill('#cry', grido);
  const nb = Buffer.byteLength(grido, 'utf8');
  controlla((await p.textContent('#meta')) === `${grido.length} caratteri · ${nb} byte · ${nb * 8} bit`, `il grido diventa dato: ${grido.length} caratteri, ${nb} byte, ${nb * 8} bit`);
  controlla((await p.textContent('#hex')) === [...Buffer.from(grido, 'utf8')].map(v => v.toString(16).toUpperCase().padStart(2, '0')).join(' '), 'sotto compaiono i byte del testo in esadecimale');
  await p.screenshot({ path: path.join(out, '3-scrivi.png') });
  await p.evaluate(() => { window.__vib = []; });
  await p.click('#send');
  await registraLuce(p);
  await p.waitForTimeout(2600);
  await p.screenshot({ path: path.join(out, '4-morse.png') });
  await aspetta(p, 'readout');
  await p.waitForTimeout(1500);
  await p.screenshot({ path: path.join(out, '5-parte.png') });
  const l = lampi(await p.evaluate(() => window.__luce));
  controlla(l.quanti === 9, `la luce fa 9 impulsi: S.O.S. (${l.quanti})`);
  controlla(l.minimo >= 334, `mai 3 lampi al secondo: tra due lampi passano almeno ${Math.round(l.minimo)} ms (${(1000 / l.minimo).toFixed(1)} al secondo)`);
  controlla(l.salto < 0.5, `la luce sale e scende morbida (salto massimo tra due fotogrammi ${l.salto.toFixed(2)})`);
  const morse = (await p.evaluate(() => window.__vib)).find(v => Array.isArray(v) && v.length === 17);
  controlla(!!morse && morse.filter((_, i) => i % 2 === 0).join() === '220,220,220,660,660,660,220,220,220', 'la vibrazione è S.O.S. in Morse');
  const km1 = await p.textContent('#kmN'); await p.waitForTimeout(1000); const km2 = await p.textContent('#kmN');
  const num = s => parseInt(s.replace(/\D/g, ''), 10);
  controlla(num(km2) - num(km1) > 250000 && num(km2) - num(km1) < 350000, `il contatore sale di circa 299.792 km al secondo (${km1} → ${km2})`);
  controlla(/^T\+ 00:00:\d\d · 0,0\d{3} UA$/.test(await p.textContent('#tele')), `telemetria: tempo dal lancio e distanza in unità astronomiche (${await p.textContent('#tele')})`);
  const anno = new Date(Date.now() + 4.2465 * 365.25 * 864e5).getFullYear(), anno2 = new Date(Date.now() + 2 * 4.2465 * 365.25 * 864e5).getFullYear();
  controlla((await p.textContent('#eta')).includes(String(anno)), `anno di arrivo alla distanza di Proxima: ${anno}`);
  controlla((await p.textContent('#eta')).includes(String(anno2)), `anno minimo per una risposta: ${anno2}`);
  await p.waitForTimeout(7000);
  controlla(await p.evaluate(() => getComputedStyle(document.querySelector('#dp').parentElement).opacity === '1'), 'alla fine compare DON\'T PANIC');
  await p.screenshot({ path: path.join(out, '6-dont-panic.png') });
  // Tocco su Sirio: ascensione retta 6,752 ore, 8,601 anni luce
  const sb = await p.locator('#slab').boundingBox(), cima = Math.max(sb.height * .13, 80), fondo = sb.height * .6, yB1 = cima + (fondo - cima) * .5;
  await p.mouse.click(sb.x + sb.width * (.06 + (1 - 6.752 / 24) * .88), sb.y + yB1 - (8.601 - 1) / 12 * (yB1 - cima));
  controlla(await p.evaluate(() => document.getElementById('slab').dataset.sel) === 'Sirius', 'toccando una stella la mira si sposta su di lei (Sirio)');
  await p.waitForTimeout(200);
  await p.screenshot({ path: path.join(out, '7-mira-sirio.png') });
  await p.click('#again');
  controlla(await stato(p) === 'idle', '"Un altro grido" riporta al monolite');
  await p.reload(); await p.waitForTimeout(400);
  controlla(await p.evaluate(() => JSON.parse(localStorage.getItem('sos-proto-v1')).length === 1), 'dopo aver ricaricato la pagina la stella c\'è ancora');
  await p.click('#lang');
  controlla((await p.textContent('#hintMain')) === 'Press and hold the monolith' && (await p.textContent('#note')).includes('Prototype'), 'il pulsante EN cambia tutti i testi in inglese');
  await p.click('#info');
  controlla(await p.isVisible('#about') && (await p.textContent('#aboutBody')).includes('prototype'), 'la scheda informazioni spiega che è un prototipo');
  await p.screenshot({ path: path.join(out, '8-informazioni-en.png') });
  await p.click('#closeAbout');
  controlla(t.errori.length === 0, `nessun errore nella pagina ${t.errori.join(' | ')}`);
  controlla(t.esterne.length === 0, `nessuna risorsa esterna: la pagina funziona da sola ${t.esterne.join(' ')}`);
  await t.ctx.close();

  console.log('2. iPhone simulato: niente vibrazione, lingua inglese, schermo piccolo');
  t = await apri(browser, url, { ...devices['iPhone SE'], locale: 'en-GB' }, { senzaVibrazione: true }); p = t.page;
  controlla((await p.textContent('#hintMain')) === 'Press and hold the monolith', 'su un telefono non italiano parte in inglese');
  await tieniPremuto(p, 1400);
  controlla(await stato(p) === 'compose', 'senza vibrazione il gesto funziona lo stesso');
  await p.fill('#cry', 'Is anybody out there? '.repeat(7).slice(0, 140));
  await p.click('#send'); await aspetta(p, 'readout'); await p.waitForTimeout(7000);
  const dentro = await p.evaluate(() => {
    const s = document.getElementById('slab').getBoundingClientRect(), n = document.getElementById('note').getBoundingClientRect();
    const r = [...document.querySelectorAll('#readout > *')].map(e => e.getBoundingClientRect());
    return { fuori: r.some(x => x.top < s.top + 60 || x.bottom > n.top + 1 || x.right > s.right), sovrapposti: r.some((x, i) => i && x.top < r[i - 1].bottom - 1) };
  });
  controlla(!dentro.fuori && !dentro.sovrapposti, 'su uno schermo piccolo (320 × 568) tutti i testi finali ci stanno');
  await p.screenshot({ path: path.join(out, '9-iphone-piccolo-en.png') });
  controlla(t.errori.length === 0, `nessun errore nella pagina ${t.errori.join(' | ')}`);
  await t.ctx.close();

  console.log('3. "Riduci movimento" attivo');
  t = await apri(browser, url, { ...devices['Pixel 7'], locale: 'it-IT', reducedMotion: 'reduce' }); p = t.page;
  await tieniPremuto(p, 1400);
  await p.fill('#cry', 'Piano, per favore.');
  await p.click('#send'); await registraLuce(p); await aspetta(p, 'readout');
  const lc = lampi(await p.evaluate(() => window.__luce));
  controlla(lc.quanti <= 1 && lc.max <= 0.51, `la luce non lampeggia: si accende una volta sola, piano (impulsi ${lc.quanti}, massimo ${lc.max.toFixed(2)})`);
  controlla(await p.evaluate(() => getComputedStyle(document.querySelector('#dp').parentElement).opacity === '1'), 'i testi finali compaiono subito, senza animazioni');
  await t.ctx.close();

  console.log('4. Tastiera');
  t = await apri(browser, url, { viewport: { width: 1280, height: 800 }, locale: 'it-IT' }); p = t.page;
  await p.focus('#slab'); await p.keyboard.press('Enter');
  controlla(await stato(p) === 'compose', 'con Invio il monolite si sveglia anche senza toccare');
  await p.screenshot({ path: path.join(out, '10-computer.png') });
  await t.ctx.close();

  await browser.close(); server.close();
  console.log(`\nRisultato: ${ok} controlli superati, ${ko} falliti`);
  process.exit(ko ? 1 : 0);
})();
