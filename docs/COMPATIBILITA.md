# Matrice di compatibilità con Rhino 8

Ultimo aggiornamento: 13/12/2026 · openNURBS v8.35.26251.13001

## Legenda

| Stato | Significato |
|---|---|
| ⬜ Non verificato | Nessun test ancora |
| 🟡 Andata/ritorno OK | Letto, salvato come Rhino 8, riletto e confrontato senza differenze dal nostro strumento, **sui file d'esempio di openNURBS**. Non è ancora compatibilità |
| 🟠 Differenze note | Il confronto trova differenze: vedi [DIFFERENZE.md](DIFFERENZE.md) |
| 🟢 Letto da Rhino 8 reale | File **salvati da Rhino 8 vero** (archivio 80, fonte ufficiale McNeel) letti, salvati da Kurva3D come Rhino 8, riletti e confrontati senza differenze. Manca ancora l'altra metà: aprire in Rhino 8 i file scritti da Kurva3D |
| ✅ Verificato con Rhino 8 | Test incrociato: file di Rhino 8 → nostro programma → riaperto in Rhino 8 senza differenze, **e** file creato da noi aperto correttamente in Rhino 8 |

**Nessuna categoria è ancora ✅.** Dal 13/12/2026 diverse categorie sono 🟢 (vedi
"File di Rhino 8 ufficiali di McNeel" qui sotto). Per arrivarci servono file salvati da Rhino 8
reale (cartella `tests/rhino8_files/`) e il controllo in Rhino 8 dei file che
produciamo.

**File di prova per Rhino 8 (0.10)**: `tests/rhino8_check/` contiene 14 script, uno
per categoria (curve, superfici, B-rep, SubD, mesh, blocchi annidati, livelli e tipi
di linea, materiali e texture, annotazioni, gruppi e testo utente, viste/CPlane/sezioni,
luci e sole, tavole, cronologia). Ogni test crea il `.3dm` in `build/rhino8_check/`,
lo rilegge e lo confronta con il modello in memoria (test `rhino8check_*`). Le
istruzioni per il controllo in Rhino 8 sono in `tests/rhino8_check/LEGGIMI.md`.

## File .3dm (lettura e scrittura)

Test automatici: 153 file d'esempio (versioni Rhino 1→8), andata e ritorno in
formato Rhino 8. 147 identici, 6 con differenze note (tutti di Rhino 1, 3, 4, 5).
Tutti i file di Rhino 6, 7 e 8 risultano identici.

| Categoria | Lettura | Scrittura v8 | Andata/ritorno | Rhino 8 reale | Cosa confronta il test | Note |
|---|---|---|---|---|---|---|
| **NURBS**: curve (NURBS, linee, archi, polilinee, policurve) | 🟡 | 🟡 | 🟡 | 🟢 | bytes serializzati, bounding box, attributi | Policurve di Rhino 1: 🟠 D-004. File di Rhino 8 di McNeel: curve NURBS, archi, polilinee. |
| **NURBS**: superfici (NURBS, rivoluzione, piane) | 🟡 | 🟡 | 🟡 | ⬜ | come sopra | |
| **B-rep** (polisuperfici, superfici tagliate) | 🟡 | 🟡 | 🟡 | 🟢 | come sopra | B-rep di Rhino 3: 🟠 D-005. File reali di Rhino 5 (MHD287, MHD278: 162 B-rep, 3172 facce con mesh di rendering): 0 differenze, vedi "File reali di terzi". File di Rhino 8 di McNeel: B-rep (anche con mesh di rendering e decalcomanie). |
| Estrusioni (ON_Extrusion) | 🟡 | 🟡 | 🟡 | 🟢 | come sopra | File di Rhino 8 di McNeel: 11 estrusioni. |
| **SubD** | 🟡 | 🟡 | 🟡 | 🟢 | hash geometrico e topologico SubD | 15 oggetti da file Rhino 7 e 8. File di Rhino 8 di McNeel: 3 SubD (anche con pieghe e texture); subduv.3dm e posteffects.3dm sono di Rhino 9 e non contano. |
| **Mesh** | 🟡 | 🟡 | 🟡 | 🟢 | bytes serializzati, attributi | Colori per vertice non verificati a parte. File reale di Rhino 5 (lion face 25 mm pendant: 3 mesh, 1,17 milioni di facce): 0 differenze, normali e coordinate texture conservate. File di Rhino 8 di McNeel: mesh semplice e con texture. |
| Punti e nuvole di punti | 🟡 | 🟡 | 🟡 | 🟢 | come curve | File di Rhino 8 di McNeel: 8 punti, 1 nuvola. |
| **Blocchi** (definizioni e istanze) | 🟡 | 🟡 | 🟡 | 🟢 | definizione: nome, tipo, numero oggetti; istanza: bytes | Un solo file d'esempio (Rhino 4). Blocchi collegati e annidati non testati. File di Rhino 8 di McNeel: 2 definizioni, 4 istanze; non annidati, non collegati. |
| **Livelli** | 🟡 | 🟡 | 🟡 | 🟢 | percorso completo, colore, colore di stampa, spessore di stampa, visibile, bloccato, tipo di linea | Colori per viewport e sezioni non confrontati. File di Rhino 8 di McNeel: livelli dei 12 file. |
| **Materiali** | 🟡 | 🟡 | 🟡 | 🟢 | nome, diffuso, speculare, lucentezza, trasparenza, riflettivita', IOR, emissione, valori PBR, texture, collegamento al render content | Render content di Rhino 8 (0.10): conservati e confrontati (tipo, nome, XML); i materiali modificati in Kurva3D aggiornano il render content collegato (test "Render content", D-068). Materiali PBR creati da Kurva3D (SetMaterial PBR=Yes, 0.15): metallo, rugosita' e colore base riletti identici (test "SetMaterial_PBR"). Nessun file d'esempio con materiali PBR di Rhino: servono file di Rhino 8 reale. Texture di Kurva3D (0.8): materiale ON_Material con texture bitmap, immagine incorporata (ON_EmbeddedFile), mappatura (ON_TextureMapping) sul canale 1 degli attributi: salvataggio e rilettura testati tra Kurva3D e openNURBS (test "Texture"); **non ancora aperti in Rhino 8 reale** (da verificare: Rhino crea un materiale personalizzato dal materiale semplice e legge la mappatura associata all'id ON_UniversalRenderEngineId). File di Rhino 8 di McNeel: materiali semplici, render content e PBR (RenderContent.3dm). |
| **Annotazioni** (testo, quote, leader, punti di testo) | 🟡 | 🟡 | 🟡 | ⬜ | bytes serializzati | Quote di Rhino 4/5: 🟠 D-006. Creazione con Text, Dim*, Leader, Centermark: testata (salva e rilegge identico), disegno nelle viste semplificato D-028. File di Rhino 8 di McNeel: solo 2 testi e 1 punto di testo letti identici (🟢 parziale); quote, direttrici e retini di Rhino 8 non provati. |
| Stili di quota | 🟡 | 🟡 | 🟡 | 🟢 | nome, altezza testo, frecce, scala | Solo alcuni campi. File di Rhino 8 di McNeel: 4 stili (tabella). |
| Retini e motivi retino | 🟡 | 🟡 | 🟡 | ⬜ | bytes / nome | |
| Tipi di linea | 🟡 | 🟡 | 🟡 | 🟢 | nome, segmenti, lunghezza motivo | File di Rhino 8 di McNeel: 6 tipi di linea. |
| Gruppi | 🟡 | 🟡 | 🟡 | 🟢 | nome | File di Rhino 8 di McNeel: 7 gruppi. |
| Piani di sezione (clipping) | 🟡 | 🟡 | 🟡 | ⬜ | bytes serializzati | Da file Rhino 8. Creati da ClippingPlane (0.10): piano, estensione, viste in cui sono attivi; salvataggio e rilettura testati; **direzione del taglio non ancora confrontata con Rhino 8 reale** (D-061) |
| Luci | 🟡 | 🟡 | 🟡 | 🟢 | bytes serializzati (dal 13/12/2026: prima lo strumento di confronto saltava la tabella delle luci, vedi D-007) | Create da PointLight, DirectionalLight, SpotLight, RectangularLight (0.12): ON_Light del .3dm. Sole, cielo e piano di terra nelle impostazioni di rendering (ON_3dmRenderSettings): salvataggio e rilettura testati (test "Rendering"); **da aprire in Rhino 8 reale**. File di Rhino 8 di McNeel: 1 luce (light.3dm). |
| Viste con nome, unità, tolleranza | 🟡 | 🟡 | 🟡 | ⬜ | nome, posizione e direzione della camera, proiezione; CPlane con nome (origine, normale); unità, tolleranza assoluta |  NamedView e NamedCPlane (0.10) scrivono nelle stesse tabelle di Rhino (m_named_views, m_named_cplanes): nome, camera e piano testati in salvataggio e rilettura. Le viste delle finestre si salvano nel file e si rileggono all'apertura (viste con lo stesso nome) |
| Tavole e dettagli (layout) | 🟡 | 🟡 | 🟡 | ⬜ | nome e formato delle tavole, oggetti nello spazio pagina | Create da Layout/Detail (0.11): vista di tipo pagina con dimensioni in mm, ON_DetailView con vista, scala e bordo, oggetti con spazio pagina e id della tavola; salvataggio e rilettura testati (test "Tavole_e_PDF"); **da aprire in Rhino 8 reale** |
| Istantanee (Snapshots) | 🔴 | 🔴 | 🔴 | ⬜ | — | Formato proprio di Kurva3D in una stringa del documento: Rhino non le vede e Kurva3D non legge quelle di Rhino (D-061) |
| Mappature delle texture | 🟡 | 🟡 | 🟡 | 🟢 | tipo di mappatura, canale dell'oggetto | Create da ApplyTexture e Apply*Mapping (0.8). File di Rhino 8 di McNeel: 1 mappatura (subd.3dm). |
| Testo utente (oggetti, livelli, documento) | 🟡 | 🟡 | 🟡 | 🟢 | chiavi e valori | SetUserText, SetDocumentUserText (0.10). File di Rhino 8 di McNeel: oggetti e documento. |
| Cronologia (record di Rhino) | 🟡 | 🟡 | 🟡 | ⬜ | contenuto serializzato dei record | Conservata cosi' com'e'; Kurva3D non la usa e salva la propria (D-065) |
| File incorporati | 🟡 | 🟡 | 🟡 | 🟢 | nome e contenuto (SHA-1) | Immagini delle texture (ApplyTexture), percorso assoluto come Rhino. File di Rhino 8 di McNeel: immagini delle texture. |
| Dati propri di Kurva3D nel testo utente (modificatori di mesh, decalcomanie, stili di sezione, selezioni con nome, stati dei livelli) | 🟡 | 🟡 | 🟡 | ⬜ | conservati come testo utente di oggetti e documento | Rhino 8 li conserva come testo ma non li usa: non vede Displacement, Decal, stili di sezione e stati dei livelli di Kurva3D, e Kurva3D non legge quelli di Rhino (D-076, D-078, D-079) |
| Render content (materiali, ambienti, texture di Rhino 8) | 🟡 | 🟡 | 🟡 | 🟢 | tipo, nome, XML (attributi in ordine) | 3 file d'esempio di Rhino 4, 5, 7 (D-068). File di Rhino 8 di McNeel: render content dei 12 file. |
| Gruppi, colore e spessore di stampa degli oggetti, spazio pagina | 🟡 | 🟡 | 🟡 | ⬜ | per oggetto | |
| Sole, piano di terra, cielo | 🟡 | 🟡 | 🟡 | ⬜ | acceso, azimut, altezza, quota | |

## File di Rhino 8 ufficiali di McNeel (13/12/2026)

Fonte: i file di prova del repository ufficiale **mcneel/rhino3dm** (licenza MIT,
cartella `tests/models` e `tests/DotNetTester`, commit 0fee4d8 del 09/12/2026). Si
scaricano con `git clone https://github.com/mcneel/rhino3dm` e si provano con
`cmake -DKURVA3D_REAL_3DM_DIR=<cartella>`. Non sono copiati nel repository.

Versione controllata nell'intestazione di ogni file: **12 file di Rhino 8**
(archivio 80), 3 di Rhino 9 (layouts, posteffects, subduv: non contano per Rhino 8),
1 salvato da Rhino 8 in formato Rhino 7 (test_in).

| File (Rhino 8) | Contenuto | Andata e ritorno | Salvato da kurva3d | Aperto in kurva3d |
|---|---|---|---|---|
| blocks | 1 definizione (4 oggetti), 2 istanze, B-rep, estrusioni, curva | 0 differenze | 0 differenze | ✔ |
| file3dm_stuff | punti, nuvola, curve NURBS/arco/polilinea, B-rep, estrusioni, blocco, 2 materiali, 6 tipi di linea, 2 gruppi, 9 motivi retino, 2 viste con nome, file incorporato, testo utente del documento | 0 | 0 | ✔ |
| groups | 5 gruppi, B-rep, 5 estrusioni | 0 | 0 | ✔ |
| light | 1 luce | 0 | 0 | ✔ |
| mesh | mesh | 0 | 0 | ✔ |
| meshWithTexture | mesh con materiale e texture | 0 | 0 | ✔ |
| object_UserStrings | estrusione con testo utente | 0 | 0 | ✔ |
| sphereDecals | B-rep con decalcomanie, 2 file incorporati | 0 | 0 | ✔ |
| subd | SubD con materiale, texture e mappatura | 0 | 0 | ✔ (texture visibile) |
| subdBox | SubD | 0 | 0 | ✔ |
| subd_creases | SubD con pieghe (file senza "creato da") | 0 | 0 | ✔ |
| textEntities_r8 | 2 testi, 1 punto di testo | 0 | 0 | ✔ dopo la correzione dello Zoom estensione (vedi sotto) |

Anche i 3 file di Rhino 9 e test_in si leggono e tornano con 0 differenze.

**Secondo giro (13/12/2026, sera)**, alla ricerca di quote, retini, blocchi annidati,
materiali PBR e tavole di Rhino 8. Fonti: `mcneel/rhino-developer-samples` (licenza
MIT, commit c5b21f0; 27 file .3dm, di cui 18 di Rhino 8) e i 3 file `V8` di openNURBS
(gia' nei test automatici). Tutti: 0 differenze in andata e ritorno.

| Richiesta | Trovato in un file di Rhino 8 ufficiale? | Esito |
|---|---|---|
| Materiali PBR | si': `RenderContent.3dm` (materiali "Physically Based" e "Metal" di Rhino 8) e `fileWithMaterial.3dm` (PBR scritto da rhino3dm, non da Rhino) | 🟢 colore base, metallo e rugosita' identici dopo il salvataggio (controllo con rhino3dm); render content conservati; nella vista Renderizzato di kurva3d i colori PBR sono quelli giusti (viola e rosso metallico) |
| Retini | si': `v8_selective_clipping.3dm` (3 retini con motivo, Rhino 8) | 🟢 0 differenze; visibili in kurva3d. Il file usa anche il **taglio selettivo** di Rhino 8, che kurva3d non applica (D-084) |
| Quote e direttrici | **no**: nessun file di Rhino 8 di McNeel contiene quote o direttrici | ⬜ non verificato |
| Blocchi annidati | **no**: i blocchi dei file di Rhino 8 sono a un livello | ⬜ non verificato |
| Tavole (layout) | **no**: l'unico file con tavole (`layouts.3dm`) e' di Rhino 9 | ⬜ non verificato per Rhino 8 (il file di Rhino 9 si legge con 0 differenze) |

Altre fonti controllate senza file utili: `opennurbs` (ramo principale), `compute.rhino3d`,
`Rhino.Testing`, `rhino.inside`, rami `8.x` di `rhino3dm` e `8` di `rhino-developer-samples`.
Il forum di McNeel e i modelli d'esempio di rhino3d.com non sono raggiungibili da qui.
Per quote, blocchi annidati e tavole serve un file salvato da Rhino 8: la via piu'
semplice e' la versione di valutazione gratuita di Rhino 8 per Windows con gli script di
`tests/rhino8_check/` (vedi il LEGGIMI della cartella).

Problemi trovati e corretti in questa prova:
- lo strumento di confronto (`ModelCompare`, `3dm-info`) non guardava la tabella delle
  luci di openNURBS (RenderLight): le luci non erano mai state confrontate. Ora lo sono;
  l'indice della luce nella tabella (dato di runtime) non conta;
- in `kurva3d`, senza le misure dei caratteri (font mancante) i testi non avevano
  ingombro: Zoom estensione li ignorava. Ora l'ingombro si stima dal testo.

Cosa **non** e' ancora verificato con Rhino 8 reale: aprire in Rhino 8 i file scritti
da Kurva3D (manca Rhino 8 qui: e' l'ultimo passo per arrivare a ✅); quote, direttrici
e retini; blocchi annidati e collegati; materiali PBR; tavole di Rhino 8 (l'unico file
con tavole e' di Rhino 9); piani di sezione; cronologia di Rhino 8; superfici NURBS non
tagliate come oggetti a se'; il confronto delle viste delle finestre (D-007).

## File reali di terzi (12/12/2026)

Due modelli di gioielleria scaricati da internet da mattia, **MHD287.3dm** (25,5 MB)
e **MHD278.3dm** (29,8 MB). Licenza ignota: i file **non** sono nel repository, qui
c'e' solo il nome. Per ripetere la prova: `cmake -DKURVA3D_REAL_3DM_DIR=<cartella>`
crea un test `real_<nome>` per ogni .3dm della cartella.

Attenzione: nonostante la provenienza, **sono file di Rhino 5** (archivio 50, creati da
"Rhinoceros 5.0 - Asian Corporate", openNURBS 201406175), non di Rhino 8. Valgono
quindi come prova di lettura di file Rhino 5 reali e di scrittura in formato Rhino 8,
**non** come test incrociato con Rhino 8: nessuna voce passa a ✅.

| Contenuto | MHD287 | MHD278 |
|---|---|---|
| B-rep (polisuperfici) | 150 (810 facce, 645 con mesh di rendering salvata) | 12 (2362 facce, 2361 con mesh di rendering) |
| Curve NURBS | 1 | 0 |
| Blocchi | 1 definizione statica ("Diamond_Round", 1 B-rep) e 52 istanze | 1 definizione statica ("Diamond_Round") e 94 istanze |
| Livelli | 34 (non annidati) | 34 |
| Materiali / render content | 40 / 238 | 32 / 784 |
| Tipi di linea, gruppi, stili di quota, motivi retino | 5, 2, 1, 1 | 0, 0, 2, 1 |
| Mappature texture | 1 | 1 |
| Record di cronologia di Rhino | 14 | 0 |
| Oggetti nascosti | 29 | 1 |
| Unita', tolleranza | mm, 0,001 | mm, 0,001 |
| Assenti | SubD, mesh, annotazioni, texture/immagini, file incorporati | come MHD287 |

Prove fatte (Linux, build di sviluppo):

| Prova | Risultato |
|---|---|
| `3dm-info`: lettura e inventario | ✔ letti senza errori in 0,25 s e 0,5 s; nessun B-rep non valido (`ON_Brep::IsValid`) |
| `3dm-roundtrip`: lettura → salvataggio Rhino 8 → rilettura → `ModelCompare` | ✔ 0 differenze (203 e 106 oggetti), file scritti come Rhino 8 (archivio 80) |
| Salvataggio da `kurva3d` (SaveAs nella finestra) e da `cad-console`, poi `3dm-roundtrip --compare` con l'originale | ✔ 0 differenze; un secondo giro sul file salvato da kurva3d: 0 differenze |
| Controllo indipendente con rhino3dm (libreria Python di McNeel) su originale e copia Rhino 8 | ✔ stessi conteggi di oggetti, facce, mesh di rendering, modalita' (nascosto/definizione di blocco), livelli, materiali, blocchi, viste, unita' |
| Apertura in `kurva3d` (Xvfb): Wireframe, Ombreggiato, Renderizzato | ✔ nessun errore; anelli, pietre e istanze dei blocchi visibili nelle quattro viste. Su Windows mattia li ha aperti e renderizzati senza blocchi |

Terzo file, **lion face 25 mm pendant.3dm** (ciondolo, anche questo Rhino 5, archivio 50):
1 B-rep e 3 **mesh** chiuse e valide (578.588 + 2 × 294.802 facce, con normali e
coordinate texture, senza colori per vertice), 33 livelli. Andata e ritorno: 0 differenze;
rhino3dm conferma stessi vertici, facce, normali e coordinate texture nella copia Rhino 8.
Aperto in `kurva3d` in Ombreggiato e Renderizzato senza errori; su Windows mattia lo ha
usato senza problemi.

Cosa resta da fare: aprire in Rhino 8 reale i file salvati da Kurva3D (manca Rhino 8
qui) e provare file **salvati da Rhino 8** con SubD, mesh, annotazioni, blocchi
annidati e materiali PBR. Il confronto non controlla ancora le viste delle finestre
(D-007), quindi la conservazione delle viste e' stata controllata solo nel numero (4).

## Interfaccia e comandi

| Area | Stato |
|---|---|
| Finestra principale, viewport | 🟠 Prima versione `kurva3d` (4 viste, riga di comando, Livelli, Proprietà): provata solo su Linux, non ancora confrontata con Rhino 8. Differenze D-001, D-019…D-023 |
| Riga comandi (sintassi delle macro) | 🟡 `kurva3d` e `cad-console`: richiesta punti passo-passo, Invio/Spazio/Esc come Rhino |
| Input col mouse | 🟠 Clic per i punti, elastico, osnap Fine/Medio/Centro/Vertice, snap griglia, orto, selezione a clic e finestra, selezione chiesta dal comando, clic sugli oggetti per Trim/Extend/Fillet/Shell (D-008, D-009, D-027) |
| Comandi di disegno e modifica | 🟡 81 comandi su 301 censiti (22 con OpenCASCADE), testati in automatico ma non ancora confrontati con Rhino 8: vedi [COMANDI.md](COMANDI.md) |
| Scorciatoie e alias | 🟠 Solo Ctrl+N/O/S/Z/Y/A, Canc, Esc, Invio/Spazio ripete l'ultimo comando |

I file prodotti dai comandi vengono salvati in formato Rhino 8, riletti e
confrontati in ogni test (nessuna differenza); i B-rep prodotti da OpenCASCADE
passano anche il controllo `IsValid` di openNURBS. Resta da aprirli in Rhino 8.

## Formati di scambio (0.9, 0.11, 0.15)

Dalla 0.15 il doppio clic (o Apri) su DXF, STEP e IGES crea un documento con le unita'
del file e con tutto quello che il formato contiene (vedi D-074). Test automatici
(test "Scambio_file"): DXF R2018 testo, R2018 binario e R12 cp1252 scritti da
[ezdxf](https://ezdxf.mozman.de) (`tests/exchange_files/`, script di generazione nel
LEGGIMI della cartella), letti e controllati voce per voce, salvati come .3dm e riletti.

| Formato | Import | Export | Verificato con | Note |
|---|---|---|---|---|
| STEP (.stp/.step) | ✔ nomi, colori, livelli, unita' | ✔ nomi, colori, livelli | andata e ritorno in Kurva3D (solidi chiusi, ingombro identico; nome, colore e livello; documento in pollici riaperto in pollici) | ⬜ da provare con file di altri CAD e con Rhino 8. Assiemi appiattiti |
| IGES (.igs/.iges) | ✔ nomi, colori, unita' | ✔ nomi, colori | andata e ritorno in Kurva3D (nome, colore, pollici) | ⬜ come sopra. Livelli IGES numerici: il nome non torna |
| STL | ✔ | ✔ (binario e ASCII) | andata e ritorno, mesh chiusa | ⬜ |
| OBJ (+ .mtl) | ✔ | ✔ | andata e ritorno con materiali e texture (test "Formati mesh") | ⬜ da provare con Rhino 8, Blender |
| glTF 2.0 (.gltf, .glb) | ✔ | ✔ | andata e ritorno con materiali PBR, trasparenza, texture incorporata, Y in alto e metri; struttura controllata (accessori, buffer, indici) | ⬜ da provare con il validatore Khronos, Rhino 8, Blender |
| 3MF | ✔ | ✔ | andata e ritorno con colori e unita' | ⬜ da provare con un programma di stampa 3D (Cura, PrusaSlicer, Bambu Studio) e Rhino 8 |
| PLY | ✔ | ✔ (binario e ASCII) | andata e ritorno con colori per vertice, nuvola di punti | ⬜ da provare con MeshLab, Rhino 8 |
| DXF (lettura R12...R2018, testo e binario; scrittura R12) | ✔ livelli, tipi di linea, colori/spessori per oggetto, blocchi veri e attributi, testi, quote vere e stili di quota, retini, direttrici, gruppi, spazio carta, unita' | ✔ livelli (anche vuoti), tipi di linea, colori, blocchi, testi, quote vere (lineari, allineate, angolari, raggio, diametro) con stile; retini come contorni | file di ezdxf (R2018, R2018 binario, R12 cp1252) controllati voce per voce; DXF esportato da Kurva3D riletto (blocchi, testi, livelli); DXF batterie dell'utente: quote "32", "4" e "4,4" come in AutoCAD; stessi DXF (LP403232, LPR443535) aperti, modificati (testo, spostamento, nuova linea), salvati in DXF e 3DM e riletti: 3DM identico, DXF riletto identico, quote comprese (stesse misure "35", "4,4", "32", "4"); DXF scritto controllato con l'audit di ezdxf (0 errori) | ⬜ da provare con file di AutoCAD e con Rhino 8. Non letti: solidi ACIS, immagini, xref (D-074) |
| FBX, Collada (.dae), 3DS, DirectX (.x) | ✔ mesh, nomi, materiali (colore, trasparenza, texture), gerarchia dei nodi, unita' (FBX, Collada), asse verticale | ✔ mesh con materiali; FBX in centimetri e Collada in metri con Y in alto, 3DS con Z in alto | andata e ritorno in Kurva3D (test "Assimp_*": stesse dimensioni e stesso orientamento) | ⬜ da provare con Rhino 8, Blender, 3ds Max. Libreria Open Asset Import (Assimp, BSD). Solo mesh: niente NURBS, curve, luci, camere, animazioni (D-077). Import anche di .lwo, .off, .ase, .blend, .x3d |
| DWG | ⬜ | ⬜ | | richiede librerie a pagamento (ODA) o con licenza GPL incompatibile con la vendita (LibreDWG) |
| SketchUp (.skp) | ⬜ | ⬜ | | SDK con licenza propria, da valutare |

