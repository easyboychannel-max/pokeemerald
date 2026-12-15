# ZAP · Ripristino della compilazione

Base di lavoro `zap-chaos-league` al commit `1ffa87f4`. La generazione delle mappe si arrestava su `data/maps/VelmoraGymReception/map.json`. Nei quattro commit del progetto non risultano file sotto le tre directory degli interni o sotto `data/tilesets/secondary/velmora_gym`.

## Interni provvisori

Le tre mappe tecniche rispettano le dimensioni dichiarate nel progetto. Ciascuna ha uno script vuoto e un'uscita verso il punto 2 di DewfordTown. La porta cittadina resta invariata. Le stanze non sono raggiungibili dal villaggio e non contengono ancora la lotta o la logica dell'ascensore.

Il simbolo gTileset_VelmoraGym usa temporaneamente le risorse GenericBuilding. Le dichiarazioni dei 19 file mancanti sono conservate in `src/data/tilesets/velmora_*.h.pending`. Quando si recuperano le risorse originali, verificare gli indici dei metatile e ripristinare insieme le dichiarazioni, i riferimenti in headers.h e i layout. Non sostituire automaticamente i prototipi o la mappa esterna con V7.

## Verifiche

Con gli strumenti di compilazione indicati in INSTALL.md e GCC ARM disponibile nel PATH, dalla radice eseguire

```sh
python3 tests/zap/check_gym.py
make -j3 modern
```

Il test statico controlla le tre registrazioni, le dimensioni, la presenza degli script e l'accesso all'uscita dal centro. Per provare ciascun interno in gioco servirà un collegamento di ingresso. La build tecnica non rappresenta l'Alpha giocabile.

## Esito della prima prova

GCC ARM 14.2.1, binutils 2.44 e newlib 4.5 hanno prodotto un file GBA da 16 MiB. Con il core libretro mGBA 0.10.5 su Linux il test ha eseguito 1.300 fotogrammi a 240 × 160 con 668 cambi di immagine. Dopo START è comparso il menu NEW GAME. Titolo e menu grafico restano quelli della base.

Restano due avvisi in file invariati rispetto al branch originale. Il primo riguarda un parametro inutilizzato in asm/macros/battle_anim_script.inc:305. Il secondo segnala una possibile scrittura fuori limite in src/pokemon.c:4251 durante la modifica dei PP. Da verificare prima di convalidare i combattimenti. Nessuna prova di salvataggio, di accesso agli interni o su Lemuroid.
