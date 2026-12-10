// Prova da capo a fondo: un "visitatore" usa il telecomando e il monolite virtuale reagisce.
//   node prova_e2e.js <test_effetti> <cartella uscita>
const { chromium } = require('playwright');
const { spawn } = require('child_process');
const path = require('path');
const fs = require('fs');

const BIN = process.argv[2], OUT = process.argv[3];
const PORTA = 8093, BASE = `http://localhost:${PORTA}`;
let ok = 0, ko = 0;
const controlla = (c, msg) => { if (c) { ok++; console.log('  ok    ' + msg); } else { ko++; console.log('  ERRORE ' + msg); } };
const attesa = (ms) => new Promise((r) => setTimeout(r, ms));

(async () => {
  fs.mkdirSync(OUT, { recursive: true });
  const server = spawn('node', [path.join(__dirname, 'server.js'), BIN, String(PORTA)], { stdio: ['ignore', 'pipe', 'inherit'] });
  const log = [];
  server.stdout.on('data', (d) => log.push(d.toString()));
  await attesa(800);

  // 1. le API rifiutano messaggi incompleti, come farà l'ESP32
  console.log('1. API');
  const post = (b) => fetch(BASE + '/api/messaggio', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(b) });
  controlla((await post({ testo: '', nome: 'A', email: 'a@b.it', consenso: true })).status === 400, 'messaggio vuoto rifiutato');
  controlla((await post({ testo: 'ciao', nome: 'A', email: 'senza-chiocciola', consenso: true })).status === 400, 'email non valida rifiutata');
  controlla((await post({ testo: 'ciao', nome: 'A', email: 'a@b.it' })).status === 400, 'senza consenso rifiutato');
  const redirect = await fetch(BASE + '/generate_204', { redirect: 'manual' });
  controlla(redirect.status === 302, 'il portale automatico rimanda al telecomando (come chiede Android)');

  // 2. il visitatore usa il telecomando
  console.log('2. Telecomando');
  const browser = await chromium.launch();
  const ctx = await browser.newContext({ viewport: { width: 1180, height: 860 }, recordVideo: { dir: OUT, size: { width: 1180, height: 860 } } });
  const pagina = await ctx.newPage();
  await pagina.goto(BASE + '/banco');
  const tel = pagina.frameLocator('#tel');
  await attesa(1500);
  const bottone = tel.locator('#lancia');
  controlla(await bottone.isDisabled(), 'il pulsante resta spento finché il modulo non è completo');
  await tel.locator('#testo').pressSequentially('Ciao universo, qui Salve. Siamo ancora qui a guardarti.', { delay: 25 });
  await tel.locator('#nome').fill('Marta');
  await tel.locator('#email').fill('marta@example.com');
  await tel.locator('#consenso').check();
  controlla(!(await bottone.isDisabled()), 'modulo completo: il pulsante si accende');
  await pagina.screenshot({ path: path.join(OUT, '1-telecomando.png') });

  // un tocco breve non basta
  const box = await bottone.boundingBox();
  await pagina.mouse.move(box.x + box.width / 2, box.y + box.height / 2);
  await pagina.mouse.down(); await attesa(400); await pagina.mouse.up();
  controlla((await tel.locator('#aiuto').textContent()).includes('Tieni premuto'), 'un tocco breve non lancia: chiede di tenere premuto');

  // pressione lunga: lancio
  await pagina.mouse.down(); await attesa(900);
  await pagina.screenshot({ path: path.join(OUT, '2-carica.png') });
  await attesa(900); await pagina.mouse.up();
  await attesa(1600);
  await pagina.screenshot({ path: path.join(OUT, '3-lancio.png') });
  controlla(await tel.locator('#dopo').isVisible(), 'dopo il lancio il telefono dice di guardare il monolite');
  const fasi = new Set();
  for (let i = 0; i < 20; i++) { fasi.add((await (await fetch(BASE + '/api/stato')).json()).fase); await attesa(450); }
  controlla(fasi.has('lancio') && fasi.has('riposo'), 'il monolite ha lanciato ed è tornato a riposo (fasi viste: ' + [...fasi].join(', ') + ')');
  await attesa(1200);
  await pagina.screenshot({ path: path.join(OUT, '4-custodito.png') });
  controlla((await tel.locator('#titoloDopo').textContent()).includes('custodisce'), 'a fine lancio il telefono conferma che il messaggio è custodito');

  // 3. due visitatori insieme: coda
  console.log('3. Coda');
  const r1 = await (await post({ testo: 'primo', nome: 'Luca', email: 'l@x.it', consenso: true })).json();
  const r2 = await (await post({ testo: 'secondo', nome: 'Sara', email: 's@x.it', consenso: true })).json();
  controlla(r1.coda === 0 && r2.coda === 1, `il secondo messaggio va in coda (posizioni ${r1.coda}, ${r2.coda})`);
  await attesa(16500);
  controlla((await (await fetch(BASE + '/api/stato')).json()).fase === 'riposo', 'smaltita la coda, il monolite torna a riposo');
  controlla(log.join('').split('messaggio ').length - 1 === 3, 'il server ha registrato 3 messaggi');

  await ctx.close(); await browser.close(); server.kill();
  console.log(`\nRisultato: ${ok} controlli superati, ${ko} falliti`);
  process.exit(ko ? 1 : 0);
})().catch((e) => { console.error(e); process.exit(2); });
