// S.O.S. — firmware del monolite (ESP32, core Arduino-ESP32 3.x)
//
// Librerie (Gestore librerie di Arduino IDE): FastLED, DFRobotDFPlayerMini.
// WiFi, WebServer, DNSServer, LittleFS, HTTPClient e Preferences sono già nel core ESP32.
//
// Prima di caricarlo: compilare config.h, poi `python3 ../genera_pagina.py`
// per rigenerare pagina.h da telecomando.html.
//
// Cosa fa:
//  - crea la rete aperta "S.O.S." con portale automatico: chi si collega vede il telecomando
//  - riceve i messaggi (POST /api/messaggio), li salva in memoria e fa partire il lancio di luce
//  - se c'è la rete del parco, inoltra i messaggi salvati al server, uno alla volta
//  - risponde a GET /api/stato con la fase del monolite, per il telefono
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <LittleFS.h>
#include <HTTPClient.h>
#include <FastLED.h>
#include <DFRobotDFPlayerMini.h>
#include "config.h"
#include "effetti.h"
#include "pagina.h"

using namespace sos;

static Monolite monolite;
static CRGB leds[LED_TOTALI];
static WebServer server(80);
static DNSServer dns;
static DFRobotDFPlayerMini lettore;
static bool audioPronto = false;
static const char* CODA_FILE = "/messaggi.jsonl";
static uint32_t ultimoInoltro = 0;

// ---------- utilità ----------
static String jsonEscape(const String& s) {
  String o; o.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if (c == '\n') o += "\\n";
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}
// Estrae un campo stringa da un JSON piatto (il telecomando manda solo stringhe e un booleano)
static String campo(const String& json, const char* nome) {
  String chiave = String("\"") + nome + "\"";
  int i = json.indexOf(chiave); if (i < 0) return "";
  i = json.indexOf(':', i); if (i < 0) return "";
  i = json.indexOf('"', i); if (i < 0) return "";
  String v; bool esc = false;
  for (int k = i + 1; k < (int)json.length(); k++) {
    char c = json[k];
    if (esc) { v += (c == 'n') ? '\n' : c; esc = false; }
    else if (c == '\\') esc = true;
    else if (c == '"') break;
    else v += c;
  }
  v.trim();
  return v;
}
static void rispondi(int codice, const String& corpo) { server.send(codice, "application/json", corpo); }
static const char* nomeFase(Fase f) {
  switch (f) { case Fase::Carica: return "carica"; case Fase::Lancio: return "lancio"; case Fase::Scia: return "scia"; default: return "riposo"; }
}

// ---------- pagine e API ----------
static void paginaTelecomando() { server.send_P(200, "text/html; charset=utf-8", PAGINA_TELECOMANDO); }
static void portale() {   // Android, iPhone, Windows: qualunque indirizzo porta al telecomando
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}
static void stato() {
  rispondi(200, String("{\"fase\":\"") + nomeFase(monolite.fase()) + "\",\"coda\":" + monolite.inCoda() + "}");
}
static void nuovoMessaggio() {
  String corpo = server.arg("plain");
  if (corpo.length() == 0 || corpo.length() > 2048) return rispondi(400, "{\"errore\":\"dati non leggibili\"}");
  String testo = campo(corpo, "testo"), nome = campo(corpo, "nome"), email = campo(corpo, "email");
  if (testo.length() == 0 || testo.length() > 1200) return rispondi(400, "{\"errore\":\"messaggio vuoto o troppo lungo\"}");
  if (nome.length() == 0 || email.indexOf('@') < 1 || email.indexOf('.', email.indexOf('@')) < 0)
    return rispondi(400, "{\"errore\":\"nome o email mancanti\"}");
  if (corpo.indexOf("\"consenso\":true") < 0) return rispondi(400, "{\"errore\":\"consenso mancante\"}");

  // 1. salva: il messaggio non si perde anche se manca internet o salta la corrente
  File f = LittleFS.open(CODA_FILE, FILE_APPEND);
  if (!f) return rispondi(500, "{\"errore\":\"memoria piena\"}");
  f.printf("{\"testo\":\"%s\",\"nome\":\"%s\",\"email\":\"%s\",\"millis\":%lu}\n",
           jsonEscape(testo).c_str(), jsonEscape(nome).c_str(), jsonEscape(email).c_str(), (unsigned long)millis());
  f.close();

  // 2. lancio di luce: subito, oppure in coda se un lancio è già in corso
  bool subito = monolite.lancia(millis(), (const uint8_t*)testo.c_str(), testo.length());   // la firma di luce nasce dal testo
  int davanti = subito ? 0 : monolite.inCoda();
  rispondi(200, String("{\"ok\":true,\"coda\":") + davanti + "}");
}

// ---------- inoltro al server ----------
// Manda il primo messaggio salvato; se il server risponde 2xx lo toglie dal file.
static void inoltra() {
  if (strlen(SERVER_URL) == 0 || WiFi.status() != WL_CONNECTED) return;
  if (monolite.fase() != Fase::Riposo) return;   // niente rete durante il lancio: la luce non deve scattare
  File f = LittleFS.open(CODA_FILE, FILE_READ);
  if (!f || f.size() == 0) { if (f) f.close(); return; }
  String primo = f.readStringUntil('\n');
  String resto = f.readString();
  f.close();
  HTTPClient http;
  http.setTimeout(4000);
  if (!http.begin(SERVER_URL)) return;
  http.addHeader("Content-Type", "application/json");
  int codice = http.POST(primo);
  http.end();
  if (codice >= 200 && codice < 300) {
    File g = LittleFS.open(CODA_FILE, FILE_WRITE);
    if (g) { g.print(resto); g.close(); }
  }
}

// ---------- setup / loop ----------
void setup() {
  Serial.begin(115200);
  LittleFS.begin(true);

  FastLED.addLeds<WS2812B, PIN_STRISCIA_1, GRB>(leds + 0 * LED_STRISCIA, LED_STRISCIA);
  FastLED.addLeds<WS2812B, PIN_STRISCIA_2, GRB>(leds + 1 * LED_STRISCIA, LED_STRISCIA);
  FastLED.addLeds<WS2812B, PIN_STRISCIA_3, GRB>(leds + 2 * LED_STRISCIA, LED_STRISCIA);
  FastLED.addLeds<WS2812B, PIN_STRISCIA_4, GRB>(leds + 3 * LED_STRISCIA, LED_STRISCIA);
  FastLED.addLeds<WS2812B, PIN_ANELLO, GRB>(leds + INIZIO_ANELLO, LED_ANELLO);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, BUDGET_mA);   // seconda sicurezza oltre a quella del motore
  FastLED.clear(true);

  ledcAttach(PIN_UV, 5000, 8);   // PWM 5 kHz, 8 bit (API core 3.x)
  ledcWrite(PIN_UV, 0);

  Serial2.begin(9600, SERIAL_8N1, PIN_DF_RX, PIN_DF_TX);
  audioPronto = lettore.begin(Serial2);
  if (audioPronto) lettore.volume(VOLUME_AUDIO);
  Serial.println(audioPronto ? "audio pronto" : "DFPlayer non trovato: si va avanti senza suono");

  // Wi-Fi: rete aperta S.O.S. + (se configurata) rete del parco
  WiFi.mode(strlen(WIFI_PARCO_NOME) ? WIFI_AP_STA : WIFI_AP);
  WiFi.softAP(WIFI_SOS_NOME);
  if (strlen(WIFI_PARCO_NOME)) WiFi.begin(WIFI_PARCO_NOME, WIFI_PARCO_PASSWORD);
  dns.start(53, "*", WiFi.softAPIP());   // ogni nome porta al monolite: portale automatico

  server.on("/", HTTP_GET, paginaTelecomando);
  server.on("/api/stato", HTTP_GET, stato);
  server.on("/api/messaggio", HTTP_POST, nuovoMessaggio);
  server.onNotFound(portale);
  server.begin();

  monolite.avvia(millis());
  Serial.printf("S.O.S. pronto: rete \"%s\", indirizzo %s\n", WIFI_SOS_NOME, WiFi.softAPIP().toString().c_str());
}

void loop() {
  dns.processNextRequest();
  server.handleClient();

  static uint32_t ultimoFotogramma = 0;
  uint32_t ora = millis();
  if (ora - ultimoFotogramma >= 16) {          // ~60 fotogrammi al secondo
    ultimoFotogramma = ora;
    monolite.aggiorna(ora);
    memcpy(leds, monolite.led, sizeof(leds));    // RGB e CRGB hanno la stessa disposizione in memoria
    FastLED.show();
    ledcWrite(PIN_UV, monolite.uv);
    if (monolite.suonoCarica) { monolite.suonoCarica = false; if (audioPronto) lettore.play(1); }   // 0001.mp3 rombo
    if (monolite.suonoFirma)  { monolite.suonoFirma = false;  if (audioPronto) lettore.play(2); }   // 0002.mp3 firma
  }

  if (ora - ultimoInoltro > 30000) { ultimoInoltro = ora; inoltra(); }
}
