# Décisions

Au moins une décision par semaine : le problème, deux options, le choix, la raison.

## S1 — 10 déc. 2026 — Construire la pièce en boîtes plutôt que charger un modèle 3D

**Le problème.** La pièce vide doit être à l'échelle réelle et vérifiable à 2 cm près.

**Option A.** Des boîtes : un cube unité mis à l'échelle pour le sol, le plafond, chaque mur, et trois morceaux pour le mur de la porte (à gauche, à droite, le linteau).

**Option B.** Un modèle 3D de l'atelier, dessiné dans un logiciel de modélisation puis chargé depuis un fichier.

**Le choix.** A.

**La raison.** Avec des boîtes, chaque cote du relevé est une constante de `src/piece/Piece.h` : passer la largeur de 1,12 à 1,17 m n'a demandé qu'une ligne, et le programme relit lui-même les cotes sur les blocs à chaque lancement (`cotes OK` à 2 cm près). Avec un modèle, il faudrait le refaire à chaque correction et mesurer la scène à la main. Le chargement de fichiers reste prévu pour les outils (S2).

## S1 — 10 déc. 2026 — L'origine au coin intérieur, les murs à l'extérieur des cotes

**Le problème.** Où placer l'origine de la scène, et de quel côté donner l'épaisseur aux murs ?

**Option A.** L'origine au centre de la pièce, comme dans la salle du cours, avec des murs centrés sur les lignes du plan.

**Option B.** L'origine au coin intérieur du sol entre le mur de la porte et le mur du côté du poste (1 unité = 1 m), avec des murs de 10 cm posés à l'extérieur de la pièce.

**Le choix.** B.

**La raison.** Le relevé se lit depuis un coin : la porte « à 86 cm du coin » devient directement x = 0,86 à x = 1,81, sans moitié à calculer. Posés à l'extérieur, les murs laissent l'intérieur à 2,67 × 1,17 × 2,65 m exactement ; centrés, ils auraient pris 5 cm de chaque côté, plus que la tolérance de 2 cm.

## S1 — 10 déc. 2026 — Estimer les cotes manquantes d'après les photos

**Le problème.** Le relevé ne donne ni la position de la porte ni la largeur du mur du panneau, et plusieurs chiffres de la feuille sont raturés. L'équipe ne peut plus retourner dans l'atelier.

**Option A.** Attendre un nouveau relevé avant de construire la pièce.

**Option B.** Estimer ces cotes d'après les photos (mètre ruban et feuille A4 visibles), les marquer comme estimées dans `docs/PIECE.md`, et construire.

**Le choix.** B.

**La raison.** Sans accès à l'atelier, l'option A bloque tout le projet. Les cotes estimées sont des constantes de `Piece.h` : si un chiffre plus sûr arrive, une ligne suffit. La marge est écrite à côté de chaque estimation (± 10 cm pour la position de la porte), pour que personne ne la prenne pour une mesure.
