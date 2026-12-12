# Le panneau d'outils d'un atelier de réparation (VR-18)

Création d’un atelier de réparation de téléphones et de petits appareils à l’échelle réelle en réalité virtuelle. Chaque outil dispose d’une silhouette sur le panneau mural.
On range, on reprend, et l'application dit en fin de journée quels outils manquent.
Projet de décembre 2026 • ANI-IA-4087 • [Ines (23P011)](journal/23P011.md) et [Ahmed](journal/Ahmed.md).

## Construire et lancer

Dans PowerShell, depuis le dossier `src` :

```
powershell -ExecutionPolicy Bypass -File .\lancer.ps1
```

Le script relie le dossier `Resources` de Nkentseu, lance `jenga build --config Release`, puis ouvre `PanneauOutils.exe` (trouvé sous `src\Build\`). Si le code source de Nkentseu n'est pas dans `C:\Users\HP\Documents\GitHub\Nkentseu`, ajouter `-NkentseuSource "<dossier>"`.

À la sortie, la première ligne de `src\mesures_sortie.txt` dit si les cotes de la scène correspondent aux cotes du modèle (`cotes OK`, à 2 cm près).

## Dans l'atelier (sans casque)

| Touche | Effet |
|---|---|
| Souris | tourner la tête |
| Flèches | marcher dans l'atelier (la tête reste à l'intérieur) |
| Page précédente ou + du pavé numérique | écart entre les yeux (IPD) + 1 mm, au plus 80 mm |
| Page suivante ou − du pavé numérique | IPD − 1 mm, au moins 50 mm |
| R | IPD remis à 63 mm |
| P | masquer ou afficher le plafond |
| Échap | quitter |

L'IPD courant est affiché dans le titre de la fenêtre. La fenêtre montre l'œil gauche à gauche et l'œil droit à droite.

Si les deux yeux ne s'affichent pas, `lancer.ps1 -Mono` montre l'atelier vu par un seul œil, dessiné directement dans la fenêtre (le chemin d'affichage du chapitre 7). En mode deux yeux, le programme enregistre aussi l'image qu'il pose dans la fenêtre (les deux yeux côte à côte) dans `src\fenetre.png`. Touche F : retourne l'image haut / bas si elle apparaît à l'envers.

## Mesurer le temps d'image

Voir `MESURES.md` (script `src\mesurer.ps1`, à lancer par chaque membre sur sa machine).

## Version du kit

- Nkentseu : `<- Nkentseu : 1.0.0 (NKCore, d'après C:\Nkentseu\include\NKCore\NkVersion.h) ; compilé avec Jenga v2.8.12>`
- Kits utilisés : NKXR, NKRenderer, NKRHI, NKAudio

