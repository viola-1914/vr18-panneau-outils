// FormatPiece.cpp — module src/piece : ecrire et relire le fichier de la piece.

#include "FormatPiece.h"

#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace atelier {

namespace {

const int MOTS_LIGNE_OUTIL = 10;  // outil identifiant etat px py pz qx qy qz qw
const int MOTS_MAX = 16;
const int LONGUEUR_MOT = 64;

// Decoupe une ligne en mots separes par des espaces ou des tabulations.
int Mots(const char *ligne, char mots[MOTS_MAX][LONGUEUR_MOT]) {
    int n = 0;
    const char *c = ligne;
    while (*c != '\0') {
        while (*c == ' ' || *c == '\t' || *c == '\r' || *c == '\n') {
            ++c;
        }
        if (*c == '\0') {
            break;
        }
        int k = 0;
        while (*c != '\0' && *c != ' ' && *c != '\t' && *c != '\r' && *c != '\n') {
            if (n < MOTS_MAX && k < LONGUEUR_MOT - 1) {
                mots[n][k++] = *c;
            }
            ++c;
        }
        if (n < MOTS_MAX) {
            mots[n][k] = '\0';
        }
        ++n;
    }
    return n;
}

// Un nombre a virgule (avec un point) : tout le mot doit etre lu, et fini.
bool LireNombre(const char *mot, float &valeur) {
    if (mot[0] == '\0') {
        return false;
    }
    errno = 0;
    char *fin = nullptr;
    const double v = std::strtod(mot, &fin);
    if (fin == mot || *fin != '\0' || errno == ERANGE || !std::isfinite(v)) {
        return false;
    }
    valeur = (float)v;
    return true;
}

bool LigneVide(const char *ligne) {
    for (const char *c = ligne; *c != '\0'; ++c) {
        if (*c != ' ' && *c != '\t' && *c != '\r' && *c != '\n') {
            return *c == '#';  // un commentaire compte comme vide
        }
    }
    return true;
}

void AjouterDetail(BilanLecture &bilan, int numeroLigne, const char *raison) {
    const size_t deja = std::strlen(bilan.detail);
    if (deja + 1 >= sizeof(bilan.detail)) {
        return;
    }
    std::snprintf(bilan.detail + deja, sizeof(bilan.detail) - deja, "%s%d %s", deja == 0 ? "" : ", ", numeroLigne,
                  raison);
}

}  // namespace

const char *NomVerdict(VerdictFichier v) {
    switch (v) {
        case VerdictFichier::VIDE:
            return "vide";
        case VerdictFichier::REFUS_ENTETE:
            return "refuse (en-tete)";
        case VerdictFichier::REFUS_VERSION:
            return "refuse (version)";
        case VerdictFichier::LU:
            return "lu";
    }
    return "?";
}

int EcrireTextePiece(const OutilDansFichier *outils, const char *const *identifiants, int nombre, char *texte,
                     int taille) {
    int ecrit = std::snprintf(texte, (size_t)taille, "vr18-piece %d\n# outil identifiant etat px py pz qx qy qz qw\n",
                              VERSION_FORMAT_PIECE);
    if (ecrit < 0 || ecrit >= taille) {
        return -1;
    }
    for (int i = 0; i < nombre; ++i) {
        const OutilDansFichier &o = outils[i];
        const int n = std::snprintf(texte + ecrit, (size_t)(taille - ecrit),
                                    "outil %s %s %.9g %.9g %.9g %.9g %.9g %.9g %.9g\n", identifiants[i],
                                    o.range ? "RANGE" : "LIBRE", (double)o.p[0], (double)o.p[1], (double)o.p[2],
                                    (double)o.q[0], (double)o.q[1], (double)o.q[2], (double)o.q[3]);
        if (n < 0 || n >= taille - ecrit) {
            return -1;
        }
        ecrit += n;
    }
    return ecrit;
}

BilanLecture LireTextePiece(const char *const *lignes, int nombreLignes, const char *const *identifiants, int nombre,
                            const BornesPiece &bornes, OutilDansFichier *outils) {
    BilanLecture bilan;
    char mots[MOTS_MAX][LONGUEUR_MOT];

    // La premiere ligne non vide : « vr18-piece version ».
    int k = 0;
    while (k < nombreLignes && LigneVide(lignes[k])) {
        ++k;
    }
    if (k >= nombreLignes) {
        bilan.verdict = VerdictFichier::VIDE;
        return bilan;
    }
    const int n0 = Mots(lignes[k], mots);
    float version = 0.f;
    if (n0 != 2 || std::strcmp(mots[0], "vr18-piece") != 0 || !LireNombre(mots[1], version)) {
        bilan.verdict = VerdictFichier::REFUS_ENTETE;
        return bilan;
    }
    if (version != (float)VERSION_FORMAT_PIECE) {
        bilan.verdict = VerdictFichier::REFUS_VERSION;
        return bilan;
    }
    bilan.verdict = VerdictFichier::LU;

    bool vu[OUTILS_MAX_FICHIER] = {false};
    for (int l = k + 1; l < nombreLignes; ++l) {
        const int numero = l + 1;  // numerotee a partir de 1, comme dans un editeur
        if (LigneVide(lignes[l])) {
            continue;
        }
        const int n = Mots(lignes[l], mots);

        // 1. TRONQUEE : 10 mots, le mot outil, neuf nombres lisibles.
        float v[7] = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
        bool lisible = (n == MOTS_LIGNE_OUTIL && std::strcmp(mots[0], "outil") == 0);
        for (int j = 0; lisible && j < 7; ++j) {
            lisible = LireNombre(mots[3 + j], v[j]);
        }
        if (!lisible) {
            AjouterDetail(bilan, numero, "TRONQUEE");
            ++bilan.ignores;
            continue;
        }
        // 2. INCONNU : un identifiant qu'on ne connait pas.
        int i = -1;
        for (int c = 0; c < nombre && c < OUTILS_MAX_FICHIER; ++c) {
            if (std::strcmp(mots[1], identifiants[c]) == 0) {
                i = c;
            }
        }
        if (i < 0) {
            AjouterDetail(bilan, numero, "INCONNU");
            ++bilan.ignores;
            continue;
        }
        // 3. DOUBLON : le meme outil deja repris plus haut.
        if (vu[i]) {
            AjouterDetail(bilan, numero, "DOUBLON");
            ++bilan.ignores;
            continue;
        }
        // 4. ETAT : RANGE ou LIBRE, rien d'autre.
        const bool range = std::strcmp(mots[2], "RANGE") == 0;
        if (!range && std::strcmp(mots[2], "LIBRE") != 0) {
            AjouterDetail(bilan, numero, "ETAT");
            ++bilan.ignores;
            continue;
        }
        // 5. HORS_PIECE : une position hors des murs.
        if (v[0] < bornes.xMin || v[0] > bornes.xMax || v[1] < bornes.yMin || v[1] > bornes.yMax ||
            v[2] < bornes.zMin || v[2] > bornes.zMax) {
            AjouterDetail(bilan, numero, "HORS_PIECE");
            ++bilan.ignores;
            continue;
        }
        // 6. ORIENTATION : un quaternion presque nul ne decrit aucune rotation.
        const float longueur = std::sqrt(v[3] * v[3] + v[4] * v[4] + v[5] * v[5] + v[6] * v[6]);
        if (longueur < 0.000001f) {
            AjouterDetail(bilan, numero, "ORIENTATION");
            ++bilan.ignores;
            continue;
        }
        OutilDansFichier &o = outils[i];
        o.present = true;
        o.range = range;
        o.p[0] = v[0];
        o.p[1] = v[1];
        o.p[2] = v[2];
        o.q[0] = v[3];
        o.q[1] = v[4];
        o.q[2] = v[5];
        o.q[3] = v[6];
        if (std::fabs(longueur - 1.f) > 0.001f) {
            for (int c = 0; c < 4; ++c) {
                o.q[c] /= longueur;  // la meme rotation, de longueur 1
            }
            ++bilan.corriges;
        }
        vu[i] = true;
        ++bilan.charges;
    }
    return bilan;
}

}  // namespace atelier
