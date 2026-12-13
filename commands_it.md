# ShadyWoods - comandi e build

Foresta notturna esplorata in prima persona: terreno, alberi procedurali, un capanno in legno (OBJ) con un tavolo dentro, staccionate lungo il bordo (OBJ), luci della luna e della lanterna e un cielo a cubemap.

## Requisiti

- Windows 10/11, Visual Studio 2022 (toolset v143) con "Sviluppo desktop con C++"
- GPU con OpenGL 3.3 core
- configurazione x64 (Debug o Release)

Tutte le librerie sono già dentro il repository, non serve installare nulla:

| Libreria | Versione | Dove | Licenza |
|---|---|---|---|
| GLFW | 3.4 | 
| GLAD | OpenGL 3.3 core |
| Dear ImGui | 1.91.5 | 
| GLM | 1.0.3 | 
| stb_image | - | 
| PerlinNoise | Ryo Suzuki | `dependencies_GL_GLFW/include/PerlinNoise.hpp` | MIT |

## Comandi

| Tasto | Azione |
|---|---|
| Mouse | guarda intorno (funziona anche quando il giocatore è bloccato da un ostacolo) |
| W A S D | cammina avanti / sinistra / indietro / destra |
| SHIFT | corri |
| SPACE | salta |
| R | reset (giocatore di nuovo all'inizio, orientamento iniziale) |
| TAB | apri / chiudi il menu impostazioni (cursore liberato) |
| ESC | esci |

Nel menu, con "Free camera (fly)" selezionato:

| Tasto | Azione |
|---|---|
| W A S D | muovi |
| Q / E | su / giù |
| frecce o trascina con il tasto destro del mouse | ruota la vista |

La camera libera serve solo per il debug: NON collide con gli ostacoli. Per la dimostrazione delle collisioni lasciala deselezionata.

## Controlli di rendering (menu, scheda "Scene")
- **Skybox**: cubemap attivata / disattivata (attiva di default)
- **Moon direction**: direzione della luna (luce direzionale, quindi ha una direzione e non una posizione); il disco visibile si muove con lei
- **Lights**: casella per accendere / spegnere ogni luce
  - **Lantern**: con "Follow camera" selezionato la lanterna resta in mano al giocatore. Deselezionato = tre slider **X, Y, Z** spostano la lanterna nel mondo
- **Specular model**: Phong / Blinn-Phong
- **Shading mode**: Flat / Gouraud / Phong, applicato a tutti gli oggetti
- **Reset visit**: come R
- Wireframe, colore di sfondo, sensibilità del mouse

Scheda "Materials" (oggetto selezionato): luce on/off, modalità di shading della singola parte, colore diffuso e speculare, shininess, UV tiling, texture on/off.
