// Banco di prova del motore luci: compila effetti.h sul computer e ne
// verifica il comportamento, simulando il tempo dell'ESP32.
//
//   g++ -std=c++17 -O2 -pthread -I../firmware/sos_monolite test_effetti.cpp -o test_effetti
//   ./test_effetti              -> esegue i controlli
//   ./test_effetti --frames f   -> salva anche i fotogrammi (30 fps) per l'animazione
//   ./test_effetti --live       -> modalità interattiva: legge "LANCIA <testo>" da stdin,
//                                  scrive i fotogrammi su stdout (per il banco web)
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include "effetti.h"

using namespace sos;

static int falliti = 0, passati = 0;
#define CONTROLLA(cond, ...) do { if (cond) { passati++; std::printf("  ok    " __VA_ARGS__); std::printf("\n"); } \
  else { falliti++; std::printf("  ERRORE " __VA_ARGS__); std::printf("\n"); } } while (0)

static uint8_t maxAnello(const Monolite& m) {
  uint8_t mx = 0;
  for (int i = INIZIO_ANELLO; i < LED_TOTALI; i++) mx = std::max(mx, m.led[i].b);
  return mx;
}
static bool acceso(const Monolite& m, int s, int i, int soglia = 40) { return m.led[s * LED_STRISCIA + i].b > soglia; }
static int piuAlto(const Monolite& m) { int h = -1; for (int i = 0; i < LED_STRISCIA; i++) if (acceso(m, 0, i, 3)) h = i; return h; }
static bool corpoSpento(const Monolite& m) { for (int i = 0; i < INIZIO_ANELLO; i++) if (m.led[i].b) return false; return true; }

static void scriviFotogramma(FILE* f, const Monolite& m) {
  std::fwrite(m.led, sizeof(RGB), LED_TOTALI, f);
  std::fputc(m.uv, f);
}

// Legge la firma come la vedrebbe un osservatore guardando il LED più basso
static std::vector<int> leggiFirma(Monolite& m, uint32_t inizioLancio) {
  std::vector<int> bit;
  for (int b = 0; b < FIRMA_BIT; b++) {
    uint32_t t = inizioLancio + INIZIO_FIRMA + (uint32_t)((b + 0.2f) * 1000 / BIT_AL_SEC);
    m.aggiorna(t);
    bit.push_back(acceso(m, 0, 0) ? 1 : 0);
  }
  return bit;
}
static std::vector<int> bitDi(const char* s) {
  std::vector<int> v; int n = (int)std::strlen(s);
  for (int i = 0; i < FIRMA_BIT; i++) v.push_back((((const uint8_t*)s)[(i / 8) % n] >> (7 - i % 8)) & 1);
  return v;
}

static int modalitaLive() {
  Monolite m; std::mutex mu; std::atomic<bool> fine{false}; uint32_t richieste = 0;
  auto t0 = std::chrono::steady_clock::now();
  auto ora = [&] { return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count(); };
  m.avvia(ora());
  std::thread lettore([&] {
    std::string riga;
    while (std::getline(std::cin, riga)) {
      if (riga.rfind("LANCIA", 0) != 0) continue;
      std::string testo = riga.size() > 7 ? riga.substr(7) : "";
      std::lock_guard<std::mutex> l(mu);
      m.lancia(ora(), (const uint8_t*)testo.data(), (int)testo.size()); richieste++;
    }
    fine = true;
  });
  const char* nomi[] = {"riposo", "carica", "lancio", "scia"};
  std::string out;
  while (!fine) {
    {
      std::lock_guard<std::mutex> l(mu);
      m.aggiorna(ora());
      out = "{\"fase\":\""; out += nomi[(int)m.fase()]; out += "\",\"coda\":" + std::to_string(m.inCoda());
      out += ",\"richieste\":" + std::to_string(richieste) + ",\"uv\":" + std::to_string(m.uv) + ",\"mA\":" + std::to_string(correnteStimata_mA(m.led, LED_TOTALI));
      out += ",\"suono\":\""; out += m.suonoCarica ? "carica" : (m.suonoFirma ? "firma" : ""); out += "\"";
      m.suonoCarica = m.suonoFirma = false;
      out += ",\"led\":\"";
      static const char* hex = "0123456789abcdef";
      for (int i = 0; i < LED_TOTALI; i++) { const uint8_t* p = &m.led[i].r; for (int k = 0; k < 3; k++) { out += hex[p[k] >> 4]; out += hex[p[k] & 15]; } }
      out += "\"}\n";
    }
    std::fwrite(out.data(), 1, out.size(), stdout); std::fflush(stdout);
    std::this_thread::sleep_for(std::chrono::milliseconds(33));
  }
  lettore.join();
  return 0;
}

int main(int argc, char** argv) {
  if (argc > 1 && std::strcmp(argv[1], "--live") == 0) return modalitaLive();
  FILE* frames = nullptr;
  if (argc > 2 && std::strcmp(argv[1], "--frames") == 0) frames = std::fopen(argv[2], "wb");

  std::printf("Monolite S.O.S. — %d LED (4 x %d + anello %d)\n", LED_TOTALI, LED_STRISCIA, LED_ANELLO);
  std::printf("Durate: carica %u ms, lancio %u ms, scia %u ms\n\n", T_CARICA, T_LANCIO, T_SCIA);
  const char* MSG = "Ciao universo, qui Salve.";

  // 1. Riposo
  std::printf("1. Riposo\n");
  Monolite m; m.avvia(0);
  uint8_t mxRiposo = 0;
  for (uint32_t t = 0; t <= 4000; t += 10) { m.aggiorna(t); mxRiposo = std::max(mxRiposo, maxAnello(m)); if (frames && t < 1000 && t % 30 == 0) scriviFotogramma(frames, m); }
  CONTROLLA(corpoSpento(m), "a riposo il corpo e' spento (sembra pietra nera)");
  CONTROLLA(mxRiposo > 0 && mxRiposo < 40, "la base respira piano (picco %u/255)", mxRiposo);
  CONTROLLA(m.uv == 0, "UV spento a riposo");

  // 2. Un lancio completo, campionato ogni 10 ms
  std::printf("\n2. Il lancio, fase per fase\n");
  const uint32_t T0 = 5000;
  CONTROLLA(m.lancia(T0, (const uint8_t*)MSG, (int)std::strlen(MSG)), "il lancio parte subito");
  CONTROLLA(m.suonoCarica, "parte il suono della carica");
  uint8_t picchi[3] = {0, 0, 0}; int altezzaMaxCarica = 0; uint8_t minRitrazione = 255;
  uint32_t t50 = 0, t100 = 0, piccoCorrente = 0; bool lampoBianco = false, svuotato = false, buioDiColpo = false, suonoFirmaVisto = false;
  uint32_t ritornoRiposo = 0;
  Fase prima = m.fase();
  for (uint32_t t = T0; t <= T0 + 10000; t += 10) {
    m.aggiorna(t);
    uint32_t dt = t - T0;
    if (frames && dt % 30 == 0 && dt <= 7600) scriviFotogramma(frames, m);
    piccoCorrente = std::max(piccoCorrente, correnteStimata_mA(m.led, LED_TOTALI));
    if (m.suonoFirma) { suonoFirmaVisto = true; m.suonoFirma = false; }
    if (m.fase() == Fase::Carica && dt < T_RESPIRI) { int n = dt * 3 / T_RESPIRI; picchi[n] = std::max(picchi[n], maxAnello(m)); altezzaMaxCarica = std::max(altezzaMaxCarica, piuAlto(m)); }
    if (m.fase() == Fase::Carica && dt >= T_CARICA - 120) minRitrazione = std::min(minRitrazione, maxAnello(m));
    if (m.fase() == Fase::Lancio) {
      uint32_t l = dt - T_CARICA;
      if (!t50 && piuAlto(m) >= LED_STRISCIA / 2) t50 = l;
      if (!t100 && piuAlto(m) >= LED_STRISCIA - 1 && l < T_ACCENSIONE + 10) t100 = l;
      if (l >= T_ACCENSIONE + 20 && l < T_ACCENSIONE + 60) { const RGB& c = m.led[LED_STRISCIA - 1]; if (c.g > 100) lampoBianco = true; }
      if (l >= INIZIO_FIRMA - 20 && l < INIZIO_FIRMA) { bool basso = false; for (int i = 0; i < 90; i++) if (acceso(m, 0, i, 3)) basso = true; if (!basso) svuotato = true; }
    }
    if (prima == Fase::Lancio && m.fase() == Fase::Scia) buioDiColpo = corpoSpento(m);
    if (prima == Fase::Scia && m.fase() == Fase::Riposo) ritornoRiposo = dt;
    prima = m.fase();
  }
  CONTROLLA(picchi[0] < picchi[1] && picchi[1] < picchi[2], "tre respiri sempre piu' forti (%u, %u, %u)", picchi[0], picchi[1], picchi[2]);
  CONTROLLA(altezzaMaxCarica <= (int)(LED_STRISCIA * 0.28f), "durante i respiri la luce resta nel piede (fino al LED %d)", altezzaMaxCarica);
  CONTROLLA(minRitrazione < 40, "presa di fiato: prima dello scatto la base cala quasi al buio (%u/255)", minRitrazione);
  CONTROLLA(t50 > 0 && t100 > t50 && (t100 - t50) < t50 / 2,
            "il fronte accelera: prima meta' in %u ms, seconda meta' in %u ms", t50, t100 - t50);
  CONTROLLA(lampoBianco, "lampo bianco-viola in cima");
  CONTROLLA(svuotato, "dopo il lampo il corpo si e' svuotato dal basso");
  CONTROLLA(suonoFirmaVisto, "parte il suono della firma");
  CONTROLLA(buioDiColpo, "a fine lancio il corpo si spegne di colpo");
  CONTROLLA(piccoCorrente <= BUDGET_mA, "corrente di picco %.1f A (limite %.1f A)", piccoCorrente / 1000.0, BUDGET_mA / 1000.0);
  CONTROLLA(ritornoRiposo > 0, "torna a riposo dopo %.1f s", ritornoRiposo / 1000.0);

  // 3. La firma di luce e' il messaggio
  std::printf("\n3. La firma del messaggio\n");
  Monolite a; a.avvia(0); a.lancia(0, (const uint8_t*)MSG, (int)std::strlen(MSG));
  for (uint32_t t = 0; t <= T_CARICA; t += 10) a.aggiorna(t);
  std::vector<int> lettaA = leggiFirma(a, T_CARICA);
  CONTROLLA(lettaA == bitDi(MSG), "i bit che salgono sono esattamente i primi 12 byte del messaggio");
  const char* ALTRO = "Ti voglio bene, nonna.";
  Monolite b; b.avvia(0); b.lancia(0, (const uint8_t*)ALTRO, (int)std::strlen(ALTRO));
  for (uint32_t t = 0; t <= T_CARICA; t += 10) b.aggiorna(t);
  std::vector<int> lettaB = leggiFirma(b, T_CARICA);
  int diversi = 0; for (int i = 0; i < FIRMA_BIT; i++) diversi += lettaA[i] != lettaB[i];
  CONTROLLA(diversi > 20, "due messaggi diversi accendono il monolite in modo diverso (%d bit su %d)", diversi, FIRMA_BIT);
  Monolite c; c.avvia(0); c.lancia(0);
  for (uint32_t t = 0; t <= T_CARICA; t += 10) c.aggiorna(t);
  CONTROLLA(leggiFirma(c, T_CARICA) == bitDi("S.O.S."), "senza testo la firma e' S.O.S.");

  // 4. Tre messaggi quasi insieme: coda, nell'ordine giusto
  std::printf("\n4. Tre messaggi insieme\n");
  Monolite q; q.avvia(0);
  q.lancia(0, (const uint8_t*)"AAAA", 4); q.lancia(300, (const uint8_t*)"BBBB", 4); q.lancia(600, (const uint8_t*)"CCCC", 4);
  CONTROLLA(q.inCoda() == 2, "due messaggi aspettano in coda");
  std::string ordine; uint32_t t = 0; uint32_t lanciVisti = 0;
  while (t < 60000) {
    q.aggiorna(t);
    if (q.lanciEseguiti > lanciVisti) { lanciVisti = q.lanciEseguiti; ordine += (char)q.firmaCorrente()[0]; }
    if (q.fase() == Fase::Riposo && q.inCoda() == 0 && lanciVisti == 3) break;
    t += 10;
  }
  CONTROLLA(ordine == "ABC", "partono nell'ordine di arrivo, ognuno con la sua firma (%s)", ordine.c_str());
  CONTROLLA(q.fase() == Fase::Riposo, "alla fine torna a riposo, dopo %.1f s", t / 1000.0);

  // 5. Limite di corrente anche a luminosita' massima
  std::printf("\n5. Luminosita' al massimo\n");
  Monolite forte; forte.luminosita = 255; forte.avvia(0); forte.lancia(0, (const uint8_t*)MSG, (int)std::strlen(MSG));
  uint32_t picco = 0;
  for (uint32_t k = 0; k < 9000; k += 10) { forte.aggiorna(k); picco = std::max(picco, correnteStimata_mA(forte.led, LED_TOTALI)); }
  CONTROLLA(picco <= BUDGET_mA, "il tetto di corrente regge: picco %.1f A", picco / 1000.0);

  if (frames) std::fclose(frames);
  std::printf("\nRisultato: %d controlli superati, %d falliti\n", passati, falliti);
  return falliti ? 1 : 0;
}
