# Crédits et réalisations

## Ressources utilisées

| Ressource | Source | Utilisation |
|---|---|---|
| Moteur Nkentseu | Kit R3D 1.1.0 (NKXR, NKRenderer, NKRHI et NKAudio) publié par Rihen | Installation séparée du dépôt |
| Exercices d’Ines (23P011) | ANI-IA-4087, chapitre 6, exercice 9 et chapitre 7, exercice 1 | Adaptation du rendu stéréoscopique et de la mesure du temps d’image dans `src/main.cpp` |

## Réalisations des 10 et 11 décembre 2026

- Création de la pièce à l’échelle réelle dans `src/piece/Piece.h` et `src/piece/Piece.cpp`.
- Création de la boucle VR et correction de l’affichage des deux yeux dans `src/main.cpp`.
- Création du fichier de configuration `src/PanneauOutils.jenga` et des scripts `src/lancer.ps1` et `src/mesurer.ps1`.
- Création du plan de l’atelier (`docs/photos/plan.png`), réduction des photographies et floutage des passants.
- Création de la documentation technique et du journal de bord d’Ines (`journal/23P011.md`).

## Réalisations du jalon 2 (11 au 13 décembre 2026)

- Cinq modèles d’outils simplifiés dans `src/assets/outils/`, écrits par `tools/generer_modeles.py`, et leur chargement avec contrôle de taille dans `src/piece/Outils.h` et `src/piece/Outils.cpp`.
- Poste de travail et panneau ajoutés à la scène dans `src/piece/Piece.h` et `src/piece/Piece.cpp`.
- Saisie, pose et rangement sur les silhouettes, refus de la mauvaise silhouette et inventaire dans `src/interaction/Saisie.h` et `src/interaction/Saisie.cpp`, d’après les exercices d’Ines du chapitre 9 (exercices 7 et 8).
- Téléportation et rotation par crans dans `src/interaction/Deplacement.h` et `src/interaction/Deplacement.cpp`, d’après les exercices d’Ines du chapitre 13 (exercices 5, 6 et 8 à 10).
- Passage de la boucle VR au simulateur NKXR dans `src/main.cpp`, sur le modèle de l’application `NKXRDemo` du moteur Nkentseu, avec l’affichage corrigé du jalon 1.
- Décisions de la semaine 2 dans `DECISIONS.md`, sections ajoutées dans `docs/PIECE.md`, `MESURES.md` et `README.md`.

## Réalisations du jalon 3 (19 décembre 2026)

- Tableau des consignes au-dessus du panneau dans `src/interface/Tableau.h` et `src/interface/Tableau.cpp`, d’après les exercices d’Ines du chapitre 14 (exercices 1, 2 et 4).
- Police de 5 × 7 points, dessinée pour le projet, dans `src/interface/Police.h` et `src/interface/Police.cpp`.
- Textes du tableau dans `src/interface/Textes.h`, `src/interface/Textes.cpp` et `src/interface/textes_panneau.txt`.
- Sons placés (refus, rangement, souffle de la station à air chaud), fabriqués par `AudioGenerator` de NKAudio, dans `src/interface/Sons.h` et `src/interface/Sons.cpp`, d’après les exercices d’Ines du chapitre 14 (exercices 6, 7 et 9).
- Outil saisi de loin qui vient dans la main dans `src/interaction/Saisie.h` et `src/interaction/Saisie.cpp`.

