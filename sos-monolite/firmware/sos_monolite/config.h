// config.h — impostazioni da compilare prima di caricare il firmware
#pragma once

// Rete Wi-Fi del parco (per inoltrare i messaggi al server). Vuoto = solo rete S.O.S.
#define WIFI_PARCO_NOME     ""
#define WIFI_PARCO_PASSWORD ""

// Rete aperta creata dal monolite: chi si collega vede subito il telecomando
#define WIFI_SOS_NOME "S.O.S."

// Dove inoltrare i messaggi (POST JSON). Vuoto = restano solo nella memoria del monolite.
// [DA DEFINIRE con Vito: indirizzo del suo archivio o del suo modulo]
#define SERVER_URL ""

// Pin (ESP32-DevKitC). Le uscite LED passano dal 74AHCT125 alimentato a 5 V.
#define PIN_STRISCIA_1 13
#define PIN_STRISCIA_2 14
#define PIN_STRISCIA_3 27
#define PIN_STRISCIA_4 26
#define PIN_ANELLO     33
#define PIN_UV         25   // gate del MOSFET IRLZ44N
#define PIN_DF_RX      16   // ESP32 RX2 <- TX del DFPlayer
#define PIN_DF_TX      17   // ESP32 TX2 -> RX del DFPlayer (con resistenza da 1 kΩ)

#define VOLUME_AUDIO 22     // 0..30
