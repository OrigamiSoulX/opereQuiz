# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Chi lo tiene premuto lo sveglia, scrive un grido
d'aiuto all'universo e lo guarda partire, a colori, tra le stelle vere.
È una pagina web (`index.html`, i caratteri in `caratteri/`, i dati in `dati/`, le immagini
in `immagini/`, due suoni in `suoni/`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

0. All'apertura c'è solo l'avviso sulla luce, in basso, con la "Versione calma" a un tocco. Niente da accettare. La torcia è già scelta: dopo un secondo e mezzo il browser chiede da solo il permesso. Chi dice no va avanti con la luce dello schermo.
1. Lo schermo è pieno di schiuma, come nella vasca da bagno: circa 200 bolle, tutte sullo stesso piano. Si toccano e si schiacciano, ma nessuna copre un'altra. Dentro ognuna c'è un universo diverso (spirali, buchi neri, nebulose, sistemi solari, reti di galassie, segni della nostra lingua); negli angoli tra le grandi si attaccano grappoli di piccole. Quella al centro è il nostro: il bordo vibra con le onde di S, O, S e dentro gira la Via Lattea. L'avviso sta in una bolla vuota tutta sua. Ogni tanto una bolla scoppia e ne nasce un'altra; con un tocco breve la fai scoppiare tu. Mentre le immagini si caricano suona una melodia.
2. Tieni premuta una bolla qualsiasi: cresce, spinge tutte le altre fuori dallo schermo e si entra nella scrittura.
3. La tastiera è una ragnatela cosmica intorno a un buco nero: migliaia di punti a colori uniti da fili, come nel finale. Ogni tasto e ogni lettera del grido è una costellazione. Dentro le vocali, fuori le consonanti in ordine alfabetico. Sopra non c'è scritto nulla: compare solo quello che scrivi. Ogni lettera nasce nella lingua aliena e si decifra in circa 0,8 secondi. Un filo di luce unisce le lettere che scrivi; nel buio al centro resta la costellazione di tutto il grido. Un tocco sul buco nero è lo spazio; **tenuto premuto, lancia**. Il grido è lungo al massimo 140 caratteri.
4. Il telefono trasmette "S.O.S." in Morse tre volte, per 25 secondi, e con la torcia se c'è il permesso. Dal buco nero escono circa centocinquanta fotografie, dal microbo alla galassia. Ogni foto è fatta di grani: è nitida quando sta ferma, poi si sbriciola e sotto c'è già la prossima. Alla fine tutto si richiude nel punto da cui parte il viaggio.
5. Il grido è un cerchio di colori che si allarga alla velocità della luce. Lo sguardo invece vola: Terra e Luna, il Sole e i pianeti, le sonde Voyager, le stelle vicine, nebulose, un buco nero, la Via Lattea intera, Andromeda, fino alla ragnatela cosmica. Ogni corpo è un pallino di luce colorato con il suo nome. Ci sono solo la grafica e i nomi dei luoghi. Le frasi compaiono al centro, si decifrano e svaniscono.
6. Alla fine: le possibilità che qualcuno senta (tra 0,4% e 47% che nella galassia ci sia qualcun altro; quasi 0 che senta proprio questo grido). La risposta è il titolo: **DON'T PANIC**, in sei lingue, una alla volta. Poi resta il cielo, che si gira con un dito, e due parole: "Un altro grido" e "Attestato".

## I colori

Nove colori, un giro intero della ruota: blu del mare, verde acqua, verde, giallo, arancio, rosso,
magenta, viola, indaco. Sono i nove impulsi di ogni S.O.S.

Ogni lettera ha il suo colore: dalla a alla z si fa un giro intero della ruota. È il colore della sua
cellula nell'occhio e del suo arco, nel cerchio del grido e nell'attestato. Così ogni
grido ha colori suoi.

Le fotografie non hanno più nessun filtro colore. Quelle a colori hanno i colori loro, quelle in bianco e nero
restano in bianco e nero. L'opera tocca solo la luce: schiarisce le foto buie e le pareggia tra loro.

## SOS Onda: una lingua che è un font

`caratteri/SOS-Onda.ttf` è un font vero: si installa sul computer e si usa in qualsiasi programma.
Lo costruisce `dati/font_onda.py`.

- **Ogni lettera è un sistema solare fatto di bit.** Il bordo ha un'onda per ogni bit acceso (da 2 a 9 creste), sull'orbita interna c'è un pianeta per ogni bit acceso, al centro un nucleo.
- **Una parola è un segno solo.** La prima lettera sta al centro, le altre le crescono intorno come orbite. Lo fa il font da solo mentre si scrive (regola "calt"). Fino a 9 lettere per segno, poi ne comincia un altro. Con le "alternative contestuali" spente le lettere restano separate.
- Vale un byte per carattere (Latin-1), quindi copre italiano, inglese e gli accenti usati nell'opera.
- È un codice, non una lingua con una sua grammatica: cambia la scrittura, non le parole.

**Da decidere dall'artista**: nome definitivo e licenza del font.

## I caratteri che si leggono

- **SOS Stelle**, nostro, per i tasti e il grido: ogni lettera è una costellazione. Lo costruisce `dati/font_stelle.py`: assottiglia le lettere di Major Mono fino alla linea di mezzo e mette una stella su punte, incroci e curve. Sono due file: fili e stelle insieme, e solo le stelle, così hanno colori diversi. Essendo un'opera derivata da Major Mono, resta sotto la stessa licenza libera (SIL OFL).
- **Major Mono Display** (SIL OFL) per i titoli e le parole proposte.
- **Kode Mono** (SIL OFL) per frasi, luoghi e testi piccoli.

## La tastiera

È una ragnatela di circa 4000 punti intorno a un buco nero, disegnata dalla scheda grafica. Ogni punto si lega al più
vicino, la stessa regola della ragnatela del finale; ma **questa è inventata, quella del finale è vera**. Vicino a una lettera i punti
prendono il suo colore. Il buco nero piega le posizioni come una lente gravitazionale: quando lo tieni premuto si allarga e
spinge via tutto. Mentre scrivi, le lettere più probabili si accendono e sotto compaiono tre parole. La regola si impara subito: **vocali dentro, consonanti fuori in ordine alfabetico, in senso
orario**. Nei quattro angoli: punto, domanda, numeri e accenti, cancella. È più lenta di una QWERTY per chi scrive
tanto; per una frase va bene, e la lentezza è parte del gesto.

Le parole proposte vengono da `dati/parole.js`: le 5000 parole più usate in italiano e in inglese
(hermitdave/FrequencyWords, da OpenSubtitles 2018, licenza CC BY-SA 4.0), senza volgarità.
Scrivendo "perche" propone "perché".

Il campo di testo resta quello vero, con `inputmode="none"`: il telefono non apre la sua tastiera, ma una tastiera
fisica funziona. Tenendo premuta una vocale arriva l'accento. Dal secondo strato si richiama la tastiera del telefono,
per chi scrive in un altro alfabeto o usa un lettore di schermo.

## L'attestato

Alla fine, toccando "Attestato", compare sullo schermo un'immagine che si può salvare, condividere o
tenere premuta: un anello con un arco per ogni byte del grido, nel
colore della sua lettera, e otto punti per i suoi otto bit. Il testo del grido non c'è. Dice la data,
quanti caratteri e quanti bit, e dice la verità: "Prototipo: il grido non è stato trasmesso nello
spazio con un'antenna".

**Non è un Open Badge.** Un Open Badge vero (standard 1EdTech) ha bisogno di tre cose che oggi mancano:
un ente che lo rilascia, con nome e indirizzo web; un servizio che firma o ospita un attestato per ogni
persona, cioè un piccolo server o una piattaforma di badge; e un fatto vero da attestare. Finché la
trasmissione radio non è confermata, un badge che dice "ha inviato un messaggio nello spazio" sarebbe
falso. Quando la trasmissione sarà vera, l'immagine è già pronta per diventare il disegno del badge.

## Scheda di stile

- **Idea in una riga**: il tuo telefono è il monolite, e ti mostra quanto è lontano tutto.
- **Emozione**: vertigine.
- **Materiale**: il nero. **Luce**: il colore. **Caratteri**: SOS Stelle e SOS Onda, i nostri; Major Mono Display e Kode Mono.
- **Colori**: il nero `#000000` (il vuoto) e nove colori pieni, un giro della ruota (tinte 200, 165, 110, 52, 28, 0, 318, 272, 228). Testo chiaro `#f4f2ee`; ambra `#ffcf8f` per "tu sei qui" e per la riga sul prototipo. Le stelle hanno il loro colore vero, reso più vivo.
- **Tre livelli di luce**: buio di base; il colore come accento; le stelle come scintillio.
- **Un suono**: versi brevi e acuti, senza parole. **Un gesto**: tenere premuto.
- **Interfaccia**: essenziale. Niente cornici né bottoni: la bolla, il testo, il buco nero. Poche parole piccole.

Riferimenti, una cosa presa da ognuno: il monolite di *2001* (la proporzione 1:4:9 e il silenzio);
*Powers of Ten* di Charles e Ray Eames (l'allontanamento per potenze di dieci: la somiglianza è voluta
e va dichiarata nei testi del bando); Ryoji Ikeda (il dato bianco su nero); il robot Cozmo (i piccoli
gesti che lo fanno sembrare vivo, qui senza faccia); *Arrival* (la frase circolare; qui la forma si calcola dai bit) e le figure di Chladni; il buco nero di *Interstellar* (la forma del disco, che viene dalla fisica);
le immagini raccolte dall'artista su Pinterest: la bolla luminosa calda da un lato e fredda dall'altro, la nebulosa di grani, le immagini veloci intorno a un cerchio fermo.

## Data art: tutto quello che si vede è un dato

| Cosa si vede | Che dato è | Da dove viene |
| --- | --- | --- |
| I punti | 109.400 stelle, ognuna alla sua posizione e distanza in tre dimensioni; grandezza = luminosità vera, tinta = colore della stella | catalogo HYG v4.1 (`dati/stelle.js`, preparato da `dati/estrai_cielo.py`) |
| I nomi | le stelle entro 4 parsec e le più luminose del cielo, con la distanza e l'anno in cui il grido sarà così lontano | catalogo HYG v4.1 (`dati/nomi.json`) |
| I cerchi | distanza della Luna (384.400 km), del Sole (1 unità astronomica), orbita di Nettuno (30,07 UA), 1 giorno luce, 1 anno luce, 100 anni luce | valori astronomici noti |
| Il cerchio del grido | il testo del grido in byte (UTF-8): un arco per byte, nel colore della sua lettera; gli spazi restano vuoti | quello che la persona scrive |
| Il colore di una cellula, di un punto, di un arco | il valore del byte: 26 passi per un giro della ruota dei colori | quello che la persona scrive |
| Il raggio del cerchio | secondi passati dal lancio × velocità della luce, in tempo reale | orologio del telefono |
| La scritta accanto al centro | i km percorsi dal grido, in tempo reale | orologio del telefono |
| Il bordo della bolla e i segni nel buco nero | i bit delle lettere: un'onda per ogni bit acceso | S, O, S a riposo; poi quello che la persona scrive |
| La melodia dell'attesa | il ritmo è S.O.S. in Morse; le note vengono dai byte delle lettere; il suono si apre con le immagini già caricate | caricamento e testo |
| I pianeti | posizione approssimata di oggi intorno al Sole, distanza vera | elementi orbitali medi |
| Nebulose e buchi neri | direzione e distanza vere (approssimate, segnate con ~) | valori astronomici pubblicati |
| Sonde Voyager 1 e 2, telescopio Webb | distanza di oggi (stimata da quella di inizio 2026 e dalla velocità), direzione approssimata | NASA/JPL, EarthSky |
| La ragnatela cosmica | 44.782 galassie vere (`dati/galassie.js`, da `dati/ragnatela.py`). Il colore dice quanto è affollata la zona; i fili uniscono galassie vicine | 2MASS Redshift Survey (Huchra e altri 2012), Sloan Digital Sky Survey DR18 |

**La schiuma è immaginazione.** Che esistano altri universi è un'ipotesi: nessuno li ha mai osservati. Di vero c'è la forma:
le pareti tra le bolle seguono la regola geometrica della schiuma (diagramma di potenza), e alcune bolle contengono fotografie NASA di nebulose e galassie del nostro universo.

**Cosa non è in scala o non è una foto.** I pianeti e le nebulose sono disegnati molto più grandi del vero, se no non
si vedrebbero. La Via Lattea intera è un modello di 46.000 punti: nessuno l'ha mai fotografata da fuori. I buchi neri
sono disegnati.

**La ragnatela cosmica è vera, ma è una fetta.** Si vede uno strato di universo spesso circa 200 milioni di anni luce: tutto insieme
coprirebbe i fili. Le zone nere ai lati non sono vuote: lì mancano le misure (anche perché la Via Lattea copre la vista).
La distanza di ogni galassia è stimata dalla velocità con cui si allontana. Negli ammassi l'allungamento dovuto alle
velocità interne è stato corretto. I fili sono una linea nostra tra galassie vicine, non un oggetto fotografato.

Scelte fatte a mano, dichiarate: Proxima Centauri è a 4,2465 anni luce (il catalogo dice 4,227); una
stella senza nome (HIP 82724) non viene nominata; tre nomi sono resi più riconoscibili (Alpha Centauri,
Epsilon Eridani, 61 Cygni).

Le possibilità che qualcuno senta: Sandberg, Drexler e Ord, *Dissolving the Fermi Paradox* (arXiv:1806.02404, 2018), stimano
tra 53% e 99,6% la probabilità di essere soli nella galassia, cioè senza altre civiltà rilevabili. L'opera mostra il resto:
tra 0,4% e 47%. È una stima su ciò che non sappiamo, non una misura. «Quasi 0», per questo grido, è un giudizio nostro:
nessuno lo ha calcolato.

Limiti da dire: lo sguardo si allontana più veloce della luce, il grido no (lo dice anche l'opera).
La luce di un telefono si disperde: il cerchio mostra la distanza che quella luce percorrerebbe, non la
prova che qualcuno possa riceverla. Il catalogo è fitto fino a qualche centinaio di anni luce: oltre,
le stelle ci sono ma non sono nel catalogo.

## Luce, suono, vibrazione: cosa fa il segno

| Momento | Luce | Suono | Vibrazione (Android) |
| --- | --- | --- | --- |
| Riposo | un mare di bolle, ognuna un universo; quella al centro vibra con le onde di S, O, S | la melodia, dopo il primo tocco | — |
| Tocco breve | la bolla toccata scoppia e ne nasce un'altra | verso di spavento, poi di curiosità | un tocco |
| Tenere premuto | la bolla sotto il dito cresce e spinge via le altre | tono che sale | battiti che accelerano |
| Risveglio | la bolla inghiotte lo schermo, compare il buco nero | quattro note che salgono | cinque colpi |
| Scrivere | la lettera nasce aliena e si decifra, il gas si accende, il segno cresce nel buco nero | una nota scelta dal byte | un tocco |
| Lanciare | il buco nero inghiotte lo schermo | tono che sale | tre colpi |
| Morse | circa centocinquanta fotografie di grani, a tempo; a ogni impulso la luce della foto sale al massimo, e la torcia si accende | nota pura, crepitio, un colpo di tamburo a ogni impulso, un tocco secco a ogni taglio | S.O.S. tre volte |
| Viaggio | il cerchio del grido si allarga, lo sguardo vola | la sonificazione di Perseo; una nota sempre più grave a ogni distanza | un tocco a ogni distanza |
| Don't Panic | un piccolo scatto di gioia | quattro note, poi il centro della Via Lattea | due colpi |

## Crediti di immagini e suoni

Le immagini sono 657. L'elenco completo, con titolo, autore, licenza e pagina di origine di ognuna, è
in `immagini/elenco.json`. **41 immagini della Wellcome Collection sono CC BY 4.0**: si possono usare
e modificare, ma l'autore va citato (l'elenco lo fa, e va portato anche nei materiali del bando).

| Fonte | Quante | Cosa | Licenza |
| --- | --- | --- | --- |
| NASA (images.nasa.gov) | 270 | macchine, Terra, Luna, pianeti, nebulose, galassie | pubblico dominio, secondo le linee guida NASA |
| Cleveland Museum of Art, Open Access | 162 | piatti, monete, specchi, medaglie, maschere, elmi, orologi | CC0 |
| iNaturalist | 150 | microbi, fiori, funghi, lumache, ragni, animali | solo fotografie CC0 |
| Wellcome Collection | 43 | cellule, pollini, virus, occhi | 41 CC BY 4.0, 1 CC0, 1 pubblico dominio |
| Library of Congress | 32 | fotografie storiche: lavoro, fabbriche, guerra, rovine | raccolte FSA/OWI, Detroit Publishing, Bain, Matson: pubblico dominio o senza restrizioni note |

Online servono solo i 24 pacchetti di `immagini/pacchi/`, preparati da `dati/impacchetta.py`: a ogni grido se
ne scaricano 8, circa 4 MB. I file `.webp` singoli servono per guardare e cambiare le immagini.

L'ordine del racconto: il microscopico, l'acqua, i fiori, la terra, i piccoli animali, gli animali, gli
oggetti, la storia, le macchine, la Terra da lontano, i mondi, il profondo.

Un programma ha cercato il cerchio in circa 3500 fotografie; la scelta finale è stata fatta a occhio.
Ogni immagine è allineata sul suo cerchio. Quelle senza un cerchio (rovine, lavoro, battaglie, deserti)
sono viste dentro un tondo, come da un oblò: così restano anche le cose brutte.
Non ci sono fotografie di cadaveri né di violenza su persone riconoscibili: qui un'immagine dura meno di
un decimo di secondo, senza contesto, e il telefono può essere in mano a un bambino. È una scelta di
cura, e l'artista può cambiarla.

L'idea di far correre immagini diverse intorno a una forma ferma viene da un video indicato
dall'artista su Pinterest (circa 12 immagini al secondo, 43 secondi, dal microbo alla galassia). La somiglianza è forte e va
dichiarata: di nuovo qui ci sono il Morse, il colore, la luce del telefono e il viaggio che ne esce.

Suoni del viaggio (pagina "A Universe of Sound" di Chandra, chandra.si.edu/sound):
- `suoni/perseo.mp3`: sonificazione dell'ammasso di Perseo (le onde di pressione intorno al buco nero, riportate a note udibili), primi 30 secondi;
- `suoni/centro-galattico.mp3`: sonificazione del centro della Via Lattea, 44 secondi.

Credito: NASA/CXC/SAO/K. Arcand, SYSTEM Sounds (M. Russo, A. Santaguida). La pagina dei permessi di Chandra
dice che sul materiale Chandra non viene rivendicato alcun diritto d'autore e chiede il riconoscimento;
avverte anche che materiali di terzi possono avere diritti propri. **Prima del bando conviene scrivere a
cxcpub@cfa.harvard.edu per conferma sull'uso delle sonificazioni in un'opera.**

Le stelle vengono dal catalogo HYG v4.1 (astronexus/HYG-Database).
Le galassie vengono dal 2MASS Redshift Survey (Huchra e altri 2012, dall'archivio HEASARC della NASA) e dalla Sloan Digital Sky Survey, DR18 (www.sdss.org).

## Sicurezza e accessibilità

- **Avviso all'inizio**: è l'unico testo lungo della prima schermata, con la "Versione calma" a un tocco.
- **Lampi del Morse**: unità di 250 ms, quindi 2 al secondo (limite: 3). La luce sale in 70 ms e scende in 100 ms. La torcia segue lo stesso ritmo.
- **Quanta luce**: la luminanza media dello schermo durante la trasmissione è circa 0,32 su 1; nei picchi arriva a 0,75. È meno della versione con i filtri (0,48): di più, i colori veri si lavano via.
- **Immagini veloci**: cambiano fino a 12 volte al secondo; ogni foto si sbriciola sulla successiva. Le foto sono pareggiate nella luce (`dati/luce.py`). In più **l'opera si misura da sola**: prima di trasmettere simula ogni cambio con la regola WCAG 2.3.1 e sceglie l'immagine che non supera il limite; se non ce n'è una adatta, il taglio salta. Misura fotogramma per fotogramma su tre scelte casuali: la zona che supera i 3 lampi al secondo occupa dal 18% al 19% della finestra di riferimento (limite: 25%); lampi rossi sotto l'1%. **È una misura nostra, non una certificazione**: prima di una mostra conviene un controllo con uno strumento riconosciuto (PEAT o Harding) e un avviso all'ingresso.
- **Versione calma e «Riduci movimento»**: niente lampi e niente immagini veloci (i nove colori si accendono una volta, piano), niente tremolio, niente volo: il cielo intero compare subito, e le bolle e il buco nero stanno fermi.
- **Suono**: parte al primo tocco; si regola con il volume del telefono.
- **Colore**: nessuna informazione passa solo dal colore. Le lettere sono scritte, i luoghi hanno un nome.
- **Tastiera e lettori di schermo**: Invio sveglia il monolite; gli stati vengono annunciati.
- **Lingue**: italiano e inglese semplice. Parte nella lingua del telefono.

## Cosa funziona dove

| Effetto | Android (Chrome) | iPhone (Safari) |
| --- | --- | --- |
| Luce dello schermo, 3D | sì | sì |
| Vibrazione | sì | no: restano luce e suono |
| Suono | sì | sì; **da provare** con il telefono in silenzioso |
| Torcia vera insieme al Morse | sì, con il permesso della fotocamera; **da provare su un telefono vero** | solo se quel Safari dichiara di conoscere la torcia; **da verificare**. Altrimenti lampeggia lo schermo |

**Luminosità e torcia, cosa può fare una pagina web.** Non può alzare la luminosità del telefono: per questo
conviene metterla al massimo. Può mostrare immagini molto chiare. Non può accendere la torcia senza un "Consenti" della
persona: la pagina lo chiede da sola appena si apre. Il primo suono invece ha sempre bisogno di un tocco.
Un'installazione con un telefono nostro può avere tutto già concesso.

## Prova automatica

```bash
cd prova && node prova.js <cartella di uscita>        # tutto
node prova.js <cartella di uscita> 1                    # solo una parte, da 1 a 5
```

71 controlli su telefoni simulati: 3D avviato, 109.400 stelle caricate, font alieno, avviso, gesto, buco nero, decifrazione, melodia, lancio tenendo premuto, parole proposte,
140 caratteri, almeno 120 immagini diverse in un grido, trasmissione a colori, S.O.S. tre volte, mai 3 lampi al secondo, cambi misurati prima di trasmettere,
salita di almeno 70 ms, vibrazione in Morse, km del grido, frasi al centro che svaniscono, sguardo da
3 secondi luce alla ragnatela cosmica, anni, titolo in più lingue, attestato, inglese, schermo piccolo,
torcia (finta), versione calma, "riduci movimento", tastiera fisica, nessuna risorsa esterna. Vibrazione, torcia, suono e fluidità veri
si possono verificare solo su telefoni reali.

## Video per il bando

`media/video-bando.mp4`: 1 minuto e 54 secondi, 1920×1080, didascalie in inglese, suono vero dell'opera. È una sola
ripresa del prototipo al computer, fotogramma per fotogramma: **non dimostra** la fluidità su un telefono vero.
Lampi misurati con `video/lampi.py` (stima, non uno strumento certificato): al massimo il 2,6% dello schermo del
telefono supera i 3 lampi al secondo; il limite usato è il 25%.

Per rifarlo (per esempio per aggiungere un nome):

```
export SOS_OUT=/tmp/sos-video
node video/cart.js                      # cartelli e didascalie
node video/film.js audio                # suono, in tempo reale
node video/film.js video 30 finale      # immagini, circa 4 minuti
bash video/monta.sh /tmp/sos-video/video.mp4
python3 video/lampi.py /tmp/sos-video/video.mp4
```

## Punti aperti

- Link pubblico su Vercel, poi il QR code definitivo.
- Prova su un Android e un iPhone veri: torcia, permesso, suono e soprattutto fluidità dei grani.
- Nome e licenza del font SOS Onda.
- Due schermi collegati (telefono e computer o proiezione): da fare, serve un piccolo servizio di collegamento.
- Immagini: manca una bomba atomica; pochi animali del mare.
- Controllo dei lampi con uno strumento riconosciuto, prima di mostrare l'opera in pubblico.
- Trasmissione vera nello spazio: nessun partner confermato. Finché manca, i testi dicono "prototipo".
- Open Badge vero: servono un ente che lo rilascia, un servizio che lo firma e la trasmissione vera (vedi "L'attestato").
- Video di 1–2 minuti per il bando A MAZE. Awards 2027 (scadenza 10 gennaio 2027).
- Restituzione fisica, proposta in corso: "buco nero", cubo nero di 84 mm sospeso in un cubo trasparente di 15 cm.
  La luce viola esce dai segni del QR, disegnati a gocce. Simulazioni: `media/buco-nero-1.jpg` e `-2.jpg`; disegno dei
  fori: `media/buco-nero-fori.svg` (link di prova, da rifare con quello definitivo); generatore: `dati/buco-nero.py`.
  I fori tondi separati non si leggono da vicino. È un QR chiaro su nero: da provare su più telefoni prima di tagliare.
  Prima versione con etichette: `media/cubo-iridescente.jpg` e `media/cubo-trasparente.jpg`.
- Fase 2, installazione fisica: lastra nera 1:4:9 alta circa 90 cm con un telefono incassato.

La prima versione del progetto (monolite alto 225 cm con LED e scheda ESP32) è archiviata in `../sos-monolite/`.
