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
