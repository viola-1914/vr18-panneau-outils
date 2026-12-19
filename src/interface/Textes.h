// Textes.h — module src/interface : ce que dit le tableau des consignes
// (VR-18, jalon 3).
//
// Le tableau a 5 lignes de 20 lettres. La premiere (en jaune) dit ce qui se
// passe, les trois suivantes quoi faire, la derniere compte les outils ranges.
// Chaque situation (accueil, outil tenu, refus...) a ses quatre lignes.
//
// Les textes ont une valeur par defaut ici, et peuvent etre reecrits SANS
// recompiler dans src/interface/textes_panneau.txt, une ligne par texte :
//     refus.0 = Pas ici !
// {OUTIL} est remplace par le nom de l'outil concerne, {N} par un nombre
// (outils ranges, ou outils manquants), {TOTAL} par 5. Les lettres accentuees
// perdent leur accent (la police n'en a pas), et une ligne de plus de 20
// lettres est coupee : mesures_sortie.txt dit combien de textes ont ete lus.

#pragma once

namespace ihm {

static const int LIGNES = 5;
static const int COLONNES = 20;
static const int TAILLE_MODELE = 96;  // octets d'un texte du fichier (UTF-8)

enum class Situation { ACCUEIL, TENU, PLACE, REFUS, RANGE, FINI, INVENTAIRE, COMPLET, ANNULE, NOMBRE };

struct TexteTableau {
    char lignes[LIGNES][COLONNES + 1];
};

bool Egaux(const TexteTableau &a, const TexteTableau &b);

enum class Lecture { VIDE, LUE, INCONNUE, TROP_LONGUE };

class Textes {
   public:
    Textes();  // les textes par defaut

    // Une ligne du fichier textes_panneau.txt (sans le retour a la ligne).
    // Les lignes vides et celles qui commencent par # sont des commentaires.
    Lecture LireLigne(const char *ligne);

    // Les cinq lignes du tableau pour une situation. outil : le nom qui
    // remplace {OUTIL} ; ranges : le nombre d'outils a leur place.
    void Composer(Situation s, const char *outil, int ranges, int total, TexteTableau &t) const;

    // L'inventaire de fin de journee : les noms des outils absents.
    void ComposerInventaire(const char *const *absents, int n, int ranges, int total, TexteTableau &t) const;

    int Lues() const { return mLues; }
    int Inconnues() const { return mInconnues; }
    int TropLongues() const { return mTropLongues; }

   private:
    char mModeles[(int)Situation::NOMBRE][LIGNES - 1][TAILLE_MODELE];
    char mStatut[TAILLE_MODELE];
    int mLues = 0;
    int mInconnues = 0;
    int mTropLongues = 0;
};

// Remplace {OUTIL}, {N} et {TOTAL} dans modele, puis passe en capitales sans
// accent et coupe a COLONNES lettres. Rend true si rien n'a ete coupe.
bool Remplir(const char *modele, const char *outil, int n, int total, char *ligne);

}  // namespace ihm
