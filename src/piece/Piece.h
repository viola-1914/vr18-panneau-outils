// Piece.h — module src/piece : l'atelier a taille reelle (VR-18, jalons 1 et 2).
//
// Jalon 2 : le poste de travail et le panneau d'outils sont ajoutes (voir
// docs/PIECE.md, cotes estimees d'apres photo).
//
// Une unite = un metre. Origine : le coin interieur du sol entre le mur de la
// porte et le mur du cote du poste de travail (voir DECISIONS.md, S1).
//   +X : le long du mur de la porte, du coin du poste vers la porte (0 a 2,67)
//   +Y : vers le haut (sol a 0, plafond a 2,65)
//   +Z : du mur de la porte vers le mur du fond (0 a 1,17)
// Les murs ont une epaisseur, posee A L'EXTERIEUR de ces bornes : les cotes
// interieures restent exactement celles du releve.
//
// La source de chaque cote (mesuree, lecture incertaine, estimee, calculee)
// est dans docs/PIECE.md. Changer une cote ici suffit : tout le reste suit.

#pragma once

#include "NKMath/NkMat.h"
#include "NKRenderer/NkRenderer.h"

#include "NKContainers/Sequential/NkVector.h"

#include <cstddef>

using namespace nkentseu;
using namespace nkentseu::renderer;

namespace atelier {

// ── Les cotes, en metres ─────────────────────────────────────────────────
static const float32 LONGUEUR = 2.67f;         // mur de la porte et mur du fond
static const float32 LARGEUR = 1.17f;          // murs lateraux
static const float32 HAUTEUR = 2.65f;          // sous plafond
static const float32 PORTE_LARGEUR = 0.95f;
static const float32 PORTE_HAUTEUR = 2.10f;
static const float32 PORTE_DEPUIS_COIN = 0.86f;  // du coin x = 0 au bord de la porte
static const float32 EPAISSEUR_MUR = 0.10f;

// ── Le mobilier (jalon 2), estime d'apres photo : voir docs/PIECE.md ──────
// Le poste de travail, contre le mur de la porte (z = 0), dans le coin x = 0.
static const float32 POSTE_LONGUEUR = 0.80f;   // le long de X
static const float32 POSTE_PROFONDEUR = 0.36f; // le long de Z
static const float32 POSTE_HAUTEUR = 0.82f;    // dessus du plateau
// Le panneau d'outils : une planche accrochee au-dessus du poste, sur le
// meme mur. Sa face avant est a z = PANNEAU_FACE.
static const float32 PANNEAU_X0 = 0.05f;
static const float32 PANNEAU_X1 = 0.80f;
static const float32 PANNEAU_Y0 = 1.05f;
static const float32 PANNEAU_Y1 = 1.70f;
static const float32 PANNEAU_EPAISSEUR = 0.015f;
static const float32 PANNEAU_FACE = PANNEAU_EPAISSEUR;

// Tolerance demandee par l'enonce entre la scene et le releve.
static const float32 TOLERANCE = 0.02f;

// Un bloc : un cube unite (-0,5 a +0,5) mis a l'echelle de sa taille puis
// translate a son centre (Translate * Scale, comme dans la salle du cours).
struct Bloc {
    const char *nom;
    NkVec3f centre;
    NkVec3f taille;
    NkVec3f couleur;
    bool plafond;  // vrai pour le plafond, qu'on peut masquer (touche P)
};

// Tous les blocs de l'atelier : sol, quatre murs (le mur de la porte en trois
// morceaux autour de l'ouverture), plafond, sol exterieur devant la porte, un
// metre virtuel de 1 m pose au pied du mur du fond, et (jalon 2) le poste de
// travail et la planche du panneau d'outils.
NkVector<Bloc> ConstruireAtelier();

// Relit les cotes INTERIEURES sur les blocs eux-memes (faces des murs, du sol,
// du plafond, bords de l'ouverture) et les compare au releve, a 2 cm pres.
// Ecrit un compte rendu d'une ligne dans rapport. Rend vrai si tout est bon.
bool VerifierCotes(const NkVector<Bloc> &blocs, char *rapport, size_t tailleRapport);

}  // namespace atelier
