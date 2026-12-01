# Piskvorky

Hra piskvorky v terminali. Hrac si zvoli velkost plochy (3x3 az 15x15) a pocet znakov v rade potrebnych na vyhru.

## Mody
1. **Singleplayer** – hrac proti pocitacu, ktory vybera policka nahodne
2. **Multiplayer** – dvaja hraci sa striedaju
3. **Proti algoritmu** (bonus) – pocitac hra pomocou algoritmu Minimax s Alpha-Beta orezavanim

Skore vitaza (pocet tahov) sa uklada do suboru `skore.txt`.

## Subory
- `main.cpp` – menu, nastavenie hry, opakovanie hier
- `singleplayer.cpp` – mod 1
- `multiplayer.cpp` – mod 2
- `algoritmus.cpp` – mod 3 (Minimax)
- `plocha.cpp` – vykreslenie plochy, kontrola vyhry a remizy
- `vstup.cpp` – nacitanie vstupu od hraca
- `skore.cpp` – ukladanie skore

## Spustenie
Visual Studio: **File → Open → Folder** a vybrat priecinok, v ktorom je `CMakeLists.txt`.
Potom hore v ponuke spustenia vybrat `piskvorkyfinal.exe`.
