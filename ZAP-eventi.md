# ZAP · Prova di Velmora

La patch cumulativa parte da 1ffa87f4 e include il ripristino della fase 1. Compilare con `make -j3 modern`. Usare un salvataggio separato di prova. Per provare il normale avvio non tenere premuti i dorsali.

1. Tenere L (protagonista maschile) o R (femminile) mentre si conferma Nuova partita, fino alla schermata del nome. Inserire il nome e confermare.
2. La prova inizia al ritorno dal bosco, in (7,11). Premere A davanti a Dafne. Al termine accettare il ritorno a casa o raggiungere la casa con ingresso (17,14).
3. Voltarsi verso l'alto e parlare con Diana in (6,3). Prima di Dafne rimanda dal personaggio. Dopo Dafne consegna il completo e abilita la corsa con B all'esterno. Il trasferimento nella stessa casa aggiorna lo sprite. La seconda interazione ha un testo distinto.
4. START, Zaino. Su e giù cambiano categoria, sinistra e destra scorrono le pile. SELECT alterna ordine nativo e ordine per nome interno. R gestisce sei preferiti. A apre la posizione nella tasca nativa. B esce. Due Pozioni, cinque Poké Ball e una Pepita sono dati di prova.

La variabile 0x404E distingue base, ritorno, dialogo con Dafne e dono ricevuto. Le variabili 4083, 408B, 4091, 409B, 409D e 40A1 conservano gli ID preferiti. Gli oggetti esauriti restano contrassegnati per il riacquisto. Le categorie sono viste sulle tasche native. Strumenti include bacche e strumenti base. Megapietre è vuota. La grafica originale delle tasche interne e alcuni testi inglesi restano da sostituire.

Gli sprite di campo sono generati con python3 tools/zap/outfits.py. Accessori, ritratti, riflessi e grafica di lotta richiedono ancora rifiniture. La prova usa i PNG e gli interni di base come segnaposto per Dafne e Diana. La donna in città ora resta ferma anche nella mappa base. I dialoghi sono una versione breve di prova. Il prologo, il bosco, il compagno, le lotte e la medaglia non sono inclusi nella sequenza.

Verifica con mGBA libretro 0.10.5 su Linux. Provati i due ingressi, Dafne, ritorno rapido, Diana e cambio abito, seconda conversazione con Diana, apertura Zaino, preferito, indicatore A-Z e apertura della tasca. Restano da provare salvataggio e ricarica, rifiuto del ritorno rapido e Lemuroid.
