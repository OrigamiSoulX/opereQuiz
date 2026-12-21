# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Chi lo tiene in mano lo sveglia, scrive un grido
d'aiuto all'universo e lo guarda partire. È una sola pagina web (`index.html` + il carattere
`space-grotesk.woff2`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

1. Schermo nero. Un bordo di luce calda respira, un respiro ogni 10 secondi.
2. Tieni premuto il monolite per 1,2 secondi: la luce sotto il dito rivela la mappa, il telefono vibra a battiti sempre più vicini e si sveglia.
3. Scrivi il tuo grido d'aiuto all'universo (massimo 140 caratteri). Mentre scrivi, il testo diventa dato: ogni carattere i suoi byte, ogni byte otto bit.
4. Il telefono trasmette "S.O.S." in Morse con luce, vibrazione e suono. Sotto, il segnale viene disegnato mentre parte.
5. Il grido sale come una riga di bit, calda vicino alla Terra e fredda in lontananza. La sua altezza è la distanza che la luce ha davvero percorso da quel momento.
6. Un contatore mostra i km percorsi (299.792 km/s), l'anno in cui il grido sarà lontano quanto Proxima Centauri (4,2465 anni luce) e l'anno prima del quale una risposta non può arrivare. Poi: **DON'T PANIC**.

## Data art: tutto quello che si vede è un dato

| Cosa si vede | Che dato è | Da dove viene |
| --- | --- | --- |
| I punti in alto | le 31 stelle entro 4 parsec: posizione orizzontale = ascensione retta, altezza = distanza (scala lineare da 1 a 13 anni luce), grandezza = magnitudine apparente, tinta = tipo spettrale | catalogo HYG v4.1 (`dati/stelle.json`, estratto con `dati/estrai_stelle.py`) |
| Il righello in basso | tempo-luce in scala logaritmica, da un decimo di secondo a un anno | calcolo |
| Luna, Sole, orbita di Nettuno | 384.400 km (distanza media), 1 unità astronomica, 30,07 unità astronomiche | valori astronomici noti |
| La riga di punti | il testo del grido in bit (UTF-8), otto celle per byte; la lunghezza della riga è la lunghezza del testo | quello che la persona scrive |
| L'altezza della riga | secondi passati dal lancio × velocità della luce, in tempo reale | orologio del telefono |
| Il colore della riga | la distanza: caldo alla Terra, freddo da un anno luce in poi | calcolo |
| L'anno accanto a ogni stella | l'anno in cui il grido sarà lontano quanto quella stella | data del lancio + distanza |
| I byte in esadecimale sotto il testo | gli stessi byte, scritti come li scriverebbe uno strumento | quello che la persona scrive |
| "T+ 00:00:09 · 0,0195 UA" | tempo dal lancio e distanza in unità astronomiche | orologio del telefono |
| La mira su una stella | ascensione retta, declinazione, tipo spettrale e magnitudine di quella stella; all'inizio è su Proxima, toccando un'altra stella si sposta | catalogo HYG v4.1 |
| L'arco intorno al dito | quanto manca al risveglio: un giro completo = 1,2 secondi | tempo di pressione |
| La linea a onde durante il Morse | il segnale S.O.S. che il telefono sta emettendo | lo stesso segnale che comanda luce, suono e vibrazione |

Due scelte fatte a mano, dichiarate: Proxima Centauri è a 4,2465 anni luce (il catalogo dice 4,227) e una
stella senza nome del catalogo (HIP 82724) è esclusa. Tra il righello e le stelle la scala cambia: il
salto è segnato dalle due linee tratteggiate a "1 anno luce".

Un limite da dire: la luce di un telefono si spande in tutte le direzioni e si perde. La riga è la
distanza che quella luce percorrerebbe, non la prova che qualcuno possa riceverla.

## Perché ogni scelta (i tre livelli di Don Norman)

| Livello | Scelta | Scopo emotivo |
| --- | --- | --- |
| Primo impatto | schermo nero, bordo caldo che respira piano | calma e mistero: l'oggetto sembra vivo ma non chiede nulla |
| Primo impatto | cornice, righelli e numeri piccoli da strumento di missione, niente decorazioni | fiducia e straniamento: sembra uno strumento spaziale, quindi quello che mostra è vero |
| Gesto | tenere premuto, non toccare | impegno: per svegliarlo ci vuole un atto voluto, come una mano posata sulla pietra |
| Gesto | la luce sotto il dito rivela la mappa; battiti che accelerano | il telefono risponde al corpo: il cielo compare perché lo stai toccando |
| Gesto | scrivere e vedere il testo diventare bit | distacco: le parole smettono di essere tue e diventano segnale |
| Gesto | S.O.S. in Morse lento e morbido | il grido diventa rito: si aspetta, si guarda, non si può accelerare |
| Significato | la riga supera la Luna in 1,28 secondi, poi rallenta sulla scala | meraviglia e poi misura: la luce è velocissima e l'universo è enorme |
| Significato | gli anni scritti accanto alle stelle | la misura vera del silenzio: 2031, 2032, 2034… |
| Significato | "Don't Panic" come ultima parola | la risposta a un S.O.S. che per anni non può avere risposta |

## Sicurezza e accessibilità

- **Lampi**: unità Morse di 220 ms, quindi al massimo 2,3 lampi al secondo (limite: 3). La luce sale in 70 ms e scende in 110 ms, mai di colpo, e non è mai bianca piena.
- **Riduci movimento**: se è attivo sul telefono, niente lampi (la luce si accende una volta, piano) e niente onde; i testi finali compaiono subito. La riga del grido si muove comunque, lentamente, perché è un dato come le lancette di un orologio.
- **Tastiera e lettori di schermo**: Invio sveglia il monolite; gli stati vengono annunciati.
- **Lingue**: italiano e inglese semplice. Parte nella lingua del telefono; il pulsante in alto la cambia.

## Cosa funziona dove

| Effetto | Android (Chrome) | iPhone (Safari) | Alternativa |
| --- | --- | --- | --- |
| Luce dello schermo | sì | sì | — |
| Vibrazione | sì | no | onde di luce sotto il dito, bordo che pulsa, suono |
| Suono (ronzio, Morse) | sì, se la persona lo accende | sì, se la persona lo accende; **da provare** con il telefono in silenzioso | luce e simboli Morse sullo schermo |
| Torcia vera | solo da sito HTTPS e con permesso della fotocamera; **da provare su un telefono vero** | no | lo schermo che pulsa |
| Puntare il telefono al cielo | non fatto | non fatto | si decide dopo le prove |

## Prova automatica

```bash
cd prova && node prova.js <cartella di uscita>
```

33 controlli su telefoni simulati: gesto, 140 caratteri, conteggio di byte e bit, esadecimale, telemetria, mira su una stella, 9 impulsi S.O.S., mai 3 lampi
al secondo, vibrazione in Morse, contatore, anni, grido che resta dopo il ricaricamento, inglese, schermo piccolo,
"riduci movimento", tastiera, nessuna risorsa esterna. Vibrazione, torcia e suono veri si possono
verificare solo su telefoni reali.

## Punti aperti

- Conferma di Vito Lecci e del Parco Astronomico Sidereus: finché manca, i testi dicono "prototipo" e non promettono trasmissioni.
- Prova su un Android e un iPhone veri.
- Video di 1–2 minuti per il bando A MAZE. Awards 2027 (scadenza 10 gennaio 2027).
- Fase 2, installazione fisica: lastra nera 1:4:9 alta circa 90 cm con un telefono incassato.

La prima versione del progetto (monolite alto 225 cm con LED e scheda ESP32) è archiviata in `../sos-monolite/`.
