# Le panneau d'outils d'un atelier de réparation (VR-18)

Création d’un atelier de réparation de téléphones et de petits appareils à l’échelle réelle en réalité virtuelle. Chaque outil dispose d’une silhouette sur le panneau mural.
On range, on reprend, et l'application dit en fin de journée quels outils manquent.
Projet de décembre 2026 • ANI-IA-4087 • [Ines (23P011)](journal/23P011.md) et [Ahmed](journal/Ahmed.md).

## Construire et lancer

Il faut le kit **R3D 1.1.0** (NKXR, NKRenderer, NKRHI et NKAudio dans un seul kit) et NKCode 1.7.2 ou plus récent (Jenga 2.12 ou plus). Décompresser l'archive du kit et poser son dossier `R3D` dans `src\Kits\`, pour avoir `src\Kits\R3D\R3D.jenga`. Le kit reste sur la machine : `Kits/` est dans `.gitignore`, il n'entre jamais dans le dépôt.

Dans PowerShell, depuis le dossier `src` :

```
powershell -ExecutionPolicy Bypass -File .\lancer.ps1
```

Le script vérifie que le kit est en place, lance `jenga build --config Release` (Jenga doit écrire `[kit R3D 1.1.0] charge depuis ...`), puis ouvre `PanneauOutils.exe` (trouvé sous `src\Build\`). Les nuanceurs du moteur sont copiés par le kit à côté de l'exécutable ; l'ancien raccourci `src\Resources` du jalon 1 est retiré par le script.

À la sortie, `src\mesures_sortie.txt` dit si les cotes de la scène correspondent aux cotes du modèle (`cotes OK`, à 2 cm près) et si les cinq outils ont été chargés depuis leurs fichiers (`5/5 charges`). Code de sortie : 0 si tout va bien, 6 si les cotes sont fausses, 7 si un outil n'a pas pu être chargé, 8 si le tableau des consignes n'a pas pu être créé. Le même fichier dit aussi si le son a démarré (`son :`), combien de pixels couvre une lettre du tableau (`tableau=`) et combien de sons ont été joués (`sons_joues=`).

La tête, les deux yeux et les mains viennent de NKXR, sur son **simulateur** (pas besoin de casque). La variable `PANNEAU_API` (`opengl`, `vulkan`, `dx11`, `dx12`) choisit l'interface graphique essayée en premier.

## Dans l'atelier (simulateur NKXR, sans casque)

On part debout à 75 cm du panneau, face à lui. Les cinq outils sont posés sur le poste de travail ; le but est de les ranger chacun sur sa silhouette.

| Touche | Effet |
|---|---|
| Souris | tourner la tête |
| Z Q S D (ou W A S D) | faire un pas (Espace / C : monter, descendre ; Maj : plus vite) |
| Clic droit tenu | saisir l'outil près de la main droite, ou de loin celui que touche le rayon (il s'éclaire) ; saisi de loin, il vient dans la main |
| Relâcher le clic droit | poser : près de sa silhouette, l'outil s'y range ; devant une autre, il est refusé et revient ; ailleurs, il se pose à plat sur le poste ou le sol |
| Flèche haut tenue | viser le sol (main gauche) ; marque verte = cible valide |
| Relâcher la flèche haut | téléportation, avec un court fondu au noir ; cible rouge = annulée |
| Flèches gauche / droite | tourner de 30 degrés (relâcher avant le cran suivant) |
| I | inventaire de fin de journée : les outils qui ne sont pas à leur place |
| N | nouvelle journée : les outils reviennent sur le poste (et la pièce gardée aussi) |
| Page précédente ou + du pavé numérique | écart entre les yeux (IPD) + 1 mm, au plus 80 mm |
| Page suivante ou − du pavé numérique | IPD − 1 mm, au moins 50 mm |
| R | IPD remis à 63 mm |
| P | masquer ou afficher le plafond |
| F | retourner l'image haut / bas, si elle apparaît à l'envers |
| Échap | quitter |

### Le tableau des consignes et les sons (jalon 3)

Au-dessus du panneau, un tableau sombre à cadre orange dit à la personne quoi faire : quoi prendre, où le porter, quand lâcher, à qui est la forme qui refuse, puis le bilan du soir (touche I) et le nombre d'outils rangés. La première ligne est en jaune. Les lettres font 42 mm de haut, pour être lisibles depuis la place de départ (voir `DECISIONS.md`, S3, et la ligne `tableau=` de `src\mesures_sortie.txt`).

Les textes du tableau sont dans `src/interface/textes_panneau.txt` : on peut les réécrire sans recompiler, une ligne par texte, 20 lettres au plus (les accents sont retirés à l'affichage).

Trois sons, placés dans l'atelier (NKAudio) : un bourdonnement à la silhouette qui refuse un outil, un tintement à la place d'un outil rangé, et le souffle doux de la station à air chaud, qui part de la station et la suit quand on la déplace. Avec un casque audio, on entend chaque son venir de son endroit ; en tournant la tête, le souffle passe d'une oreille à l'autre.

L'IPD, le nombre d'outils rangés et les messages restent aussi dans le titre de la fenêtre : sur la machine d'Ines, le dessin 2D du moteur n'affichait rien de juste (correctif 4 du jalon 1), c'est pourquoi le tableau est dessiné en 3D. La fenêtre montre l'œil gauche à gauche et l'œil droit à droite. La silhouette visée devient verte si c'est la bonne, rouge si ce n'est pas la place de l'outil tenu.

Si les deux yeux ne s'affichent pas, `lancer.ps1 -Mono` montre l'atelier vu par un seul œil, dessiné directement dans la fenêtre (le chemin d'affichage du chapitre 7) ; on y saisit et range les outils de la même façon. En mode deux yeux, le programme enregistre aussi l'image qu'il pose dans la fenêtre dans `src\fenetre.png`, que `lancer.ps1` ouvre à la fin.

Les modèles des outils (`src/assets/outils/*.obj`) sont écrits par `tools/generer_modeles.py` (Python 3) ; on ne le relance que si une taille change (voir `docs/PIECE.md`).

### La pièce gardée (jalon 5)

La pièce se garde toute seule : chaque fois qu'un outil est rangé, posé ailleurs, ou que N lance une nouvelle journée, la place des cinq outils est écrite dans `%APPDATA%\PanneauOutils\piece.txt` (le dossier de données de l'application, que le moteur donne avec `NkDirectory::GetAppDataDirectory()`). Au lancement suivant, l'atelier reprend les outils là où on les a laissés, et le titre de la fenêtre dit combien sont à leur place. Il n'y a rien à faire pour enregistrer, et on peut retirer le casque sans quitter.

Le fichier est un texte qu'on peut ouvrir : une ligne d'en-tête avec la version (`vr18-piece 1`), puis une ligne par outil (`outil identifiant RANGE|LIBRE px py pz qx qy qz qw`). Au chargement, chaque ligne est vérifiée : une ligne fausse est ignorée et dite dans `src\mesures_sortie.txt` (ligne `piece_chargement=`), un fichier d'une autre version laisse la pièce par défaut. Voir `src/piece/FormatPiece.h` et `DECISIONS.md` (S5).

| Variable | Effet |
|---|---|
| `VR18_PIECE=chemin` | un autre fichier de pièce (pour les essais) |
| `VR18_PIECE_NEUVE=1` | ne relit pas le fichier : la pièce par défaut (le fichier n'est pas effacé) |
| `VR18_PIECE_BANC=1` | écrit la pièce 200 fois au lancement, pour mesurer la durée d'une écriture |

`src\tester_piece.ps1 -Prenom <prénom>` lance les sept essais du jalon 5 sur des fichiers préparés (jamais sur votre vraie pièce) et écrit `src\ma_ligne_tests_s5.txt`.

## Mesurer le temps d'image

Voir `MESURES.md` (script `src\mesurer.ps1`, à lancer par chaque membre sur sa machine).

Jalon 4 : `src\mesurer_s4.ps1 -Prenom <prénom>` mesure, sans attente de l'écran, le coût de la stéréo et la copie des yeux avant et après son optimisation (six lancements, environ deux minutes). Les deux variables qu'il utilise peuvent aussi servir seules :

| Variable | Effet |
|---|---|
| `VR18_YEUX=1` | un seul œil dessiné dans la boucle des deux yeux (l'œil gauche, recopié dans les deux moitiés) |
| `VR18_COPIE=lignes` | l'ancienne copie des yeux vers la fenêtre (1 440 copies par image au lieu de 722) |

`src\mesures_sortie.txt` dit alors combien d'yeux ont été dessinés (`yeux_dessines=`), quelle copie a servi (`copie=`, `copies_par_image=`) et le temps de rendu de l'image (`rendu_mediane_ms=`). Voir `MESURES.md` et `DECISIONS.md` (S4).

## Version du kit

- Kit : R3D 1.1.0 (depuis le jalon 2 ; le jalon 1 a été fait avec Nkentseu 1.0.0 et Jenga v2.8.12)
- Modules utilisés : NKXR, NKRenderer, NKRHI, NKAudio (tous dans le kit R3D)
- Jenga : 2.12.1 (celui de NKCode 1.8.1)

