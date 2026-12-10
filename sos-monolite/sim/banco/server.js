// Banco di prova: fa le veci dell'ESP32.
// - serve il telecomando (lo stesso file che va sull'ESP32) e le stesse API
// - fa girare il motore luci compilato (test_effetti --live) e ne trasmette i
//   fotogrammi alla pagina del monolite virtuale (Server-Sent Events)
//
//   node server.js <percorso di test_effetti> [porta]
const http = require('http');
const fs = require('fs');
const path = require('path');
const { spawn } = require('child_process');

const BIN = process.argv[2];
const PORTA = Number(process.argv[3] || 8080);
const RADICE = path.join(__dirname, '..', '..');
const TELECOMANDO = path.join(RADICE, 'firmware', 'telecomando.html');

const motore = spawn(BIN, ['--live'], { stdio: ['pipe', 'pipe', 'inherit'] });
let ultimo = { fase: 'riposo', coda: 0, richieste: 0 };
let inviati = 0; // richieste mandate al motore (quelle non ancora viste nei fotogrammi sono 'in volo')
const ascoltatori = new Set();
let resto = '';
motore.stdout.on('data', (blocco) => {
  resto += blocco.toString();
  let i;
  while ((i = resto.indexOf('\n')) >= 0) {
    const riga = resto.slice(0, i); resto = resto.slice(i + 1);
    try { const f = JSON.parse(riga); ultimo = { fase: f.fase, coda: f.coda, richieste: f.richieste }; } catch (e) { continue; }
    for (const r of ascoltatori) r.write('data: ' + riga + '\n\n');
  }
});

const messaggi = [];
function json(res, codice, dati) { res.writeHead(codice, { 'Content-Type': 'application/json' }); res.end(JSON.stringify(dati)); }

http.createServer((req, res) => {
  const url = req.url.split('?')[0];
  if (req.method === 'GET' && (url === '/' || url === '/index.html')) {
    res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8' }); return fs.createReadStream(TELECOMANDO).pipe(res);
  }
  if (req.method === 'GET' && ['/monolite', '/banco'].includes(url)) {
    res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8' });
    return fs.createReadStream(path.join(__dirname, url.slice(1) + '.html')).pipe(res);
  }
  if (req.method === 'GET' && url === '/api/stato') return json(res, 200, { fase: ultimo.fase, coda: ultimo.coda });
  if (req.method === 'GET' && url === '/eventi') {
    res.writeHead(200, { 'Content-Type': 'text/event-stream', 'Cache-Control': 'no-cache', Connection: 'keep-alive' });
    ascoltatori.add(res); req.on('close', () => ascoltatori.delete(res)); return;
  }
  if (req.method === 'POST' && url === '/api/messaggio') {
    let corpo = '';
    req.on('data', (c) => { corpo += c; if (corpo.length > 4096) req.destroy(); });
    req.on('end', () => {
      let m; try { m = JSON.parse(corpo); } catch (e) { return json(res, 400, { errore: 'dati non leggibili' }); }
      const testo = String(m.testo || '').trim(), nome = String(m.nome || '').trim(), email = String(m.email || '').trim();
      if (!testo || testo.length > 280) return json(res, 400, { errore: 'messaggio vuoto o troppo lungo' });
      if (!nome || !/.+@.+\..+/.test(email)) return json(res, 400, { errore: 'nome o email mancanti' });
      if (m.consenso !== true) return json(res, 400, { errore: 'consenso mancante' });
      // messaggi davanti a questo: quelli in coda, quelli appena inviati e il lancio in corso
      const inVolo = inviati - ultimo.richieste;
      const coda = ultimo.coda + inVolo + (ultimo.fase === 'riposo' ? 0 : 1);
      inviati++;
      messaggi.push({ testo, nome, email, quando: new Date().toISOString() });
      motore.stdin.write('LANCIA ' + testo.replace(/[\r\n]+/g, ' ') + '\n');
      console.log(`messaggio ${messaggi.length} da ${nome}: "${testo}"`);
      return json(res, 200, { ok: true, coda });
    });
    return;
  }
  // come il portale automatico dell'ESP32: ogni altro indirizzo porta al telecomando
  res.writeHead(302, { Location: '/' }); res.end();
}).listen(PORTA, () => console.log(`banco di prova su http://localhost:${PORTA}/banco`));
