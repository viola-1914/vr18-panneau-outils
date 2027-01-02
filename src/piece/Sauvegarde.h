// Sauvegarde.h — module src/piece : la piece se garde et se recharge
// (VR-18, jalon 5).
//
// Ce qui est garde : pour chacun des cinq outils, s'il est range sur sa
// silhouette, et sinon ou il est pose. Le format est dans FormatPiece.h.
//
// OU : pas a cote de l'executable (en lecture seule une fois installe), pas
// dans le dossier courant (il n'existe pas sur Android), mais dans le dossier
// de donnees de l'application que le moteur sait donner :
// NkDirectory::GetAppDataDirectory(), soit %APPDATA%\PanneauOutils\piece.txt
// sous Windows. VR18_PIECE=chemin le remplace (pour les tests).
//
// QUAND : apres chaque geste qui change la piece (un outil range, un outil
// pose, une nouvelle journee), pas a la fermeture : personne ne ferme
// proprement une application de realite virtuelle.
//
// COMMENT : on ecrit d'abord piece.txt.tmp, puis on le renomme en piece.txt.
// Si le programme s'arrete au milieu, l'ancien fichier (ou le .tmp complet)
// reste lisible : on ne perd jamais toute la piece.

#pragma once

#include "Outils.h"
#include "FormatPiece.h"

namespace atelier {

struct EtatOutil {
    bool range = false;
    xr::NkXrPose pose;
};

struct ResultatChargement {
    bool trouve = false;    // un fichier existait
    bool secours = false;   // c'est le .tmp qui a ete lu (ecriture interrompue)
    BilanLecture bilan;
};

// Le chemin du fichier (calcule une fois, le dossier est cree au besoin).
const char *CheminPiece();

// L'identifiant stable d'un outil dans le fichier.
const char *IdentifiantOutil(int i);

// Ecrit la piece. Rend false si le fichier n'a pas pu etre ecrit.
bool SauverPiece(const EtatOutil etat[NOMBRE_OUTILS]);

// Relit la piece. etat[i] et repris[i] ne sont remplis que pour les outils
// repris du fichier ; les autres gardent leur place de depart.
ResultatChargement ChargerPiece(EtatOutil etat[NOMBRE_OUTILS], bool repris[NOMBRE_OUTILS]);

// Une ligne de compte rendu : « piece : lu, 5 repris, 0 ignore(s), ... ».
void DecrireChargement(const ResultatChargement &r, char *texte, usize taille);

}  // namespace atelier
