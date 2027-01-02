// main.cpp — VR-18, jalon 5 : le panneau d'outils dans la boucle NKXR,
// avec le tableau des consignes, les sons places, deux mesures, et la piece
// qui se garde et se recharge.
//
// Jalon 5 (semaine du 28 dec. au 3 janv.), jalon leger :
//   - la piece se garde : apres chaque geste qui la change (un outil range,
//     un outil pose, N pour une nouvelle journee), la place des cinq outils
//     est ecrite dans un fichier texte, dans le dossier de donnees de
//     l'application (%APPDATA%\PanneauOutils\piece.txt sous Windows) ;
//   - elle se recharge : au lancement, le fichier est relu et verifie ligne
//     par ligne ; une ligne fausse est ignoree, un en-tete faux ou une autre
//     version laissent la piece par defaut (src/piece/Sauvegarde.*,
//     FormatPiece.*). Le compte rendu va dans mesures_sortie.txt ;
//   - la duree d'une ecriture est mesuree (piece_ecriture_*), et
//     VR18_PIECE_BANC=1 ecrit la piece 200 fois au lancement pour la mesurer.
//   Les essais se lancent avec tester_piece.ps1.
//
// Jalon 4 (semaine du 21 au 27 dec.), jalon leger :
//   - le cout de la stereo : VR18_YEUX=1 ne dessine que l'oeil gauche (il est
//     recopie dans les deux moities), tout le reste est identique ; la
//     difference de temps d'image avec deux yeux est le cout du deuxieme oeil ;
//   - une optimisation mesuree avant et apres : la copie des yeux vers la
//     fenetre. Avant (VR18_COPIE=lignes) : chaque oeil est retourne ligne par
//     ligne, 720 copies par oeil, 1440 par image. Apres (par defaut) : les
//     deux yeux sont copies d'un bloc dans une paire « brute », puis la paire
//     entiere est retournee ligne par ligne : 2 + 720 = 722 copies par image ;
//   - une deuxieme mesure, le temps de rendu : de l'ouverture de l'image de
//     l'ecran a sa fin (passes des yeux, copies, Present, EndFrame), sans
//     l'attente de l'image suivante. Elle va dans mesures_sortie.txt.
//   Les deux mesures se lancent avec mesurer_s4.ps1.
//
// Jalon 3 (semaine du 14 au 20 dec.) :
//   - un tableau lisible dans l'espace, au-dessus du panneau, dit a la
//     personne servie quoi faire (src/interface/Tableau.*, Textes.*,
//     Police.*). Il remplace le message du titre de la fenetre, qui reste
//     en double pour le test ;
//   - trois sons places, avec NKAudio (src/interface/Sons.*) : le refus a la
//     silhouette, le tintement du rangement, le souffle de la station a air
//     chaud. L'auditeur suit la tete a chaque image ;
//   - l'outil saisi de loin vient dans la main (src/interaction/Saisie.*).
//
// Jalon 2 :
// Ce qui change depuis le jalon 1 : la tete, les deux yeux et les mains
// viennent maintenant de NKXR (backend SIMULATEUR, celui que l'enonce
// demande pour travailler sans casque), avec la boucle complete du cours :
// WaitFrame -> BeginFrame -> SyncActions -> LocateViews -> une passe par
// oeil -> EndFrame (chapitre 10, exercice 1). Meme organisation que la demo
// NKXRDemo du moteur :
//   - un renderer « ecran » (Render2D + post-traitement, sans 3D) possede la
//     frame ;
//   - deux renderers « oeil » (Render3D) dessinent chacun dans sa cible hors
//     ecran ; ils ne font jamais BeginFrame : on rejoue pour eux
//     FlushGraphRebuilds, ResetFrame, Upload, puis on execute leur graphe sur
//     le tampon de commandes de l'ecran ;
//   - les deux images sont COPIEES cote a cote dans une cible « paire »
//     (1280 x 720), que le blit plein ecran du moteur pose dans la fenetre.
//
// Affichage repris du correctif 4 du jalon 1 (11 dec.) : sur sa machine, le
// Render2D lisait mal ses sommets (la fenetre montrait un degrade vert-bleu
// au lieu des yeux), donc ni DrawOffscreen, ni FillRect, ni texte a l'ecran.
// La copie retourne les lignes (les yeux rangent leur image le haut en
// premier) ; la touche F annule ce retournement. Le texte d'aide et les
// messages passent dans le titre de la fenetre ; le fondu de la
// teleportation eteint la lumiere de la scene au lieu de poser un voile noir.
// VR18_MONO=1 (lancer.ps1 -Mono) : un seul oeil, dessine directement dans la
// fenetre (le chemin du chapitre 7), comme temoin.
//
// Dans la scene : l'atelier du jalon 1, le poste de travail, le panneau et
// ses cinq silhouettes, les cinq outils charges depuis src/assets/outils/,
// les deux mains et les rayons.
//
// Commandes dans le simulateur (voir README.md) :
//   souris : la tete            ZQSD / WASD : faire un pas (Espace / C : monter, descendre)
//   clic droit tenu : saisir (la main, ou de loin au rayon) ; relacher : poser
//   fleche HAUT tenue : viser le sol, relacher : teleportation
//   fleches GAUCHE / DROITE : tourner de 30 degres
//   I : inventaire de fin de journee      N : nouvelle journee (outils sur le poste)
//   Page precedente / + du pave : IPD + 1 mm    Page suivante / - du pave : IPD - 1 mm
//   R : IPD 63 mm    P : plafond    F : retourner l'image    Echap : quitter
//
// La mesure (chapitre 7, exercice 1) est celle du jalon 1 : au debut de
// chaque image (juste apres WaitFrame), NkChrono::Now() ; on ecarte les 30
// premieres images, on garde 1000 intervalles. Sortie dans
// mesures_sortie.txt, avec la ligne des cotes et la ligne des outils charges.
//
// Variables d'environnement :
//   MASALLE_EXIT=1040     s'arrete seule apres 1040 images (mesurer.ps1)
//   NK_VK_MAILBOX=1       sans attente de l'ecran
//   MASALLE_IPD_MM=65     IPD de depart, en millimetres
//   PANNEAU_API=vulkan    interface essayee en premier (opengl, vulkan, dx11, dx12)
//   VR18_MONO=1           un seul oeil, plein cadre (temoin)
//   VR18_YEUX=1           jalon 4 : un seul oeil dessine dans la boucle des deux yeux
//   VR18_COPIE=lignes     jalon 4 : l'ancienne copie (1440 copies par image)
//   VR18_PIECE=chemin     jalon 5 : le fichier de la piece (sinon le dossier de donnees)
//   VR18_PIECE_NEUVE=1    jalon 5 : ne relit pas le fichier, part de la piece par defaut
//   VR18_PIECE_BANC=1     jalon 5 : ecrit la piece 200 fois au lancement (mesure)
//
// Diagnostic : a l'image 20, la paire est relue et enregistree dans
// fenetre.png (l'image exacte que le blit pose dans la fenetre).

#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKLogger/NkLog.h"
#include "NKRHI/Core/NkDeviceFactory.h"
#include "NKRHI/Core/NkGraphicsApi.h"
#include "NKRenderer/NkRenderer.h"
#include "NKRenderer/Core/NkCamera.h"
#include "NKRenderer/Core/NkRenderGraph.h"
#include "NKRenderer/Core/NkTextureLibrary.h"
#include "NKRenderer/Materials/NkMaterialCollection.h"
#include "NKRenderer/Mesh/NkMeshSystem.h"
#include "NKRenderer/Tools/Offscreen/NkOffscreenTarget.h"
#include "NKRenderer/Tools/PostProcess/NkPostProcessStack.h"
#include "NKRenderer/Tools/Render3D/NkRender3D.h"
#include "NKXR/NKXR.h"
#include "NKMath/NkMat.h"
#include "NKMath/NkFunctions.h"
#include "NKTime/NkChrono.h"
#include "NKContainers/Sequential/NkVector.h"
#include "NKContainers/Utilities/NkSort.h"
#include "NKFileSystem/NkFile.h"

#include "piece/Piece.h"
#include "piece/Outils.h"
#include "piece/Sauvegarde.h"
#include "interaction/Saisie.h"
#include "interaction/Deplacement.h"
#include "interface/Tableau.h"
#include "interface/Textes.h"
#include "interface/Sons.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nkentseu;
using namespace nkentseu::renderer;
namespace nkxr = nkentseu::xr;

static void ConfigureAppData(NkAppData &d) {
    d.appName = "PanneauOutils";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

// ── Tailles ──────────────────────────────────────────────────────────────
static const uint32 LARGEUR_FENETRE = 1280;
static const uint32 HAUTEUR_FENETRE = 720;
static const uint32 LARGEUR_OEIL = 640;  // la moitie de la fenetre
static const uint32 HAUTEUR_OEIL = 720;
static const uint32 BANDE_MILIEU = 2;    // px laisses noirs de chaque cote du milieu
static const int IMAGE_CAPTURE = 20;     // diagnostic : la paire relue dans fenetre.png
static const float32 AMBIANCE = 0.5f;    // lumiere d'ambiance (0,05 par defaut dans le moteur)
static const float32 LUMIERE = 2.f;      // lumiere directionnelle, sans ombre

// ── Les yeux ─────────────────────────────────────────────────────────────
static const float32 IPD_DEFAUT = 0.063f;  // metres
static const float32 IPD_MIN = 0.050f;
static const float32 IPD_MAX = 0.080f;
static const float32 PAS_IPD = 0.001f;

// ── La tete, la plateforme ───────────────────────────────────────────────
static const float32 HAUTEUR_YEUX = 1.60f;     // debout ; voir DECISIONS.md (S1)
static const float32 VITESSE_PAS = 0.8f;       // m/s, le pas « physique » du simulateur
static const float32 PAS_DE_TEMPS_MAX = 0.1f;  // borne du pas (chapitre 13, exo 4)
// Depart : debout a 75 cm du mur du panneau, face a lui (-Z).
static const float32 DEPART_X = 0.45f;
static const float32 DEPART_Z = 0.75f;

// ── La mesure ────────────────────────────────────────────────────────────
static const int IMAGES_ECARTEES = 30;
static const int INTERVALLES_MESURES = 1000;

// ── Couleurs ─────────────────────────────────────────────────────────────
static const NkVec3f TEINTE_SILHOUETTE = {0.12f, 0.12f, 0.13f};
static const NkVec3f TEINTE_ACCEPTE = {0.15f, 0.75f, 0.25f};
static const NkVec3f TEINTE_REFUS = {0.90f, 0.12f, 0.10f};
static const float32 DUREE_MESSAGE = 4.f;  // secondes, dans le titre

namespace {

float32 Borner(float32 v, float32 mini, float32 maxi) {
    return v < mini ? mini : (v > maxi ? maxi : v);
}

bool EnvVrai(const char *nom) {
    const char *v = std::getenv(nom);
    return v != nullptr && v[0] != '\0' && v[0] != '0';
}

// La sortie de mesure : une ligne par appel (NkFile ajoute le retour).
struct Sortie {
    NkFile fichier;
    bool ouvert = false;
    void Ligne(const char *texte) {
        if (ouvert) {
            fichier.WriteLine(texte);
        }
    }
};

NkCamera3D CameraOeil(const nkxr::NkXrPose &oeil, const nkxr::NkXrFov &fov) {
    NkCamera3DData cd;
    cd.position = oeil.position;
    cd.target = cd.position + nkxr::NkXrForward(oeil.orientation);
    cd.up = nkxr::NkXrUp(oeil.orientation);
    cd.fovY = (fov.angleUp - fov.angleDown) * 180.f / math::NK_PI_F;
    const float32 tanW = math::NkTan(fov.angleRight) - math::NkTan(fov.angleLeft);
    const float32 tanH = math::NkTan(fov.angleUp) - math::NkTan(fov.angleDown);
    cd.aspect = (tanH > 1e-6f) ? (tanW / tanH) : 1.f;
    cd.nearPlane = 0.03f;  // les outils se regardent de pres
    cd.farPlane = 50.f;
    // Champ symetrique, comme au jalon 1 (chemin deja vu sur sa machine).
    cd.useFovAsym = false;
    return NkCamera3D(cd);
}

// Le temoin a un oeil : la tete, plein cadre, 70 degres comme au jalon 1.
NkCamera3D CameraTete(const nkxr::NkXrPose &tete, float32 aspect) {
    NkCamera3DData cd;
    cd.position = tete.position;
    cd.target = cd.position + nkxr::NkXrForward(tete.orientation);
    cd.up = nkxr::NkXrUp(tete.orientation);
    cd.fovY = 70.f;
    cd.aspect = aspect;
    cd.nearPlane = 0.03f;
    cd.farPlane = 50.f;
    return NkCamera3D(cd);
}

// Copie l'image d'un oeil dans la paire, a partir de la colonne xPaire
// (correctif 4 du jalon 1). retourner : la ligne y de l'oeil va en ligne
// (hauteur - 1 - y) de la paire.
// Jalon 4 : renvoie le nombre de copies enregistrees (1, ou une par ligne).
int CopierOeil(NkICommandBuffer *cmd, NkTextureHandle oeil, NkTextureHandle paire, uint32 xOeil, uint32 xPaire,
               uint32 largeur, bool retourner) {
    cmd->TextureBarrier(oeil, NkResourceState::NK_SHADER_READ, NkResourceState::NK_TRANSFER_SRC);
    cmd->TextureBarrier(paire, NkResourceState::NK_SHADER_READ, NkResourceState::NK_TRANSFER_DST);
    NkTextureCopyRegion r{};
    r.srcX = xOeil;
    r.dstX = xPaire;
    r.width = largeur;
    r.depth = 1;
    if (retourner) {
        r.height = 1;
        for (uint32 y = 0; y < HAUTEUR_OEIL; ++y) {
            r.srcY = y;
            r.dstY = HAUTEUR_OEIL - 1 - y;
            cmd->CopyTexture(oeil, paire, r);
        }
    } else {
        r.srcY = 0;
        r.dstY = 0;
        r.height = HAUTEUR_OEIL;
        cmd->CopyTexture(oeil, paire, r);
    }
    cmd->TextureBarrier(paire, NkResourceState::NK_TRANSFER_DST, NkResourceState::NK_SHADER_READ);
    cmd->TextureBarrier(oeil, NkResourceState::NK_TRANSFER_SRC, NkResourceState::NK_SHADER_READ);
    return retourner ? (int)HAUTEUR_OEIL : 1;
}

// Mediane d'une liste de durees (ms) ; 0 si vide.
float64 Mediane(const NkVector<float64> &valeurs) {
    if (valeurs.Size() == 0) {
        return 0.0;
    }
    NkVector<float64> tries = valeurs;
    NkSort(tries.Data(), tries.Data() + tries.Size());
    const usize n = tries.Size();
    return (n % 2 == 1) ? tries[n / 2] : 0.5 * (tries[n / 2 - 1] + tries[n / 2]);
}

// La scene d'un renderer : camera, lumieres (eteintes pendant le fondu).
void CommencerScene(NkRender3D *r3d, const NkCamera3D &camera, float32 fondu) {
    const float32 allume = 1.f - fondu;
    r3d->SetIBLStrength(AMBIANCE * allume);
    r3d->SetIBLColor({1.f, 1.f, 1.f});
    NkSceneContext sctx;
    sctx.camera = camera;
    // Pas d'ombre : le plafond plongerait tout l'atelier dans la sienne.
    NkLightDesc lumiere;
    lumiere.type = NkLightType::NK_DIRECTIONAL;
    lumiere.direction = {-0.3f, -1.f, 0.4f};
    lumiere.color = {1.f, 0.96f, 0.9f};
    lumiere.intensity = LUMIERE * allume;
    lumiere.castShadow = false;
    sctx.lights.PushBack(lumiere);
    r3d->BeginScene(sctx);
}

void Boite(NkRender3D *r3d, NkMeshHandle cube, const NkVec3f &centre, const NkVec3f &taille, const NkVec3f &teinte) {
    NkDrawCall3D dc;
    dc.mesh = cube;
    dc.transform = NkMat4f::Translate(centre) * NkMat4f::Scale(taille);
    dc.aabb = {{centre.x - taille.x * 0.5f, centre.y - taille.y * 0.5f, centre.z - taille.z * 0.5f},
               {centre.x + taille.x * 0.5f, centre.y + taille.y * 0.5f, centre.z + taille.z * 0.5f}};
    dc.tint = teinte;
    dc.roughness = 0.8f;
    dc.castShadow = false;
    r3d->Submit(dc);
}

// Un trait fin de a vers b (rayon de visee, visee de teleportation).
void Trait(NkRender3D *r3d, NkMeshHandle cube, const NkVec3f &a, const NkVec3f &b, const NkVec3f &teinte) {
    const NkVec3f d = b - a;
    const float32 longueur = d.Len();
    if (longueur < 1e-4f) {
        return;
    }
    const NkQuatf q(NkVec3f(0.f, 0.f, -1.f), d * (1.f / longueur));
    const NkVec3f milieu = a + d * 0.5f;
    NkDrawCall3D dc;
    dc.mesh = cube;
    dc.transform = NkMat4f::Translate(milieu) * q.ToMat4() * NkMat4f::Scale({0.004f, 0.004f, longueur});
    dc.aabb = {{math::NkMin(a.x, b.x) - 0.01f, math::NkMin(a.y, b.y) - 0.01f, math::NkMin(a.z, b.z) - 0.01f},
               {math::NkMax(a.x, b.x) + 0.01f, math::NkMax(a.y, b.y) + 0.01f, math::NkMax(a.z, b.z) + 0.01f}};
    dc.tint = teinte;
    dc.roughness = 1.f;
    dc.castShadow = false;
    r3d->Submit(dc);
}

// Tout ce qu'un oeil voit. La MEME scene pour les deux : seule la camera change.
struct Scene {
    const NkVector<atelier::Bloc> *blocs = nullptr;
    bool avecPlafond = true;
    const interaction::Saisie *saisie = nullptr;
    const interaction::Deplacement *deplacement = nullptr;
    bool paumeValide[2] = {false, false};  // 0 : gauche, 1 : droite
    nkxr::NkXrPose paume[2];
    bool mainFermee = false;
    bool viseeValide = false;
    NkVec3f origineVisee;
    NkVec3f finVisee;
    bool viseeGaucheValide = false;
    NkVec3f origineViseeGauche;
    const ihm::Tableau *tableau = nullptr;
};

void SoumettreScene(NkRender3D *r3d, NkMeshSystem *maillages, const atelier::ModelesOutils &modeles,
                    ihm::MaillagesTableau &texte, const Scene &s) {
    const NkMeshHandle cube = maillages->GetCube();

    // Le tableau des consignes, au-dessus du panneau.
    if (s.tableau != nullptr) {
        s.tableau->Soumettre(r3d, maillages, texte, cube);
    }

    // L'atelier et le mobilier.
    for (usize i = 0; i < s.blocs->Size(); ++i) {
        const atelier::Bloc &b = (*s.blocs)[i];
        if (b.plafond && !s.avecPlafond) {
            continue;
        }
        Boite(r3d, cube, b.centre, b.taille, b.couleur);
    }

    // Les silhouettes : l'empreinte de chaque outil peinte sur la planche
    // (longueur le long de X, largeur vers le bas), 5 mm de marge.
    const int tenu = s.saisie->Tenu();
    const int proche = s.saisie->SilhouetteProche();
    for (int i = 0; i < atelier::NOMBRE_OUTILS; ++i) {
        const atelier::DefinitionOutil &o = atelier::Outil(i);
        NkVec3f teinte = TEINTE_SILHOUETTE;
        if (tenu >= 0 && proche == i) {
            teinte = s.saisie->Refuse() ? TEINTE_REFUS : TEINTE_ACCEPTE;
        }
        Boite(r3d, cube, {o.xPanneau, o.yPanneau, atelier::PANNEAU_FACE + 0.001f},
              {o.taille.x + 0.01f, o.taille.z + 0.01f, 0.002f}, teinte);
    }

    // Les cinq outils.
    const int vise = s.saisie->Vise();
    for (int i = 0; i < atelier::NOMBRE_OUTILS; ++i) {
        const atelier::DefinitionOutil &o = atelier::Outil(i);
        const nkxr::NkXrPose &pose = s.saisie->Pose(i);
        NkDrawCall3D dc;
        dc.mesh = modeles.maillage[i];
        dc.transform = pose.ToMat4();
        NkVec3f teinte = o.couleur;
        if (!modeles.charge[i]) {
            // Modele absent : un cube rouge de sa taille, a sa place.
            dc.transform = dc.transform * NkMat4f::Scale(o.taille);
            teinte = TEINTE_REFUS;
        } else if (i == tenu && s.saisie->Refuse()) {
            teinte = TEINTE_REFUS;
        } else if (i == vise) {
            teinte = {math::NkMin(o.couleur.x * 1.35f + 0.1f, 1.f), math::NkMin(o.couleur.y * 1.35f + 0.1f, 1.f),
                      math::NkMin(o.couleur.z * 1.35f + 0.1f, 1.f)};
        }
        dc.aabb = atelier::BoiteMonde(i, pose);
        dc.tint = teinte;
        dc.roughness = 0.6f;
        dc.castShadow = false;
        r3d->Submit(dc);
    }

    // Les deux mains : une petite boite a la paume.
    for (int m = 0; m < 2; ++m) {
        if (!s.paumeValide[m]) {
            continue;
        }
        const nkxr::NkXrPose &p = s.paume[m];
        NkDrawCall3D dc;
        dc.mesh = cube;
        dc.transform = p.ToMat4() * NkMat4f::Scale({0.05f, 0.03f, 0.09f});
        dc.aabb = {{p.position.x - 0.1f, p.position.y - 0.1f, p.position.z - 0.1f},
                   {p.position.x + 0.1f, p.position.y + 0.1f, p.position.z + 0.1f}};
        dc.tint = (m == 1 && s.mainFermee) ? NkVec3f{1.f, 0.55f, 0.2f} : NkVec3f{0.25f, 0.85f, 0.95f};
        dc.roughness = 0.5f;
        dc.castShadow = false;
        r3d->Submit(dc);
    }

    // Le rayon de la main droite, quand elle ne tient rien.
    if (s.viseeValide && tenu < 0) {
        Trait(r3d, cube, s.origineVisee, s.finVisee, vise >= 0 ? NkVec3f{1.f, 1.f, 0.4f} : NkVec3f{0.6f, 0.6f, 0.7f});
    }

    // La visee de teleportation : un trait et une marque au sol.
    if (s.deplacement->Vise() && s.viseeGaucheValide) {
        const bool valide = s.deplacement->CibleValide();
        const NkVec3f teinte = valide ? TEINTE_ACCEPTE : TEINTE_REFUS;
        if (valide) {
            Trait(r3d, cube, s.origineViseeGauche, s.deplacement->Cible(), teinte);
            const NkVec3f c = s.deplacement->Cible();
            Boite(r3d, cube, {c.x, 0.005f, c.z}, {0.30f, 0.01f, 0.30f}, teinte);
        }
    }
}

// Ce que le tableau doit dire en ce moment. Un message (refus, rangement,
// inventaire...) reste affiche DUREE_MESSAGE secondes ; sinon, le tableau
// suit ce que fait la personne : rien en main, un outil en main, un outil
// devant sa place, tout range.
struct MessageTableau {
    ihm::Situation situation = ihm::Situation::ACCUEIL;
    int outil = -1;      // l'outil dont on parle (nom a la place de {OUTIL})
    float32 reste = 0.f; // secondes d'affichage restantes
    int absents[atelier::NOMBRE_OUTILS];
    int nombreAbsents = 0;
};

void ComposerTableau(const ihm::Textes &textes, const MessageTableau &msg, const interaction::Saisie &saisie,
                     ihm::TexteTableau &t) {
    int ranges = 0;
    for (int i = 0; i < atelier::NOMBRE_OUTILS; ++i) {
        ranges += (saisie.EtatDe(i) == interaction::Etat::RANGE) ? 1 : 0;
    }
    const int total = atelier::NOMBRE_OUTILS;
    if (msg.reste > 0.f) {
        if (msg.situation == ihm::Situation::INVENTAIRE) {
            const char *noms[atelier::NOMBRE_OUTILS];
            for (int k = 0; k < msg.nombreAbsents; ++k) {
                noms[k] = atelier::Outil(msg.absents[k]).nom;
            }
            textes.ComposerInventaire(noms, msg.nombreAbsents, ranges, total, t);
        } else {
            textes.Composer(msg.situation, msg.outil >= 0 ? atelier::Outil(msg.outil).nom : "", ranges, total, t);
        }
        return;
    }
    const int tenu = saisie.Tenu();
    if (tenu >= 0) {
        const bool devantSaPlace = (saisie.SilhouetteProche() == tenu);
        textes.Composer(devantSaPlace ? ihm::Situation::PLACE : ihm::Situation::TENU, atelier::Outil(tenu).nom,
                        ranges, total, t);
    } else {
        textes.Composer(ranges == total ? ihm::Situation::FINI : ihm::Situation::ACCUEIL, "", ranges, total, t);
    }
}

}  // namespace

int nkmain(const NkEntryState &) {
    Sortie sortie;
    sortie.ouvert = sortie.fichier.Open("mesures_sortie.txt", NkFileMode::NK_WRITE);
    char ligne[512];

    // L'atelier, et la preuve que ses cotes sont celles du releve.
    const NkVector<atelier::Bloc> blocs = atelier::ConstruireAtelier();
    char rapportCotes[256];
    const bool cotesOk = atelier::VerifierCotes(blocs, rapportCotes, sizeof(rapportCotes));
    logger.Info("[VR18] {0}", rapportCotes);
    sortie.Ligne(rapportCotes);

    // Les textes du tableau : ceux du programme, reecrits par le fichier s'il existe.
    ihm::Textes textes;
    {
        NkFile fichierTextes;
        if (fichierTextes.Open("interface/textes_panneau.txt", NkFileMode::NK_READ)) {
            const NkVector<NkString> lignesTextes = fichierTextes.ReadLines();
            for (usize i = 0; i < lignesTextes.Size(); ++i) {
                textes.LireLigne(lignesTextes[i].CStr());
            }
            fichierTextes.Close();
            std::snprintf(ligne, sizeof(ligne), "textes : interface/textes_panneau.txt, %d lus, %d inconnus, %d coupes",
                          textes.Lues(), textes.Inconnues(), textes.TropLongues());
        } else {
            std::snprintf(ligne, sizeof(ligne), "textes : ceux du programme (pas de interface/textes_panneau.txt)");
        }
        logger.Info("[VR18] {0}", ligne);
        sortie.Ligne(ligne);
    }

    const bool sansAttente = EnvVrai("NK_VK_MAILBOX");
    const char *envExit = std::getenv("MASALLE_EXIT");
    const long long imagesMax = (envExit != nullptr) ? std::atoll(envExit) : 0;
    float32 ipd = IPD_DEFAUT;
    if (const char *envIpd = std::getenv("MASALLE_IPD_MM")) {
        ipd = Borner((float32)std::atof(envIpd) / 1000.f, IPD_MIN, IPD_MAX);
    }

    const bool mono = EnvVrai("VR18_MONO");
    // Jalon 4 : un seul oeil dessine (cout de la stereo), et la copie d'avant.
    const bool unSeulOeil = EnvVrai("VR18_YEUX") && std::getenv("VR18_YEUX")[0] == '1';
    const char *envCopie = std::getenv("VR18_COPIE");
    const bool copieLignes = envCopie != nullptr && std::strcmp(envCopie, "lignes") == 0;
    char titre[320];
    std::snprintf(titre, sizeof(titre), "VR-18 panneau d'outils - simulateur NKXR");

    NkWindowConfig winCfg;
    winCfg.title = titre;
    winCfg.width = LARGEUR_FENETRE;
    winCfg.height = HAUTEUR_FENETRE;
    winCfg.centered = true;
    winCfg.resizable = false;
    NkWindow window(winCfg);
    if (!window.IsValid()) {
        logger.Error("[VR18] Creation fenetre KO");
        return 1;
    }
    const uint32 W = (uint32)window.GetSize().width;
    const uint32 H = (uint32)window.GetSize().height;

    // ── L'interface graphique : la premiere qui demarre vraiment ──
    // Ordre du jalon 1 ; PANNEAU_API met une interface en tete (changer de
    // backend = changer une donnee, pas le code).
    NkGraphicsApi ordreApi[5] = {
        NkGraphicsApi::NK_GFX_API_OPENGL, NkGraphicsApi::NK_GFX_API_OPENGL, NkGraphicsApi::NK_GFX_API_VULKAN,
        NkGraphicsApi::NK_GFX_API_DX11, NkGraphicsApi::NK_GFX_API_DX12,
    };
    if (const char *envApi = std::getenv("PANNEAU_API")) {
        if (std::strcmp(envApi, "vulkan") == 0) {
            ordreApi[0] = NkGraphicsApi::NK_GFX_API_VULKAN;
        } else if (std::strcmp(envApi, "dx11") == 0) {
            ordreApi[0] = NkGraphicsApi::NK_GFX_API_DX11;
        } else if (std::strcmp(envApi, "dx12") == 0) {
            ordreApi[0] = NkGraphicsApi::NK_GFX_API_DX12;
        }
    }
    NkIDevice *device = nullptr;
    NkRenderer *ecran = nullptr;
    for (int i = 0; i < 5 && ecran == nullptr; ++i) {
        NkDeviceInitInfo devInfo{};
        devInfo.surface = window.GetSurfaceDesc();
        devInfo.width = W;
        devInfo.height = H;
        devInfo.api = ordreApi[i];
        if (sansAttente) {
            devInfo.context.opengl.swapInterval = NkGLSwapInterval::NK_GL_SWAP_IMMEDIATE;
        }
        device = NkDeviceFactory::CreateWithFallback(devInfo, {ordreApi[i]});
        if (device == nullptr || !device->IsValid()) {
            NkDeviceFactory::Destroy(device);
            continue;
        }
        // Deux yeux : l'ecran ne fait que poser la paire dans la fenetre ; il lui
        // faut le post-traitement, qui porte le blit plein ecran (sans 3D, le
        // moteur n'ajoute aucune autre passe). Un oeil (temoin) : l'ecran
        // dessine lui-meme l'atelier, comme au chapitre 7.
        NkRendererConfig cfg;
        cfg.api = device->GetApi();
        cfg.width = W;
        cfg.height = H;
        cfg.subsystems = mono ? (NK_SS_RENDER3D | NK_SS_SHADOW) : (NK_SS_RENDER2D | NK_SS_POST_PROCESS);
        if (sansAttente) {
            cfg.vsync = false;
        }
        ecran = NkRenderer::Create(device, cfg);
        if (ecran == nullptr) {
            NkDeviceFactory::Destroy(device);
        }
    }
    if (ecran == nullptr) {
        logger.Error("[VR18] Aucune interface graphique ne demarre le renderer");
        window.Close();
        return 2;
    }
    const char *nomApi = NkGraphicsApiName(device->GetApi());

    // ── La session XR, sur le simulateur ──
    nkxr::NkXrSessionDesc xrDesc;
    xrDesc.window = &window;
    xrDesc.ipdMeters = IPD_DEFAUT;  // on recale les yeux nous-memes (IPD reglable)
    xrDesc.halfRate = false;
    xrDesc.simulator.eyeHeightMeters = HAUTEUR_YEUX;
    xrDesc.simulator.moveSpeed = VITESSE_PAS;
    nkxr::NkXrApplyEnvOverrides(xrDesc);
    // Le casque reel n'est pas pour ce jalon : on reste sur le simulateur,
    // quelle que soit NK_XR_BACKEND.
    xrDesc.backend = nkxr::NkXrBackendType::NK_XR_BACKEND_SIMULATOR;
    nkxr::NkXrSession *xr = nkxr::NkXrSession::Create(xrDesc);
    if (xr == nullptr) {
        logger.Error("[VR18] Session XR (simulateur) KO");
        NkRenderer::Destroy(ecran);
        NkDeviceFactory::Destroy(device);
        window.Close();
        return 4;
    }

    // ── Le son : NKAudio, trois sons places ──
    ihm::Sons sons;
    {
        char rapportSon[160];
        sons.Demarrer(rapportSon, sizeof(rapportSon));
        logger.Info("[VR18] {0}", rapportSon);
        sortie.Ligne(rapportSon);
    }

    // ── Deux cibles hors ecran et deux renderers, un par oeil ──
    NkOffscreenTarget *cibles[nkxr::NK_XR_EYE_COUNT] = {nullptr, nullptr};
    NkRenderer *oeil[nkxr::NK_XR_EYE_COUNT] = {nullptr, nullptr};
    nkxr::NkXrSwapchain *chaines[nkxr::NK_XR_EYE_COUNT] = {nullptr, nullptr};
    NkTextureHandle oeilRhi[nkxr::NK_XR_EYE_COUNT] = {};
    NkOffscreenTarget *paire = nullptr;
    NkTextureHandle paireRhi{};
    // Jalon 4 : la paire « brute » (les deux yeux copies d'un bloc, pas encore
    // retournes), qu'on retourne ensuite en une seule passe de 720 lignes.
    NkOffscreenTarget *paireBrute = nullptr;
    NkTextureHandle paireBruteRhi{};
    bool retourner = true;  // touche F
    atelier::ModelesOutils modeles[nkxr::NK_XR_EYE_COUNT];
    int outilsCharges = 0;
    // Le tableau des consignes : un texte, un jeu de maillages par renderer.
    ihm::Tableau tableau;
    ihm::MaillagesTableau texteTableau[nkxr::NK_XR_EYE_COUNT];
    bool tableauOk = false;
    {
        ihm::TexteTableau t0;
        MessageTableau m0;
        interaction::Saisie s0;
        ComposerTableau(textes, m0, s0, t0);
        tableau.Ecrire(t0);
    }
    char rapportOutils[256];
    if (mono) {
        // Le temoin : l'ecran dessine lui-meme, il charge donc les outils.
        outilsCharges = atelier::ChargerModeles(ecran->GetMeshSystem(), modeles[0], rapportOutils,
                                                sizeof(rapportOutils));
        logger.Info("[VR18] {0}", rapportOutils);
        sortie.Ligne(rapportOutils);
        tableauOk = tableau.Creer(ecran->GetMeshSystem(), texteTableau[0]);
    } else {
        NkOffscreenDesc od;
        od.width = LARGEUR_OEIL;
        od.height = HAUTEUR_OEIL;
        od.hasDepth = false;  // chaque renderer d'oeil a sa propre profondeur
        od.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
        od.readable = true;
        od.readback = true;
        for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
            const char *nomOeil = (e == 0) ? "oeil_gauche" : "oeil_droit";
            od.name = nomOeil;
            cibles[e] = ecran->CreateOffscreen(od);
            if (cibles[e] == nullptr) {
                logger.Error("[VR18] Cible hors ecran KO");
                return 3;
            }
            // Meme configuration qu'au jalon 1 (yeux deja vus sur sa machine).
            NkRendererConfig cfgOeil;
            cfgOeil.api = device->GetApi();
            cfgOeil.width = LARGEUR_OEIL;
            cfgOeil.height = HAUTEUR_OEIL;
            cfgOeil.subsystems = NK_SS_RENDER3D | NK_SS_SHADOW;
            oeil[e] = NkRenderer::Create(device, cfgOeil);
            if (oeil[e] == nullptr) {
                logger.Error("[VR18] Renderer d'oeil KO");
                return 4;
            }
            oeilRhi[e] = ecran->GetTextures()->GetRHIHandle(cibles[e]->GetColorResult());
            oeil[e]->SetFinalColorTarget(oeilRhi[e]);
            oeil[e]->SetRenderSizeOverride(LARGEUR_OEIL, HAUTEUR_OEIL);

            // Les cinq outils, depuis leurs fichiers (chaque renderer a ses tampons).
            const int n = atelier::ChargerModeles(oeil[e]->GetMeshSystem(), modeles[e], rapportOutils,
                                                  sizeof(rapportOutils));
            if (e == 0) {
                outilsCharges = n;
                logger.Info("[VR18] {0}", rapportOutils);
                sortie.Ligne(rapportOutils);
            }
            // Le tableau des consignes : ses deux maillages de texte, dans ce renderer.
            const bool ok = tableau.Creer(oeil[e]->GetMeshSystem(), texteTableau[e]);
            tableauOk = (e == 0) ? ok : (tableauOk && ok);

            nkxr::NkXrSwapchainDesc scDesc;
            scDesc.width = LARGEUR_OEIL;
            scDesc.height = HAUTEUR_OEIL;
            scDesc.imageCount = 1;
            scDesc.eye = nkxr::NkXrEye(e);
            scDesc.name = nomOeil;
            chaines[e] = xr->CreateSwapchain(scDesc);
            chaines[e]->SetImageNative(0, uint64(oeilRhi[e].id));
        }
        // La paire : les deux yeux cote a cote, a la taille de la fenetre. Creee
        // effacee (noir) : les 4 px du milieu, jamais copies, restent noirs.
        od.width = LARGEUR_FENETRE;
        od.height = HAUTEUR_FENETRE;
        od.name = "paire";
        paire = ecran->CreateOffscreen(od);
        if (!copieLignes) {
            od.name = "paire_brute";
            paireBrute = ecran->CreateOffscreen(od);
            if (paireBrute == nullptr) {
                logger.Error("[VR18] Paire brute KO");
                return 5;
            }
            paireBruteRhi = ecran->GetTextures()->GetRHIHandle(paireBrute->GetColorResult());
        }
        NkPostProcessStack *postEcran = ecran->GetPostProcess();
        if (paire == nullptr || postEcran == nullptr) {
            logger.Error("[VR18] Paire ou post-traitement de l'ecran KO (pas de blit)");
            return 5;
        }
        // Appele a la fin de la passe Overlay2D de l'ecran, quand la fenetre est
        // la cible ouverte : un triangle plein ecran qui recopie la paire.
        paireRhi = ecran->GetTextures()->GetRHIHandle(paire->GetColorResult());
        const NkTextureHandle source = paireRhi;
        ecran->SetUIOverlayCallback([postEcran, source](NkICommandBuffer *c) { postEcran->ExecuteBlit(c, source); });
    }

    // ── Les actions : saisir (paume) et viser (rayon) a droite ; viser le
    // sol a gauche ; le « manche » pour la teleportation et les crans ──
    nkxr::NkXrActionSet actions;
    const nkxr::NkXrActionHandle actSaisir = actions.CreateAction(
        {"saisir", nkxr::NkXrActionType::NK_XR_ACTION_BOOL, nkxr::NkXrActionUsage::NK_XR_USAGE_GRAB});
    const nkxr::NkXrActionHandle actPaume = actions.CreateAction(
        {"paume", nkxr::NkXrActionType::NK_XR_ACTION_POSE, nkxr::NkXrActionUsage::NK_XR_USAGE_GRIP_POSE});
    const nkxr::NkXrActionHandle actPaumeGauche = actions.CreateAction(
        {"paume_gauche", nkxr::NkXrActionType::NK_XR_ACTION_POSE, nkxr::NkXrActionUsage::NK_XR_USAGE_GRIP_POSE_LEFT});
    const nkxr::NkXrActionHandle actVisee = actions.CreateAction(
        {"viser", nkxr::NkXrActionType::NK_XR_ACTION_POSE, nkxr::NkXrActionUsage::NK_XR_USAGE_AIM_POSE});
    const nkxr::NkXrActionHandle actViseeGauche = actions.CreateAction(
        {"viser_sol", nkxr::NkXrActionType::NK_XR_ACTION_POSE, nkxr::NkXrActionUsage::NK_XR_USAGE_AIM_POSE_LEFT});
    const nkxr::NkXrActionHandle actManche = actions.CreateAction(
        {"se_deplacer", nkxr::NkXrActionType::NK_XR_ACTION_VEC2, nkxr::NkXrActionUsage::NK_XR_USAGE_MOVE});
    const nkxr::NkXrActionHandle actVibrer = actions.CreateAction(
        {"vibrer", nkxr::NkXrActionType::NK_XR_ACTION_HAPTIC, nkxr::NkXrActionUsage::NK_XR_USAGE_HAPTIC});
    xr->AttachActionSet(actions);

    // ── L'etat du jeu ──
    interaction::Saisie saisie;
    interaction::Deplacement deplacement;
    deplacement.Placer({DEPART_X, 0.f, DEPART_Z}, 0.f);
    bool avecPlafond = true;
    char inventaireFin[192] = "non demande";
    bool demandeInventaire = false;
    bool demandeNouvelleJournee = false;
    char message[192] = "Range les cinq outils sur leurs silhouettes (clic droit tenu, puis relacher).";
    float32 tempsMessage = 2.f * DUREE_MESSAGE;
    int refus = 0;
    int rangements = 0;
    MessageTableau messageTableau;

    // ── Jalon 5 : la piece se recharge ──
    {
        char rapportPiece[512];
        if (EnvVrai("VR18_PIECE_NEUVE")) {
            std::snprintf(rapportPiece, sizeof(rapportPiece),
                          "piece_chargement=non relu (VR18_PIECE_NEUVE=1), piece par defaut (%s)", atelier::CheminPiece());
        } else {
            atelier::EtatOutil lus[atelier::NOMBRE_OUTILS];
            bool repris[atelier::NOMBRE_OUTILS];
            const atelier::ResultatChargement chargement = atelier::ChargerPiece(lus, repris);
            for (int i = 0; i < atelier::NOMBRE_OUTILS; ++i) {
                if (!repris[i]) {
                    continue;
                }
                // Range : sa place EXACTE. Libre : posee a plat, comme quand on l'a lache.
                const nkxr::NkXrPose pose =
                    lus[i].range ? atelier::PoseRangee(i) : atelier::PoseSurSupport(i, lus[i].pose);
                saisie.Restaurer(i, pose, lus[i].range);
            }
            atelier::DecrireChargement(chargement, rapportPiece, sizeof(rapportPiece));
            if (chargement.trouve && chargement.bilan.verdict == atelier::VerdictFichier::LU) {
                int manquants[atelier::NOMBRE_OUTILS];
                const int absents = saisie.Inventaire(manquants);
                std::snprintf(message, sizeof(message), "Piece rechargee : %d outil(s) sur 5 a leur place.",
                              atelier::NOMBRE_OUTILS - absents);
            }
        }
        logger.Info("[VR18] {0}", rapportPiece);
        sortie.Ligne(rapportPiece);
        int manquantsDepart[atelier::NOMBRE_OUTILS];
        std::snprintf(rapportPiece, sizeof(rapportPiece), "piece_ranges_au_depart=%d",
                      atelier::NOMBRE_OUTILS - saisie.Inventaire(manquantsDepart));
        sortie.Ligne(rapportPiece);
    }
    // ── Jalon 5 : la piece se garde, apres chaque geste qui la change ──
    int sauvegardes = 0;
    int echecsSauvegarde = 0;
    NkVector<float64> tempsEcriture;  // ms, une par ecriture
    auto GarderPiece = [&]() {
        atelier::EtatOutil etat[atelier::NOMBRE_OUTILS];
        for (int i = 0; i < atelier::NOMBRE_OUTILS; ++i) {
            saisie.PlaceStable(i, etat[i].pose, etat[i].range);
        }
        const float64 debut = NkChrono::Now().nanoseconds;
        const bool ok = atelier::SauverPiece(etat);
        tempsEcriture.PushBack((NkChrono::Now().nanoseconds - debut) / 1.0e6);
        if (ok) {
            ++sauvegardes;
        } else {
            ++echecsSauvegarde;
        }
    };
    if (EnvVrai("VR18_PIECE_BANC")) {
        // La mesure de l'ecriture : 200 fois la meme piece, celle qu'on vient de relire.
        for (int k = 0; k < 200; ++k) {
            GarderPiece();
        }
        float64 maxi = 0.0;
        for (usize k = 0; k < tempsEcriture.Size(); ++k) {
            maxi = tempsEcriture[k] > maxi ? tempsEcriture[k] : maxi;
        }
        std::snprintf(ligne, sizeof(ligne), "piece_banc=%d ecritures (%d echec(s)), mediane %.3f ms, max %.3f ms",
                      sauvegardes + echecsSauvegarde, echecsSauvegarde, Mediane(tempsEcriture), maxi);
        logger.Info("[VR18] {0}", ligne);
        sortie.Ligne(ligne);
        sauvegardes = 0;
        echecsSauvegarde = 0;
        tempsEcriture.Clear();
    }
    // La lisibilite du tableau (chapitre 14, exercice 1), en pixels d'oeil.
    float32 pixelsDepart = -1.f;
    float32 distanceDepart = 0.f;
    float32 pixelsMin = 1e9f;
    float32 pixelsMax = 0.f;
    int changementsTableau = 0;

    bool enMarche = true;
    NkEventSystem &evenements = NkEvents();
    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
        enMarche = false;
    });
    evenements.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
        const NkKey k = e->GetKey();
        if (k == NkKey::NK_ESCAPE) {
            xr->RequestExit();
        } else if (k == NkKey::NK_PAGE_UP || k == NkKey::NK_NUMPAD_ADD) {
            ipd = Borner(ipd + PAS_IPD, IPD_MIN, IPD_MAX);
        } else if (k == NkKey::NK_PAGE_DOWN || k == NkKey::NK_NUMPAD_SUB) {
            ipd = Borner(ipd - PAS_IPD, IPD_MIN, IPD_MAX);
        } else if (k == NkKey::NK_R) {
            ipd = IPD_DEFAUT;
        } else if (k == NkKey::NK_P) {
            avecPlafond = !avecPlafond;
        } else if (k == NkKey::NK_I) {
            demandeInventaire = true;
        } else if (k == NkKey::NK_N) {
            demandeNouvelleJournee = true;
        } else if (k == NkKey::NK_F) {
            retourner = !retourner;
        }
    });
    window.ShowMouse(false);
    window.ClipMouseToClient(true);

    nkxr::NkXrSpace stage(nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE);
    bool sessionEnCours = false;
    long long image = 0;
    NkVector<float64> debuts;
    debuts.Reserve(INTERVALLES_MESURES + 1);
    // Jalon 4 : le temps de rendu de chaque image mesuree (ms), et les copies.
    NkVector<float64> rendus;
    rendus.Reserve(INTERVALLES_MESURES + 1);
    int copiesParImage = 0;
    float64 precedent = NkChrono::Now().nanoseconds;
    bool captureOk = false;
    bool retourneeCapture = true;

    while (enMarche && window.IsOpen()) {
        evenements.PollEvents();
        if (!enMarche) {
            break;
        }
        nkxr::NkXrEvent xev;
        while (xr->PollEvent(xev)) {
            if (xev.type != nkxr::NkXrEventType::NK_XR_EVENT_STATE_CHANGED) {
                continue;
            }
            if (xev.state == nkxr::NkXrSessionState::NK_XR_STATE_READY) {
                sessionEnCours = xr->Begin();
            } else if (xev.state == nkxr::NkXrSessionState::NK_XR_STATE_STOPPING) {
                xr->End();
                sessionEnCours = false;
            } else if (xev.state == nkxr::NkXrSessionState::NK_XR_STATE_EXITING) {
                enMarche = false;
            }
        }
        if (!enMarche || !sessionEnCours) {
            NkChrono::SleepMilliseconds(5);
            continue;
        }

        nkxr::NkXrFrameState etatImage;
        if (!xr->WaitFrame(etatImage)) {
            continue;
        }
        // ── DEBUT DE L'IMAGE : la mesure, le pas de temps borne ──
        const float64 maintenant = NkChrono::Now().nanoseconds;
        if (image >= IMAGES_ECARTEES && (int)debuts.Size() < INTERVALLES_MESURES + 1) {
            debuts.PushBack(maintenant);
        }
        const float32 dt = Borner((float32)((maintenant - precedent) / 1.0e9), 0.f, PAS_DE_TEMPS_MAX);
        precedent = maintenant;
        ++image;
        if (imagesMax > 0 && image == imagesMax) {
            xr->RequestExit();
        }

        xr->BeginFrame();
        xr->SyncActions();

        // ── Le suivi : les deux yeux, recales a l'IPD choisie ──
        nkxr::NkXrView vues[nkxr::NK_XR_EYE_COUNT];
        const bool vuesOk = xr->LocateViews(stage, etatImage.predictedDisplayTime, vues);
        NkVec3f teteSuivi(0.f, HAUTEUR_YEUX, 0.f);
        nkxr::NkXrPose oeilSuivi[nkxr::NK_XR_EYE_COUNT];
        if (vuesOk) {
            teteSuivi = (vues[0].position + vues[1].position) * 0.5f;
            const NkVec3f droite = nkxr::NkXrRight(vues[0].orientation);
            for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
                oeilSuivi[e].position = teteSuivi + droite * ((e == 0 ? -0.5f : 0.5f) * ipd);
                oeilSuivi[e].orientation = vues[e].orientation;
            }
        }

        // ── Le deplacement d'abord (le saut a lieu au noir) ──
        const nkxr::NkXrTime t = etatImage.predictedDisplayTime;
        nkxr::NkXrPose viseeGaucheSuivi;
        const bool viseeGaucheOk = xr->LocateActionPose(actViseeGauche, stage, t, viseeGaucheSuivi);
        {
            const nkxr::NkXrPose viseeGauche = deplacement.Repere().VersMonde(viseeGaucheSuivi);
            nkxr::NkXrActionStateVec2 manche;
            interaction::EntreesDeplacement ed;
            ed.dt = dt;
            if (xr->GetActionStateVec2(actManche, manche) && manche.active) {
                ed.manche = manche.current;
            }
            ed.viseeValide = viseeGaucheOk;
            ed.origineVisee = viseeGauche.position;
            ed.directionVisee = nkxr::NkXrForward(viseeGauche.orientation);
            ed.teteSuivi = teteSuivi;
            const int annulesAvant = deplacement.Annules();
            deplacement.MettreAJour(ed);
            if (deplacement.Annules() != annulesAvant) {
                std::snprintf(message, sizeof(message), "Teleportation annulee : vise le sol de l'atelier.");
                tempsMessage = DUREE_MESSAGE;
                messageTableau.situation = ihm::Situation::ANNULE;
                messageTableau.outil = -1;
                messageTableau.reste = DUREE_MESSAGE;
            }
        }

        // ── Le monde = plateforme * suivi : camera, mains, rayons ──
        const interaction::Plateforme &plateforme = deplacement.Repere();
        Scene scene;
        scene.blocs = &blocs;
        scene.avecPlafond = avecPlafond;
        scene.saisie = &saisie;
        scene.deplacement = &deplacement;
        scene.tableau = tableauOk ? &tableau : nullptr;

        nkxr::NkXrPose suivi;
        scene.paumeValide[1] = xr->LocateActionPose(actPaume, stage, t, suivi);
        scene.paume[1] = plateforme.VersMonde(suivi);
        scene.paumeValide[0] = xr->LocateActionPose(actPaumeGauche, stage, t, suivi);
        scene.paume[0] = plateforme.VersMonde(suivi);
        scene.viseeValide = xr->LocateActionPose(actVisee, stage, t, suivi);
        const nkxr::NkXrPose visee = plateforme.VersMonde(suivi);
        scene.viseeGaucheValide = viseeGaucheOk;
        scene.origineViseeGauche = plateforme.VersMonde(viseeGaucheSuivi).position;

        // ── La saisie ──
        nkxr::NkXrActionStateBool bouton;
        xr->GetActionStateBool(actSaisir, bouton);
        interaction::EntreesMain em;
        em.dt = dt;
        em.paumeValide = scene.paumeValide[1];
        em.paume = scene.paume[1];
        em.viseeValide = scene.viseeValide;
        em.origineVisee = visee.position;
        em.directionVisee = nkxr::NkXrForward(visee.orientation);
        em.fermee = bouton.active && bouton.current;
        const interaction::Evenements ev = saisie.MettreAJour(em);
        // Jalon 5 : un outil range, ou pose et immobile, change la piece.
        bool pieceChangee = (ev.range >= 0 || ev.arrete >= 0);
        scene.mainFermee = em.fermee;
        scene.origineVisee = em.origineVisee;
        scene.finVisee = em.origineVisee + em.directionVisee * interaction::PORTEE_VISEE;

        if (ev.pris >= 0) {
            xr->ApplyHaptic(actVibrer, 0.3f, 0.03f);
        }
        if (ev.refuse >= 0) {
            ++refus;
            xr->ApplyHaptic(actVibrer, 0.9f, 0.15f);
            std::snprintf(message, sizeof(message), "Refuse : la place du %s n'est pas ici.",
                          atelier::Outil(ev.refuse).nom);
            tempsMessage = DUREE_MESSAGE;
            // Le tableau dit A QUI est cette forme ; le son part de la forme.
            const int forme = saisie.SilhouetteProche();
            messageTableau.situation = ihm::Situation::REFUS;
            messageTableau.outil = forme;
            messageTableau.reste = DUREE_MESSAGE;
            if (forme >= 0) {
                sons.Refus(atelier::PoseRangee(forme).position);
            }
            logger.Info("[VR18] refus : {0} presente a la mauvaise silhouette", atelier::Outil(ev.refuse).nom);
        }
        if (ev.range >= 0) {
            ++rangements;
            xr->ApplyHaptic(actVibrer, 0.5f, 0.05f);
            std::snprintf(message, sizeof(message), "%s : a sa place.", atelier::Outil(ev.range).nom);
            tempsMessage = DUREE_MESSAGE;
            messageTableau.situation = ihm::Situation::RANGE;
            messageTableau.outil = ev.range;
            messageTableau.reste = 0.5f * DUREE_MESSAGE;
            sons.Range(atelier::PoseRangee(ev.range).position);
        }
        if (demandeInventaire) {
            demandeInventaire = false;
            int manquants[atelier::NOMBRE_OUTILS];
            const int n = saisie.Inventaire(manquants);
            int ecrit = (n == 0) ? std::snprintf(message, sizeof(message), "Inventaire : tout est a sa place.")
                                 : std::snprintf(message, sizeof(message), "Inventaire, %d absent(s) :", n);
            for (int k = 0; k < n && ecrit > 0 && (usize)ecrit < sizeof(message); ++k) {
                ecrit += std::snprintf(message + ecrit, sizeof(message) - (usize)ecrit, "%s %s", k == 0 ? "" : ",",
                                       atelier::Outil(manquants[k]).nom);
            }
            tempsMessage = 2.f * DUREE_MESSAGE;
            logger.Info("[VR18] {0}", message);
            std::snprintf(inventaireFin, sizeof(inventaireFin), "%s", message);
            messageTableau.situation = ihm::Situation::INVENTAIRE;
            messageTableau.nombreAbsents = n;
            for (int k = 0; k < n; ++k) {
                messageTableau.absents[k] = manquants[k];
            }
            messageTableau.reste = 2.f * DUREE_MESSAGE;
        }
        if (demandeNouvelleJournee) {
            demandeNouvelleJournee = false;
            saisie.Reinitialiser();
            std::snprintf(message, sizeof(message), "Nouvelle journee : les outils sont sur le poste.");
            tempsMessage = DUREE_MESSAGE;
            messageTableau.reste = 0.f;
            pieceChangee = true;
        }
        if (pieceChangee) {
            GarderPiece();  // tout de suite : personne ne ferme proprement en VR
        }
        tempsMessage -= dt;
        messageTableau.reste -= dt;

        // ── Le tableau des consignes : son texte, et sa lisibilite d'ici ──
        {
            ihm::TexteTableau t;
            ComposerTableau(textes, messageTableau, saisie, t);
            if (tableau.Ecrire(t)) {
                ++changementsTableau;
            }
            if (vuesOk) {
                nkxr::NkXrPose tete;
                tete.position = teteSuivi;
                tete.orientation = vues[0].orientation;
                const nkxr::NkXrPose teteMonde = plateforme.VersMonde(tete);
                const float32 distance = (ihm::CentreTableau() - teteMonde.position).Len();
                // Le champ vertical de l'image : celui de l'oeil, ou 70 degres pour le temoin.
                const float32 champ = mono ? 70.f * math::NK_PI_F / 180.f : (vues[0].fov.angleUp - vues[0].fov.angleDown);
                const float32 px = ihm::PixelsLettre(distance, champ, mono ? H : HAUTEUR_OEIL);
                if (pixelsDepart < 0.f) {
                    pixelsDepart = px;
                    distanceDepart = distance;
                }
                pixelsMin = math::NkMin(pixelsMin, px);
                pixelsMax = math::NkMax(pixelsMax, px);

                // ── Le son : l'auditeur est la tete (position, avant ET haut) ──
                sons.Ecouteur(teteMonde.position, nkxr::NkXrForward(teteMonde.orientation),
                              nkxr::NkXrUp(teteMonde.orientation));
            }
            // Le souffle part de la station a air chaud, ou qu'elle soit.
            sons.Souffle(saisie.Pose(0).position);
        }

        // ── Le titre de la fenetre : l'etat, puis le message ou l'aide ──
        // (pas de texte dans l'image : voir l'en-tete, Render2D)
        {
            int ranges = 0;
            for (int i = 0; i < atelier::NOMBRE_OUTILS; ++i) {
                ranges += (saisie.EtatDe(i) == interaction::Etat::RANGE) ? 1 : 0;
            }
            char nouveau[sizeof(titre)];
            std::snprintf(nouveau, sizeof(nouveau), "VR-18 - outils %d/%d - ranges %d/%d - IPD %.0f mm - %s",
                          outilsCharges, atelier::NOMBRE_OUTILS, ranges, atelier::NOMBRE_OUTILS, ipd * 1000.f,
                          tempsMessage > 0.f ? message
                                             : "clic droit tenu : saisir | fleche haut : teleporter | "
                                               "gauche/droite : tourner | I : inventaire | F : retourner");
            if (std::strcmp(nouveau, titre) != 0) {
                std::memcpy(titre, nouveau, sizeof(titre));
                window.SetTitle(NkString(titre));
            }
        }

        // ── Une passe par oeil, puis l'ecran ──
        const float32 fondu = deplacement.Fondu();
        if (etatImage.shouldRender && vuesOk && mono && ecran->BeginFrame()) {
            // Le temoin : la tete (milieu des deux yeux), plein cadre.
            nkxr::NkXrPose tete;
            tete.position = teteSuivi;
            tete.orientation = vues[0].orientation;
            NkRender3D *r3d = ecran->GetRender3D();
            CommencerScene(r3d, CameraTete(plateforme.VersMonde(tete), (float32)W / (float32)H), fondu);
            SoumettreScene(r3d, ecran->GetMeshSystem(), modeles[0], texteTableau[0], scene);
            ecran->Present();
            ecran->EndFrame();
        } else if (etatImage.shouldRender && vuesOk && !mono && ecran->BeginFrame()) {
            const float64 debutRendu = NkChrono::Now().nanoseconds;
            NkICommandBuffer *cmd = ecran->GetCmd();
            for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
                uint32 indexImage = 0;
                chaines[e]->AcquireImage(indexImage);
                if (unSeulOeil && e == 1) {
                    // Cout de la stereo : l'oeil droit n'est pas dessine ; sa
                    // place dans la paire recoit l'oeil gauche (meme copie).
                    chaines[e]->ReleaseImage();
                    continue;
                }
                NkRenderer *r = oeil[e];
                NkRender3D *r3d = r->GetRender3D();
                r->FlushGraphRebuilds();
                r3d->ResetFrame();  // sinon il herite des UBO de l'image precedente
                if (auto *mc = r->GetMaterialCollection()) {
                    mc->Upload();
                }
                CommencerScene(r3d, CameraOeil(plateforme.VersMonde(oeilSuivi[e]), vues[e].fov), fondu);
                SoumettreScene(r3d, r->GetMeshSystem(), modeles[e], texteTableau[e], scene);
                if (auto *graphe = r->GetRenderGraph()) {
                    graphe->Execute(cmd);
                }
                chaines[e]->ReleaseImage();
            }
            // Les deux yeux copies dans la paire : l'oeil gauche en colonnes 0 a
            // 637, l'oeil droit en colonnes 642 a 1279 ; les 4 colonnes du milieu
            // restent noires. Le blit de l'ecran pose ensuite la paire.
            // Avec VR18_YEUX=1, l'oeil gauche va dans les deux moities.
            const NkTextureHandle droite = unSeulOeil ? oeilRhi[0] : oeilRhi[1];
            int copies = 0;
            if (copieLignes || !retourner) {
                // Avant (jalon 3) : chaque oeil retourne ligne par ligne, 2 x 720 copies.
                copies += CopierOeil(cmd, oeilRhi[0], paireRhi, 0, 0, LARGEUR_OEIL - BANDE_MILIEU, retourner);
                copies += CopierOeil(cmd, droite, paireRhi, BANDE_MILIEU, LARGEUR_OEIL + BANDE_MILIEU,
                                     LARGEUR_OEIL - BANDE_MILIEU, retourner);
            } else {
                // Apres (jalon 4) : les deux yeux d'un bloc dans la paire brute
                // (2 copies), puis la paire brute retournee dans la paire, une
                // ligne de 1280 px a la fois (720 copies). Meme image a l'arrivee.
                copies += CopierOeil(cmd, oeilRhi[0], paireBruteRhi, 0, 0, LARGEUR_OEIL - BANDE_MILIEU, false);
                copies += CopierOeil(cmd, droite, paireBruteRhi, BANDE_MILIEU, LARGEUR_OEIL + BANDE_MILIEU,
                                     LARGEUR_OEIL - BANDE_MILIEU, false);
                copies += CopierOeil(cmd, paireBruteRhi, paireRhi, 0, 0, LARGEUR_FENETRE, true);
            }
            copiesParImage = copies;
            ecran->Present();
            ecran->EndFrame();
            if (image > IMAGES_ECARTEES && (int)rendus.Size() < INTERVALLES_MESURES) {
                rendus.PushBack((NkChrono::Now().nanoseconds - debutRendu) / 1.0e6);
            }

            // Diagnostic : l'image posee dans la fenetre, relue a l'image 20
            // (avant les images mesurees, qui commencent a la 31e).
            if (image == IMAGE_CAPTURE) {
                device->WaitIdle();
                captureOk = paire->Capture("fenetre.png");
                retourneeCapture = retourner;
                logger.Info("[VR18] capture de la fenetre : {0}", captureOk ? "OK" : "ECHEC");
            }
        }

        nkxr::NkXrLayerProjection couche;
        couche.space = nkxr::NkXrSpaceType::NK_XR_SPACE_STAGE;
        for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
            couche.views[e].pose.position = vues[e].position;
            couche.views[e].pose.orientation = vues[e].orientation;
            couche.views[e].fov = vues[e].fov;
            couche.views[e].swapchain = chaines[e];
            couche.views[e].imageIndex = chaines[e]->GetLastReleasedIndex();
        }
        nkxr::NkXrFrameEndInfo fin;
        fin.displayTime = etatImage.predictedDisplayTime;
        fin.projection = (vuesOk && !mono) ? &couche : nullptr;
        xr->EndFrame(fin);
        if (!etatImage.shouldRender) {
            NkChrono::SleepMilliseconds(4);
        }
    }

    // ── Les intervalles : mediane, maximum, moyenne, hors budget ──
    NkVector<float64> intervalles;
    for (usize i = 1; i < debuts.Size(); ++i) {
        intervalles.PushBack((debuts[i] - debuts[i - 1]) / 1.0e6);  // ns -> ms
    }
    std::snprintf(ligne, sizeof(ligne), "api=%s", nomApi);
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "affichage=%s", mono ? "un oeil (temoin)" : "deux yeux, copie + blit");
    sortie.Ligne(ligne);
    if (!mono) {
        // Jalon 4 : les conditions de la mesure.
        std::snprintf(ligne, sizeof(ligne), "yeux_dessines=%d", unSeulOeil ? 1 : 2);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "copie=%s", copieLignes ? "lignes (avant)" : "paire brute (apres)");
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "copies_par_image=%d", copiesParImage);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "rendus_mesures=%d", (int)rendus.Size());
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "rendu_mediane_ms=%.3f", Mediane(rendus));
        sortie.Ligne(ligne);
    }
    if (!mono) {
        std::snprintf(ligne, sizeof(ligne), "image_retournee=%s (a la capture), %s (a la fin)",
                      retourneeCapture ? "oui" : "non", retourner ? "oui" : "non");
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "capture_fenetre=%s", captureOk ? "fenetre.png" : "ECHEC");
        sortie.Ligne(ligne);
    }
    std::snprintf(ligne, sizeof(ligne), "mode=%s", sansAttente ? "sans attente" : "ecran");
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "ipd_mm=%.0f", ipd * 1000.f);
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "outils_charges=%d", outilsCharges);
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "rangements=%d", rangements);
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "refus=%d", refus);
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "teleportations=%d", deplacement.Sauts());
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "crans=%d", deplacement.Crans());
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "dernier_inventaire=%s", inventaireFin);
    sortie.Ligne(ligne);
    {
        float64 maxi = 0.0;
        for (usize k = 0; k < tempsEcriture.Size(); ++k) {
            maxi = tempsEcriture[k] > maxi ? tempsEcriture[k] : maxi;
        }
        std::snprintf(ligne, sizeof(ligne), "piece_sauvegardes=%d", sauvegardes);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "piece_echecs_sauvegarde=%d", echecsSauvegarde);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "piece_ecriture_mediane_ms=%.3f", Mediane(tempsEcriture));
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "piece_ecriture_max_ms=%.3f", maxi);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "piece_fichier=%s", atelier::CheminPiece());
        sortie.Ligne(ligne);
    }
    if (pixelsDepart >= 0.f) {
        std::snprintf(ligne, sizeof(ligne),
                      "tableau=%s, lettre %.0f mm ; au depart a %.2f m : %.1f px (seuil du cours : 20 px) ; "
                      "pendant l'essai : de %.1f a %.1f px ; %d changements de texte",
                      tableauOk ? "affiche" : "ECHEC", ihm::HAUTEUR_LETTRE * 1000.f, distanceDepart, pixelsDepart,
                      pixelsMin, pixelsMax, changementsTableau);
    } else {
        std::snprintf(ligne, sizeof(ligne), "tableau=%s, lettre %.0f mm ; aucune vue (pas de mesure)",
                      tableauOk ? "affiche" : "ECHEC", ihm::HAUTEUR_LETTRE * 1000.f);
    }
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "sons_joues=%d (%s)", sons.Joues(), sons.Actif() ? "son actif" : "son coupe");
    sortie.Ligne(ligne);
    std::snprintf(ligne, sizeof(ligne), "intervalles=%d", (int)intervalles.Size());
    sortie.Ligne(ligne);
    if (intervalles.Size() > 0) {
        float64 somme = 0.0;
        float64 maximum = 0.0;
        int hors90 = 0;
        int hors72 = 0;
        for (usize i = 0; i < intervalles.Size(); ++i) {
            const float64 v = intervalles[i];
            somme += v;
            maximum = v > maximum ? v : maximum;
            hors90 += (v > 1000.0 / 90.0) ? 1 : 0;
            hors72 += (v > 1000.0 / 72.0) ? 1 : 0;
        }
        const usize n = intervalles.Size();
        const float64 mediane = Mediane(intervalles);
        std::snprintf(ligne, sizeof(ligne), "mediane_ms=%.3f", mediane);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "max_ms=%.3f", maximum);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "moyenne_ms=%.3f", somme / (float64)n);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "hors_budget_90hz=%d", hors90);
        sortie.Ligne(ligne);
        std::snprintf(ligne, sizeof(ligne), "hors_budget_72hz=%d", hors72);
        sortie.Ligne(ligne);
    }
    if (sortie.ouvert) {
        sortie.fichier.Close();
    }

    // Le pointeur est toujours rendu avant de finir.
    window.ClipMouseToClient(false);
    window.ShowMouse(true);
    device->WaitIdle();
    for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
        if (chaines[e] != nullptr) {
            xr->DestroySwapchain(chaines[e]);
        }
        if (oeil[e] != nullptr) {
            NkRenderer::Destroy(oeil[e]);
        }
        if (cibles[e] != nullptr) {
            ecran->DestroyOffscreen(cibles[e]);
        }
    }
    if (paire != nullptr) {
        ecran->DestroyOffscreen(paire);
    }
    if (paireBrute != nullptr) {
        ecran->DestroyOffscreen(paireBrute);
    }
    sons.Arreter();
    nkxr::NkXrSession::Destroy(xr);
    NkRenderer::Destroy(ecran);
    NkDeviceFactory::Destroy(device);
    window.Close();
    // 6 : les cotes ne sont pas celles du releve ; 7 : un outil n'a pas pu etre
    // charge ; 8 : le tableau des consignes n'a pas pu etre cree.
    if (!cotesOk) {
        return 6;
    }
    if (outilsCharges != atelier::NOMBRE_OUTILS) {
        return 7;
    }
    return tableauOk ? 0 : 8;
}
