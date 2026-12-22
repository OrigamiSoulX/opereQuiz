# S.O.S. – Don't Panic

Prototipo dell'opera: **il telefono è il monolite**. Chi lo tiene premuto lo sveglia, scrive un grido
d'aiuto all'universo e lo guarda partire, a colori, tra le stelle vere.
È una pagina web (`index.html`, il carattere `space-grotesk.woff2`, i dati in `dati/`, le immagini
in `immagini/`, due suoni in `suoni/`), senza server e senza risorse esterne.

> Prototipo. Il telefono trasmette "S.O.S." con luce, suono e vibrazione. Nessun messaggio viene
> ancora inviato nello spazio con un'antenna, e quello che si scrive resta solo sul telefono.

## L'esperienza

1. Schermo nero. Al centro vive un segno: un quadratino di 3×3 celle, nove celle in nove colori. Dice S·O·S una lettera alla volta, si sposta, sobbalza se lo tocchi appena, si addormenta se nessuno lo tocca. L'invito "Tieni premuto" compare solo dopo qualche secondo.
2. Tieni premuto per 1,2 secondi: il segno corre sotto il dito, le celle si accendono una dopo l'altra e intorno si allarga una luce colorata. Poi una goccia dal bordo iridescente si apre dal dito e mostra la scena nuova.
3. Sullo schermo restano solo il testo e la tastiera: bolle di sapone trasparenti e iridescenti che galleggiano a onda, una per lettera. Mentre scrivi, le lettere più probabili si gonfiano. Il grido è lungo al massimo 140 caratteri. In alto, tre bolle più lunghe propongono la parola. Tra il testo e le bolle c'è solo il segno, che mostra l'ultima lettera nel suo alfabeto. La bolla grande con la freccia in su trasmette; quella con la freccia a sinistra cancella, e se non c'è più nulla da cancellare riporta al monolite.
4. Il telefono trasmette "S.O.S." in Morse tre volte, per 21 secondi. Una goccia si apre su un cerchio, e il cerchio non si sposta più: dentro corrono circa duecento immagini, da 3 a 12 al secondo, dal microbo ai fiori, agli animali, alle opere, alle guerre, alle macchine, ai pianeti, alle galassie. Cambia tutto, il cerchio resta. Un alone di luce colorata batte il Morse. Alla fine tutto si chiude nel punto da cui parte il viaggio.
5. Il grido è un cerchio di colori, un arco per ogni lettera: si allarga alla velocità della luce e supera la distanza della Luna in 1,28 secondi. Poi lo sguardo si allontana molto più in fretta: Sole, orbita di Nettuno, un anno luce di vuoto, le stelle vicine, mille anni luce. Il colore dello spazio fa il giro dei nove colori. Sullo schermo ci sono solo la grafica e i nomi dei luoghi. Tre frasi compaiono al centro, una alla volta, e svaniscono.
6. Alla fine, al centro, il titolo: **DON'T PANIC**, e poi la stessa frase in italiano, francese, tedesco, spagnolo e portoghese, una alla volta, ognuna nel suo colore. Poi resta il cielo, che si può girare con un dito, e due parole: "Un altro grido" e "Attestato".

Tra una scena e l'altra la transizione è una goccia: un contorno morbido, con il bordo che si apre in
tre colori, si allarga dal dito e mostra la scena nuova, oppure si chiude sul buio.

## I colori

Nove colori, un giro intero della ruota: blu del mare, verde acqua, verde, giallo, arancio, rosso,
magenta, viola, indaco. Sono le nove celle del segno e i nove impulsi di ogni S.O.S.

Ogni lettera ha il suo colore: dalla a alla z si fa un giro intero della ruota. È il colore della sua
bolla sulla tastiera e del suo arco, nel cerchio del grido e nell'attestato. Così ogni
grido ha colori suoi.

Le immagini sono state colorate prima, una volta per tutte: quelle in bianco e nero prendono il colore
del punto del racconto in cui stanno, quelle già colorate lo tengono e diventano più vive. **Limite da
dire**: le fotografie in bianco e nero, le lune e le galassie grigie non sono colorate "com'erano":
hanno una tinta scelta dall'opera.

## L'alfabeto di bit e la tastiera

Ogni lettera è un quadrato di 3×3 celle. La cella al centro c'è sempre. Le otto intorno, in senso
orario da in alto a sinistra, sono accese dove il bit del carattere vale 1. Le scritte compaiono prima
in questo alfabeto e poi si traducono, una lettera alla volta.

La tastiera è nostra. Da vedere non è convenzionale: bolle di sapone che galleggiano a onda, disegnate
dalla scheda grafica come pellicole sottili (il colore nasce dallo spessore del velo, che scorre).
Da usare sì: l'ordine delle lettere è quello che le dita conoscono già (QWERTY). In basso: cancella,
numeri e simboli, spazio, punto, trasmetti.

**Le bolle ascoltano.** Per ogni lettera l'opera conta quante parole d'uso comune continuano così, e
gonfia quelle più probabili: dopo "univ" cresce la E. La previsione non è un menu, è la forma della
tastiera; e una bolla più grande è anche più facile da toccare. Una molla riporta ogni bolla al suo
posto, le bolle si respingono quando si toccano, e dove si toccano nasce una parete piatta.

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
- **Interfaccia**: essenziale. Niente cornici né bottoni: il segno, il testo, le bolle. Poche parole piccole. La scritta "Tieni premuto" compare solo se nessuno tocca per qualche secondo.

Riferimenti, una cosa presa da ognuno: il monolite di *2001* (la proporzione 1:4:9 e il silenzio);
*Powers of Ten* di Charles e Ray Eames (l'allontanamento per potenze di dieci: la somiglianza è voluta
e va dichiarata nei testi del bando); Ryoji Ikeda (il dato bianco su nero); il robot Cozmo (i piccoli
gesti che lo fanno sembrare vivo, qui senza faccia); il messaggio di Arecibo (il testo come griglia di bit);
il prisma che apre la luce bianca nei colori (somiglia alla copertina di *The Dark Side of the Moon*: qui i colori sono nove e hanno un significato);
le immagini raccolte dall'artista su Pinterest (la goccia morbida con il bordo iridescente; la nuvola di punti su una griglia di misura).

## Data art: tutto quello che si vede è un dato

| Cosa si vede | Che dato è | Da dove viene |
| --- | --- | --- |
| I punti | 109.400 stelle, ognuna alla sua posizione e distanza in tre dimensioni; grandezza = luminosità vera, tinta = colore della stella | catalogo HYG v4.1 (`dati/stelle.js`, preparato da `dati/estrai_cielo.py`) |
| I nomi | le stelle entro 4 parsec e le più luminose del cielo, con la distanza e l'anno in cui il grido sarà così lontano | catalogo HYG v4.1 (`dati/nomi.json`) |
| I cerchi | distanza della Luna (384.400 km), del Sole (1 unità astronomica), orbita di Nettuno (30,07 UA), 1 giorno luce, 1 anno luce, 100 anni luce | valori astronomici noti |
| Il cerchio del grido | il testo del grido in byte (UTF-8): un arco per byte, nel colore della sua lettera; gli spazi restano vuoti | quello che la persona scrive |
| Il colore di una bolla, di un punto, di un arco | il valore del byte: 26 passi per un giro della ruota dei colori | quello che la persona scrive |
| Il raggio del cerchio | secondi passati dal lancio × velocità della luce, in tempo reale | orologio del telefono |
| La scritta accanto al centro | i km percorsi dal grido, in tempo reale | orologio del telefono |
| Le celle del segno mentre tieni premuto | il tempo di pressione: otto celle = 1,2 secondi | il gesto |

Scelte fatte a mano, dichiarate: Proxima Centauri è a 4,2465 anni luce (il catalogo dice 4,227); una
stella senza nome (HIP 82724) non viene nominata; tre nomi sono resi più riconoscibili (Alpha Centauri,
Epsilon Eridani, 61 Cygni).

Limiti da dire: lo sguardo si allontana più veloce della luce, il grido no (lo dice anche l'opera).
La luce di un telefono si disperde: il cerchio mostra la distanza che quella luce percorrerebbe, non la
prova che qualcuno possa riceverla. Il catalogo è fitto fino a qualche centinaio di anni luce: oltre,
le stelle ci sono ma non sono nel catalogo.

## Luce, suono, vibrazione: cosa fa il segno

| Momento | Luce | Suono | Vibrazione (Android) |
| --- | --- | --- | --- |
| Riposo | il segno dice S·O·S, respira, si sposta, saltella | un verso curioso ogni tanto | — |
| Tocco breve | sobbalza, poi si sporge verso il dito | verso di spavento, poi di curiosità | un tocco |
| Tenere premuto | corre sotto il dito, le otto celle si accendono, onde | tono che sale | battiti che accelerano |
| Risveglio | scatto, compaiono le stelle | quattro note che salgono | cinque colpi |
| Scrivere | un battito a ogni tasto, le lettere probabili si gonfiano, il segno mostra la lettera, lo sfondo prende il suo colore | una nota scelta dal byte | un tocco |
| Morse | circa duecento immagini intorno a un cerchio fermo; un alone colorato batte S.O.S. tre volte | nota pura, crepitio, un tocco a ogni immagine che diventa un fremito | S.O.S. tre volte |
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

- **Lampi del Morse**: unità di 220 ms, quindi al massimo 2,3 al secondo (limite: 3). La luce sale in 70 ms e scende in 110 ms; tra un impulso e l'altro resta al 66%.
- **Immagini veloci**: cambiano fino a 12 volte al secondo. Per non creare lampi hanno tutte la stessa luce (disco chiaro, intorno scuro) e ognuna si scioglie nella successiva. Misura fotogramma per fotogramma con la regola WCAG 2.3.1, su tre scelte casuali: la zona che supera i 3 lampi al secondo occupa dal 3% all'11% della finestra di riferimento (limite: 25%); lampi rossi sotto l'1%. **È una misura nostra, non una certificazione**: prima di una mostra conviene un controllo con uno strumento riconosciuto (PEAT o Harding) e un avviso all'ingresso.
- **Riduci movimento**: niente lampi e niente immagini veloci (i nove colori si accendono una volta, piano), niente tremolio, niente volo: il cielo intero compare subito, e il segno e le bolle stanno fermi.
- **Suono**: parte al primo tocco; si regola con il volume del telefono.
- **Colore**: nessuna informazione passa solo dal colore. Le lettere sono scritte sulle bolle, i luoghi hanno un nome.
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
cd prova && node prova.js <cartella di uscita>        # tutto
node prova.js <cartella di uscita> 1                    # solo una parte, da 1 a 4
```

47 controlli su telefoni simulati: 3D avviato, 109.400 stelle caricate, gesto, tastiera di bolle, parole proposte,
140 caratteri, almeno 120 immagini diverse in un grido, trasmissione a colori, S.O.S. tre volte, mai 3 lampi al secondo,
salita di almeno 70 ms, vibrazione in Morse, km del grido, frasi al centro che svaniscono, sguardo da
3 secondi luce a mille anni luce, anni, titolo in più lingue, attestato, inglese, schermo piccolo,
"riduci movimento", tastiera fisica, nessuna risorsa esterna. Vibrazione, torcia, suono e fluidità veri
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
