# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Chi lo tiene in mano lo sveglia, scrive un grido
d'aiuto all'universo e lo guarda partire. È una sola pagina web (`index.html` + il carattere
`space-grotesk.woff2`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

1. Schermo nero. Un bordo di luce calda respira, un respiro ogni 10 secondi.
2. Tieni premuto il monolite per 1,2 secondi: la luce si accende sotto il dito, il telefono vibra a battiti sempre più vicini e si sveglia.
3. Scrivi il tuo grido d'aiuto all'universo (massimo 140 caratteri).
4. Il telefono trasmette "S.O.S." in Morse con luce, vibrazione e suono.
5. Il grido sale come una luce, calda alla partenza e fredda in lontananza, e resta in cielo come una stella.
6. Un contatore mostra i km percorsi alla velocità della luce (299.792 km/s), l'anno in cui il grido
   sarà lontano quanto Proxima Centauri (4,2465 anni luce) e l'anno prima del quale una risposta non
   può arrivare (andata e ritorno). Poi: **DON'T PANIC**.

## Perché ogni scelta (i tre livelli di Don Norman)

| Livello | Scelta | Scopo emotivo |
| --- | --- | --- |
| Primo impatto | schermo nero, bordo caldo che respira piano | calma e mistero: l'oggetto sembra vivo ma non chiede nulla |
| Primo impatto | luce calda, mai bianca piena | vicinanza: è la luce di una stanza, non di un allarme |
| Gesto | tenere premuto, non toccare | impegno: per svegliarlo ci vuole un atto voluto, come una mano posata sulla pietra |
| Gesto | battiti che accelerano (vibrazione, onde di luce, tono che sale) | il telefono risponde al corpo: si sveglia perché lo stai toccando |
| Gesto | S.O.S. in Morse lento e morbido | il grido diventa rito: si aspetta, si guarda, non si può accelerare |
| Significato | la luce diventa fredda e piccola | distanza: quello che hai detto non è più tuo |
| Significato | i km che crescono e gli anni di attesa | la misura vera del silenzio dell'universo |
| Significato | "Don't Panic" come ultima parola | la risposta a un S.O.S. che per anni non può avere risposta |

## Sicurezza e accessibilità

- **Lampi**: unità Morse di 220 ms, quindi al massimo 2,3 lampi al secondo (limite: 3). La luce sale in 70 ms e scende in 110 ms, mai di colpo, e non è mai bianca piena.
- **Riduci movimento**: se è attivo sul telefono, niente lampi (la luce si accende una volta, piano), niente onde, niente luce che viaggia; i testi finali compaiono subito.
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

30 controlli su telefoni simulati: gesto, 140 caratteri, 9 impulsi S.O.S., mai 3 lampi al secondo,
vibrazione in Morse, contatore, anni, stella che resta dopo il ricaricamento, inglese, schermo piccolo,
"riduci movimento", tastiera, nessuna risorsa esterna. Vibrazione, torcia e suono veri si possono
verificare solo su telefoni reali.

## Punti aperti

- Conferma di Vito Lecci e del Parco Astronomico Sidereus: finché manca, i testi dicono "prototipo" e non promettono trasmissioni.
- Prova su un Android e un iPhone veri.
- Video di 1–2 minuti per il bando A MAZE. Awards 2027 (scadenza 10 gennaio 2027).
- Fase 2, installazione fisica: lastra nera 1:4:9 alta circa 90 cm con un telefono incassato.

La prima versione del progetto (monolite alto 225 cm con LED e scheda ESP32) è archiviata in `../sos-monolite/`.
