# ZAP — prova del bosco

Queste istruzioni sostituiscono l'avvio di prova di ZAP-eventi.md. Compilare con `make modern`. Scegliere Nuova partita, personaggio e nome. Dopo il prologo avanzare a nord verso la luce.

1. Treecko 5 e Inkay 5.
2. Flabébé 6 e Beedrill 7.

La sconfitta fa riprovare la recluta corrente. Dopo la Baccarancia, uscire a sud attraverso il Percorso 1. Parlare con Dafne a Velmora prima di tornare da Diana. Dopo il cambio di abito servono due Pokémon in grado di lottare per la palestra.

Il profilo statico in lotta è un adattamento della tavola di Lenny Oliveira fornita per ZAP. Rigenerazione con `node tools/zap/companion.js`. Verifiche automatiche con `python3 -B -m unittest discover -s tests/zap -p 'check*.py'`.

Prove locali su mGBA, inclusa una sconfitta simulata abbassando i PS nella memoria dell'emulatore contro la seconda recluta. Il nuovo profilo è stato controllato contro Treecko. Da verificare la prima medaglia, il salvataggio e Lemuroid. Mappe, dialoghi, mosse e dono di Gible provvisori. Restano sprite mancanti, testi inglesi e sistema Legame da completare.

Zeraora parte al livello 5 e riceve esperienza da ogni avversario sconfitto, anche prima della Baccarancia. Al nuovo tentativo conserva i progressi. La condivisione con la squadra si attiva al termine del salvataggio di Zeraora.
