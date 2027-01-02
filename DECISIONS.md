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

## S3 — 19 déc. 2026 — Écrire les consignes sur un tableau fixé au-dessus du panneau, plutôt que devant les yeux

**Le problème.** Le jalon 3 demande un panneau lisible dans l'espace, qui dit à la personne servie quoi faire : quel outil prendre, où le porter, pourquoi un outil est refusé, et le bilan du soir. Jusqu'ici, ces messages passaient dans le titre de la fenêtre, que la personne ne voit pas avec un casque.

**Option A.** Un texte attaché à la tête, toujours au même endroit de la vue.

**Option B.** Un tableau ancré au monde, contre le mur juste au-dessus du panneau d'outils (x de 0,05 à 0,80 m, y de 1,74 à 2,08 m).

**Le choix.** B.

**La raison.** Le chapitre 14 (exercices 2 et 4) l'a montré : un texte attaché à la tête suit le regard, on ne peut le lire que du coin de l'œil, et il cache ce qu'on regarde, ici les outils. Une consigne qui parle du panneau est une information du lieu : comme une affiche au-dessus d'un établi, elle reste à sa place, on la trouve en levant un peu les yeux, et elle est dans la vue chaque fois qu'on regarde le panneau. La taille vient de l'exercice 1 : une lettre doit couvrir au moins 20 pixels de l'image. Une lettre de 7 points de 6 mm fait 42 mm ; depuis la place de départ (environ 0,8 m), elle couvre environ 3 degrés. Le programme calcule à chaque image combien de pixels cela fait avec le champ réel du simulateur et l'écrit dans `mesures_sortie.txt` (ligne `tableau=`) : c'est ce chiffre, mesuré, qui va dans `MESURES.md`. Le prix : 20 lettres par ligne seulement, d'où des textes courts.

## S3 — 19 déc. 2026 — Dessiner le texte en 3D avec une police à points, plutôt qu'avec le texte 2D du moteur

**Le problème.** Le moteur a un dessin 2D avec du texte (Render2D), mais sur la machine d'Ines il affiche une image fausse depuis le jalon 1 (correctif 4). Le tableau doit pourtant s'afficher chez nous deux.

**Option A.** Écrire avec Render2D dans une image, puis poser cette image sur le tableau.

**Option B.** Dessiner chaque lettre avec de petits rectangles 3D, comme le reste de l'atelier : une police de 5 × 7 points dessinée pour le projet (`src/interface/Police.cpp`), un rectangle par suite de points allumés.

**Le choix.** B.

**La raison.** Le dessin 3D est le seul chemin d'affichage déjà vu juste sur la machine d'Ines. Un texte de 5 lignes de 20 lettres fait au plus quelques centaines de rectangles, rangés dans deux maillages par œil (titre en jaune, le reste en blanc) : deux appels de dessin, et les sommets ne sont refaits que quand le texte change. Le prix : pas d'accents (« RANGÉ » s'écrit « RANGE ») et des lettres carrées. Les textes sont dans un fichier (`src/interface/textes_panneau.txt`), qu'on change sans recompiler.

## S3 — 19 déc. 2026 — Placer les sons là où ils se produisent, plutôt que de jouer un bip dans les deux oreilles

**Le problème.** Le sujet demande un son au panneau quand un outil est présenté à la mauvaise silhouette, et le jalon 3 un son placé dans la pièce.

**Option A.** Jouer les sons sans position, au même volume dans les deux oreilles.

**Option B.** Placer chaque son (NKAudio, mode 3D) : le refus part de la silhouette, le tintement du rangement de la place de l'outil, et le souffle de la station à air chaud de la station elle-même, en boucle et à faible volume. L'auditeur est la tête : sa position, son avant et son haut sont remis à jour à chaque image.

**Le choix.** B.

**La raison.** Un son placé dit où regarder : le refus vient de la forme où l'on a présenté l'outil. Le chapitre 14 donne les réglages : le haut de l'auditeur est donné à chaque image (exercice 7 : sans lui, gauche et droite s'inversent quand on penche la tête), l'atténuation suit la loi inverse avec une distance minimale de 30 cm (exercice 9), pour que le son ne devienne pas trop fort quand on approche l'oreille du panneau. Le souffle de la station sert à vérifier le placement : en tournant la tête, il doit passer d'une oreille à l'autre. Les trois sons sont fabriqués par le programme (`AudioGenerator` de NKAudio), il n'y a donc aucun fichier son à déclarer. Le prix : sans casque audio, sur des haut-parleurs, le placement s'entend mal. À vérifier au casque audio.

## S3 — 19 déc. 2026 — Faire venir dans la main l'outil saisi de loin

**Le problème.** Au test du 13 décembre, aucun outil n'a pu être rangé (0/5) : saisi de loin au rayon, l'outil restait à sa distance, et l'amener à moins de 10 cm de sa silhouette était presque impossible à la souris.

**Option A.** Agrandir la zone d'aimantation (10 cm).

**Option B.** Garder la zone, et faire venir l'outil dans la main après la saisie de loin.

**Le choix.** B.

**La raison.** La zone ne peut pas grandir : les centres des silhouettes sont à 24 cm les uns des autres, et deux zones de plus de 12 cm se toucheraient. L'outil part donc de l'écart exact qu'il avait (aucun saut à la saisie, chapitre 9, exercice 7), puis glisse jusqu'à 5 cm devant la paume en 0,3 s, avec un départ et une arrivée doux. Vérifié hors moteur sur la logique : 5 mm de déplacement à l'image de la saisie, au plus 5,6 cm par image pendant le vol (outil saisi à 85 cm, 72 images par seconde), arrivée exacte. À confirmer en refaisant le test de rangement des cinq outils.

## S4 — 27 déc. 2026 — Mesurer le coût de la stéréo dans la boucle des deux yeux, plutôt qu'avec le témoin à un œil

**Le problème.** Le jalon 4 demande le coût de la stéréo. Le programme a déjà un mode à un œil (`lancer.ps1 -Mono`), mais il passe par un autre chemin : il dessine la tête plein cadre, en 1 280 × 720, directement dans la fenêtre, sans cibles hors écran ni copies.

**Option A.** Comparer le mode deux yeux au témoin `-Mono`.

**Option B.** Ajouter un réglage (`VR18_YEUX=1`) qui, dans la boucle des deux yeux, ne dessine que l'œil gauche et le recopie dans les deux moitiés de la fenêtre. Tout le reste ne change pas : les cibles de 640 × 720, les copies, la présentation, la scène.

**Le choix.** B.

**La raison.** Avec A, deux choses changeraient à la fois : le nombre d'yeux, mais aussi la taille de l'image (un œil de 1 280 × 720 a deux fois plus de pixels qu'un œil de 640 × 720) et tout le chemin d'affichage. La différence ne serait pas le coût du deuxième œil. Avec B, une seule chose change, donc A − B est bien ce que coûte le dessin du deuxième œil. Les mesures sont faites sans attente de l'écran : avec elle, chaque image attend l'écran à 60 Hz et dure 16,7 ms quoi qu'on fasse. Résultat sur ma machine, le 27 décembre : 11,40 ms par image avec deux yeux, 7,02 ms avec un seul, donc 4,37 ms pour le deuxième œil, 38 % du temps d'image (voir `MESURES.md`, semaine 4).

## S4 — 27 déc. 2026 — Retourner la paire entière une fois, plutôt que chaque œil ligne par ligne

**Le problème.** Depuis le correctif 4 du jalon 1, l'image de chaque œil arrive à l'envers et doit être retournée avant d'aller dans la fenêtre. La copie du moteur (`CopyTexture`) ne sait pas retourner une image : on copie donc une ligne à la fois, en la posant à la hauteur opposée. Pour deux yeux de 720 lignes, cela fait 1 440 copies à chaque image, et sous OpenGL chacune est un appel séparé au pilote (`glCopyImageSubData`). C'est le point lent choisi pour l'optimisation.

**Option A.** Garder la copie ligne par ligne de chaque œil (1 440 copies par image).

**Option B.** Copier chaque œil d'un bloc dans une paire « brute » (2 copies), puis retourner la paire entière en une seule passe de 720 lignes de 1 280 pixels (720 copies) : 722 copies par image, pour la même image à l'arrivée.

**Le choix.** B.

**La raison.** Le nombre de copies est divisé par deux, et les lignes copiées sont deux fois plus longues : le pilote fait la même quantité de travail en deux fois moins d'appels. Le prix : une texture de plus (1 280 × 720, 3,7 Mo). L'ancienne copie reste disponible (`VR18_COPIE=lignes`) pour mesurer avant et après sur la même machine, le même jour. Résultat sur ma machine, le 27 décembre : de 13,77 ms à 11,40 ms par image, soit 2,38 ms de gagnés (17 %), avec deux essais de chaque réglage (voir `MESURES.md`, semaine 4). Vérifié à l'œil le même jour : l'image est à l'endroit, l'œil gauche à gauche et le droit à droite, et le tableau se lit comme au jalon 3.

Une autre piste a été écartée : couper les ombres des yeux. Rien ne projette d'ombre dans l'atelier (`castShadow = false` partout), et le moteur saute déjà la passe d'ombre quand aucune lumière n'en projette : il n'y aurait rien à gagner. Une piste reste pour plus tard : faire dessiner les yeux directement à l'endroit, pour n'avoir plus aucune copie ligne par ligne ; le moteur ne le permet pas sous OpenGL sans retourner aussi les faces des objets.

## S4 — Relecture d'Ahmed

- **Coût de la stéréo :** J'ai compris qu'on mesure le surcoût réel du rendu pour deux yeux par rapport à un seul (projection propre à chaque œil et charge doublée sur les passes concernées), afin de vérifier que la cadence reste tenable sans casque.
- **Optimisation de la copie des yeux :** Réduire ou éviter les copies intermédiaires entre tampons/yeux permet de gagner du temps GPU et de la bande passante mémoire, ce qui correspond bien à la logique du kit R3D.
- **Position :** Je suis d'accord avec ces deux décisions, à condition de garder les mesures de référence (avec et sans synchro verticale) pour vérifier que l'optimisation ne casse pas la stabilité de la frame ni la justesse des mètres/yeux.
- **Autre idée pour accélérer l'image :** Regrouper ou limiter les appels de rendu répétitifs sur le panneau d'outils et les objets statiques (batching / réutilisation de matrices), ou alléger la résolution des cibles hors zone utile quand la scène est statique.

## S5 — 2 janv. 2027 — Garder la place des outils dans un fichier texte, plutôt que dans un fichier binaire

**Le problème.** Le jalon 5 demande que la pièce se garde et se recharge. Dans notre atelier, ce qui change pendant une journée, c'est la place des cinq outils : rangés sur leur silhouette, ou posés ailleurs (sur le poste, par terre). La pièce elle-même (murs, poste, panneau) ne bouge pas, elle reste dans le code.

**Option A.** Un fichier binaire : les cinq poses écrites telles quelles en mémoire, plus petit et plus rapide à lire.

**Option B.** Un fichier texte : une ligne d'en-tête avec le numéro de version (`vr18-piece 1`), puis une ligne par outil avec son identifiant, son état (`RANGE` ou `LIBRE`), sa position et son orientation, chaque nombre écrit avec 9 chiffres.

**Le choix.** B.

**La raison.** Un fichier texte s'ouvre quand quelque chose ne va pas : on voit tout de suite un outil hors de la pièce ou une orientation nulle. Pour cinq outils, la taille et la vitesse ne comptent pas (moins de 1 Ko). Le numéro de version permet d'ajouter un champ plus tard sans lire de travers un ancien fichier. Les 9 chiffres sont nécessaires : avec 6, une position relue n'est pas exactement la même que celle écrite (cours, chapitre 16, exercice 2). Chaque outil est nommé par un identifiant fixe (le nom de son fichier `.obj`), jamais par sa place dans un tableau, qui changerait si on ajoutait un outil.

## S5 — 2 janv. 2027 — Enregistrer après chaque geste, dans le dossier de données de l'application

**Le problème.** Quand et où écrire le fichier.

**Option A.** À la fermeture, à côté de l'exécutable.

**Option B.** Après chaque geste qui change la pièce (un outil rangé, un outil posé et immobile, une nouvelle journée), dans le dossier de données de l'application donné par le moteur (`NkDirectory::GetAppDataDirectory()`, soit `%APPDATA%\PanneauOutils\piece.txt` sous Windows). On écrit d'abord `piece.txt.tmp`, puis on le renomme en `piece.txt`.

**Le choix.** B.

**La raison.** Personne ne ferme proprement une application de réalité virtuelle : on retire le casque, ou la batterie s'épuise ; à la fermeture, il serait souvent trop tard. Le dossier de l'exécutable est en lecture seule une fois l'application installée, et le dossier courant n'existe pas sur Android : le dossier de données est le seul qui convient partout. Le fichier temporaire évite de perdre toute la pièce si le programme s'arrête pendant l'écriture : au lancement, si `piece.txt` manque mais que `piece.txt.tmp` est là, c'est lui qui est relu. Un outil encore tenu ou en train de glisser est enregistré à sa dernière place stable, jamais en plein vol. Mesure de la durée d'une écriture sur ma machine, le 2 janvier : 0,98 ms en médiane sur 200 écritures dans le dossier temporaire, et environ 5 ms (jusqu'à 50 ms) dans le vrai dossier de données pendant l'essai à la main (voir `MESURES.md`, semaine 5).

## S5 — 2 janv. 2027 — Vérifier chaque ligne au chargement, et garder la pièce par défaut si le fichier ne se lit pas

**Le problème.** Le fichier peut avoir été modifié à la main, tronqué ou mal copié. Un fichier illisible ne doit pas faire tomber l'application.

**Option A.** Lire le fichier sans vérifier.

**Option B.** Vérifier chaque ligne dans un ordre fixe (ligne tronquée, outil inconnu, outil en double, état inconnu, position hors de la pièce, orientation nulle), ignorer une ligne fausse en le disant, corriger une orientation qui n'est pas tout à fait de longueur 1, et garder la pièce par défaut si l'en-tête est faux ou si la version n'est pas 1.

**Le choix.** B.

**La raison.** Avec A, une ligne fausse donnerait un outil hors des murs ou invisible, sans que rien ne dise pourquoi. Avec B, une seule ligne abîmée ne fait perdre qu'un outil, qui reste sur le poste, et `mesures_sortie.txt` dit quelle ligne et pourquoi. Les sept cas sont vérifiés par `src/tester_piece.ps1` (voir `MESURES.md`, semaine 5). Un outil rangé est remis à sa place exacte sur la silhouette ; un outil libre est reposé à plat, comme quand on l'a lâché.
