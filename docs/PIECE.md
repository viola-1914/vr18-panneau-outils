# La pièce

## Le réparateur et l’usage du panneau

L’atelier accueille un réparateur de téléphones et de petits appareils. Son prénom reste confidentiel dans le dépôt public.

Le simulateur lui permet de tester un panneau mural avant son installation. La silhouette de chaque outil indique où le ranger et permet de repérer les outils manquants.

**Accord du réparateur** — Date et forme de l’accord pour les mesures et les photographies à renseigner par l’équipe.

## Plan coté du modèle 3D

Ahmed a réalisé le relevé de terrain au mètre ruban. Ines a confirmé la longueur et la largeur de l’atelier le 10 décembre 2026.

[Feuille de relevé](photos/feuille-releve.jpg) · [Plan vu de dessus](photos/plan.png) · [Décisions de modélisation](../DECISIONS.md)

### Atelier et porte

| N° | Cote du modèle | Valeur (cm) |
|---:|---|---:|
| 1 | Longueur intérieure, le long du mur de façade | 267 |
| 2 | Largeur intérieure, de la façade au mur du fond | 117 |
| 3 | Hauteur sous plafond | 265 |
| 4 | Diagonale du sol | 291,5 |
| 5 | Largeur de la porte | 95 |
| 6 | Hauteur de la porte | 210 |
| 7 | Distance du coin côté poste au premier montant de la porte | 86 |

La diagonale du sol rectangulaire se calcule avec le théorème de Pythagore. La valeur de √(267² + 117²), arrondie au millimètre, est de 291,5 cm.

### Poste de travail, panneau et étagère

| N° | Cote du modèle | Valeur (cm) |
|---:|---|---:|
| 8 | Longueur du poste de travail | 80 |
| 9 | Profondeur du poste de travail | 36 |
| 10 | Hauteur du plan de travail | 82 |
| 11 | Largeur du pan de mur destiné au panneau | 86 |
| 12 | Distance entre le poste et le mur du panneau | 0 |
| 14 | Profondeur de l’étagère | 94 |
| 15 | Hauteur de l’étagère | 145 |
| 16 | Hauteur du bas de l’étagère au-dessus du sol | 85 |

**Repère 13 du relevé** — La mention « distance du poste aux deux murs les plus proches » indique 85 cm. Les deux points de référence restent à préciser. Cette valeur est conservée à part pour éviter de la confondre avec la distance au mur du panneau (cote 12).

### Repère de la scène

Dans `src/piece/Piece.h`, les dimensions de la pièce et de la porte sont exprimées en mètres. Une unité de la scène correspond à un mètre.

L’origine se situe au sol, dans le coin intérieur où le mur de façade rejoint le mur latéral du côté du poste de travail.

| Axe | Direction | Intervalle (m) |
|---|---|---:|
| +X | Le long de la façade, depuis le coin côté poste | 0 à 2,67 |
| +Y | Du sol vers le plafond | 0 à 2,65 |
| +Z | De la façade vers le mur du fond | 0 à 1,17 |

La porte occupe l’intervalle de **x = 0,86 m à x = 1,81 m**. Les deux pans de mur mesurent chacun 86 cm. Le panneau se place sur le pan situé au-dessus du poste de travail.

### Contrôle des cotes au lancement

Le programme compare les dimensions intérieures des blocs de la scène aux cotes du modèle. La tolérance du contrôle est de 2 cm. La première ligne de `src/mesures_sortie.txt` indique le résultat.

Exemple de sortie lorsque le contrôle réussit

```text
cotes OK : interieur 2.670 x 1.170 x 2.650 m, diagonale 2.915 m, porte 0.950 x 2.100 m a 0.860 m du coin
```

## Dimensions des outils pour la modélisation

| Outil ou partie représentée | Longueur (cm) | Largeur (cm) | Photographie |
|---|---:|---:|---|
| Station de soudage à air chaud, dessus du boîtier bleu | 22 | 18 | [Station](photos/poste-metre-profondeur.jpg) |
| Fer à souder, partie visible du manche jaune et bleu | 12 | 2 | [Manche](photos/poste-metre-profondeur.jpg) |
| Multimètre DT-830D avec étui jaune | 14 | 9 | [Multimètre](photos/outil-multimetre.jpg) |
| Tube de colle T-7000 de 110 ml, bouchon compris | 17 | 6 | [Colle](photos/outil-colle-t7000.jpg) |
| Mètre ruban, boîtier jaune | 8 | 7 | [Mètre ruban](photos/outil-metre-ruban.jpg) |

## Modèles des outils (jalon 2)

Aucun modèle 3D de ces outils n'existe. Chacun est un modèle simplifié, assemblé de boîtes et de cylindres aux tailles du tableau, écrit dans un fichier `src/assets/outils/*.obj` par le script `tools/generer_modeles.py` (le relancer après avoir changé une taille). Le programme charge les cinq fichiers au lancement, relit la taille de chaque modèle et la compare à la fiche (`src/piece/Outils.cpp`) à 5 mm près ; le résultat est la ligne `outils … (5/5 charges)` de `src/mesures_sortie.txt`.

L'épaisseur des outils ne se voit pas sur les photos, prises de dessus : elle est **supposée**, à corriger si un chiffre arrive.

| Outil | Fichier | Longueur × largeur (cm) | Épaisseur (cm) | Détail du modèle |
|---|---|---|---|---|
| Station à air chaud | `station_air_chaud.obj` | 22 × 18,5 | 10, supposée | afficheur en relief de 0,5 cm sur la façade |
| Fer à souder | `fer_a_souder.obj` | 18 × 2 | 2 | manche de 12 cm estimé ; panne de 6 cm supposée |
| Multimètre | `multimetre.obj` | 14 × 9 | 3,8 (3,5 supposée + écran) | écran en relief |
| Colle T-7000 | `colle_t7000.obj` | 17 × 6 | 2,5, supposée | tube aplati de 14 cm et bouchon de 3 cm |
| Mètre ruban | `metre_ruban.obj` | 9 × 7 | 4, supposée | boîtier de 8 cm et bout du ruban de 1 cm |

## Poste et panneau dans la scène (jalon 2)

- **Poste de travail** : plateau de 80 × 36 cm (cotes 8 et 9), dessus à 82 cm (cote 10), contre le mur de la porte dans le coin x = 0 (cote 12) ; quatre pieds de 4 cm. Constantes `POSTE_*` de `src/piece/Piece.h`.
- **Panneau** : une planche de 1,5 cm d'épaisseur sur le pan de mur au-dessus du poste (cote 11), de x = 5 à 80 cm et de 1,05 à 1,70 m de haut. Ces quatre bornes sont un **choix de l'équipe** (le panneau n'existe pas encore : c'est ce qu'on essaie), à hauteur de main pour quelqu'un assis ou debout au poste. Constantes `PANNEAU_*`.
- **Silhouettes** : l'empreinte de chaque outil (longueur × largeur, 5 mm de marge) est peinte sur la planche, en deux rangées. Chaque outil y est couché, à plat contre la planche.

| Outil | Centre de la silhouette sur la planche (x ; hauteur), en m | Place de départ sur le poste (x ; z), en m |
|---|---|---|
| Station à air chaud | 0,19 ; 1,50 | 0,14 ; 0,20 |
| Multimètre | 0,43 ; 1,50 | 0,36 ; 0,24 |
| Colle T-7000 | 0,66 ; 1,50 | 0,60 ; 0,25 |
| Fer à souder | 0,20 ; 1,22 | 0,36 ; 0,10 |
| Mètre ruban | 0,45 ; 1,22 | 0,62 ; 0,10 |

Deux centres sont toujours à plus de 20 cm l'un de l'autre : les zones d'aimantation (10 cm de rayon, `src/interaction/Saisie.h`) ne se touchent pas.

## Photographies de l’atelier

Les photos transmises le 7 décembre 2026 ont été réduites à moins de 500 Ko chacune. Les métadonnées ont été supprimées. Les passants et l’enseigne ont été floutés. Les clichés où une personne reste identifiable ou un numéro de téléphone apparaît sont exclus de la publication.

### Entrée et étagères

- [Entrée vue depuis la rue, porte ouverte](photos/vue-entree.jpg)
- [Mur du fond et étagères](photos/mur-du-fond-etageres.jpg)
- [Angle des étagères et montant de la porte](photos/angle-porte.jpg)
- [Étagères dans l’angle](photos/mur-etageres-angle.jpg)
- [Étagère bleue et plafond en planches](photos/etagere-bleue.jpg)

### Poste de travail

- [Poste contre le mur de façade, à côté de la porte](photos/poste-pres-porte.jpg)
- [Vue de face](photos/poste-face.jpg)
- [Vue de dessus avec le mètre](photos/poste-vue-dessus.jpg)
- [Station, fer à souder et mètre placé dans le sens de la profondeur](photos/poste-metre-profondeur.jpg)

## Mètre virtuel

Un mètre virtuel jaune de 1 m repose au sol, au pied du mur du fond, à partir de x = 0. Les graduations sont espacées de 10 cm. Les repères de 0, 50 et 100 cm sont rouges.

Au premier lancement, réaliser une capture avec **Impr. écran**, la coller dans Paint et l’enregistrer sous `docs/photos/metre-virtuel.png`.
