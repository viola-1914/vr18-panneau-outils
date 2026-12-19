// Tableau.cpp — module src/interface : le tableau des consignes dans l'espace.

#include "Tableau.h"

#include "NKMath/NkFunctions.h"

#include <cstring>

namespace ihm {

namespace {

const NkVec3f TEINTE_FOND = {0.05f, 0.06f, 0.07f};
const NkVec3f TEINTE_TITRE = {1.f, 0.85f, 0.2f};
const NkVec3f TEINTE_CORPS = {1.f, 1.f, 1.f};
const NkVec3f TEINTE_CADRE = {0.85f, 0.55f, 0.1f};
const float32 CADRE = 0.008f;  // la bordure orangee autour du fond

// Le texte fait au plus 20 lettres (119 points) de large et 5 lignes
// (47 points) de haut ; il est centre sur le fond.
const int LARGEUR_TEXTE = COLONNES * CELLULE_LARGEUR - 1;
const int HAUTEUR_TEXTE = (LIGNES - 1) * CELLULE_HAUTEUR + GLYPHE_HAUTEUR;

float32 GaucheTexte() {
    return 0.5f * (TABLEAU_X0 + TABLEAU_X1) - 0.5f * LARGEUR_TEXTE * POINT;
}
float32 HautTexte() {
    return 0.5f * (TABLEAU_Y0 + TABLEAU_Y1) + 0.5f * HAUTEUR_TEXTE * POINT;
}
// Les lettres sont 1 mm devant le fond.
float32 FaceTexte() {
    return TABLEAU_EPAISSEUR + 0.001f;
}

void Boite(NkRender3D *r3d, NkMeshHandle cube, const NkVec3f &centre, const NkVec3f &taille, const NkVec3f &teinte) {
    NkDrawCall3D dc;
    dc.mesh = cube;
    dc.transform = NkMat4f::Translate(centre) * NkMat4f::Scale(taille);
    dc.aabb = {{centre.x - taille.x * 0.5f, centre.y - taille.y * 0.5f, centre.z - taille.z * 0.5f},
               {centre.x + taille.x * 0.5f, centre.y + taille.y * 0.5f, centre.z + taille.z * 0.5f}};
    dc.tint = teinte;
    dc.roughness = 1.f;
    dc.castShadow = false;
    r3d->Submit(dc);
}

NkAABB BoiteTexte() {
    return {{TABLEAU_X0, TABLEAU_Y0, 0.f}, {TABLEAU_X1, TABLEAU_Y1, FaceTexte() + 0.002f}};
}

}  // namespace

NkVec3f CentreTableau() {
    return {0.5f * (TABLEAU_X0 + TABLEAU_X1), 0.5f * (TABLEAU_Y0 + TABLEAU_Y1), FaceTexte()};
}

float32 PixelsLettre(float32 distance, float32 champVerticalRad, uint32 hauteurImage) {
    if (distance <= 1e-4f || champVerticalRad <= 1e-4f) {
        return 0.f;
    }
    const float32 angle = 2.f * math::NkAtan(HAUTEUR_LETTRE / (2.f * distance));
    return angle / champVerticalRad * (float32)hauteurImage;
}

bool Tableau::Ecrire(const TexteTableau &t) {
    if (Egaux(t, mTexte)) {
        return false;
    }
    mTexte = t;
    ++mVersion;
    return true;
}

int Tableau::Rectangles(bool titre, Rectangle *sortie, int max) const {
    int n = 0;
    const int premiere = titre ? 0 : 1;
    const int derniere = titre ? 0 : LIGNES - 1;
    for (int l = premiere; l <= derniere && n < max; ++l) {
        n += ihm::Rectangles(mTexte.lignes[l], l, sortie + n, max - n);
    }
    return n;
}

void Tableau::Sommets(bool titre, NkVertex3D *sommets, int capacite) const {
    static Rectangle rects[RECTANGLES_MAX];
    const int n = Rectangles(titre, rects, RECTANGLES_MAX);
    const float32 x0 = GaucheTexte();
    const float32 y0 = HautTexte();
    const float32 z = FaceTexte();
    // La normale penche un peu vers le haut : la lumiere de l'atelier vient
    // d'en haut, une face tournee droit vers la piece n'en recevrait pas.
    const NkVec3f normale = NkVec3f(0.f, 0.6f, 0.8f);
    for (int q = 0; q < capacite / 4; ++q) {
        NkVertex3D *v = sommets + 4 * q;
        float32 gx = x0, dx = x0, hy = y0, by = y0;  // rectangle vide : 4 sommets confondus
        if (q < n) {
            gx = x0 + rects[q].x0 * POINT;
            dx = x0 + rects[q].x1 * POINT;
            hy = y0 - rects[q].y0 * POINT;
            by = y0 - rects[q].y1 * POINT;
        }
        const NkVec3f coins[4] = {{gx, by, z}, {dx, by, z}, {dx, hy, z}, {gx, hy, z}};
        for (int k = 0; k < 4; ++k) {
            v[k] = NkVertex3D{};
            v[k].pos = coins[k];
            v[k].normal = normale;
            v[k].tangent = {1.f, 0.f, 0.f};
            v[k].uv = {(k == 1 || k == 2) ? 1.f : 0.f, (k >= 2) ? 1.f : 0.f};
            v[k].uv2 = v[k].uv;
            v[k].color = 0xFFFFFFFFu;
        }
    }
}

bool Tableau::Creer(NkMeshSystem *maillages, MaillagesTableau &m) const {
    static NkVertex3D sommets[4 * RECTANGLES_MAX];
    static uint32 indices[12 * RECTANGLES_MAX];
    // Deux triangles devant, et les deux memes a l'envers : le texte se voit
    // quel que soit le sens des faces que le moteur garde.
    for (uint32 q = 0; q < (uint32)RECTANGLES_MAX; ++q) {
        const uint32 b = 4 * q;
        const uint32 tri[12] = {b, b + 1, b + 2, b, b + 2, b + 3, b, b + 2, b + 1, b, b + 3, b + 2};
        std::memcpy(indices + 12 * q, tri, sizeof(tri));
    }
    NkMeshHandle *cibles[2] = {&m.titre, &m.corps};
    for (int p = 0; p < 2; ++p) {
        Sommets(p == 0, sommets, 4 * RECTANGLES_MAX);
        NkMeshDesc d = NkMeshDesc::Simple(renderer::NkVertexLayout::Default3D(), sommets, 4 * RECTANGLES_MAX, indices,
                                          12 * RECTANGLES_MAX);
        d.dynamic = true;  // les sommets changent avec le texte
        d.bounds = BoiteTexte();
        d.debugName = (p == 0) ? "tableau_titre" : "tableau_corps";
        *cibles[p] = maillages->Create(d);
        if (!cibles[p]->IsValid()) {
            m.ok = false;
            return false;
        }
    }
    m.version = mVersion;
    m.ok = true;
    return true;
}

void Tableau::Soumettre(NkRender3D *r3d, NkMeshSystem *maillages, MaillagesTableau &m, NkMeshHandle cube) const {
    // Le cadre orange, puis le fond sombre devant lui.
    const NkVec3f centre(0.5f * (TABLEAU_X0 + TABLEAU_X1), 0.5f * (TABLEAU_Y0 + TABLEAU_Y1), 0.f);
    const NkVec3f taille(TABLEAU_X1 - TABLEAU_X0, TABLEAU_Y1 - TABLEAU_Y0, 0.f);
    Boite(r3d, cube, {centre.x, centre.y, 0.5f * TABLEAU_EPAISSEUR - 0.001f},
          {taille.x + 2.f * CADRE, taille.y + 2.f * CADRE, TABLEAU_EPAISSEUR - 0.002f}, TEINTE_CADRE);
    Boite(r3d, cube, {centre.x, centre.y, 0.5f * TABLEAU_EPAISSEUR}, {taille.x, taille.y, TABLEAU_EPAISSEUR},
          TEINTE_FOND);
    if (!m.ok) {
        return;
    }
    if (m.version != mVersion) {
        static NkVertex3D sommets[4 * RECTANGLES_MAX];
        Sommets(true, sommets, 4 * RECTANGLES_MAX);
        maillages->UpdateVertices(m.titre, sommets, 4 * RECTANGLES_MAX);
        Sommets(false, sommets, 4 * RECTANGLES_MAX);
        maillages->UpdateVertices(m.corps, sommets, 4 * RECTANGLES_MAX);
        m.version = mVersion;
    }
    const NkMeshHandle maillagesTexte[2] = {m.titre, m.corps};
    const NkVec3f teintes[2] = {TEINTE_TITRE, TEINTE_CORPS};
    for (int p = 0; p < 2; ++p) {
        NkDrawCall3D dc;
        dc.mesh = maillagesTexte[p];
        dc.transform = NkMat4f::Identity();
        dc.aabb = BoiteTexte();
        dc.tint = teintes[p];
        dc.roughness = 1.f;
        dc.castShadow = false;
        dc.receiveShadow = false;
        r3d->Submit(dc);
    }
}

}  // namespace ihm
