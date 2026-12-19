// Tableau.h — module src/interface : le tableau des consignes, ecrit dans
// l'espace au-dessus du panneau d'outils (VR-18, jalon 3).
//
// Ancre au MONDE, pas a la tete (chapitre 14, exercices 2 et 4) : c'est une
// information du lieu, comme une affiche au-dessus d'un etabli. On la trouve
// en levant les yeux, elle ne fuit pas le regard, et elle ne cache jamais les
// outils. Voir DECISIONS.md (S3).
//
// Taille des lettres (chapitre 14, exercice 1) : un point vaut 6 mm, une
// lettre 7 points, soit 42 mm. Depuis la place de depart (0,82 m), elle couvre
// 2,9 degres. La boucle calcule a chaque image combien de pixels de l'oeil
// cela fait avec le champ du simulateur, et l'ecrit dans mesures_sortie.txt
// (seuil de lisibilite du cours : 20 pixels).
//
// Dessin : un fond sombre, puis le texte en rectangles 3D (Police.h). La
// premiere ligne est en jaune, les autres en blanc. Un maillage par renderer
// (chaque oeil a le sien), mis a jour seulement quand le texte change.

#pragma once

#include "Police.h"
#include "Textes.h"

#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"

namespace ihm {

using namespace nkentseu;
using namespace nkentseu::renderer;

static const float32 POINT = 0.006f;  // metres : une lettre fait 7 points
// Le tableau, contre le mur de la porte, juste au-dessus de la planche du
// panneau (planche : x de 0,05 a 0,80 ; y de 1,05 a 1,70).
static const float32 TABLEAU_X0 = 0.05f;
static const float32 TABLEAU_X1 = 0.80f;
static const float32 TABLEAU_Y0 = 1.74f;
static const float32 TABLEAU_Y1 = 2.08f;
static const float32 TABLEAU_EPAISSEUR = 0.012f;
static const float32 HAUTEUR_LETTRE = POINT * GLYPHE_HAUTEUR;

// Le centre du texte, pour la distance de lecture et le calcul de lisibilite.
NkVec3f CentreTableau();

// Combien de pixels de l'image d'un oeil couvre une lettre vue a la distance
// donnee : angle = 2 atan(h / 2d), pixels = angle / champ vertical * hauteur.
float32 PixelsLettre(float32 distance, float32 champVerticalRad, uint32 hauteurImage);

// Un maillage de texte par renderer : jaune (ligne 0) et blanc (lignes 1 a 4).
struct MaillagesTableau {
    NkMeshHandle titre;
    NkMeshHandle corps;
    uint32 version = 0;
    bool ok = false;
};

class Tableau {
   public:
    // Rend false si le texte est le meme qu'avant (rien a refaire).
    bool Ecrire(const TexteTableau &t);
    const TexteTableau &Texte() const { return mTexte; }

    // A appeler une fois par renderer, apres sa creation.
    bool Creer(NkMeshSystem *maillages, MaillagesTableau &m) const;

    // Le fond et le texte, dans la scene de ce renderer. Les sommets du
    // renderer sont remis a jour si le texte a change depuis sa derniere image.
    void Soumettre(NkRender3D *r3d, NkMeshSystem *maillages, MaillagesTableau &m, NkMeshHandle cube) const;

    // Pour le test hors moteur : les rectangles d'une partie du texte
    // (premiere ligne, ou les quatre autres).
    int Rectangles(bool titre, Rectangle *sortie, int max) const;

   private:
    void Sommets(bool titre, NkVertex3D *sommets, int capacite) const;

    TexteTableau mTexte = {};
    uint32 mVersion = 1;
};

// Nombre maximal de rectangles d'une partie : au pire 3 suites par ligne de
// lettre (« M » en a 2, « W » 3), 7 lignes, 20 lettres, 4 lignes de texte.
static const int RECTANGLES_MAX = 3 * GLYPHE_HAUTEUR * COLONNES * (LIGNES - 1);

}  // namespace ihm
