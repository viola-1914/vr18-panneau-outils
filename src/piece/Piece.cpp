// Piece.cpp — module src/piece : construction et verification de l'atelier vide.

#include "Piece.h"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace atelier {

namespace {

const NkVec3f COULEUR_SOL = {0.78f, 0.78f, 0.76f};       // carreaux clairs
const NkVec3f COULEUR_MUR = {0.80f, 0.77f, 0.62f};       // enduit jaune pale
const NkVec3f COULEUR_FOND = {0.30f, 0.55f, 0.80f};      // mur du fond, bleu
const NkVec3f COULEUR_PLAFOND = {0.62f, 0.55f, 0.42f};   // planches
const NkVec3f COULEUR_DEHORS = {0.25f, 0.24f, 0.23f};    // sol de la rue
const NkVec3f COULEUR_METRE = {0.95f, 0.80f, 0.10f};     // ruban jaune
const NkVec3f COULEUR_GRADUATION = {0.10f, 0.10f, 0.10f};
const NkVec3f COULEUR_REPERE = {0.85f, 0.10f, 0.10f};    // 0, 50 cm, 1 m

// Un bloc donne par ses deux coins opposes : plus sur pour ne pas se tromper
// de demi-epaisseur que par centre et taille.
Bloc Entre(const char *nom, NkVec3f mini, NkVec3f maxi, NkVec3f couleur, bool plafond = false) {
    Bloc b;
    b.nom = nom;
    b.centre = {(mini.x + maxi.x) * 0.5f, (mini.y + maxi.y) * 0.5f, (mini.z + maxi.z) * 0.5f};
    b.taille = {maxi.x - mini.x, maxi.y - mini.y, maxi.z - mini.z};
    b.couleur = couleur;
    b.plafond = plafond;
    return b;
}

const Bloc *Trouver(const std::vector<Bloc> &blocs, const char *nom) {
    for (const Bloc &b : blocs) {
        if (std::strcmp(b.nom, nom) == 0) {
            return &b;
        }
    }
    return nullptr;
}

float32 Min(const Bloc &b, int axe) {
    const float32 c = axe == 0 ? b.centre.x : (axe == 1 ? b.centre.y : b.centre.z);
    const float32 t = axe == 0 ? b.taille.x : (axe == 1 ? b.taille.y : b.taille.z);
    return c - t * 0.5f;
}

float32 Max(const Bloc &b, int axe) {
    const float32 c = axe == 0 ? b.centre.x : (axe == 1 ? b.centre.y : b.centre.z);
    const float32 t = axe == 0 ? b.taille.x : (axe == 1 ? b.taille.y : b.taille.z);
    return c + t * 0.5f;
}

}  // namespace

std::vector<Bloc> ConstruireAtelier() {
    const float32 L = LONGUEUR;
    const float32 W = LARGEUR;
    const float32 H = HAUTEUR;
    const float32 e = EPAISSEUR_MUR;
    const float32 p0 = PORTE_DEPUIS_COIN;
    const float32 p1 = PORTE_DEPUIS_COIN + PORTE_LARGEUR;

    std::vector<Bloc> blocs;
    blocs.reserve(32);

    // Sol et plafond deborderont sous les murs : pas de fente dans les coins.
    blocs.push_back(Entre("sol", {-e, -e, -e}, {L + e, 0.f, W + e}, COULEUR_SOL));
    blocs.push_back(Entre("plafond", {-e, H, -e}, {L + e, H + e, W + e}, COULEUR_PLAFOND, true));

    // Murs lateraux et mur du fond, poses a l'exterieur des cotes.
    blocs.push_back(Entre("mur cote poste", {-e, 0.f, 0.f}, {0.f, H, W}, COULEUR_MUR));
    blocs.push_back(Entre("mur oppose", {L, 0.f, 0.f}, {L + e, H, W}, COULEUR_MUR));
    blocs.push_back(Entre("mur du fond", {-e, 0.f, W}, {L + e, H, W + e}, COULEUR_FOND));

    // Le mur de la porte en trois morceaux : a gauche, a droite, le linteau.
    blocs.push_back(Entre("porte, mur gauche", {-e, 0.f, -e}, {p0, H, 0.f}, COULEUR_MUR));
    blocs.push_back(Entre("porte, mur droit", {p1, 0.f, -e}, {L + e, H, 0.f}, COULEUR_MUR));
    blocs.push_back(Entre("linteau", {p0, PORTE_HAUTEUR, -e}, {p1, H, 0.f}, COULEUR_MUR));

    // Devant la porte : un bout de rue, pour ne pas voir le vide.
    blocs.push_back(Entre("dehors", {-1.f, -0.12f, -2.5f}, {L + 1.f, -0.02f, -e}, COULEUR_DEHORS));

    // Le metre virtuel : 1 m de ruban au pied du mur du fond, une graduation
    // tous les 10 cm, en rouge a 0, 50 cm et 1 m.
    const float32 zMetre = W - 0.05f;
    blocs.push_back(Entre("metre", {0.f, 0.f, zMetre - 0.013f}, {1.f, 0.004f, zMetre + 0.013f}, COULEUR_METRE));
    for (int i = 0; i <= 10; ++i) {
        const float32 x = 0.1f * (float32)i;
        const bool repere = (i == 0 || i == 5 || i == 10);
        const float32 demi = repere ? 0.004f : 0.002f;
        blocs.push_back(Entre("graduation", {x - demi, 0.004f, zMetre - 0.013f},
                              {x + demi, repere ? 0.012f : 0.008f, zMetre + 0.013f},
                              repere ? COULEUR_REPERE : COULEUR_GRADUATION));
    }
    return blocs;
}

bool VerifierCotes(const std::vector<Bloc> &blocs, char *rapport, size_t tailleRapport) {
    const Bloc *sol = Trouver(blocs, "sol");
    const Bloc *plafond = Trouver(blocs, "plafond");
    const Bloc *murPoste = Trouver(blocs, "mur cote poste");
    const Bloc *murOppose = Trouver(blocs, "mur oppose");
    const Bloc *murFond = Trouver(blocs, "mur du fond");
    const Bloc *porteGauche = Trouver(blocs, "porte, mur gauche");
    const Bloc *porteDroit = Trouver(blocs, "porte, mur droit");
    const Bloc *linteau = Trouver(blocs, "linteau");
    if (!sol || !plafond || !murPoste || !murOppose || !murFond || !porteGauche || !porteDroit || !linteau) {
        std::snprintf(rapport, tailleRapport, "cotes : bloc manquant");
        return false;
    }

    // Les cotes lues sur les FACES INTERIEURES des blocs.
    const float32 longueur = Min(*murOppose, 0) - Max(*murPoste, 0);
    const float32 largeur = Min(*murFond, 2) - Max(*porteGauche, 2);
    const float32 hauteur = Min(*plafond, 1) - Max(*sol, 1);
    const float32 porteLargeur = Min(*porteDroit, 0) - Max(*porteGauche, 0);
    const float32 porteHauteur = Min(*linteau, 1) - Max(*sol, 1);
    const float32 porteCoin = Max(*porteGauche, 0) - Max(*murPoste, 0);
    const float32 diagonale = std::sqrt(longueur * longueur + largeur * largeur);

    const bool ok = std::fabs(longueur - LONGUEUR) <= TOLERANCE && std::fabs(largeur - LARGEUR) <= TOLERANCE &&
                    std::fabs(hauteur - HAUTEUR) <= TOLERANCE &&
                    std::fabs(porteLargeur - PORTE_LARGEUR) <= TOLERANCE &&
                    std::fabs(porteHauteur - PORTE_HAUTEUR) <= TOLERANCE &&
                    std::fabs(porteCoin - PORTE_DEPUIS_COIN) <= TOLERANCE;

    std::snprintf(rapport, tailleRapport,
                  "cotes %s : interieur %.3f x %.3f x %.3f m, diagonale %.3f m, porte %.3f x %.3f m a %.3f m du coin",
                  ok ? "OK" : "FAUSSES", longueur, largeur, hauteur, diagonale, porteLargeur, porteHauteur,
                  porteCoin);
    return ok;
}

}  // namespace atelier
