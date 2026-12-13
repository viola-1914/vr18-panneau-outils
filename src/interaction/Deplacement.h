// Deplacement.h — module src/interaction : se deplacer dans l'atelier
// (VR-18, jalon 2). Le choix et ses raisons : DECISIONS.md, S2.
//
// On ne touche JAMAIS a la pose de la tete : le suivi la donne. On deplace
// le MONDE autour d'elle, par un « repere de la plateforme » (position au sol
// + lacet) applique a tout ce qui vient du suivi : la camera, les deux mains,
// le rayon (chapitre 13, exercices 1 et 3).
//
// Mode par defaut, le plus prudent (chapitre 13, exercices 8 a 10) :
//   - TELEPORTATION (exercice 5) : fleche HAUT tenue = on vise le sol avec la
//     main gauche, un arc s'affiche (vert si la cible est valide) ; relachee =
//     on y est, apres un court fondu au noir. Cible hors de l'atelier, ou dans
//     le poste de travail : ANNULE, on ne bouge pas.
//   - ROTATION PAR CRANS (exercice 6) : fleche GAUCHE / DROITE = 30 degres
//     d'un coup, autour de la tete ; il faut revenir au repos avant le cran
//     suivant (armement : seuil 0,5, rearme sous 0,25).
// Le pas physique reste possible (dans le simulateur : ZQSD/WASD).

#pragma once

#include "../piece/Piece.h"

#include "NKXR/NkXrPose.h"

namespace interaction {

static const float32 CRAN_RADIANS = 0.5235988f;  // 30 degres
static const float32 SEUIL_CRAN = 0.5f;
static const float32 SEUIL_REARMEMENT = 0.25f;
static const float32 SEUIL_VISEE = 0.5f;
static const float32 PORTEE_TELEPORT = 4.0f;    // metres, le long du rayon
static const float32 MARGE_TELEPORT = 0.20f;    // loin des murs
static const float32 FONDU_SORTIE = 0.08f;      // secondes vers le noir
static const float32 FONDU_ENTREE = 0.12f;      // secondes depuis le noir

// Le repere de la plateforme : monde = plateforme * (pose du suivi).
struct Plateforme {
    NkVec3f position;   // au sol (y = 0)
    float32 lacet = 0.f;

    xr::NkXrPose Pose() const;
    xr::NkXrPose VersMonde(const xr::NkXrPose &suivi) const { return Pose() * suivi; }
};

struct EntreesDeplacement {
    float32 dt = 0.f;
    NkVec2f manche;              // x : gauche/droite, y : avant/arriere
    bool viseeValide = false;
    NkVec3f origineVisee;        // monde
    NkVec3f directionVisee;      // monde, normee
    NkVec3f teteSuivi;           // position de la tete dans l'espace du suivi
};

class Deplacement {
   public:
    Deplacement();

    void Placer(const NkVec3f &positionSol, float32 lacet);
    void MettreAJour(const EntreesDeplacement &e);

    const Plateforme &Repere() const { return mPlateforme; }
    bool Vise() const { return mVise; }
    bool CibleValide() const { return mCibleValide; }
    const NkVec3f &Cible() const { return mCible; }
    // Opacite du fondu au noir, de 0 a 1 (a peindre par-dessus l'image).
    float32 Fondu() const { return mFondu; }
    int Sauts() const { return mSauts; }
    int Annules() const { return mAnnules; }
    int Crans() const { return mCrans; }

   private:
    void Sauter(const NkVec3f &cibleSol, const NkVec3f &teteSuivi);
    void Tourner(float32 angle, const NkVec3f &teteSuivi);

    Plateforme mPlateforme;
    bool mVise = false;
    bool mCibleValide = false;
    NkVec3f mCible;
    bool mArme = true;
    // Fondu : 0 = rien, 1 = vers le noir, 2 = depuis le noir.
    int mPhaseFondu = 0;
    float32 mTempsFondu = 0.f;
    float32 mFondu = 0.f;
    NkVec3f mSautEnAttente;
    NkVec3f mTeteEnAttente;
    int mSauts = 0;
    int mAnnules = 0;
    int mCrans = 0;
};

}  // namespace interaction
