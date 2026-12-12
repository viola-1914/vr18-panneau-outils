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
