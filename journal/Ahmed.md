# Journal personnel — Ahmed

## Semaine 1 — 30 novembre 2026

### 1. Travail effectué

- Création du relevé dimensionnel de l’atelier.
- Identification des principales dimensions de la pièce.
- Relevé des dimensions du poste de travail.
- Identification des autres éléments de mobilier.
- Préparation d'une méthode de documentation photographique des outils.
- Définition des premières questions d'observation destinées au réparateur.

### 2. Ce qui m'a résisté

- Le relevé complet des ouvertures et des diagonales reste à effectuer.
- La documentation du mobilier doit être complétée.
- La collecte des photographies des outils reste à organiser.

### 3. Cotes du modèle

- Longueur de la pièce = 2,67 m
- Largeur de la pièce = 1,17 m
- Hauteur sous plafond = 2,65 m
- Dimensions du poste de travail = 80 × 36 cm
- Hauteur du plan de travail = 82 cm

### 4. Ce que je fais ensuite

- Finaliser le relevé dimensionnel de la pièce.
- Photographier les différents murs et le mobilier.
- Constituer l'inventaire photographique des outils.
- Compléter la documentation technique.
- Préparer les données nécessaires à la reconstruction 3D.

### 5. Contributions GitHub

Fichiers documentés :
- docs/PIECE.md
- docs/MOBILIER.md
- docs/INVENTAIRE_OUTILS.md
- docs/ETUDE_UTILISATEUR.md

## Semaine 2 — Du 7 au 13 décembre 2026

### Travail effectué
- Récupération et inspection du dépôt `vr18-panneau-outils` via Termux en vue du jalon 2 (échéance 13 décembre 2026, 23 h 59).
- Préparation de la mise à jour de `MESURES.md` (section Semaine 2) et consignation de l'avancement dans `journal/Ahmed.md`.

### Ce qui a résisté
- Exécution des commandes sur Termux sans accès immédiat au poste Windows avec NKCode (>= 1.7.2), Jenga 2.12.1 et le kit R3D 1.1.0 (`src\Kits\R3D\R3D.jenga` sans `src\Kits\R3D\Exemples`), empêchant de lancer `lancer.ps1` et `mesurer.ps1 -Prenom Ahmed` directement depuis ce terminal.
- Observation sur le rangement d'un outil (clic droit maintenu puis relâchement sur sa forme sombre sur le panneau) : [à compléter lors du test sur le poste Windows].

### Mesures
- **Date :** 2026-12-13
- **Machine :** [processeur ; carte graphique ; écran — 2e colonne des lignes de mesure]
- **Ligne outils :** `[outils : ...]`
- **Code de sortie (`lancer.ps1`) :** `[0 ou code retourné]`
- **Avec synchro verticale (Oui) :** médiane `[...]` / maximum `[...]`
- **Sans synchro verticale (Non) :** médiane `[...]` / maximum `[...]`

### Ce que je fais ensuite
- Exécuter `lancer.ps1` puis `mesurer.ps1 -Prenom Ahmed` dans le terminal intégré de NKCode dès l'accès au poste Windows, reporter les lignes exactes de `src\ma_ligne_mesures.txt` et la ligne `outils :` dans `MESURES.md` (sans toucher à la Semaine 1), et pousser la mise à jour finale sur `main`.

## Semaine 2 — Du 7 au 13 décembre 2026

### Travail effectué
- Préparation et mise à jour de `MESURES.md` (section Semaine 2) et de `journal/Ahmed.md` pour le jalon 2 avant le 13 décembre 2026 à 23 h 59 depuis Termux.

### Ce qui a résisté
- Exécution sur Termux sans accès immédiat au poste Windows équipé de NKCode (>= 1.7.2), Jenga 2.12.1 et du kit R3D 1.1.0 (`src\Kits\R3D\R3D.jenga` sans `src\Kits\R3D\Exemples`) pour lancer `lancer.ps1` et `mesurer.ps1 -Prenom Ahmed`.
- Observation sur le rangement d'un outil (clic droit maintenu puis relâchement sur sa forme sombre sur le panneau) : [à compléter lors du test sur le poste Windows].

### Mesures
- **Date :** 2026-12-13
- **Machine :** [processeur ; carte graphique ; écran]
- **Ligne outils :** `[outils : ...]`
- **Code de sortie (`lancer.ps1`) :** `[0 ou autre code]`
- **Avec synchro verticale (Oui) :** médiane `[...]` / maximum `[...]`
- **Sans synchro verticale (Non) :** médiane `[...]` / maximum `[...]`

### Ce que je fais ensuite
- Exécuter `lancer.ps1` et `mesurer.ps1 -Prenom Ahmed` dans le terminal intégré de NKCode dès l'accès au poste Windows, remplacer les emplacements `[...]` par les valeurs réelles de `src\ma_ligne_mesures.txt` et pousser la mise à jour finale.
