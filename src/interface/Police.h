// Police.h — module src/interface : une police de 5 x 7 points, pour ecrire
// sur le tableau des consignes (VR-18, jalon 3).
//
// Pourquoi une police a points : sur la machine d'Ines, le dessin 2D du moteur
// (Render2D, donc le texte a l'ecran) lit mal ses sommets depuis le jalon 1.
// Le tableau est donc dessine comme le reste de l'atelier, en 3D : chaque
// lettre devient quelques rectangles poses sur le tableau (un rectangle par
// suite de points allumes sur une ligne de la lettre).
//
// Seules les capitales sans accent, les chiffres et quelques signes sont
// dessines ; EnCapitales() y ramene un texte francais (« e accent aigu » -> E).

#pragma once

#include <cstddef>

namespace ihm {

static const int GLYPHE_LARGEUR = 5;   // points
static const int GLYPHE_HAUTEUR = 7;
static const int CELLULE_LARGEUR = 6;  // un point d'espace entre deux lettres
static const int CELLULE_HAUTEUR = 10; // trois points entre deux lignes

// Les 7 lignes de la lettre c, de haut en bas, chacune ecrite avec '#' (point
// allume) et '.' ; nullptr si la lettre n'est pas dessinee.
const char *const *Glyphe(char c);

// Copie src dans dst (taille octets, zero final compris) en capitales sans
// accent : les lettres accentuees du francais (UTF-8) perdent leur accent, les
// minuscules passent en capitales, un caractere non dessine devient '?'.
void EnCapitales(const char *src, char *dst, std::size_t taille);

// Un rectangle de points allumes, en points : colonnes [x0, x1[ et lignes
// [y0, y1[, l'origine en haut a gauche du texte, y vers le bas.
struct Rectangle {
    int x0, y0, x1, y1;
};

// Decoupe une ligne de texte (deja en capitales) en rectangles : un par suite
// de points allumes sur chaque ligne de chaque lettre. numLigne decale vers le
// bas de numLigne * CELLULE_HAUTEUR. Rend le nombre de rectangles ecrits (au
// plus max).
int Rectangles(const char *ligne, int numLigne, Rectangle *sortie, int max);

}  // namespace ihm
