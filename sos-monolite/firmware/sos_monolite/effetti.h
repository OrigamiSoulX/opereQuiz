// effetti.h — motore luci del monolite S.O.S.
//
// Codice C++ puro, senza dipendenze da Arduino: lo stesso file gira
// sull'ESP32 (sos_monolite.ino) e sul computer (sim/test_effetti.cpp),
// dove viene compilato e verificato.
//
// Disposizione dei LED (indici nel buffer `led`):
//   0 .. 479   4 strisce verticali da 120 LED (2 m a 60 LED/m), 0 = in basso
//   480 .. 629 anello sotto la base, 150 LED rivolti verso il pavimento
//
// Il lancio è scritto come una sequenza di motion design:
//   CARICA   2,0 s  tre respiri sempre più forti alla base (anticipazione)
//            0,35 s la luce si ritrae: quasi buio (presa di fiato)
//   LANCIO   0,9 s  accensione: un fronte sale ACCELERANDO, punta bianca e scia
//            0,15 s lampo in cima, il corpo si svuota dal basso
//            2,0 s  firma: i bit del messaggio salgono veloci, ogni messaggio è diverso
//   SCIA     1,5 s  buio di colpo, restano le braci alla base che si spengono
#pragma once
#include <stdint.h>
#include <string.h>

namespace sos {

struct RGB { uint8_t r, g, b; };

constexpr int STRISCE       = 4;
constexpr int LED_STRISCIA  = 120;
constexpr int LED_ANELLO    = 150;
constexpr int LED_TOTALI    = STRISCE * LED_STRISCIA + LED_ANELLO;
constexpr int INIZIO_ANELLO = STRISCE * LED_STRISCIA;

// Tempi (millisecondi)
constexpr uint32_t T_RESPIRI     = 2000;
constexpr uint32_t T_RITRAZIONE  = 350;
constexpr uint32_t T_CARICA      = T_RESPIRI + T_RITRAZIONE;
constexpr uint32_t T_ACCENSIONE  = 900;
constexpr uint32_t T_LAMPO       = 150;
constexpr int      FIRMA_BYTE    = 12;                 // 96 bit di firma per ogni messaggio
constexpr int      FIRMA_BIT     = FIRMA_BYTE * 8;
constexpr float    BIT_AL_SEC    = 60.0f;
constexpr float    VEL_FIRMA     = 300.0f;             // LED al secondo: 120 LED in 0,4 s
constexpr uint32_t T_EMISSIONE   = (uint32_t)(FIRMA_BIT * 1000 / BIT_AL_SEC);              // 1600
constexpr uint32_t T_RISALITA    = (uint32_t)(LED_STRISCIA * 1000 / VEL_FIRMA);             // 400
constexpr uint32_t INIZIO_FIRMA  = T_ACCENSIONE + T_LAMPO;                                  // 1050
constexpr uint32_t T_LANCIO      = INIZIO_FIRMA + T_EMISSIONE + T_RISALITA;                 // 3050
constexpr uint32_t T_SCIA        = 1500;
constexpr uint32_t T_PAUSA       = 800;               // pausa fra due lanci in coda
constexpr float    ESP_ACCENSIONE = 2.2f;             // >1: il fronte accelera salendo
constexpr int      MAX_CODA      = 20;

// Corrente: modello WS2812B, ~20 mA per canale a 255 + ~1 mA a riposo per LED
constexpr uint32_t BUDGET_mA = 12000;  // limite imposto dal firmware

enum class Fase : uint8_t { Riposo, Carica, Lancio, Scia };

inline uint32_t correnteStimata_mA(const RGB* led, int n) {
  uint32_t somma = 0;
  for (int i = 0; i < n; i++) somma += led[i].r + led[i].g + led[i].b;
  return somma * 20 / 255 + (uint32_t)n;
}

class Monolite {
 public:
  RGB led[LED_TOTALI];
  uint8_t uv = 0;            // 0..255, uscita PWM della striscia UV
  uint8_t luminosita = 200;  // luminosità massima generale (0..255)
  bool suonoCarica = false;  // impulsi da leggere una volta: fanno partire i suoni
  bool suonoFirma  = false;
  uint32_t lanciEseguiti = 0;

  void avvia(uint32_t ora) { fase_ = Fase::Riposo; inizio_ = ora; prossimo_ = 0; coda_ = 0; testa_ = 0; aggiorna(ora); }

  // Chiamata quando arriva un messaggio: i suoi byte diventano la firma di luce.
  // Se un lancio è in corso, il messaggio va in coda con la sua firma.
  bool lancia(uint32_t ora, const uint8_t* dati = nullptr, int lunghezza = 0) {
    uint8_t firma[FIRMA_BYTE];
    preparaFirma(firma, dati, lunghezza);
    if (fase_ == Fase::Riposo && ora >= prossimo_ && coda_ == 0) {
      memcpy(firma_, firma, FIRMA_BYTE); entra(Fase::Carica, ora); return true;
    }
    if (coda_ < MAX_CODA) { memcpy(codaFirme_[(testa_ + coda_) % MAX_CODA], firma, FIRMA_BYTE); coda_++; }
    return false;
  }

  Fase fase() const { return fase_; }
  int inCoda() const { return coda_; }
  const uint8_t* firmaCorrente() const { return firma_; }

  void aggiorna(uint32_t ora) {
    const uint32_t t = ora - inizio_;
    switch (fase_) {
      case Fase::Riposo:
        if (coda_ > 0 && ora >= prossimo_) {
          memcpy(firma_, codaFirme_[testa_], FIRMA_BYTE); testa_ = (testa_ + 1) % MAX_CODA; coda_--;
          entra(Fase::Carica, ora); aggiorna(ora); return;
        }
        disegnaRiposo(ora);
        break;
      case Fase::Carica:
        if (t >= T_CARICA) { entra(Fase::Lancio, ora); aggiorna(ora); return; }
        disegnaCarica(t);
        break;
      case Fase::Lancio:
        if (t >= T_LANCIO) { entra(Fase::Scia, ora); aggiorna(ora); return; }
        if (t >= INIZIO_FIRMA && !firmaPartita_) { firmaPartita_ = true; suonoFirma = true; }
        disegnaLancio(t);
        break;
      case Fase::Scia:
        if (t >= T_SCIA) { prossimo_ = ora + T_PAUSA; entra(Fase::Riposo, ora); aggiorna(ora); return; }
        disegnaScia(t);
        break;
    }
    limitaCorrente();
  }

  // Bit i-esimo della firma (0 = primo bit del primo byte)
  bool bitFirma(int i) const { return (firma_[i / 8] >> (7 - i % 8)) & 1; }

 private:
  Fase fase_ = Fase::Riposo;
  uint32_t inizio_ = 0, prossimo_ = 0;
  int coda_ = 0, testa_ = 0;
  bool firmaPartita_ = false;
  uint8_t firma_[FIRMA_BYTE] = {0};
  uint8_t codaFirme_[MAX_CODA][FIRMA_BYTE];

  // La firma sono i primi 12 byte del messaggio, ripetuti se è più corto.
  static void preparaFirma(uint8_t* firma, const uint8_t* dati, int n) {
    static const uint8_t SOS[] = {'S', '.', 'O', '.', 'S', '.'};
    if (!dati || n <= 0) { dati = SOS; n = sizeof(SOS); }
    for (int i = 0; i < FIRMA_BYTE; i++) firma[i] = dati[i % n];
  }

  void entra(Fase f, uint32_t ora) {
    fase_ = f; inizio_ = ora;
    if (f == Fase::Carica) suonoCarica = true;
    if (f == Fase::Lancio) { lanciEseguiti++; firmaPartita_ = false; }
  }

  static uint8_t mix(uint8_t a, uint8_t b, float k) { return (uint8_t)(a + (b - a) * k); }
  static float limita(float x) { return x < 0 ? 0 : (x > 1 ? 1 : x); }
  static float potenza(float x, float e) {           // x^e senza <math.h>, per 0<=x<=1
    if (x <= 0) return 0;
    float r = 1, b = x; int n = (int)e; float f = e - n;
    for (int i = 0; i < n; i++) r *= b;
    return r * (1 - f + f * b);                        // interpolazione per la parte frazionaria
  }
  // Viola: più magenta in basso, più blu in alto
  static RGB viola(float altezza, float k) {
    k = limita(k);
    return RGB{ (uint8_t)(mix(170, 90, altezza) * k), (uint8_t)(mix(0, 20, altezza) * k), (uint8_t)(255 * k) };
  }
  // Punta del fronte: viola che sbianca
  static RGB bianco(float k) { k = limita(k); return RGB{ (uint8_t)(230 * k), (uint8_t)(190 * k), (uint8_t)(255 * k) }; }
  // Rumore deterministico per lo sfarfallio della "propulsione"
  static float rumore(uint32_t x) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return (x % 1000) / 1000.0f; }

  void spegniCorpo() { for (int i = 0; i < INIZIO_ANELLO; i++) led[i] = {0, 0, 0}; }
  void tuttiLeStrisce(int i, RGB c) { for (int s = 0; s < STRISCE; s++) led[s * LED_STRISCIA + i] = c; }
  void anello(float k, uint32_t seme, float sfarfallio) {
    for (int i = 0; i < LED_ANELLO; i++)
      led[INIZIO_ANELLO + i] = viola(0, k * (1 - sfarfallio + sfarfallio * rumore(seme * 131 + i)));
  }

  void disegnaRiposo(uint32_t ora) {
    spegniCorpo();
    float p = (ora % 4000) / 4000.0f;                 // respiro lento, periodo 4 s
    float tri = p < 0.5f ? p * 2 : (1 - p) * 2;
    for (int i = 0; i < LED_ANELLO; i++) led[INIZIO_ANELLO + i] = viola(0, 0.03f + 0.08f * tri);
    uv = 0;
  }

  void disegnaCarica(uint32_t t) {
    spegniCorpo();
    if (t < T_RESPIRI) {
      // tre respiri, ognuno più profondo: picchi 30%, 55%, 90%
      static const float PICCHI[3] = {0.30f, 0.55f, 0.90f};
      static const float ALTEZZE[3] = {0.10f, 0.18f, 0.28f};
      int n = t * 3 / T_RESPIRI; if (n > 2) n = 2;
      float x = (t - n * T_RESPIRI / 3.0f) / (T_RESPIRI / 3.0f);   // 0..1 dentro il respiro
      float s = x < 0.5f ? x * 2 : (1 - x) * 2;
      float onda = s * s * (3 - 2 * s);                 // ease in-out
      float k = PICCHI[n] * onda;
      int alto = (int)(LED_STRISCIA * ALTEZZE[n] * onda);
      for (int i = 0; i < alto; i++) tuttiLeStrisce(i, viola(i / (float)LED_STRISCIA, k * (1 - i / (float)(alto + 1))));
      anello(0.12f + 0.88f * k, t / 50, 0.1f);
      uv = (uint8_t)(255 * limita(t / (float)T_RESPIRI));
    } else {
      // presa di fiato: tutto si ritrae nell'anello e si abbassa quasi al buio
      float x = (t - T_RESPIRI) / (float)T_RITRAZIONE;
      anello(0.25f * (1 - x) + 0.04f, 0, 0);
      uv = 255;
    }
  }

  void disegnaLancio(uint32_t t) {
    spegniCorpo();
    if (t < T_ACCENSIONE) {
      // il fronte sale accelerando: altezza = (t/T)^2.2
      float fronte = potenza(t / (float)T_ACCENSIONE, ESP_ACCENSIONE) * LED_STRISCIA;
      for (int i = 0; i < LED_STRISCIA && i <= (int)fronte; i++) {
        float dietro = fronte - i;
        RGB c = dietro < 3 ? bianco(1.0f) : viola(i / (float)LED_STRISCIA, 0.15f + 0.85f / (1 + dietro / 10.0f));
        tuttiLeStrisce(i, c);
      }
      anello(1.0f, t / 30, 0.35f);                      // scarico del razzo: pieno e tremolante
    } else if (t < INIZIO_FIRMA) {
      // lampo in cima, il corpo si svuota dal basso verso l'alto
      float x = (t - T_ACCENSIONE) / (float)T_LAMPO;
      int taglio = (int)(x * LED_STRISCIA);
      for (int i = taglio; i < LED_STRISCIA; i++)
        tuttiLeStrisce(i, i >= LED_STRISCIA - 12 ? bianco(1.0f) : viola(i / (float)LED_STRISCIA, 0.6f));
      anello(1 - x * 0.7f, t / 30, 0.2f);
    } else {
      // firma: il bit partito tau secondi fa si trova all'altezza tau * VEL_FIRMA
      for (int i = 0; i < LED_STRISCIA; i++) {
        float tau = (t - INIZIO_FIRMA) / 1000.0f - i / VEL_FIRMA;
        if (tau < 0) continue;
        float pos = tau * BIT_AL_SEC;                   // in "bit"
        int b = (int)pos;
        if (b >= FIRMA_BIT) continue;
        float dentro = pos - b;                         // 0..1 dentro il periodo del bit
        float k = bitFirma(b) ? (dentro < 0.45f ? 1.0f : 0) : (dentro < 0.18f ? 0.12f : 0);
        if (k > 0) tuttiLeStrisce(i, viola(i / (float)LED_STRISCIA, k));
      }
      float coda = (t - INIZIO_FIRMA) / (float)(T_LANCIO - INIZIO_FIRMA);
      anello(0.3f * (1 - coda) + 0.1f, t / 40, 0.3f);
    }
    uv = 255;
  }

  void disegnaScia(uint32_t t) {
    // buio di colpo nel corpo; braci alla base che tremano e si spengono
    spegniCorpo();
    float k = 1 - limita(t / (float)T_SCIA);
    anello(0.04f + 0.2f * k * k, t / 60, 0.6f);
    uv = (uint8_t)(255 * k * k);
  }

  void limitaCorrente() {
    if (luminosita < 255)
      for (int i = 0; i < LED_TOTALI; i++) {
        led[i].r = led[i].r * luminosita / 255; led[i].g = led[i].g * luminosita / 255; led[i].b = led[i].b * luminosita / 255;
      }
    uint32_t mA = correnteStimata_mA(led, LED_TOTALI);
    if (mA > BUDGET_mA) {
      uint32_t utile = BUDGET_mA - LED_TOTALI, colore = mA - LED_TOTALI;
      for (int i = 0; i < LED_TOTALI; i++) {
        led[i].r = (uint8_t)((uint32_t)led[i].r * utile / colore);
        led[i].g = (uint8_t)((uint32_t)led[i].g * utile / colore);
        led[i].b = (uint8_t)((uint32_t)led[i].b * utile / colore);
      }
    }
  }
};

}  // namespace sos
