// Deplacement.cpp — module src/interaction : teleportation et rotation par crans.

#include "Deplacement.h"

#include "NKMath/NkFunctions.h"

namespace interaction {

namespace {

NkQuatf AutourDeY(float32 lacet) {
    return NkQuatf(math::NkAngle::FromRad(lacet), NkVec3f(0.f, 1.f, 0.f));
}

// Le rayon touche-t-il le sol (y = 0) dans la portee ? Rend la distance, ou -1.
float32 RayonSol(const NkVec3f &o, const NkVec3f &d) {
    if (d.y > -1e-4f) {
        return -1.f;  // le rayon ne descend pas : pas de sol devant
    }
    const float32 t = -o.y / d.y;
    return (t >= 0.f && t <= PORTEE_TELEPORT) ? t : -1.f;
}

bool CibleDansLAtelier(const NkVec3f &p) {
    const bool dansLesMurs = p.x >= MARGE_TELEPORT && p.x <= atelier::LONGUEUR - MARGE_TELEPORT &&
                             p.z >= MARGE_TELEPORT && p.z <= atelier::LARGEUR - MARGE_TELEPORT;
    // Pas dans le poste de travail (on aurait les jambes dans le plateau).
    const bool dansLePoste = p.x <= atelier::POSTE_LONGUEUR + 0.10f && p.z <= atelier::POSTE_PROFONDEUR + 0.10f;
    return dansLesMurs && !dansLePoste;
}

}  // namespace

xr::NkXrPose Plateforme::Pose() const {
    xr::NkXrPose p;
    p.position = position;
    p.orientation = AutourDeY(lacet);
    return p;
}

Deplacement::Deplacement() {
    mPlateforme.position = NkVec3f(0.f, 0.f, 0.f);
}

void Deplacement::Placer(const NkVec3f &positionSol, float32 lacet) {
    mPlateforme.position = NkVec3f(positionSol.x, 0.f, positionSol.z);
    mPlateforme.lacet = lacet;
}

void Deplacement::Sauter(const NkVec3f &cibleSol, const NkVec3f &teteSuivi) {
    // On veut la TETE (a plat) sur la cible : plateforme = cible - R * tete.
    const NkVec3f teteTournee = AutourDeY(mPlateforme.lacet) * NkVec3f(teteSuivi.x, 0.f, teteSuivi.z);
    mPlateforme.position = NkVec3f(cibleSol.x - teteTournee.x, 0.f, cibleSol.z - teteTournee.z);
    ++mSauts;
}

void Deplacement::Tourner(float32 angle, const NkVec3f &teteSuivi) {
    // On tourne AUTOUR DE LA TETE : elle ne doit pas bouger dans le monde.
    const NkVec3f teteAPlat(teteSuivi.x, 0.f, teteSuivi.z);
    const NkVec3f teteMonde = mPlateforme.position + AutourDeY(mPlateforme.lacet) * teteAPlat;
    mPlateforme.lacet += angle;
    const NkVec3f teteApres = AutourDeY(mPlateforme.lacet) * teteAPlat;
    mPlateforme.position = NkVec3f(teteMonde.x - teteApres.x, 0.f, teteMonde.z - teteApres.z);
    ++mCrans;
}

void Deplacement::MettreAJour(const EntreesDeplacement &e) {
    // ── Le fondu en cours : le saut a lieu au noir complet ──
    if (mPhaseFondu == 1) {
        mTempsFondu += e.dt;
        mFondu = math::NkClamp(mTempsFondu / FONDU_SORTIE, 0.f, 1.f);
        if (mTempsFondu >= FONDU_SORTIE) {
            Sauter(mSautEnAttente, mTeteEnAttente);
            mPhaseFondu = 2;
            mTempsFondu = 0.f;
        }
        return;  // pas d'autre commande pendant le fondu
    }
    if (mPhaseFondu == 2) {
        mTempsFondu += e.dt;
        mFondu = 1.f - math::NkClamp(mTempsFondu / FONDU_ENTREE, 0.f, 1.f);
        if (mTempsFondu >= FONDU_ENTREE) {
            mPhaseFondu = 0;
            mFondu = 0.f;
        }
        return;
    }

    // ── Teleportation : viser tant que tenu, sauter au relachement ──
    const bool viseMaintenant = e.manche.y > SEUIL_VISEE;
    if (viseMaintenant) {
        mCibleValide = false;
        if (e.viseeValide) {
            const float32 t = RayonSol(e.origineVisee, e.directionVisee);
            if (t >= 0.f) {
                mCible = e.origineVisee + e.directionVisee * t;
                mCibleValide = CibleDansLAtelier(mCible);
            }
        }
    } else if (mVise) {
        if (mCibleValide) {
            mSautEnAttente = mCible;
            mTeteEnAttente = e.teteSuivi;
            mPhaseFondu = 1;
            mTempsFondu = 0.f;
        } else {
            ++mAnnules;  // ANNULE : on ne bouge pas
        }
        mCibleValide = false;
    }
    mVise = viseMaintenant;

    // ── Rotation par crans, avec armement ──
    const float32 x = e.manche.x;
    if (mArme && math::NkAbs(x) > SEUIL_CRAN && !mVise) {
        // Fleche droite = tourner vers la droite = lacet qui diminue.
        Tourner(x > 0.f ? -CRAN_RADIANS : CRAN_RADIANS, e.teteSuivi);
        mArme = false;
    } else if (!mArme && math::NkAbs(x) < SEUIL_REARMEMENT) {
        mArme = true;
    }
}

}  // namespace interaction
