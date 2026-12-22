# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Dentro c'è una luce viva. Chi la tiene premuta la
sveglia, scrive un grido d'aiuto all'universo e lo guarda partire tra le stelle vere.
È una pagina web (`index.html`, il carattere `space-grotesk.woff2`, i dati `dati/stelle.js`, nove immagini
in `immagini/`, due suoni in `suoni/`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

1. Schermo nero. Una luce bianca con un alone di colori respira, si guarda intorno, ogni tanto fa un verso. L'invito "Tieni premuto" compare nell'alfabeto di bit e si traduce da solo, prima in una lingua e poi nell'altra. Se la tocchi appena, sobbalza e si sporge a guardare. Se nessuno la tocca, si addormenta.
2. Tieni premuto per 1,2 secondi: la luce corre sotto il dito, cresce, il telefono fa le fusa. Un arco si chiude intorno al dito. Poi si sveglia, e intorno compaiono le stelle.
3. Scrivi il tuo grido d'aiuto (massimo 140 caratteri). Ogni carattere diventa i suoi bit, ogni bit un punto su una sfera. Ogni tasto ha una nota.
4. Il telefono trasmette "S.O.S." in Morse: nove impulsi di luce che fanno punto e linea e tremano appena. Ogni impulso accende un'immagine: il mare che fiorisce, un fiume nella foresta, un'aurora, le piramidi, i campi coltivati, le città di notte, un'orma sulla Luna, la Terra che sorge, il puntino azzurro. Insieme partono suono, vibrazione e, se accesa, la torcia vera.
5. La sfera di bit si allarga alla velocità della luce: supera la distanza della Luna in 1,28 secondi. Poi lo sguardo si allontana molto più in fretta della luce: Sole, orbita di Nettuno, un giorno luce, un anno luce di vuoto, Proxima Centauri, cento, mille anni luce. Il grido resta un punto al centro.
6. Contatore dei km percorsi (299.792 km/s), anno in cui il grido sarà lontano quanto Proxima Centauri (4,2465 anni luce), anno prima del quale una risposta non può arrivare. Poi: **DON'T PANIC**.

Dopo si può esplorare: un dito per ruotare il cielo, due dita per avvicinarsi o allontanarsi, "Trova il grido" per tornare a vederlo.

Tra una scena e l'altra la transizione è una goccia: un contorno morbido, con il bordo che si apre in
tre colori, si allarga dal dito e mostra la scena nuova, oppure si chiude sul buio.

## L'alfabeto di bit

Ogni lettera è un quadrato di 3×3 celle. La cella al centro c'è sempre. Le otto intorno, in senso
orario da in alto a sinistra, sono accese dove il bit del carattere vale 1. Le scritte compaiono prima
in questo alfabeto e poi si traducono, una lettera alla volta. Sotto il testo che scrivi compare il tuo
grido in questi segni, uno per byte. Alla fine "niente panico" fa il giro delle lingue: italiano,
francese, tedesco, spagnolo, portoghese, inglese.

## Scheda di stile

- **Idea in una riga**: il tuo telefono è il monolite, e ti mostra quanto è lontano tutto.
- **Emozione**: vertigine.
- **Materiale**: il nero. **Luce**: bianca, viva. **Caratteri**: Space Grotesk per le frasi, monospaziato per i numeri.
- **Colori**: nero `#000000` (il vuoto), bianco `#f4f2ee` (la luce), ambra `#ffcf8f` (ciò che è vicino: la Terra, il grido appena partito, Don't Panic), azzurro-viola `#b6c6ff` (ciò che è lontano). Le stelle hanno il loro colore vero, dal blu al rosso. Le immagini restano a colori.
- **Tre livelli di luce**: buio di base; la luce viva come accento; le stelle come scintillio.
- **Un suono**: versi brevi e acuti, senza parole. **Un gesto**: tenere premuto.
- **Interfaccia**: essenziale. Niente cornici né bottoni: poche parole piccole, un solo pulsante pieno (Trasmetti). La scritta "Tieni premuto" compare solo se nessuno tocca per qualche secondo.

Riferimenti, una cosa presa da ognuno: il monolite di *2001* (la proporzione 1:4:9 e il silenzio);
*Powers of Ten* di Charles e Ray Eames (l'allontanamento per potenze di dieci: la somiglianza è voluta
e va dichiarata nei testi del bando); Ryoji Ikeda (il dato bianco su nero); il robot Cozmo (i piccoli
gesti che lo fanno sembrare vivo, qui senza faccia); il messaggio di Arecibo (il testo come griglia di bit);
le immagini raccolte dall'artista su Pinterest (la goccia morbida con il bordo iridescente; la nuvola di punti su una griglia di misura).

## Data art: tutto quello che si vede è un dato

| Cosa si vede | Che dato è | Da dove viene |
| --- | --- | --- |
| I punti | 109.400 stelle, ognuna alla sua posizione e distanza in tre dimensioni; grandezza = luminosità vera, tinta = colore della stella | catalogo HYG v4.1 (`dati/stelle.js`, preparato da `dati/estrai_cielo.py`) |
| I nomi | le stelle entro 4 parsec e le più luminose del cielo, con la distanza e l'anno in cui il grido sarà così lontano | catalogo HYG v4.1 (`dati/nomi.json`) |
| I cerchi | distanza della Luna (384.400 km), del Sole (1 unità astronomica), orbita di Nettuno (30,07 UA), 1 giorno luce, 1 anno luce, 100 anni luce | valori astronomici noti |
| La sfera di punti | il testo del grido in bit (UTF-8): un punto per bit, acceso se vale 1 | quello che la persona scrive |
| Il raggio della sfera | secondi passati dal lancio × velocità della luce, in tempo reale | orologio del telefono |
| Il righello a sinistra | scala logaritmica delle distanze: il triangolo è fin dove arriva lo sguardo, il segno ambra è dove si trova davvero il grido | calcolo |
| L'arco intorno al dito | il tempo di pressione: un giro = 1,2 secondi | il gesto |

Scelte fatte a mano, dichiarate: Proxima Centauri è a 4,2465 anni luce (il catalogo dice 4,227); una
stella senza nome (HIP 82724) non viene nominata; tre nomi sono resi più riconoscibili (Alpha Centauri,
Epsilon Eridani, 61 Cygni).

Limiti da dire: lo sguardo si allontana più veloce della luce, il grido no (lo dice anche l'opera).
La luce di un telefono si disperde: la sfera mostra la distanza che quella luce percorrerebbe, non la
prova che qualcuno possa riceverla. Il catalogo è fitto fino a qualche centinaio di anni luce: oltre,
le stelle ci sono ma non sono nel catalogo.

## Luce, suono, vibrazione: cosa fa l'essere di luce

| Momento | Luce | Suono | Vibrazione (Android) |
| --- | --- | --- | --- |
| Riposo | respiro irregolare, piccoli spostamenti, saltelli | un verso curioso ogni tanto | — |
| Tocco breve | sobbalza, poi si sporge verso il dito | verso di spavento, poi di curiosità | un tocco |
| Tenere premuto | corre sotto il dito, cresce, onde, arco | tono che sale | battiti che accelerano |
| Risveglio | scatto, compaiono le stelle | quattro note che salgono | cinque colpi |
| Scrivere | un battito a ogni tasto, la sfera cresce | una nota scelta dal byte | un tocco |
| Morse | nove immagini luminose, una per impulso | nota pura e crepitio | S.O.S. |
| Viaggio | la sfera si allarga, lo sguardo vola | la sonificazione di Perseo; una nota sempre più grave a ogni distanza | un tocco a ogni distanza |
| Don't Panic | un piccolo scatto di gioia | quattro note, poi il centro della Via Lattea | due colpi |

## Crediti di immagini e suoni

| N. | Impulso | Immagine | Fonte (identificativo NASA) |
| --- | --- | --- | --- |
| 1 | punto | fioritura di fitoplancton al largo del Sudafrica | NASA/GSFC, `GSFC_20171208_Archive_e001794` |
| 2 | punto | fiumi e foresta in Brasile dalla Stazione Spaziale | NASA/JSC, `iss009e15488` |
| 3 | punto | aurora boreale dalla Stazione Spaziale | NASA/JSC, `iss072e159172` |
| 4 | linea | Giza e le piramidi dalla Stazione Spaziale | NASA/JSC, `iss032e009123` |
| 5 | linea | campi irrigati a cerchio in Arabia Saudita | NASA/JSC, `s32-96-032` |
| 6 | linea | città di notte dalla Stazione Spaziale | NASA/JSC, `iss067e302248` |
| 7 | punto | orma di un astronauta sulla Luna, Apollo 11 | NASA/JSC, `as11-40-5877` |
| 8 | punto | la Terra che sorge sulla Luna, Apollo 8 | NASA/JSC, `as08-14-2383` |
| 9 | punto | "Pale Blue Dot Revisited", Voyager 1 | NASA/JPL-Caltech, `PIA23645` |

Le immagini vengono dalla libreria images.nasa.gov, sono ritagliate in verticale e schiarite mentre lampeggiano.

Suoni del viaggio (pagina "A Universe of Sound" di Chandra, chandra.si.edu/sound):
- `suoni/perseo.mp3`: sonificazione dell'ammasso di Perseo (le onde di pressione intorno al buco nero, riportate a note udibili), primi 30 secondi;
- `suoni/centro-galattico.mp3`: sonificazione del centro della Via Lattea, 44 secondi.

Credito: NASA/CXC/SAO/K. Arcand, SYSTEM Sounds (M. Russo, A. Santaguida). La pagina dei permessi di Chandra
dice che sul materiale Chandra non viene rivendicato alcun diritto d'autore e chiede il riconoscimento;
avverte anche che materiali di terzi possono avere diritti propri. **Prima del bando conviene scrivere a
cxcpub@cfa.harvard.edu per conferma sull'uso delle sonificazioni in un'opera.**

Le stelle vengono dal catalogo HYG v4.1 (astronexus/HYG-Database).

## Sicurezza e accessibilità

- **Lampi**: unità Morse di 220 ms, quindi al massimo 2,3 lampi al secondo (limite: 3). La luce sale in 70 ms e scende in 110 ms. Il tremolio della fiamma non supera mai l'8% della luce: resta sotto la soglia di un lampo.
- **Riduci movimento**: niente lampi (la luce si accende una volta, piano), niente tremolio, niente volo: il cielo intero compare subito, e la luce viva sta ferma.
- **Suono**: parte al primo tocco; il pulsante "Suono" lo spegne.
- **Tastiera e lettori di schermo**: Invio sveglia il monolite; gli stati vengono annunciati.
- **Lingue**: italiano e inglese semplice. Parte nella lingua del telefono.

## Cosa funziona dove

| Effetto | Android (Chrome) | iPhone (Safari) |
| --- | --- | --- |
| Luce dello schermo, 3D | sì | sì |
| Vibrazione | sì | no: restano luce e suono |
| Suono | sì | sì; **da provare** con il telefono in silenzioso |
| Torcia vera insieme al Morse | solo da sito HTTPS e con permesso della fotocamera; **da provare su un telefono vero** | no: lampeggia lo schermo |

## Prova automatica

```bash
cd prova && node prova.js <cartella di uscita>
```

38 controlli su telefoni simulati: 3D avviato, 109.400 stelle caricate, gesto, 140 caratteri, bit, alfabeto di bit,
nove immagini nel Morse,
9 impulsi S.O.S., mai 3 lampi al secondo, salita di almeno 70 ms, vibrazione in Morse, contatore,
sguardo da 3 secondi luce a mille anni luce, anni, "Trova il grido", inglese, schermo piccolo,
"riduci movimento", tastiera, nessuna risorsa esterna. Vibrazione, torcia e suono veri si possono
verificare solo su telefoni reali.

## Punti aperti

- Link pubblico (GitHub Pages va attivato dalle impostazioni del repository).
- Prova su un Android e un iPhone veri.
- Due schermi collegati (telefono e computer o proiezione): da fare, serve un piccolo servizio di collegamento.
- Conferma di Vito Lecci e del Parco Astronomico Sidereus: finché manca, i testi dicono "prototipo".
- Video di 1–2 minuti per il bando A MAZE. Awards 2027 (scadenza 10 gennaio 2027).
- Fase 2, installazione fisica: lastra nera 1:4:9 alta circa 90 cm con un telefono incassato.

La prima versione del progetto (monolite alto 225 cm con LED e scheda ESP32) è archiviata in `../sos-monolite/`.
