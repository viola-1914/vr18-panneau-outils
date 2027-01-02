// FormatPiece.h — module src/piece : le format du fichier qui garde la piece
// (VR-18, jalon 5). Rien du moteur ici : on peut le compiler et le tester seul.
//
// La piece devient une DONNEE (chapitre 21 du livre) : pour chaque outil, son
// identifiant stable, s'il est range, et sa pose (position, orientation). Un
// fichier TEXTE, qu'on peut ouvrir quand ca ne marche pas, avec la version
// sur la premiere ligne :
//
//     vr18-piece 1
//     # outil identifiant etat px py pz qx qy qz qw
//     outil fer_a_souder RANGE 0.2 1.22 0.025 0.707106769 0 0 0.707106769
//     outil multimetre LIBRE 1.30000007 0.0189999994 0.600000024 0 0 0 1
//
// Les nombres sont ecrits avec 9 chiffres (%.9g) : un float relu revient
// alors EXACTEMENT le meme (chapitre 16, exercice 2). Avec 6, il change.
//
// L'identifiant est un nom fixe (celui du fichier .obj), jamais un indice de
// tableau : il ne change pas si on ajoute ou retire un outil.
//
// Le chargeur verifie chaque ligne et ne plante jamais (chapitre 16, exo 3) :
// un en-tete faux ou une autre version, et on garde la piece par defaut ;
// une ligne fausse est ignoree et dite ; une orientation pas tout a fait
// normee est corrigee.

#pragma once

namespace atelier {

static const int VERSION_FORMAT_PIECE = 1;
static const int OUTILS_MAX_FICHIER = 16;

// Un outil tel qu'il est dans le fichier.
struct OutilDansFichier {
    bool present = false;  // une ligne valable l'a donne
    bool range = false;    // RANGE (sur sa silhouette) ou LIBRE (pose ailleurs)
    float p[3] = {0.f, 0.f, 0.f};
    float q[4] = {0.f, 0.f, 0.f, 1.f};  // qx qy qz qw
};

// Les limites de la piece, pour refuser une position absurde.
struct BornesPiece {
    float xMin, xMax, yMin, yMax, zMin, zMax;
};

enum class VerdictFichier { VIDE, REFUS_ENTETE, REFUS_VERSION, LU };

struct BilanLecture {
    VerdictFichier verdict = VerdictFichier::VIDE;
    int charges = 0;   // outils repris du fichier
    int ignores = 0;   // lignes ignorees
    int corriges = 0;  // orientations renormees
    char detail[256] = "";  // « 3 TRONQUEE, 5 DOUBLON » : les lignes ignorees
};

// Ecrit la piece dans texte (taille octets). Rend la longueur ecrite, ou -1
// si le tampon est trop petit.
int EcrireTextePiece(const OutilDansFichier *outils, const char *const *identifiants, int nombre, char *texte,
                     int taille);

// Lit un fichier deja decoupe en lignes. outils[i] est rempli pour chaque
// outil trouve (present = true) ; les autres ne sont pas touches.
BilanLecture LireTextePiece(const char *const *lignes, int nombreLignes, const char *const *identifiants, int nombre,
                            const BornesPiece &bornes, OutilDansFichier *outils);

// Pour les messages : « vide », « refuse (en-tete) », ...
const char *NomVerdict(VerdictFichier v);

}  // namespace atelier
