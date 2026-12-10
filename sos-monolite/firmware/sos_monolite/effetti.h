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
// Sequenza di un lancio:
//   RIPOSO  la base "respira" piano, il corpo è spento (sembra pietra nera)
//   CARICA  1,5 s: la base e il piede del monolite si caricano di viola, UV sale
//   LANCIO  il segnale S.O.S. in Morse sale lungo le strisce come impulsi di luce
//   SCIA    1,5 s: tutto si spegne dall'alto, si torna a RIPOSO
#pragma once
#include <stdint.h>

namespace sos {

struct RGB { uint8_t r, g, b; };

constexpr int STRISCE      = 4;
constexpr int LED_STRISCIA = 120;
constexpr int LED_ANELLO   = 150;
constexpr int LED_TOTALI   = STRISCE * LED_STRISCIA + LED_ANELLO;
constexpr int INIZIO_ANELLO = STRISCE * LED_STRISCIA;

// Tempi (millisecondi)
constexpr uint32_t T_CARICA   = 1500;
constexpr uint32_t T_UNITA    = 120;   // unità Morse: punto = 1, linea = 3
constexpr uint32_t T_SCIA     = 1500;
constexpr uint32_t T_PAUSA    = 800;   // pausa fra due lanci in coda
constexpr float    VELOCITA   = 150.0f; // LED al secondo: 120 LED in 0,8 s

// S.O.S. in unità Morse (1 = acceso). S = ···  O = –––
constexpr uint8_t MORSE[] = {1,0,1,0,1, 0,0,0, 1,1,1,0,1,1,1,0,1,1,1, 0,0,0, 1,0,1,0,1};
constexpr int UNITA_MORSE = sizeof(MORSE);
constexpr uint32_t T_SEGNALE = UNITA_MORSE * T_UNITA;                         // 3240 ms
constexpr uint32_t T_LANCIO  = T_SEGNALE + (uint32_t)(LED_STRISCIA * 1000.0f / VELOCITA) + 60; // + tempo di salita

// Corrente: modello WS2812B, ~20 mA per canale a 255 + ~1 mA a riposo per LED
constexpr uint32_t BUDGET_mA = 12000;  // limite imposto dal firmware (alimentatore da 30 A)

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
  bool suonoMorse  = false;
  uint32_t lanciEseguiti = 0;

  void avvia(uint32_t ora) { fase_ = Fase::Riposo; inizio_ = ora; prossimo_ = 0; coda_ = 0; aggiorna(ora); }

  // Chiamata quando arriva un messaggio. Se un lancio è in corso, va in coda.
  bool lancia(uint32_t ora) {
    if (fase_ == Fase::Riposo && ora >= prossimo_) { entra(Fase::Carica, ora); return true; }
    if (coda_ < 20) coda_++;
    return false;
  }

  Fase fase() const { return fase_; }
  int inCoda() const { return coda_; }

  void aggiorna(uint32_t ora) {
    const uint32_t t = ora - inizio_;
    switch (fase_) {
      case Fase::Riposo:
        if (coda_ > 0 && ora >= prossimo_) { coda_--; entra(Fase::Carica, ora); aggiorna(ora); return; }
        disegnaRiposo(ora);
        break;
      case Fase::Carica:
        if (t >= T_CARICA) { entra(Fase::Lancio, ora); aggiorna(ora); return; }
        disegnaCarica(t);
        break;
      case Fase::Lancio:
        if (t >= T_LANCIO) { entra(Fase::Scia, ora); aggiorna(ora); return; }
        disegnaLancio(t);
        break;
      case Fase::Scia:
        if (t >= T_SCIA) { prossimo_ = ora + T_PAUSA; entra(Fase::Riposo, ora); aggiorna(ora); return; }
        disegnaScia(t);
        break;
    }
    limitaCorrente();
  }

 private:
  Fase fase_ = Fase::Riposo;
  uint32_t inizio_ = 0, prossimo_ = 0;
  int coda_ = 0;

  void entra(Fase f, uint32_t ora) {
    fase_ = f; inizio_ = ora;
    if (f == Fase::Carica) suonoCarica = true;
    if (f == Fase::Lancio) { suonoMorse = true; lanciEseguiti++; }
  }

  static uint8_t mix(uint8_t a, uint8_t b, float k) { return (uint8_t)(a + (b - a) * k); }
  static float limita(float x) { return x < 0 ? 0 : (x > 1 ? 1 : x); }
  // Viola: più magenta in basso, più blu in alto
  static RGB viola(float altezza, float intensita) {
    RGB c{ mix(170, 90, altezza), mix(0, 20, altezza), 255 };
    c.r = (uint8_t)(c.r * intensita); c.g = (uint8_t)(c.g * intensita); c.b = (uint8_t)(c.b * intensita);
    return c;
  }
  // Rumore deterministico per lo sfarfallio della "propulsione"
  static float rumore(uint32_t x) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return (x % 1000) / 1000.0f; }

  void spegniCorpo() { for (int i = 0; i < INIZIO_ANELLO; i++) led[i] = {0, 0, 0}; }
  void anello(float intensita, uint32_t seme) {
    for (int i = 0; i < LED_ANELLO; i++) {
      float k = intensita * (0.85f + 0.15f * rumore(seme * 131 + i));
      led[INIZIO_ANELLO + i] = viola(0, limita(k));
    }
  }
  void disegnaRiposo(uint32_t ora) {
    spegniCorpo();
    // respiro lento: periodo 4 s, intensità 3%..11%
    float fasePeriodo = (ora % 4000) / 4000.0f;
    float tri = fasePeriodo < 0.5f ? fasePeriodo * 2 : (1 - fasePeriodo) * 2;
    float k = 0.03f + 0.08f * tri;
    for (int i = 0; i < LED_ANELLO; i++) led[INIZIO_ANELLO + i] = viola(0, k);
    uv = 0;
  }
  void disegnaCarica(uint32_t t) {
    float k = limita(t / (float)T_CARICA);
    spegniCorpo();
    // il piede del monolite si accende fino al 15% dell'altezza
    int alto = (int)(LED_STRISCIA * 0.15f * k);
    for (int s = 0; s < STRISCE; s++)
      for (int i = 0; i < alto; i++)
        led[s * LED_STRISCIA + i] = viola(i / (float)LED_STRISCIA, k * (1 - i / (float)(alto + 1)) * 0.8f);
    anello(0.15f + 0.85f * k * k, t / 40);
    uv = (uint8_t)(255 * k);
  }
  // Il segnale parte dal basso: il LED i vede ciò che è partito i/VELOCITA secondi fa
  void disegnaLancio(uint32_t t) {
    for (int i = 0; i < LED_STRISCIA; i++) {
      float tau = t / 1000.0f - i / VELOCITA;          // istante di partenza, in secondi
      float acceso = 0;
      if (tau >= 0 && tau < T_SEGNALE / 1000.0f) {
        int u = (int)(tau * 1000.0f / T_UNITA);
        acceso = MORSE[u] ? 1.0f : 0.0f;
      }
      RGB c = viola(i / (float)LED_STRISCIA, acceso);
      for (int s = 0; s < STRISCE; s++) led[s * LED_STRISCIA + i] = c;
    }
    // la base resta accesa come lo scarico di un razzo, finché il segnale parte
    float spinta = t < T_SEGNALE ? 1.0f : limita(1 - (t - T_SEGNALE) / 600.0f);
    anello(0.2f + 0.8f * spinta, t / 40);
    uv = 255;
  }
  void disegnaScia(uint32_t t) {
    float k = 1 - limita(t / (float)T_SCIA);
    spegniCorpo();
    // un ultimo bagliore in cima che svanisce
    for (int i = LED_STRISCIA - 12; i < LED_STRISCIA; i++)
      for (int s = 0; s < STRISCE; s++)
        led[s * LED_STRISCIA + i] = viola(1, k * k * (i - (LED_STRISCIA - 12)) / 12.0f);
    anello(0.11f + 0.09f * k, t / 40);
    uv = (uint8_t)(255 * k * k);
  }
  void limitaCorrente() {
    // luminosità generale
    if (luminosita < 255)
      for (int i = 0; i < LED_TOTALI; i++) {
        led[i].r = led[i].r * luminosita / 255; led[i].g = led[i].g * luminosita / 255; led[i].b = led[i].b * luminosita / 255;
      }
    // tetto di corrente: se si supera il budget, si abbassa tutto in proporzione
    uint32_t mA = correnteStimata_mA(led, LED_TOTALI);
    if (mA > BUDGET_mA) {
      uint32_t utile = BUDGET_mA - LED_TOTALI;            // parte che dipende dal colore
      uint32_t colore = mA - LED_TOTALI;
      for (int i = 0; i < LED_TOTALI; i++) {
        led[i].r = (uint8_t)((uint32_t)led[i].r * utile / colore);
        led[i].g = (uint8_t)((uint32_t)led[i].g * utile / colore);
        led[i].b = (uint8_t)((uint32_t)led[i].b * utile / colore);
      }
    }
  }
};

}  // namespace sos
