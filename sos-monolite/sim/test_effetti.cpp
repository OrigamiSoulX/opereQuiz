// Banco di prova del motore luci: compila effetti.h sul computer e ne
// verifica il comportamento, simulando il tempo dell'ESP32.
//
//   g++ -std=c++17 -O2 -I../firmware/sos_monolite test_effetti.cpp -o test_effetti
//   ./test_effetti              -> esegue i controlli
//   ./test_effetti --frames f   -> salva anche i fotogrammi (30 fps) per l'animazione
//   ./test_effetti --live       -> modalità interattiva: legge "LANCIA" da stdin,
//                                  scrive i fotogrammi su stdout (per il banco web)
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <mutex>
#include "effetti.h"

using namespace sos;

static int falliti = 0, passati = 0;
#define CONTROLLA(cond, ...) do { if (cond) { passati++; std::printf("  ok    " __VA_ARGS__); std::printf("\n"); } \
  else { falliti++; std::printf("  ERRORE " __VA_ARGS__); std::printf("\n"); } } while (0)

static uint8_t maxCorpo(const Monolite& m) {
  uint8_t mx = 0;
  for (int i = 0; i < INIZIO_ANELLO; i++) { mx = std::max(mx, std::max(m.led[i].r, std::max(m.led[i].g, m.led[i].b))); }
  return mx;
}
static uint8_t maxAnello(const Monolite& m) {
  uint8_t mx = 0;
  for (int i = INIZIO_ANELLO; i < LED_TOTALI; i++) mx = std::max(mx, m.led[i].b);
  return mx;
}
static bool acceso(const Monolite& m, int s, int i) { const RGB& c = m.led[s * LED_STRISCIA + i]; return c.b > 40; }

static void scriviFotogramma(FILE* f, const Monolite& m) {
  std::fwrite(m.led, sizeof(RGB), LED_TOTALI, f);
  std::fputc(m.uv, f);
}

static int modalitaLive() {
  Monolite m; std::mutex mu; std::atomic<bool> fine{false}; uint32_t richieste = 0;
  auto t0 = std::chrono::steady_clock::now();
  auto ora = [&] { return (uint32_t)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count(); };
  m.avvia(ora());
  std::thread lettore([&] {
    std::string riga;
    while (std::getline(std::cin, riga)) if (riga == "LANCIA") { std::lock_guard<std::mutex> l(mu); m.lancia(ora()); richieste++; }
    fine = true;
  });
  const char* nomi[] = {"riposo", "carica", "lancio", "scia"};
  std::string out;
  while (!fine) {
    {
      std::lock_guard<std::mutex> l(mu);
      m.aggiorna(ora());
      // una riga JSON per fotogramma: fase, coda, uv, corrente e colori in esadecimale
      out = "{\"fase\":\""; out += nomi[(int)m.fase()]; out += "\",\"coda\":" + std::to_string(m.inCoda());
      out += ",\"richieste\":" + std::to_string(richieste) + ",\"uv\":" + std::to_string(m.uv) + ",\"mA\":" + std::to_string(correnteStimata_mA(m.led, LED_TOTALI));
      out += ",\"suono\":\""; out += m.suonoCarica ? "carica" : (m.suonoMorse ? "morse" : ""); out += "\"";
      m.suonoCarica = m.suonoMorse = false;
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

  Monolite m;
  m.avvia(0);

  // 1. Riposo
  std::printf("1. Riposo\n");
  uint8_t mxAnelloRiposo = 0;
  for (uint32_t t = 0; t <= 4000; t += 20) { m.aggiorna(t); mxAnelloRiposo = std::max(mxAnelloRiposo, maxAnello(m)); if (frames && t < 1000 && t % 33 < 20) scriviFotogramma(frames, m); }
  CONTROLLA(maxCorpo(m) == 0, "a riposo il corpo e' spento (sembra pietra nera)");
  CONTROLLA(mxAnelloRiposo > 0 && mxAnelloRiposo < 40, "la base respira piano (picco %u/255)", mxAnelloRiposo);
  CONTROLLA(m.uv == 0, "UV spento a riposo");

  // 2. Arriva un messaggio: lancio completo, campionato ogni 10 ms
  std::printf("\n2. Arriva un messaggio\n");
  uint32_t T0 = 5000;
  CONTROLLA(m.lancia(T0), "il lancio parte subito");
  CONTROLLA(m.suonoCarica, "parte il suono della carica");
  uint32_t piccoCorrente = 0, primaCima = 0, ritornoRiposo = 0;
  int limitePiede = 0; bool sopraIlPiedeInCarica = false;
  std::vector<int> morseBase;   // stato del LED piu' basso, campionato a meta' di ogni unita'
  uint32_t inizioLancio = 0;
  Fase precedente = m.fase();
  for (uint32_t t = T0; t <= T0 + 12000; t += 10) {
    m.aggiorna(t);
    if (frames && (t - T0) % 30 == 0 && t <= T0 + 8500) scriviFotogramma(frames, m);
    piccoCorrente = std::max(piccoCorrente, correnteStimata_mA(m.led, LED_TOTALI));
    if (m.fase() == Fase::Carica) {
      for (int i = (int)(LED_STRISCIA * 0.15f) + 1; i < LED_STRISCIA; i++) if (acceso(m, 0, i)) sopraIlPiedeInCarica = true;
    }
    if (m.fase() == Fase::Lancio && precedente != Fase::Lancio) inizioLancio = t;
    if (m.fase() == Fase::Lancio) {
      uint32_t dt = t - inizioLancio;
      if (dt % T_UNITA == T_UNITA / 2 && (int)morseBase.size() < UNITA_MORSE) morseBase.push_back(acceso(m, 0, 0) ? 1 : 0);
      if (!primaCima && acceso(m, 0, LED_STRISCIA - 1)) primaCima = dt;
      if (dt == 400) { for (int i = 0; i < LED_STRISCIA; i++) if (acceso(m, 2, i)) limitePiede = i; }
    }
    if (precedente == Fase::Scia && m.fase() == Fase::Riposo) ritornoRiposo = t;
    precedente = m.fase();
  }
  CONTROLLA(!sopraIlPiedeInCarica, "durante la carica si accende solo il piede (15%% in basso)");
  CONTROLLA(inizioLancio - T0 == T_CARICA, "il lancio inizia dopo %u ms di carica", inizioLancio - T0);
  CONTROLLA(limitePiede <= 62, "dopo 0,4 s la luce e' salita fino al LED %d (atteso <= 60)", limitePiede);
  CONTROLLA(primaCima >= 780 && primaCima <= 820, "il primo impulso raggiunge la cima dopo %u ms (atteso ~800)", primaCima);
  bool morseOk = (int)morseBase.size() == UNITA_MORSE;
  for (int u = 0; morseOk && u < UNITA_MORSE; u++) morseOk = morseBase[u] == MORSE[u];
  std::string letto; for (int v : morseBase) letto += v ? '#' : '.';
  CONTROLLA(morseOk, "la base emette S.O.S. in Morse: %s", letto.c_str());
  CONTROLLA(m.lanciEseguiti == 1, "un messaggio = un lancio");
  CONTROLLA(piccoCorrente <= BUDGET_mA, "corrente di picco %.1f A (limite %.1f A)", piccoCorrente / 1000.0, BUDGET_mA / 1000.0);
  CONTROLLA(ritornoRiposo > 0, "torna a riposo dopo %.1f s", (ritornoRiposo - T0) / 1000.0);

  // 3. Tre messaggi quasi insieme: coda
  std::printf("\n3. Tre messaggi insieme\n");
  uint32_t T1 = 20000;
  m.lancia(T1); m.lancia(T1 + 300); m.lancia(T1 + 600);
  CONTROLLA(m.inCoda() == 2, "due messaggi aspettano in coda");
  uint32_t t = T1;
  while (t < T1 + 60000 && !(m.fase() == Fase::Riposo && m.inCoda() == 0 && t > T1 + 1000)) { m.aggiorna(t); t += 10; }
  CONTROLLA(m.lanciEseguiti == 4, "eseguiti tutti e tre i lanci (totale %u)", m.lanciEseguiti);
  CONTROLLA(m.fase() == Fase::Riposo, "alla fine torna a riposo, dopo %.1f s", (t - T1) / 1000.0);

  // 4. Limite di corrente anche a luminosita' massima
  std::printf("\n4. Luminosita' al massimo\n");
  Monolite forte; forte.luminosita = 255; forte.avvia(0); forte.lancia(0);
  uint32_t picco = 0;
  for (uint32_t k = 0; k < 9000; k += 10) { forte.aggiorna(k); picco = std::max(picco, correnteStimata_mA(forte.led, LED_TOTALI)); }
  CONTROLLA(picco <= BUDGET_mA, "il tetto di corrente regge: picco %.1f A", picco / 1000.0);

  if (frames) std::fclose(frames);
  std::printf("\nRisultato: %d controlli superati, %d falliti\n", passati, falliti);
  return falliti ? 1 : 0;
}
