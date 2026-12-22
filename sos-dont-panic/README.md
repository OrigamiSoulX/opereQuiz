# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Dentro c'è una luce viva. Chi la tiene premuta la
sveglia, scrive un grido d'aiuto all'universo e lo guarda partire tra le stelle vere.
È una pagina web (`index.html`, il carattere `space-grotesk.woff2`, i dati `dati/stelle.js`, nove immagini
in `immagini/`, due suoni in `suoni/`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

1. Schermo nero. Al centro vive un segno del nostro alfabeto: un quadratino di 3×3 celle che dice S·O·S una lettera alla volta, si sposta, sobbalza se lo tocchi appena, si addormenta se nessuno lo tocca. L'invito "Tieni premuto" compare solo dopo qualche secondo, e si traduce da solo da una lingua all'altra.
2. Tieni premuto per 1,2 secondi: il segno corre sotto il dito e le sue otto celle si accendono una dopo l'altra. Il telefono fa le fusa. Poi una goccia dal bordo iridescente si apre dal dito e mostra la scena nuova.
3. Sullo schermo restano solo il testo e la nostra tastiera, che non è una tastiera a righe: è una zattera di bolle di sapone che galleggiano sull'acqua. Le bolle si attirano appena, si appoggiano una all'altra con pareti piatte come nella schiuma, si spingono via quando ne tocchi una e tornano piano al loro posto. Stanno su una spirale come i semi di un girasole, con le lettere più usate al centro. In alto, tre bolle più lunghe propongono la parola che stai scrivendo. Scrivi il tuo grido d'aiuto (massimo 140 caratteri). La bolla ambra con la freccia trasmette; quella con la freccia a sinistra cancella, e se non c'è più nulla da cancellare riporta al monolite.
4. Il telefono trasmette "S.O.S." in Morse: nove impulsi di luce, e a ogni impulso un'immagine. Le immagini sono 427, in nove capitoli, e a ogni grido se ne sceglie una per capitolo: il mare, la terra e il cielo, gli animali, le prime opere dell'uomo, l'arte e il lavoro, le città e le ferite, la Luna, la Terra da lontano, i pianeti.
5. La sfera di bit si allarga alla velocità della luce e supera la distanza della Luna in 1,28 secondi. Poi lo sguardo si allontana molto più in fretta: Sole, orbita di Nettuno, un anno luce di vuoto, le stelle vicine, mille anni luce. Sullo schermo ci sono solo il cielo e i nomi dei luoghi. Al centro passano tre frasi, una alla volta, e svaniscono.
6. Alla fine, al centro, il titolo: **DON'T PANIC**, e poi la stessa frase in italiano, francese, tedesco, spagnolo e portoghese, una alla volta, grande, senza sottotitoli. Poi anche questo svanisce e resta il cielo, con accanto al centro i km percorsi dal grido (299.792 km/s).

Dopo si può esplorare: un dito per ruotare il cielo, due dita per avvicinarsi o allontanarsi, "Trova il grido" per tornare a vederlo.

Tra una scena e l'altra la transizione è una goccia: un contorno morbido, con il bordo che si apre in
tre colori, si allarga dal dito e mostra la scena nuova, oppure si chiude sul buio.

## L'alfabeto di bit

Ogni lettera è un quadrato di 3×3 celle. La cella al centro c'è sempre. Le otto intorno, in senso
orario da in alto a sinistra, sono accese dove il bit del carattere vale 1. Le scritte compaiono prima
in questo alfabeto e poi si traducono, una lettera alla volta. Sotto il testo che scrivi compare il tuo
grido in questi segni. Alla fine il titolo "Don't Panic" fa il giro delle lingue: italiano, francese,
tedesco, spagnolo, portoghese.

La tastiera è nostra e non è convenzionale: 32 bolle su una spirale di fillotassi (angolo aureo), in
ordine di frequenza delle lettere, più due bolle fisse negli angoli (cancella, trasmetti) e una piccola
per cifre, accenti e simboli. La fisica è quella di una zattera di bolle: una molla debole riporta
ogni bolla al suo posto, le bolle vicine si attirano appena e si respingono quando si schiacciano,
l'acqua smorza il movimento e una corrente lenta le fa oscillare. Dove due bolle si toccano il
contorno diventa piatto. Il bordo ha i colori di un velo di sapone che gira piano.

Le parole proposte vengono da `dati/parole.js`: le 5000 parole più usate in italiano e in inglese
(elenchi di frequenza di hermitdave/FrequencyWords, da OpenSubtitles 2018, licenza CC BY-SA 4.0),
senza volgarità. La tastiera propone le più frequenti che cominciano come la parola in corso, anche
senza accenti: scrivendo "perche" propone "perché".

Il campo di testo resta quello vero, con `inputmode="none"`: così il telefono non apre la sua
tastiera, ma una tastiera fisica funziona lo stesso. La maiuscola arriva da sola all'inizio e dopo un
punto. Tenendo premuta una vocale arriva l'accento. Dal secondo strato si può richiamare la tastiera
del telefono, per chi scrive in un altro alfabeto o usa un lettore di schermo.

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
| La scritta accanto al centro | i km percorsi dal grido, in tempo reale | orologio del telefono |
| Le celle del segno mentre tieni premuto | il tempo di pressione: otto celle = 1,2 secondi | il gesto |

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
| Riposo | il segno dice S·O·S, respira, si sposta, saltella | un verso curioso ogni tanto | — |
| Tocco breve | sobbalza, poi si sporge verso il dito | verso di spavento, poi di curiosità | un tocco |
| Tenere premuto | corre sotto il dito, le otto celle si accendono, onde | tono che sale | battiti che accelerano |
| Risveglio | scatto, compaiono le stelle | quattro note che salgono | cinque colpi |
| Scrivere | un battito a ogni tasto, la sfera cresce | una nota scelta dal byte | un tocco |
| Morse | nove immagini luminose, una per impulso | nota pura e crepitio | S.O.S. |
| Viaggio | la sfera si allarga, lo sguardo vola | la sonificazione di Perseo; una nota sempre più grave a ogni distanza | un tocco a ogni distanza |
| Don't Panic | un piccolo scatto di gioia | quattro note, poi il centro della Via Lattea | due colpi |

## Crediti di immagini e suoni

Le immagini sono 427, tutte da archivi che le rilasciano senza diritti o in pubblico dominio. L'elenco
completo, con titolo, autore, licenza e pagina di origine di ognuna, è in `immagini/elenco.json`.

| Fonte | Quante | Cosa | Licenza |
| --- | --- | --- | --- |
| NASA (images.nasa.gov) | 224 | la Terra dallo spazio, la Luna, i pianeti | pubblico dominio, secondo le linee guida NASA |
| Cleveland Museum of Art, Open Access | 112 | opere di molte culture: maschere, Buddha, vasi greci, mosaici, miniature, dipinti, incisioni | CC0 |
| Library of Congress | 53 | fotografie storiche: lavoro minorile, tempeste di polvere, rovine di guerra, baraccopoli, fabbriche, grattacieli, ponti, piramidi | raccolte FSA/OWI, National Child Labor Committee, Detroit Publishing, Bain, Matson, Civil War: pubblico dominio o senza restrizioni note |
| iNaturalist | 38 | animali, piante, funghi | solo fotografie CC0 |

| Capitolo | Impulso | Tema | Immagini |
| --- | --- | --- | --- |
| 1 | punto | il mare | 26 |
| 2 | punto | la terra e il cielo | 66 |
| 3 | punto | gli animali | 24 |
| 4 | linea | le prime opere dell'uomo | 73 |
| 5 | linea | l'arte e il lavoro | 78 |
| 6 | linea | le città e le ferite | 92 |
| 7 | punto | la Luna | 26 |
| 8 | punto | la Terra da lontano | 19 |
| 9 | punto | i pianeti | 23 |

Dentro ci sono cose belle e cose brutte: un leopardo che mangia la preda, una carcassa dipinta, la Morte
di Dürer, i dannati, rovine di guerra, trincee, corazzate, bambini al lavoro in fabbrica, baraccopoli,
campi distrutti dall'erosione. Non ci sono fotografie di cadaveri né di violenza su persone
riconoscibili: negli archivi consultati non le ho cercate, perché qui un'immagine lampeggia per meno
di un secondo, senza contesto, e il telefono può essere in mano a un bambino. È una scelta di cura, e
l'artista può cambiarla. Le immagini vengono ritagliate in verticale e schiarite mentre lampeggiano.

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

45 controlli su telefoni simulati: 3D avviato, 109.400 stelle caricate, gesto, tastiera di bolle, parole proposte, 140 caratteri,
nove immagini nel Morse, frasi al centro che svaniscono,
9 impulsi S.O.S., mai 3 lampi al secondo, salita di almeno 70 ms, vibrazione in Morse, contatore,
sguardo da 3 secondi luce a mille anni luce, anni, "Trova il grido", inglese, schermo piccolo,
"riduci movimento", tastiera, nessuna risorsa esterna. Vibrazione, torcia e suono veri si possono
verificare solo su telefoni reali.

## Punti aperti

- Link pubblico (GitHub Pages va attivato dalle impostazioni del repository).
- Prova su un Android e un iPhone veri.
- Due schermi collegati (telefono e computer o proiezione): da fare, serve un piccolo servizio di collegamento.
- Immagini: mancano gli animali del mare e una bomba atomica; gli archivi raggiungibili da qui non li avevano in pubblico dominio.
- Conferma di Vito Lecci e del Parco Astronomico Sidereus: finché manca, i testi dicono "prototipo".
- Video di 1–2 minuti per il bando A MAZE. Awards 2027 (scadenza 10 gennaio 2027).
- Fase 2, installazione fisica: lastra nera 1:4:9 alta circa 90 cm con un telefono incassato.

La prima versione del progetto (monolite alto 225 cm con LED e scheda ESP32) è archiviata in `../sos-monolite/`.
