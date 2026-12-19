// Textes.cpp — module src/interface : les textes du tableau des consignes.

#include "Textes.h"

#include "Police.h"

#include <cstdio>
#include <cstring>

namespace ihm {

namespace {

const char *const NOMS[(int)Situation::NOMBRE] = {
    "accueil", "tenu", "place", "refus", "range", "fini", "inventaire", "complet", "annule",
};

// Les textes par defaut : chaque ligne tient en 20 lettres, meme avec le plus
// long nom d'outil (« STATION A AIR CHAUD », 19 lettres) a la place de {OUTIL}.
const char *const DEFAUTS[(int)Situation::NOMBRE][LIGNES - 1] = {
    {"Range tes outils", "1 Prends un outil", "2 Porte-le a sa", "  forme dessinee"},
    {"Tu tiens :", "{OUTIL}", "Porte-le a sa forme", "puis lache le clic"},
    {"C'est sa place :", "{OUTIL}", "Lache maintenant", ""},
    {"Pas ici !", "Cette forme est", "celle de :", "{OUTIL}"},
    {"{OUTIL}", "est a sa place", "", "Prends le suivant"},
    {"Tout est range", "Bravo !", "", "I : bilan du soir"},
    {"Il manque {N} :", "", "", ""},
    {"Bilan du soir", "Rien ne manque", "", "Bonne soiree"},
    {"Deplacement annule", "Vise le sol", "de l'atelier", ""},
};
const char *const STATUT_DEFAUT = "Ranges {N}/{TOTAL}   I:bilan";

void Copier(char *dst, const char *src) {
    std::snprintf(dst, TAILLE_MODELE, "%s", src);
}

// Saute les espaces au debut, et retire ceux de la fin (en place).
const char *Nettoyer(char *s) {
    while (*s == ' ' || *s == '\t') {
        ++s;
    }
    std::size_t n = std::strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) {
        s[--n] = '\0';
    }
    return s;
}

}  // namespace

bool Egaux(const TexteTableau &a, const TexteTableau &b) {
    for (int i = 0; i < LIGNES; ++i) {
        if (std::strcmp(a.lignes[i], b.lignes[i]) != 0) {
            return false;
        }
    }
    return true;
}

bool Remplir(const char *modele, const char *outil, int n, int total, char *ligne) {
    char brut[4 * TAILLE_MODELE];
    std::size_t k = 0;
    for (std::size_t i = 0; modele[i] != '\0' && k + 1 < sizeof(brut);) {
        const char *remplacant = nullptr;
        char nombre[16];
        std::size_t saute = 0;
        if (std::strncmp(modele + i, "{OUTIL}", 7) == 0) {
            remplacant = (outil != nullptr) ? outil : "";
            saute = 7;
        } else if (std::strncmp(modele + i, "{N}", 3) == 0) {
            std::snprintf(nombre, sizeof(nombre), "%d", n);
            remplacant = nombre;
            saute = 3;
        } else if (std::strncmp(modele + i, "{TOTAL}", 7) == 0) {
            std::snprintf(nombre, sizeof(nombre), "%d", total);
            remplacant = nombre;
            saute = 7;
        }
        if (remplacant != nullptr) {
            for (std::size_t j = 0; remplacant[j] != '\0' && k + 1 < sizeof(brut); ++j) {
                brut[k++] = remplacant[j];
            }
            i += saute;
        } else {
            brut[k++] = modele[i++];
        }
    }
    brut[k] = '\0';
    char capitales[4 * TAILLE_MODELE];
    EnCapitales(brut, capitales, sizeof(capitales));
    const bool entier = std::strlen(capitales) <= (std::size_t)COLONNES;
    std::snprintf(ligne, COLONNES + 1, "%s", capitales);
    return entier;
}

Textes::Textes() {
    for (int s = 0; s < (int)Situation::NOMBRE; ++s) {
        for (int l = 0; l < LIGNES - 1; ++l) {
            Copier(mModeles[s][l], DEFAUTS[s][l]);
        }
    }
    Copier(mStatut, STATUT_DEFAUT);
}

Lecture Textes::LireLigne(const char *ligneFichier) {
    char tampon[2 * TAILLE_MODELE];
    std::snprintf(tampon, sizeof(tampon), "%s", ligneFichier);
    char *s = const_cast<char *>(Nettoyer(tampon));
    if (s[0] == '\0' || s[0] == '#') {
        return Lecture::VIDE;
    }
    char *egal = std::strchr(s, '=');
    if (egal == nullptr) {
        ++mInconnues;
        return Lecture::INCONNUE;
    }
    *egal = '\0';
    const char *cle = Nettoyer(s);
    const char *texte = Nettoyer(egal + 1);

    char *cible = nullptr;
    if (std::strcmp(cle, "statut") == 0) {
        cible = mStatut;
    } else {
        for (int si = 0; si < (int)Situation::NOMBRE && cible == nullptr; ++si) {
            const std::size_t n = std::strlen(NOMS[si]);
            if (std::strncmp(cle, NOMS[si], n) == 0 && cle[n] == '.' && cle[n + 1] >= '0' &&
                cle[n + 1] < (char)('0' + LIGNES - 1) && cle[n + 2] == '\0') {
                cible = mModeles[si][cle[n + 1] - '0'];
            }
        }
    }
    if (cible == nullptr) {
        ++mInconnues;
        return Lecture::INCONNUE;
    }
    Copier(cible, texte);
    ++mLues;
    // Trop long, meme avec le plus long nom d'outil (et 5 outils au plus) ?
    char essai[COLONNES + 1];
    if (!Remplir(texte, "STATION A AIR CHAUD", 5, 5, essai)) {
        ++mTropLongues;
        return Lecture::TROP_LONGUE;
    }
    return Lecture::LUE;
}

void Textes::Composer(Situation s, const char *outil, int ranges, int total, TexteTableau &t) const {
    for (int l = 0; l < LIGNES - 1; ++l) {
        Remplir(mModeles[(int)s][l], outil, ranges, total, t.lignes[l]);
    }
    Remplir(mStatut, outil, ranges, total, t.lignes[LIGNES - 1]);
}

void Textes::ComposerInventaire(const char *const *absents, int n, int ranges, int total, TexteTableau &t) const {
    if (n == 0) {
        Composer(Situation::COMPLET, "", ranges, total, t);
        return;
    }
    Remplir(mModeles[(int)Situation::INVENTAIRE][0], "", n, total, t.lignes[0]);
    // Un nom par ligne ; s'il y en a plus de trois, la derniere ligne compte le reste.
    for (int l = 1; l < LIGNES - 1; ++l) {
        const int k = l - 1;
        if (l == LIGNES - 2 && n > LIGNES - 2) {
            char reste[32];
            std::snprintf(reste, sizeof(reste), "et %d autre(s)", n - k);
            Remplir(reste, "", 0, total, t.lignes[l]);
        } else {
            Remplir(k < n ? absents[k] : "", "", 0, total, t.lignes[l]);
        }
    }
    Remplir(mStatut, "", ranges, total, t.lignes[LIGNES - 1]);
}

}  // namespace ihm
