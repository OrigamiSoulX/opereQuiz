# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Chi lo tiene premuto lo sveglia, scrive un grido
d'aiuto all'universo e lo guarda partire, a colori, tra le stelle vere.
È una pagina web (`index.html`, il carattere `space-grotesk.woff2`, i dati in `dati/`, le immagini
in `immagini/`, due suoni in `suoni/`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

0. La soglia: un avviso breve (luce molto forte, immagini veloci) e la scelta. "Entra con la torcia" chiede il permesso e accende la torcia per un istante; "Entra senza torcia"; "Versione calma", senza lampi e senza immagini veloci.
1. Schermo nero, nessun simbolo al centro. La lastra è una membrana tesa che vibra appena: le linee che restano ferme disegnano S, O, S nell'alfabeto di onde. L'invito "Tieni premuto" compare solo dopo qualche secondo.
2. Tieni premuto per 1,2 secondi: le onde partono dal dito e si accendono. Poi una goccia si apre dal dito e mostra la scena nuova.
3. Si apre un occhio su uno sfondo senza linee: è la tastiera. Non ha contorni: ogni lettera è una macchia di colore che sfuma nella vicina. La pupilla sta al centro esatto dello schermo, dove poi si apre il cerchio delle immagini. Nell'iride, dentro ci sono le vocali, fuori le consonanti in ordine alfabetico. Mentre scrivi, le lettere più probabili si dilatano e si accendono; sotto l'occhio compaiono tre parole. Nella pupilla cresce il grido nell'alfabeto di onde. Un tocco sulla pupilla è lo spazio. **Tenuta premuta, la pupilla si dilata, inghiotte lo schermo e lancia**: è lo stesso gesto dell'inizio. Il grido è lungo al massimo 140 caratteri.
4. Il telefono trasmette "S.O.S." in Morse tre volte, per 25 secondi, e, se scelta, con la torcia. Dalla pupilla si apre la prima immagine. Poi corrono circa centocinquanta fotografie nitide a tutto schermo, con tagli netti e a tempo: due per ogni punto del Morse, uno solo nelle pause, una raffica a 12 al secondo tra un S.O.S. e l'altro. Si va dal microbo alla galassia: cambia tutto, il cerchio resta al suo posto. A ogni impulso la luce della foto sale al massimo e l'immagine dà un piccolo colpo in avanti. Alla fine tutto si chiude nel punto da cui parte il viaggio.
5. Il grido è un cerchio di colori, un arco per ogni lettera: si allarga alla velocità della luce e supera la distanza della Luna in 1,28 secondi. Poi lo sguardo si allontana molto più in fretta: Sole, orbita di Nettuno, un anno luce di vuoto, le stelle vicine, mille anni luce. Il colore dello spazio fa il giro dei nove colori. Sullo schermo ci sono solo la grafica e i nomi dei luoghi. Tre frasi compaiono al centro, una alla volta, e svaniscono.
6. Alla fine compaiono al centro le possibilità che qualcuno senta: tra 0,4% e 47% che nella galassia ci sia qualcun altro; quasi 0 che senta proprio questo grido. La risposta è il titolo: **DON'T PANIC**, e poi la stessa frase in italiano, francese, tedesco, spagnolo e portoghese, una alla volta, ognuna nel suo colore. Poi resta il cielo, che si può girare con un dito, e due parole: "Un altro grido" e "Attestato".

Tra una scena e l'altra la transizione è una goccia: un contorno morbido, con il bordo che si apre in
tre colori, si allarga dal dito e mostra la scena nuova, oppure si chiude sul buio.

## I colori

Nove colori, un giro intero della ruota: blu del mare, verde acqua, verde, giallo, arancio, rosso,
magenta, viola, indaco. Sono i nove impulsi di ogni S.O.S.

Ogni lettera ha il suo colore: dalla a alla z si fa un giro intero della ruota. È il colore della sua
cellula nell'occhio e del suo arco, nel cerchio del grido e nell'attestato. Così ogni
grido ha colori suoi.

Le immagini sono state colorate prima, una volta per tutte: quelle in bianco e nero prendono il colore
del punto del racconto in cui stanno, quelle già colorate lo tengono e diventano più vive. **Limite da
dire**: le fotografie in bianco e nero, le lune e le galassie grigie non sono colorate "com'erano":
hanno una tinta scelta dall'opera.

## L'alfabeto di onde e l'occhio

La scrittura aliena non è fatta di segni tracciati da una mano, ma di vibrazioni. Ogni lettera è una goccia
che vibra: i suoi otto bit sono otto onde possibili intorno al bordo, da due a nove creste. Dove il bit vale
1 l'onda c'è, dove vale 0 manca. Una frase non è una fila di lettere: le gocce stanno una dentro l'altra,
come gli anelli di un albero, e il grido intero è una forma sola. La stessa idea muove la lastra a riposo:
otto onde in otto direzioni, una per bit. Le scritte compaiono prima in questo alfabeto e poi si traducono.
Parente da dichiarare: le figure di Chladni (la sabbia sulle lastre che vibrano) e, per l'idea di una frase
circolare, il film *Arrival*; qui però la forma non è disegnata, si calcola dai bit.

La tastiera è un occhio, disegnato dalla scheda grafica come un tessuto vivo: le cellule si spartiscono lo
spazio e chi è più probabile ne prende di più (dopo "univ" si accende la E). È aliena da vedere, ma ha una
regola che si impara subito: **vocali dentro, consonanti fuori in ordine alfabetico, in senso orario**. Conta
l'angolo, non la forma: ogni cellula è uno spicchio intero, largo circa 48 punti su un telefono normale,
più di un tasto comune. Nei quattro angoli: punto, domanda, numeri e accenti, cancella (oltre il vuoto si torna
al monolite). È più lenta di una QWERTY per chi scrive tanto; per una frase va bene, e la lentezza è parte del gesto.

Le parole proposte vengono da `dati/parole.js`: le 5000 parole più usate in italiano e in inglese
(elenchi di frequenza di hermitdave/FrequencyWords, da OpenSubtitles 2018, licenza CC BY-SA 4.0),
senza volgarità. La tastiera propone le più frequenti che cominciano come la parola in corso, anche
senza accenti: scrivendo "perche" propone "perché".

Il campo di testo resta quello vero, con `inputmode="none"`: così il telefono non apre la sua
tastiera, ma una tastiera fisica funziona lo stesso. La maiuscola arriva da sola all'inizio e dopo un
punto. Tenendo premuta una vocale arriva l'accento. Dal secondo strato si può richiamare la tastiera
del telefono, per chi scrive in un altro alfabeto o usa un lettore di schermo.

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
- **Materiale**: il nero. **Luce**: il colore. **Caratteri**: Space Grotesk per le frasi, monospaziato per i numeri.
- **Colori**: il nero `#000000` (il vuoto) e nove colori pieni, un giro della ruota (tinte 200, 165, 110, 52, 28, 0, 318, 272, 228). Testo chiaro `#f4f2ee`; ambra `#ffcf8f` per "tu sei qui" e per la riga sul prototipo. Le stelle hanno il loro colore vero, reso più vivo.
- **Tre livelli di luce**: buio di base; il colore come accento; le stelle come scintillio.
- **Un suono**: versi brevi e acuti, senza parole. **Un gesto**: tenere premuto.
- **Interfaccia**: essenziale. Niente cornici né bottoni: la membrana, il testo, l'occhio. Poche parole piccole. La scritta "Tieni premuto" compare solo se nessuno tocca per qualche secondo.

Riferimenti, una cosa presa da ognuno: il monolite di *2001* (la proporzione 1:4:9 e il silenzio);
*Powers of Ten* di Charles e Ray Eames (l'allontanamento per potenze di dieci: la somiglianza è voluta
e va dichiarata nei testi del bando); Ryoji Ikeda (il dato bianco su nero); il robot Cozmo (i piccoli
gesti che lo fanno sembrare vivo, qui senza faccia); l'occhio di HAL 9000 (lo sguardo della macchina; qui è un'iride viva e a colori);
il prisma che apre la luce bianca nei colori (somiglia alla copertina di *The Dark Side of the Moon*: qui i colori sono nove e hanno un significato);
le immagini raccolte dall'artista su Pinterest (la goccia morbida con il bordo iridescente; la nuvola di punti su una griglia di misura).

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
| Le linee sulla lastra e le forme nella pupilla | i bit delle lettere: un'onda per ogni bit acceso | S, O, S a riposo; poi quello che la persona scrive |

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
| Riposo | la membrana vibra e disegna S, O, S | — | — |
| Tocco breve | un'onda parte dal dito | verso di spavento, poi di curiosità | un tocco |
| Tenere premuto | le onde si addensano sotto il dito e si accendono | tono che sale | battiti che accelerano |
| Risveglio | si apre l'occhio, compaiono le stelle | quattro note che salgono | cinque colpi |
| Scrivere | la cellula si accende, le lettere probabili si dilatano, il grido cresce nella pupilla | una nota scelta dal byte | un tocco |
| Lanciare | la pupilla si dilata e inghiotte lo schermo | tono che sale | tre colpi |
| Morse | circa centocinquanta fotografie nitide, tagli netti a tempo; a ogni impulso la luce della foto sale al massimo, e la torcia si accende | nota pura, crepitio, un colpo di tamburo a ogni impulso, un tocco secco a ogni taglio | S.O.S. tre volte |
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

## Sicurezza e accessibilità

- **Avviso all'inizio**: compare prima di tutto, con la "Versione calma" a un tocco.
- **Lampi del Morse**: unità di 250 ms, quindi 2 al secondo (limite: 3). La luce sale in 70 ms e scende in 100 ms. La torcia segue lo stesso ritmo.
- **Quanta luce**: la luminanza media dello schermo durante la trasmissione è circa 0,48 su 1; nei picchi arriva a 0,90. La luce moltiplica la foto: non la copre di bianco, quindi il dettaglio resta.
- **Immagini veloci**: cambiano fino a 12 volte al secondo, con tagli netti. Le foto sono pareggiate nella luce (`dati/luce.py`). In più **l'opera si misura da sola**: prima di trasmettere simula ogni taglio con la regola WCAG 2.3.1 e sceglie l'immagine che non supera il limite; se non ce n'è una adatta, il taglio salta. Misura fotogramma per fotogramma su tre scelte casuali: la zona che supera i 3 lampi al secondo occupa dal 12% al 16% della finestra di riferimento (limite: 25%); lampi rossi sotto l'1%. Senza questa scelta si arrivava al 63%. **È una misura nostra, non una certificazione**: prima di una mostra conviene un controllo con uno strumento riconosciuto (PEAT o Harding) e un avviso all'ingresso.
- **Versione calma e «Riduci movimento»**: niente lampi e niente immagini veloci (i nove colori si accendono una volta, piano), niente tremolio, niente volo: il cielo intero compare subito, e la membrana e l'occhio stanno fermi.
- **Suono**: parte al primo tocco; si regola con il volume del telefono.
- **Colore**: nessuna informazione passa solo dal colore. Le lettere sono scritte nelle cellule, i luoghi hanno un nome.
- **Tastiera e lettori di schermo**: Invio sveglia il monolite; gli stati vengono annunciati.
- **Lingue**: italiano e inglese semplice. Parte nella lingua del telefono.

## Cosa funziona dove

| Effetto | Android (Chrome) | iPhone (Safari) |
| --- | --- | --- |
| Luce dello schermo, 3D | sì | sì |
| Vibrazione | sì | no: restano luce e suono |
| Suono | sì | sì; **da provare** con il telefono in silenzioso |
| Torcia vera insieme al Morse | sì, con il permesso della fotocamera; **da provare su un telefono vero** | solo se quel Safari dichiara di conoscere la torcia; **da verificare**. Altrimenti lampeggia lo schermo |

**Luminosità e torcia, cosa può fare una pagina web.** Non può alzare la luminosità del telefono: per questo la
soglia chiede di metterla al massimo. Può mostrare immagini molto chiare. Non può accendere la torcia da sola appena si apre
il QR code: il browser vuole un tocco e un "Consenti". Dopo il primo permesso, di solito, basta il tocco.
Un'installazione con un telefono nostro può avere tutto già concesso.

## Prova automatica

```bash
cd prova && node prova.js <cartella di uscita>        # tutto
node prova.js <cartella di uscita> 1                    # solo una parte, da 1 a 5
```

61 controlli su telefoni simulati: 3D avviato, 109.400 stelle caricate, avviso, gesto, occhio, lancio tenendo premuto, parole proposte,
140 caratteri, almeno 120 immagini diverse in un grido, trasmissione a colori, S.O.S. tre volte, mai 3 lampi al secondo, tagli misurati prima di trasmettere,
salita di almeno 70 ms, vibrazione in Morse, km del grido, frasi al centro che svaniscono, sguardo da
3 secondi luce a mille anni luce, anni, titolo in più lingue, attestato, inglese, schermo piccolo,
torcia (finta), versione calma, "riduci movimento", tastiera fisica, nessuna risorsa esterna. Vibrazione, torcia, suono e fluidità veri
si possono verificare solo su telefoni reali.

## Punti aperti

- Link pubblico (GitHub Pages va attivato dalle impostazioni del repository).
- Prova su un Android e un iPhone veri.
- Due schermi collegati (telefono e computer o proiezione): da fare, serve un piccolo servizio di collegamento.
- Immagini: manca una bomba atomica; pochi animali del mare.
- Controllo dei lampi con uno strumento riconosciuto, prima di mostrare l'opera in pubblico.
- Conferma di Vito Lecci e del Parco Astronomico Sidereus: finché manca, i testi dicono "prototipo".
- Open Badge vero: servono un ente che lo rilascia, un servizio che lo firma e la trasmissione vera (vedi "L'attestato").
- Video di 1–2 minuti per il bando A MAZE. Awards 2027 (scadenza 10 gennaio 2027).
- Fase 2, installazione fisica: lastra nera 1:4:9 alta circa 90 cm con un telefono incassato.

La prima versione del progetto (monolite alto 225 cm con LED e scheda ESP32) è archiviata in `../sos-monolite/`.
