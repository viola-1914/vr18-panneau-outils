// Outils.h — module src/piece : les cinq outils du panneau (VR-18, jalon 2).
//
// Chaque outil est un MODELE charge depuis un fichier (src/assets/outils/*.obj,
// genere par tools/generer_modeles.py), avec :
//   - sa taille attendue, relue sur le modele au chargement (ecart > 5 mm =
//     modele refuse, on le dit dans mesures_sortie.txt) ;
//   - sa place sur le panneau (la silhouette) ;
//   - sa place de depart, posee a plat sur le poste de travail.
//
// Repere d'un modele : +X sa longueur, +Y son epaisseur, +Z sa largeur,
// origine au centre de sa boite. Sur le panneau, l'outil est couche contre la
// planche : on le tourne de +90 degres autour de X (son epaisseur part vers
// +Z, hors du mur ; sa largeur part vers le bas).

#pragma once

#include "Piece.h"

#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKXR/NkXrPose.h"

namespace atelier {

static const int NOMBRE_OUTILS = 5;

struct DefinitionOutil {
    const char *nom;       // pour l'affichage et l'inventaire
    const char *fichier;   // chemin depuis src/ (le dossier de lancement)
    NkVec3f taille;        // attendue : longueur (X), epaisseur (Y), largeur (Z)
    NkVec3f couleur;       // le chargeur OBJ du moteur ignore les materiaux
    float32 xPanneau;      // centre de la silhouette sur la planche
    float32 yPanneau;
    float32 xPoste;        // centre au depart, sur le plateau du poste
    float32 zPoste;
    float32 lacetPoste;    // radians, autour de +Y
};

const DefinitionOutil &Outil(int i);

// La pose EXACTE de l'outil range a sa place (centre + orientation, monde).
xr::NkXrPose PoseRangee(int i);

// La pose de depart, a plat sur le poste de travail.
xr::NkXrPose PoseDepart(int i);

// Pose a plat sur ce qu'il y a sous un point : le plateau du poste s'il est
// dessous, sinon le sol. Le lacet est garde, l'outil est remis a plat.
xr::NkXrPose PoseSurSupport(int i, const xr::NkXrPose &pose);

// Boite englobante d'un outil dans le repere du MONDE : les 8 coins de sa
// boite locale transformes par la pose, puis min/max (chapitre 12, exo 4).
NkAABB BoiteMonde(int i, const xr::NkXrPose &pose);

// Les maillages, un jeu par renderer d'oeil (chaque renderer a ses tampons).
struct ModelesOutils {
    NkMeshHandle maillage[NOMBRE_OUTILS];
    bool charge[NOMBRE_OUTILS];
};

// Charge les cinq fichiers. Un fichier introuvable fait rendre au moteur son
// cube de repli SANS erreur : on compare donc le maillage rendu au cube, puis
// la taille relue a la taille attendue. Un outil refuse est dessine en cube
// rouge a sa place (on le voit, on ne le cache pas). Rend le nombre d'outils
// charges et ecrit une ligne de compte rendu dans rapport.
int ChargerModeles(NkMeshSystem *maillages, ModelesOutils &modeles, char *rapport, usize tailleRapport);

}  // namespace atelier
