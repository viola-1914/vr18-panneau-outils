// Outils.cpp — module src/piece : les cinq outils, leurs places, leur chargement.

#include "Outils.h"

#include "NKMath/NkFunctions.h"

#include <cstdio>

namespace atelier {

namespace {

// Tailles = celles des modeles generes (tools/generer_modeles.py), d'apres
// docs/PIECE.md : longueur et largeur estimees sur photo, epaisseur SUPPOSEE.
// Disposition sur la planche (x de 0,05 a 0,80 ; y de 1,05 a 1,70) : deux
// rangees, au moins 24 cm entre deux centres pour que les zones d'aimantation
// (10 cm de rayon) ne se touchent pas.
const DefinitionOutil OUTILS[NOMBRE_OUTILS] = {
    {"station a air chaud", "assets/outils/station_air_chaud.obj", {0.220f, 0.100f, 0.185f},
     {0.20f, 0.45f, 0.75f}, 0.19f, 1.50f, 0.14f, 0.20f, 0.f},
    {"fer a souder", "assets/outils/fer_a_souder.obj", {0.180f, 0.020f, 0.020f},
     {0.90f, 0.35f, 0.15f}, 0.20f, 1.22f, 0.36f, 0.10f, -0.15f},
    {"multimetre", "assets/outils/multimetre.obj", {0.140f, 0.038f, 0.090f},
     {0.95f, 0.75f, 0.10f}, 0.43f, 1.50f, 0.36f, 0.24f, 0.f},
    {"colle T-7000", "assets/outils/colle_t7000.obj", {0.170f, 0.025f, 0.060f},
     {0.85f, 0.85f, 0.90f}, 0.66f, 1.50f, 0.60f, 0.25f, 0.20f},
    {"metre ruban", "assets/outils/metre_ruban.obj", {0.090f, 0.040f, 0.070f},
     {0.95f, 0.55f, 0.10f}, 0.45f, 1.22f, 0.62f, 0.10f, 0.f},
};

const float32 TOLERANCE_MODELE = 0.005f;  // 5 mm entre le fichier et la fiche

NkQuatf AutourDeY(float32 lacet) {
    return NkQuatf(math::NkAngle::FromRad(lacet), NkVec3f(0.f, 1.f, 0.f));
}

}  // namespace

const DefinitionOutil &Outil(int i) {
    return OUTILS[i];
}

xr::NkXrPose PoseRangee(int i) {
    const DefinitionOutil &o = OUTILS[i];
    xr::NkXrPose p;
    p.position = NkVec3f(o.xPanneau, o.yPanneau, PANNEAU_FACE + o.taille.y * 0.5f);
    p.orientation = NkQuatf(math::NkAngle::FromDeg(90.f), NkVec3f(1.f, 0.f, 0.f));
    return p;
}

xr::NkXrPose PoseDepart(int i) {
    const DefinitionOutil &o = OUTILS[i];
    xr::NkXrPose p;
    p.position = NkVec3f(o.xPoste, POSTE_HAUTEUR + o.taille.y * 0.5f, o.zPoste);
    p.orientation = AutourDeY(o.lacetPoste);
    return p;
}

xr::NkXrPose PoseSurSupport(int i, const xr::NkXrPose &pose) {
    const DefinitionOutil &o = OUTILS[i];
    // Le lacet de la longueur de l'outil : X tourne de a autour de Y donne
    // (cos a, 0, -sin a), donc a = atan2(-f.z, f.x).
    const NkVec3f f = pose.orientation * NkVec3f(1.f, 0.f, 0.f);
    const float32 lacet = (f.x * f.x + f.z * f.z > 1e-8f) ? math::NkAtan2(-f.z, f.x) : 0.f;

    xr::NkXrPose p;
    p.orientation = AutourDeY(lacet);
    const float32 x = math::NkClamp(pose.position.x, 0.05f, LONGUEUR - 0.05f);
    const float32 z = math::NkClamp(pose.position.z, 0.05f, LARGEUR - 0.05f);
    const bool surPoste = (x <= POSTE_LONGUEUR && z <= POSTE_PROFONDEUR);
    const float32 dessous = surPoste ? POSTE_HAUTEUR : 0.f;
    p.position = NkVec3f(x, dessous + o.taille.y * 0.5f, z);
    return p;
}

NkAABB BoiteMonde(int i, const xr::NkXrPose &pose) {
    const NkVec3f d = OUTILS[i].taille * 0.5f;
    NkAABB b;
    for (int k = 0; k < 8; ++k) {
        const NkVec3f coin((k & 1) ? d.x : -d.x, (k & 2) ? d.y : -d.y, (k & 4) ? d.z : -d.z);
        const NkVec3f m = pose.Transform(coin);
        b.min = NkVec3f(math::NkMin(b.min.x, m.x), math::NkMin(b.min.y, m.y), math::NkMin(b.min.z, m.z));
        b.max = NkVec3f(math::NkMax(b.max.x, m.x), math::NkMax(b.max.y, m.y), math::NkMax(b.max.z, m.z));
    }
    return b;
}

int ChargerModeles(NkMeshSystem *maillages, ModelesOutils &modeles, char *rapport, usize tailleRapport) {
    const NkMeshHandle cube = maillages->GetCube();
    int charges = 0;
    int ecrit = std::snprintf(rapport, tailleRapport, "outils");
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        const DefinitionOutil &o = OUTILS[i];
        NkMeshHandle h = maillages->Import(NkString(o.fichier), false);
        const char *verdict = "ok";
        bool ok = !(h == cube);
        if (!ok) {
            verdict = "introuvable";
        } else {
            const NkAABB &b = maillages->GetBounds(h);
            const NkVec3f lu = b.max - b.min;
            ok = math::NkAbs(lu.x - o.taille.x) <= TOLERANCE_MODELE &&
                 math::NkAbs(lu.y - o.taille.y) <= TOLERANCE_MODELE &&
                 math::NkAbs(lu.z - o.taille.z) <= TOLERANCE_MODELE;
            if (!ok) {
                verdict = "mauvaise taille";
            }
        }
        modeles.maillage[i] = ok ? h : cube;
        modeles.charge[i] = ok;
        charges += ok ? 1 : 0;
        if (ecrit > 0 && (usize)ecrit < tailleRapport) {
            ecrit += std::snprintf(rapport + ecrit, tailleRapport - (usize)ecrit, "%s %s : %s", i == 0 ? " :" : ",",
                                   o.nom, verdict);
        }
    }
    if (ecrit > 0 && (usize)ecrit < tailleRapport) {
        std::snprintf(rapport + ecrit, tailleRapport - (usize)ecrit, " (%d/%d charges)", charges, NOMBRE_OUTILS);
    }
    return charges;
}

}  // namespace atelier
