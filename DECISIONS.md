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

## S2 — 11 déc. 2026 — Se déplacer par téléportation et rotation par crans, plutôt qu'en glissant

**Le problème.** L'atelier ne fait que 2,67 × 1,17 m, mais la personne doit aller du poste à l'autre bout, et se tourner vers le panneau, sans rendre malade. Il faut un mode de déplacement en plus du pas physique.

**Option A.** Glisser en continu au stick (flèches), avec un vignettage qui resserre la vue pendant le mouvement (chapitre 13, exercice 7). Rapide et précis pour avancer de 30 cm.

**Option B.** Se téléporter : on vise le sol avec la main gauche tant que la flèche haut est tenue, on y est au relâchement après un fondu au noir de 0,2 s ; une cible hors de l'atelier ou dans le poste est annulée (chapitre 13, exercice 5). Pour tourner : des crans de 30 degrés autour de la tête, réarmés seulement quand on revient au repos (exercice 6).

**Le choix.** B, comme réglage par défaut. Le pas physique reste possible (ZQSD dans le simulateur) pour les derniers centimètres devant le panneau.

**La raison.** Le confort compte autant que la vitesse. Le chapitre 13 (exercices 8 à 10) l'a montré : il n'y a pas de réglage qui convient à tout le monde, les personnes sensibles préfèrent les sauts, et le réglage par défaut doit être le plus prudent. Dans une pièce aussi petite, un glissement continu met le mur à 50 cm des yeux en mouvement, ce qui gêne vite ; un saut ne fait aucun mouvement vu. La vitesse n'y perd presque rien : un saut traverse tout l'atelier. Le prix : on ne sait pas d'avance exactement où l'on se retrouve face au panneau, d'où le pas physique gardé pour finir. Le glissement avec vignettage reste l'option à ajouter dans un menu de confort si un essai le demande.

## S2 — 11 déc. 2026 — Aimanter l'outil tenu par un poids progressif, plutôt que de le coller d'un coup

**Le problème.** Le point dur du sujet : un outil lâché près de sa silhouette doit s'y mettre exactement, sans saut dans la main.

**Option A.** Au relâchement, si l'outil est à moins de 10 cm de sa place, le poser directement à la pose exacte.

**Option B.** Tant qu'il est tenu dans la zone de 10 cm, tirer l'outil vers sa place avec un poids qui part de 0 au bord de la zone et monte en douceur (au plus 60 %) ; au relâchement, le faire glisser vers la pose exacte en quelques centièmes de seconde (approche exponentielle, 0,06 s), puis le déclarer rangé.

**Le choix.** B.

**La raison.** Avec A, l'outil saute de plusieurs centimètres à l'image du relâchement : c'est exactement ce que le sujet interdit. Avec B, il n'y a aucune marche : à l'entrée dans la zone le poids vaut 0, donc l'outil est là où la main le met, puis il glisse. La saisie elle-même ne saute pas non plus : on garde l'attache = inverse(paume) × outil prise au moment où la main se ferme (chapitre 9, exercice 7). Vérifié par l'assistant sur la logique seule, hors moteur, le 11 déc. (voir `CREDITS.md`) : le plus grand déplacement d'une image pendant l'approche est 2,5 mm quand la main bouge de 1,7 mm par image. À confirmer à l'œil dans le simulateur.
