# src/interface

Module décrit dans EQUIPE.md : le panneau lisible, l'inventaire de fin de journée, le son placé au panneau (jalon 3).

| Fichier | Rôle |
|---|---|
| `Tableau.h`, `Tableau.cpp` | le tableau des consignes au-dessus du panneau, dessiné en 3D, et le calcul de lisibilité |
| `Police.h`, `Police.cpp` | la police de 5 × 7 points et le découpage d'un texte en rectangles |
| `Textes.h`, `Textes.cpp` | ce que dit le tableau dans chaque situation, et la lecture de `textes_panneau.txt` |
| `textes_panneau.txt` | les textes du tableau, modifiables sans recompiler (20 lettres par ligne au plus) |
| `Sons.h`, `Sons.cpp` | les trois sons placés (refus, rangement, souffle de la station), avec NKAudio |
