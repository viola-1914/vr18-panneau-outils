# Mesures

## Cotes de la scène 3D

| Élément | Cote |
|---|---:|
| Longueur intérieure | 2,67 m |
| Largeur intérieure | 1,17 m |
| Hauteur sous plafond | 2,65 m |
| Épaisseur des murs | 10 cm |
| Distance du coin au bord gauche de la porte | 0,86 m |
| Distance du coin au bord droit de la porte | 1,81 m |
| Largeur de la porte | 0,95 m |
| Dimensions du poste de travail | 80 × 36 cm |
| Hauteur du plan de travail | 82 cm |

## Semaine 1 — Temps d’image

### Méthode

Le test porte sur le rendu de l’atelier pour les deux yeux.

1. Ouvrir PowerShell dans le dossier `src` du dépôt.
2. Lancer, avec son propre prénom :
   ```
   powershell -ExecutionPolicy Bypass -File .\mesurer.ps1 -Prenom Ines
   ```
   Si le code source de Nkentseu n'est pas dans `C:\Users\HP\Documents\GitHub\Nkentseu`, ajouter `-NkentseuSource "<dossier du code source de Nkentseu>"`.
3. Ne toucher ni la souris ni le clavier : l'atelier s'ouvre deux fois et se ferme seul.
4. Reporter les deux lignes de `src/ma_ligne_mesures.txt` dans le tableau des résultats.

Le programme utilise `NkChrono::Now()` au début de chaque image. Il écarte les 30 premières images et conserve 1 000 intervalles par essai. Le premier essai active la synchronisation verticale. Le second utilise `NK_VK_MAILBOX=1` sous Vulkan ou un intervalle d’échange nul sous OpenGL.

Le temps disponible par image est de 11,1 ms à 90 Hz et de 13,9 ms à 72 Hz.

### Résultats

| Membre | Machine (processeur, carte graphique, écran) | Interface graphique | Synchronisation verticale | Date | Médiane (ms) | Maximum (ms) | Images hors budget |
|---|---|---|---|---|---|---|---|
| Ines | | | Oui | | | | |
| Ines | | | Non | | | | |
| Ahmed | | | Oui | | | | |
| Ahmed | | | Non | | | | |

## Semaine 2 — Outils chargés et temps d’image

Même méthode qu’en semaine 1, avec le programme du jalon 2 : la scène contient le poste, le panneau et les cinq outils, et la tête vient du simulateur NKXR. Les résultats de la semaine 2 se reportent ici, pas dans le tableau de la semaine 1.

### Chargement des outils

Lancer `src\lancer.ps1`, puis reporter la ligne qui commence par `outils :` dans `src/mesures_sortie.txt`.

| Membre | Machine | Date | Ligne `outils` | Code de sortie |
|---|---|---|---|---|
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | 2026-12-13 | outils : station a air chaud : ok, fer a souder : ok, multimetre : ok, colle T-7000 : ok, metre ruban : ok (5/5 charges) | 0 |
| Ahmed | | | | |

### Résultats

Lancer `src\mesurer.ps1 -Prenom <prénom>`, puis reporter les deux lignes de `src/ma_ligne_mesures.txt`.

| Membre | Machine (processeur, carte graphique, écran) | Interface graphique | Synchronisation verticale | Date | Médiane (ms) | Maximum (ms) | Images hors budget |
|---|---|---|---|---|---|---|---|
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | 1000 intervalles apres 30 images, deux yeux 640x720 (simulateur NKXR), outils charges 5/5, synchro verticale oui | 2026-12-13 | 16.730 | 22.437 | 999 / 1000 au-dessus de 11,1 ms (90 Hz) ; 990 au-dessus de 13,9 ms (72 Hz) |
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | 1000 intervalles apres 30 images, deux yeux 640x720 (simulateur NKXR), outils charges 5/5, synchro verticale non | 2026-12-13 | 12.944 | 16.110 | 997 / 1000 au-dessus de 11,1 ms (90 Hz) ; 87 au-dessus de 13,9 ms (72 Hz) |
| Ahmed | | | Oui | | | | |
| Ahmed | | | Non | | | | |

## Semaine 3 — Tableau des consignes, son placé et rangement

Lancer `src\lancer.ps1`, faire le test ci-dessous, quitter avec Échap, puis reporter les lignes `son :`, `tableau=` et `sons_joues=` de `src/mesures_sortie.txt`. La ligne `tableau=` est calculée par le programme : la hauteur d'une lettre (42 mm), la distance de la tête au tableau et le champ vertical de l'œil donnent le nombre de pixels qu'une lettre couvre (chapitre 14, exercice 1 : lisible à partir de 20 pixels).

### Test

1. Au départ, sans bouger : lire le tableau au-dessus du panneau. Le texte est-il lisible ?
2. Ranger les cinq outils (clic droit tenu sur un outil, de loin ou de près, puis le porter devant sa forme et relâcher). Compter les outils rangés.
3. Présenter un outil à la forme d'un autre : le tableau dit à qui est la forme, un bourdonnement part de la forme.
4. Avec un casque audio ou des écouteurs, tourner la tête : le souffle de la station à air chaud passe-t-il d'une oreille à l'autre ?
5. Touche I : le bilan du soir s'affiche sur le tableau.

### Résultats

| Membre | Machine | Date | Ligne `son :` | Ligne `tableau=` | Outils rangés sur 5 | Son placé entendu (oui / non, casque ou haut-parleurs) | Code de sortie |
|---|---|---|---|---|---|---|---|
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | 2026-12-19 | son : WASAPI, 48000 Hz, 3/3 sons fabriques | tableau=affiche, lettre 42 mm ; au depart a 0.80 m : 30.9 px (seuil du cours : 20 px) ; pendant l'essai : de 30.9 a 66.9 px | 4 (meilleur des six essais) | non : les sons s'entendent, mais pas le côté d'où ils viennent | 0 |
| Ahmed | | | | | | | |

Remarque : la ligne `rangements=` de `mesures_sortie.txt` compte chaque rangement, y compris un outil repris puis rangé une deuxième fois ; le nombre d'outils rangés à la fin se lit dans le titre de la fenêtre (`ranges 4/5`). Pendant ce même essai, 26 refus ont été comptés : en allant vers sa forme, l'outil passe devant les formes des autres.

## Semaine 4 — Coût de la stéréo et optimisation de la copie

### Méthode

Lancer, dans le terminal de NKCode, depuis le dossier `src`, chargeur branché et autres programmes fermés :

```
powershell -ExecutionPolicy Bypass -File .\mesurer_s4.ps1 -Prenom Ines
```

Ne toucher ni la souris ni le clavier pendant environ deux minutes : l'atelier s'ouvre six fois et se ferme seul. Puis reporter les lignes de `src/ma_ligne_mesures_s4.txt` ci-dessous.

Toutes les mesures sont faites **sans attente de l'écran** (synchronisation verticale non) : avec elle, sur un écran à 60 Hz, toutes les images durent 16,7 ms et le coût d'un œil ne se voit pas (mesure de la semaine 3 : médiane 16,67 ms). Chaque lancement garde 1 000 intervalles après 30 images de démarrage, la tête immobile à la place de départ. Trois réglages, deux essais de chacun, alternés (A, B, C, A, B, C) :

- **A** : deux yeux, copie d'après (722 copies par image) ;
- **B** : un seul œil dessiné (`VR18_YEUX=1`), le reste identique, copie comprise ;
- **C** : deux yeux, copie d'avant (`VR18_COPIE=lignes`, 1 440 copies par image).

Le coût de la stéréo est A − B : le temps que coûte le dessin du deuxième œil. Le gain de l'optimisation est C − A. Deux temps sont relevés : le temps d'image (d'un début d'image au suivant, comme aux semaines 1 à 3) et le temps de rendu (de l'ouverture de l'image de l'écran à sa fin : passes des yeux, copies, présentation).

### Résultats

| Membre | Machine | Interface graphique | Réglage | Date | Médiane du temps d'image (ms) | Maximum (ms) | Médiane du temps de rendu (ms) | Intervalles | Code de sortie |
|---|---|---|---|---|---|---|---|---|---|
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | A : deux yeux, copie apres (722 copies) ; yeux_dessines=2 ; copies_par_image=722 ; essai 1 | 2026-12-27 | 11.367 | 18.891 | 11.070 | 1000 | 0 |
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | B : un oeil dessine, copie apres (722 copies) ; yeux_dessines=1 ; copies_par_image=722 ; essai 1 | 2026-12-27 | 7.142 | 12.889 | 6.782 | 1000 | 0 |
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | C : deux yeux, copie avant (1440 copies) ; yeux_dessines=2 ; copies_par_image=1440 ; essai 1 | 2026-12-27 | 13.758 | 16.450 | 13.411 | 1000 | 0 |
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | A : deux yeux, copie apres (722 copies) ; yeux_dessines=2 ; copies_par_image=722 ; essai 2 | 2026-12-27 | 11.422 | 14.107 | 11.090 | 1000 | 0 |
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | B : un oeil dessine, copie apres (722 copies) ; yeux_dessines=1 ; copies_par_image=722 ; essai 2 | 2026-12-27 | 6.905 | 11.706 | 6.626 | 1000 | 0 |
| Ines | 13th Gen Intel(R) Core(TM) i5-1334U ; Intel(R) UHD Graphics ; ecran 1366x768 a 60 Hz | OpenGL | C : deux yeux, copie avant (1440 copies) ; yeux_dessines=2 ; copies_par_image=1440 ; essai 2 | 2026-12-27 | 13.788 | 16.763 | 13.451 | 1000 | 0 |

Moyenne des deux essais (médiane du temps d'image ; médiane du temps de rendu) :

- A, deux yeux, copie d'après : 11,395 ms ; 11,080 ms
- B, un œil, copie d'après : 7,024 ms ; 6,704 ms
- C, deux yeux, copie d'avant : 13,773 ms ; 13,431 ms

### Ce que disent les mesures

- Coût de la stéréo (A − B) : 4,37 ms par image, soit 38 % du temps d'image avec deux yeux (11,40 ms). Le deuxième œil ne double pas le temps : une partie du travail (la boucle, la copie, la présentation) est faite une seule fois.
- Gain de la copie (C − A) : 2,38 ms par image, de 13,77 ms à 11,40 ms, soit 17 % de moins. Le temps de rendu baisse d'autant (2,35 ms) : le gain vient bien du rendu, pas de l'attente.
- Budget : avec deux yeux et la copie d'après, 11,40 ms, juste au-dessus des 11,1 ms d'une image à 90 Hz, et en dessous des 13,9 ms à 72 Hz. Avant l'optimisation (13,77 ms), même 72 Hz n'était pas tenu.
- Les deux essais de chaque réglage sont proches (écart de 0,24 ms au plus) ; seul le maximum du premier essai A (18,9 ms) est plus haut, une image isolée.

Ahmed n'a pas d'ordinateur : il ne peut pas faire ces mesures. Elles sont celles de la machine d'Ines seulement.

## Semaine 5 — La pièce se garde et se recharge

### Méthode

**Essais automatiques.** Lancer, dans le terminal de NKCode, depuis le dossier `src` :

```
powershell -ExecutionPolicy Bypass -File .\tester_piece.ps1 -Prenom Ines
```

Ne toucher ni la souris ni le clavier pendant environ une minute : l'atelier s'ouvre sept fois et se ferme seul, chaque fois avec un fichier de pièce préparé dans un dossier d'essai (jamais la vraie pièce). Puis reporter les lignes de `src/ma_ligne_tests_s5.txt` ci-dessous. Le septième essai écrit la pièce 200 fois et donne la durée d'une écriture.

**Essai à la main.** Avec `lancer.ps1` : ranger deux outils sur leur silhouette, poser un troisième par terre, puis quitter avec Échap. Relancer `lancer.ps1` : les trois outils doivent être là où on les a laissés, et le titre de la fenêtre doit dire « Piece rechargee : 2 outil(s) sur 5 a leur place ». Appuyer sur N, quitter, relancer : les cinq outils doivent être sur le poste.

### Résultats des essais automatiques

| Membre | Date | Essai | Attendu | Obtenu | Code de sortie | Verdict |
|---|---|---|---|---|---|---|
| Ines | 2027-01-02 | absent | aucun fichier, piece par defaut ; 0 range(s) | aucun fichier, piece par defaut ; 0 range(s) | 0 | OK |
| Ines | 2027-01-02 | valide | lu, 5 repris, 0 ignore(s), 0 corrige(s) ; 2 range(s) | lu, 5 repris, 0 ignore(s), 0 corrige(s) ; 2 range(s) | 0 | OK |
| Ines | 2027-01-02 | version | refuse (version), piece par defaut ; 0 range(s) | refuse (version), piece par defaut ; 0 range(s) | 0 | OK |
| Ines | 2027-01-02 | casse | lu, 1 repris, 5 ignore(s) [3 TRONQUEE, 4 INCONNU, 5 DOUBLON, 6 ORIENTATION, 7 HORS_PIECE], 0 corrige(s) ; 1 range(s) | lu, 1 repris, 5 ignore(s) [3 TRONQUEE, 4 INCONNU, 5 DOUBLON, 6 ORIENTATION, 7 HORS_PIECE], 0 corrige(s) ; 1 range(s) | 0 | OK |
| Ines | 2027-01-02 | corrige | lu, 1 repris, 0 ignore(s), 1 corrige(s) ; 0 range(s) | lu, 1 repris, 0 ignore(s), 1 corrige(s) ; 0 range(s) | 0 | OK |
| Ines | 2027-01-02 | secours | lu (depuis le .tmp), 5 repris, 0 ignore(s), 0 corrige(s) ; 2 range(s) | lu (depuis le .tmp), 5 repris, 0 ignore(s), 0 corrige(s) ; 2 range(s) | 0 | OK |
| Ines | 2027-01-02 | banc | lu, 5 repris, 0 ignore(s), 0 corrige(s) ; 2 range(s) | lu, 5 repris, 0 ignore(s), 0 corrige(s) ; 2 range(s) | 0 | OK |

Essais : 7 OK, 0 écart. Compilation en Release avec Jenga 2.12.1 et le kit R3D 1.1.0, le 2 janvier 2027.

Banc d'écriture (fichier d'essai dans le dossier temporaire) : 200 écritures, 0 échec, médiane 0,982 ms, maximum 3,785 ms.

### Essai à la main

Le 2 janvier 2027, avec `lancer.ps1`, deux lancements de suite, avec attente de l'écran (60 Hz), fichier `%APPDATA%\PanneauOutils\piece.txt` :

| Lancement | Chargement (`piece_chargement=`) | Rangés au départ | Rangements pendant l'essai | Écritures de la pièce | Écriture, médiane (ms) | Écriture, maximum (ms) | Code de sortie |
|---|---|---|---|---|---|---|---|
| 1 | aucun fichier, pièce par défaut | 0 | 1 | 3 | 4,501 | 51,888 | 0 |
| 2 | lu, 5 repris, 0 ignoré, 0 corrigé | 1 | 2 | 4 | 4,925 | 48,741 | 0 |

- Au deuxième lancement, l'outil rangé au premier (la station à air chaud) est déjà sur sa silhouette : on le voit sur `fenetre.png`, prise à la 20e image, avec le tableau qui affiche 1/5. Après deux rangements de plus, le titre de la fenêtre affiche « ranges 3/5 ».
- Dans le vrai dossier de données (`AppData\Roaming`), une écriture prend environ 5 ms (médiane), et jusqu'à 50 ms, contre 1 ms dans le dossier temporaire du banc. Ce n'est pas la taille du fichier (moins de 1 Ko) mais le dossier lui-même qui est plus lent sur cette machine. Une écriture de 50 ms fait sauter quelques images au moment où l'on pose un outil ; ce n'est pas encore visible à l'usage, mais si ça le devient, la piste est d'écrire le fichier en dehors de la boucle d'image.

Ahmed n'a pas d'ordinateur : il ne peut pas faire ces essais. Ils sont ceux de la machine d'Ines seulement.
