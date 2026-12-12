// main.cpp — VR-18, jalon 1 : la boucle VR (la tete, les deux yeux, la mesure).
//
// L'atelier vide (src/piece) est dessine deux fois par image, une fois par
// oeil, chacun dans sa cible hors ecran de 640 x 720. Les deux images sont
// ensuite COPIEES cote a cote dans une troisieme cible de 1280 x 720 (la
// « paire »), et la paire est recopiee dans la fenetre par le blit plein ecran
// du moteur (le meme que la passe MirrorPresent). Organisation reprise de la
// salle du chapitre 6, exercice 9 :
//   - un renderer « ecran » (Render2D + post-traitement, sans 3D) possede la frame ;
//   - deux renderers « oeil » (Render3D) ne font jamais BeginFrame : on rejoue
//     pour eux FlushGraphRebuilds, ResetFrame, Upload, puis on execute leur
//     graphe sur le tampon de commandes de l'ecran.
//
// Sans casque : la souris tourne la tete, les fleches deplacent la tete dans
// l'atelier (elle reste a l'interieur). Les deux yeux sont decales de IPD / 2
// de part et d'autre de la tete, le long de sa droite.
//
// Touches :
//   Page precedente ou + du pave numerique : IPD + 1 mm (au plus 80 mm)
//   Page suivante ou - du pave numerique   : IPD - 1 mm (au moins 50 mm)
//   R : IPD remis a 63 mm      P : plafond masque / affiche      Echap : quitter
//   F : retourne l'image (haut / bas), si jamais elle apparait a l'envers
//
// La mesure (comme au chapitre 7, exercice 1) : au DEBUT de chaque image, on
// note NkChrono::Now(). On ecarte les 30 premieres images et on garde au plus
// 1000 intervalles : mediane, maximum, moyenne, images hors budget a 90 et
// 72 Hz. Sortie dans mesures_sortie.txt (pas de console en Release).
//
// Variables d'environnement :
//   MASALLE_EXIT=1040  la salle s'arrete seule apres 1040 images
//   NK_VK_MAILBOX=1    sans attente de l'ecran (Vulkan : MAILBOX ;
//                      OpenGL : intervalle d'echange nul)
//   MASALLE_IPD_MM=65  IPD de depart, en millimetres
//   VR18_MONO=1        UN seul oeil, dessine directement dans la fenetre
//                      (le chemin du chapitre 7) : sert de temoin si les deux
//                      yeux ne s'affichent pas.
//
// Diagnostic (mode deux yeux) : a l'image 20, la paire est relue et enregistree
// dans fenetre.png : c'est exactement l'image que le blit pose dans la fenetre.
//
// Pourquoi plus de Render2D pour poser les yeux (11 dec.) : les captures des
// yeux montraient l'atelier, mais la fenetre montrait un degrade vert-bleu.
// Ses couleurs sont les octets des POSITIONS des sommets lus comme des
// couleurs (1280.0f = 00 00 A0 44 -> bleu 160) : dans cette configuration, le
// Render2D ne lit pas ses sommets correctement, et il ne lisait donc jamais
// la texture. La copie (glCopyImageSubData) et le blit plein ecran (un
// triangle, sans tampon de sommets) n'ont pas ce probleme.
//
// Pourquoi la copie retourne les lignes : sur cet OpenGL, les yeux rangent
// leur image le haut en premier, alors que la fenetre attend le bas en
// premier (relu sur les captures du 11 dec. : le sol en haut, le mur bleu a
// droite, donc retournee haut / bas seulement). La copie se fait donc ligne
// par ligne, la ligne y allant en 719 - y. La touche F annule ce retournement.
//
// L'eclairage : une lumiere directionnelle sans ombre, plus une lumiere
// d'ambiance (SetIBLStrength) a 0,5 au lieu de 0,05 par defaut : les faces
// que la lumiere n'atteint pas restaient presque noires.
// Le 11 dec., les captures etaient unies : la tete partait a 0,82 m du mur du
// fond en le regardant, et chaque oeil ne voyait que ce mur. Elle part
// maintenant au bout de l'atelier et regarde dans sa longueur.

#include "NKWindow/NKMain.h"
#include "NKWindow/Core/NkWindow.h"
#include "NKWindow/Core/NkWindowConfig.h"
#include "NKEvent/NkKeyboardEvent.h"
#include "NKEvent/NkMouseEvent.h"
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
#include "NKMath/NkMat.h"
#include "NKTime/NkChrono.h"

#include "piece/Piece.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace nkentseu;
using namespace nkentseu::renderer;

static void ConfigureAppData(NkAppData &d) {
    d.appName = "PanneauOutils";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigureAppData)

// ── Tailles ──────────────────────────────────────────────────────────────
static const uint32 LARGEUR_FENETRE = 1280;
static const uint32 HAUTEUR_FENETRE = 720;
static const uint32 LARGEUR_OEIL = 640;  // la moitie de la fenetre
static const uint32 HAUTEUR_OEIL = 720;
static const uint32 BANDE_MILIEU = 2;  // px laisses vides de chaque cote du milieu (trait de 4 px)

// ── La lumiere ───────────────────────────────────────────────────────────
static const float32 AMBIANCE = 0.5f;  // lumiere d'ambiance (le moteur met 0,05 par defaut)

// ── Les yeux ─────────────────────────────────────────────────────────────
static const float32 IPD_DEFAUT = 0.063f;  // metres
static const float32 IPD_MIN = 0.050f;
static const float32 IPD_MAX = 0.080f;
static const float32 PAS_IPD = 0.001f;

// ── La tete ──────────────────────────────────────────────────────────────
static const float32 SENSIBILITE = 0.002f;     // radians par compte de souris
static const float32 VITESSE = 0.8f;           // metres par seconde, aux fleches
static const float32 PAS_DE_TEMPS_MAX = 0.1f;  // borne du pas (chapitre 13, exo 4)
static const float32 HAUTEUR_YEUX = 1.60f;     // debout ; voir DECISIONS.md
static const float32 MARGE_MUR = 0.20f;        // la tete ne traverse pas les murs
static const float32 DEGRES_PAR_RADIAN = 57.2957795f;

// ── La mesure ────────────────────────────────────────────────────────────
static const int IMAGES_ECARTEES = 30;
static const int IMAGE_CAPTURE = 20;  // diagnostic : les deux yeux relus
static const int INTERVALLES_MESURES = 1000;

struct Tete {
    float32 lacet = 0.f;    // radians
    float32 tangage = 0.f;  // radians
    NkVec3f position = {0.f, HAUTEUR_YEUX, 0.f};

    // Regard. Convention de la salle du cours : avant = -Z, haut = +Y.
    NkVec3f Regard() const {
        return {-std::sin(lacet) * std::cos(tangage), std::sin(tangage), -std::cos(lacet) * std::cos(tangage)};
    }
    // Avant a plat, pour marcher sans s'enfoncer dans le sol.
    NkVec3f Avant() const {
        return {-std::sin(lacet), 0.f, -std::cos(lacet)};
    }
    // Droite de la tete : avant x haut. Pour lacet = 0 : (1, 0, 0).
    NkVec3f Droite() const {
        return {std::cos(lacet), 0.f, -std::sin(lacet)};
    }
};

static float32 Borner(float32 v, float32 mini, float32 maxi) {
    return v < mini ? mini : (v > maxi ? maxi : v);
}

// Le MEME atelier, soumis tel quel a chaque oeil : seule la camera change.
static void SoumettreAtelier(NkRender3D *r3d, NkMeshHandle cube, const std::vector<atelier::Bloc> &blocs,
                             const NkVec3f &positionOeil, const NkVec3f &regard, bool avecPlafond, float32 aspect) {
    NkCamera3DData cd;
    cd.position = positionOeil;
    cd.target = {positionOeil.x + regard.x, positionOeil.y + regard.y, positionOeil.z + regard.z};
    cd.up = {0.f, 1.f, 0.f};
    cd.fovY = 70.f;
    cd.aspect = aspect;
    cd.nearPlane = 0.05f;
    cd.farPlane = 50.f;
    NkCamera3D cam(cd);

    NkSceneContext sctx;
    sctx.camera = cam;

    // Une lumiere SANS ombre : dans une piece fermee, le plafond et les murs
    // plongeraient tout l'interieur dans leur ombre (le mode temoin montrait
    // un sol bleu, eclaire par le seul ciel). Aucun bloc ne projette d'ombre
    // non plus (dc.castShadow = false plus bas).
    NkLightDesc lumiere;
    lumiere.type = NkLightType::NK_DIRECTIONAL;
    lumiere.direction = {-0.3f, -1.f, 0.4f};
    lumiere.color = {1.f, 0.96f, 0.9f};
    lumiere.intensity = 2.f;
    lumiere.castShadow = false;  // pas d'ombre : chaque face est eclairee selon son orientation
    sctx.lights.PushBack(lumiere);

    r3d->BeginScene(sctx);
    for (const atelier::Bloc &b : blocs) {
        if (b.plafond && !avecPlafond) {
            continue;
        }
        NkDrawCall3D dc;
        dc.mesh = cube;
        dc.transform = NkMat4f::Translate(b.centre) * NkMat4f::Scale(b.taille);
        dc.aabb = {{b.centre.x - b.taille.x * 0.5f, b.centre.y - b.taille.y * 0.5f, b.centre.z - b.taille.z * 0.5f},
                   {b.centre.x + b.taille.x * 0.5f, b.centre.y + b.taille.y * 0.5f, b.centre.z + b.taille.z * 0.5f}};
        dc.tint = b.couleur;
        dc.roughness = 0.8f;
        dc.castShadow = false;
        r3d->Submit(dc);
    }
}

// Rejoue pour un renderer d'oeil ce que BeginFrame ferait, lui soumet
// l'atelier, puis execute son graphe sur le tampon de commandes de l'ecran.
static void DessinerOeil(NkRenderer *oeil, NkICommandBuffer *cmdEcran, NkMeshHandle cube,
                         const std::vector<atelier::Bloc> &blocs, const NkVec3f &positionOeil, const NkVec3f &regard,
                         bool avecPlafond) {
    oeil->FlushGraphRebuilds();
    oeil->GetRender3D()->ResetFrame();  // sinon il herite des UBO de l'image precedente
    if (oeil->GetMaterialCollection() != nullptr) {
        oeil->GetMaterialCollection()->Upload();
    }
    SoumettreAtelier(oeil->GetRender3D(), cube, blocs, positionOeil, regard, avecPlafond,
                     (float32)LARGEUR_OEIL / (float32)HAUTEUR_OEIL);
    oeil->GetRenderGraph()->Execute(cmdEcran);
}

// Copie l'image d'un oeil dans la paire, a partir de la colonne xPaire.
// largeur colonnes sont copiees, a partir de la colonne xOeil de l'oeil.
// retourner : la ligne y de l'oeil va en ligne (hauteur - 1 - y) de la paire.
static void CopierOeil(NkICommandBuffer *cmd, NkTextureHandle oeil, NkTextureHandle paire, uint32 xOeil,
                       uint32 xPaire, uint32 largeur, bool retourner) {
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
}

static void Titre(char *titre, size_t taille, float32 ipd, bool mono) {
    if (mono) {
        std::snprintf(titre, taille, "VR-18 atelier - UN oeil (temoin) - fleches : marcher - P : plafond - Echap");
        return;
    }
    std::snprintf(titre, taille,
                  "VR-18 atelier - IPD %.0f mm (PgPrec/PgSuiv) - fleches : marcher - P : plafond - F : retourner - Echap",
                  ipd * 1000.f);
}

int nkmain(const NkEntryState &) {
    std::FILE *sortie = std::fopen("mesures_sortie.txt", "w");

    // L'atelier, et la preuve que ses cotes sont celles du releve.
    const std::vector<atelier::Bloc> blocs = atelier::ConstruireAtelier();
    char rapportCotes[256];
    const bool cotesOk = atelier::VerifierCotes(blocs, rapportCotes, sizeof(rapportCotes));
    logger.Info("[VR18] {0}", rapportCotes);
    if (sortie != nullptr) {
        std::fprintf(sortie, "%s\n", rapportCotes);
    }

    const char *envMailbox = std::getenv("NK_VK_MAILBOX");
    const bool sansAttente = (envMailbox != nullptr && envMailbox[0] != '\0' && envMailbox[0] != '0');
    const char *envExit = std::getenv("MASALLE_EXIT");
    const long long imagesMax = (envExit != nullptr) ? std::atoll(envExit) : 0;
    float32 ipd = IPD_DEFAUT;
    const char *envIpd = std::getenv("MASALLE_IPD_MM");
    if (envIpd != nullptr) {
        ipd = Borner((float32)std::atof(envIpd) / 1000.f, IPD_MIN, IPD_MAX);
    }

    const char *envMono = std::getenv("VR18_MONO");
    const bool mono = (envMono != nullptr && envMono[0] != '\0' && envMono[0] != '0');

    char titre[160];
    Titre(titre, sizeof(titre), ipd, mono);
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
    window.ShowMouse(false);
    window.CaptureMouse(true);
    window.ClipMouseToClient(true);

    const uint32 largeur = (uint32)window.GetSize().width;
    const uint32 hauteur = (uint32)window.GetSize().height;

    // Les interfaces une a une : on garde la premiere qui demarre vraiment.
    const NkGraphicsApi ordreApi[4] = {
        NkGraphicsApi::NK_GFX_API_OPENGL,
        NkGraphicsApi::NK_GFX_API_VULKAN,
        NkGraphicsApi::NK_GFX_API_DX11,
        NkGraphicsApi::NK_GFX_API_DX12,
    };
    NkIDevice *device = nullptr;
    NkRenderer *ecran = nullptr;
    for (int i = 0; i < 4 && ecran == nullptr; ++i) {
        NkDeviceInitInfo devInfo{};
        devInfo.surface = window.GetSurfaceDesc();
        devInfo.width = largeur;
        devInfo.height = hauteur;
        devInfo.api = ordreApi[i];
        if (sansAttente) {
            devInfo.context.opengl.swapInterval = NkGLSwapInterval::NK_GL_SWAP_IMMEDIATE;
        }

        device = NkDeviceFactory::CreateWithFallback(devInfo, {ordreApi[i]});
        if (device == nullptr || !device->IsValid()) {
            NkDeviceFactory::Destroy(device);
            continue;
        }

        NkRendererConfig cfg;
        cfg.api = device->GetApi();
        cfg.width = largeur;
        cfg.height = hauteur;
        // Deux yeux : l'ecran ne fait que recopier la paire dans la fenetre. Il lui
        // faut le post-traitement, qui porte le blit plein ecran (sans 3D, le
        // moteur n'ajoute aucune autre passe de post-traitement).
        // Un oeil (temoin) : l'ecran dessine lui-meme l'atelier, comme au chapitre 7.
        cfg.subsystems = mono ? (NK_SS_RENDER3D | NK_SS_SHADOW) : (NK_SS_RENDER2D | NK_SS_POST_PROCESS);

        ecran = NkRenderer::Create(device, cfg);
        if (ecran != nullptr && ecran->Initialize()) {
            break;
        }
        NkRenderer::Destroy(ecran);
        ecran = nullptr;
        NkDeviceFactory::Destroy(device);
    }
    if (ecran == nullptr) {
        logger.Error("[VR18] Aucune interface graphique ne demarre le renderer");
        window.ClipMouseToClient(false);
        window.CaptureMouse(false);
        window.ShowMouse(true);
        window.Close();
        return 2;
    }
    const char *nomApi = NkGraphicsApiName(device->GetApi());

    NkOffscreenTarget *cibleGauche = nullptr;
    NkOffscreenTarget *cibleDroite = nullptr;
    NkRenderer *oeilGauche = nullptr;
    NkRenderer *oeilDroit = nullptr;
    NkOffscreenTarget *cibles[2] = {nullptr, nullptr};
    NkMeshHandle cubeGauche{};
    NkMeshHandle cubeDroit{};
    NkMeshHandle cubeSeul{};
    NkOffscreenTarget *paire = nullptr;
    NkTextureHandle paireRhi{};
    NkTextureHandle oeilRhi[2] = {};
    bool retourner = true;  // touche F

    if (mono) {
        cubeSeul = ecran->GetMeshSystem()->GetCube();
        ecran->GetRender3D()->SetIBLStrength(AMBIANCE);
        ecran->GetRender3D()->SetIBLColor({1.f, 1.f, 1.f});
    } else {
    // ── Deux cibles hors ecran, une par oeil ──
    NkOffscreenDesc od;
    od.width = LARGEUR_OEIL;
    od.height = HAUTEUR_OEIL;
    od.hasDepth = false;  // chaque renderer d'oeil a sa propre profondeur
    od.colorFmt = NkGPUFormat::NK_RGBA8_UNORM;
    od.readable = true;   // echantillonnee par l'ecran
    od.readback = true;   // comme au chapitre 6 (configuration deja testee)
    od.name = "oeil_gauche";
    cibleGauche = ecran->CreateOffscreen(od);
    od.name = "oeil_droit";
    cibleDroite = ecran->CreateOffscreen(od);
    // La paire : les deux yeux cote a cote, a la taille de la fenetre. Creee
    // effacee (noir) : les 4 px du milieu, jamais copies, restent noirs.
    od.width = LARGEUR_FENETRE;
    od.height = HAUTEUR_FENETRE;
    od.name = "paire";
    paire = ecran->CreateOffscreen(od);
    if (cibleGauche == nullptr || cibleDroite == nullptr || paire == nullptr) {
        logger.Error("[VR18] Cibles hors ecran KO");
        return 3;
    }

    // ── Deux renderers d'atelier, un par oeil ──
    cibles[0] = cibleGauche;
    cibles[1] = cibleDroite;
    NkRenderer **oeils[2] = {&oeilGauche, &oeilDroit};
    for (int i = 0; i < 2; ++i) {
        NkRendererConfig cfg;
        cfg.api = device->GetApi();
        cfg.width = LARGEUR_OEIL;
        cfg.height = HAUTEUR_OEIL;
        cfg.subsystems = NK_SS_RENDER3D | NK_SS_SHADOW;

        NkRenderer *r = NkRenderer::Create(device, cfg);
        if (r == nullptr || !r->Initialize()) {
            logger.Error("[VR18] Renderer d'oeil {0} KO", i);
            NkRenderer::Destroy(r);
            return 4;
        }
        r->SetFinalColorTarget(ecran->GetTextures()->GetRHIHandle(cibles[i]->GetColorResult()));
        r->SetRenderSizeOverride(LARGEUR_OEIL, HAUTEUR_OEIL);
        r->GetRender3D()->SetIBLStrength(AMBIANCE);
        r->GetRender3D()->SetIBLColor({1.f, 1.f, 1.f});
        *oeils[i] = r;
        oeilRhi[i] = ecran->GetTextures()->GetRHIHandle(cibles[i]->GetColorResult());
    }

    cubeGauche = oeilGauche->GetMeshSystem()->GetCube();
    cubeDroit = oeilDroit->GetMeshSystem()->GetCube();

    // ── La paire dans la fenetre : le blit plein ecran du moteur ──
    // Appele a la fin de la passe Overlay2D de l'ecran, quand la fenetre est la
    // cible ouverte : un triangle plein ecran qui recopie la paire.
    NkPostProcessStack *postEcran = ecran->GetPostProcess();
    if (postEcran == nullptr) {
        logger.Error("[VR18] Post-traitement de l'ecran KO (pas de blit)");
        return 5;
    }
    paireRhi = ecran->GetTextures()->GetRHIHandle(paire->GetColorResult());
    const NkTextureHandle source = paireRhi;
    ecran->SetUIOverlayCallback([postEcran, source](NkICommandBuffer *c) { postEcran->ExecuteBlit(c, source); });
    }  // fin du mode deux yeux

    // ── Les evenements ──
    bool enMarche = true;
    bool avecPlafond = true;
    bool titreAChanger = false;
    bool fleches[4] = {false, false, false, false};  // haut, bas, gauche, droite
    int32 accumX = 0;
    int32 accumY = 0;

    NkEventSystem &evenements = NkEvents();
    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
        enMarche = false;
    });
    evenements.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e) {
        const NkKey k = e->GetKey();
        if (k == NkKey::NK_ESCAPE) {
            enMarche = false;
        } else if (k == NkKey::NK_PAGE_UP || k == NkKey::NK_NUMPAD_ADD) {
            ipd = Borner(ipd + PAS_IPD, IPD_MIN, IPD_MAX);
            titreAChanger = true;
        } else if (k == NkKey::NK_PAGE_DOWN || k == NkKey::NK_NUMPAD_SUB) {
            ipd = Borner(ipd - PAS_IPD, IPD_MIN, IPD_MAX);
            titreAChanger = true;
        } else if (k == NkKey::NK_R) {
            ipd = IPD_DEFAUT;
            titreAChanger = true;
        } else if (k == NkKey::NK_P) {
            avecPlafond = !avecPlafond;
        } else if (k == NkKey::NK_F) {
            retourner = !retourner;
        } else if (k == NkKey::NK_UP) {
            fleches[0] = true;
        } else if (k == NkKey::NK_DOWN) {
            fleches[1] = true;
        } else if (k == NkKey::NK_LEFT) {
            fleches[2] = true;
        } else if (k == NkKey::NK_RIGHT) {
            fleches[3] = true;
        }
    });
    evenements.AddEventCallback<NkKeyReleaseEvent>([&](NkKeyReleaseEvent *e) {
        const NkKey k = e->GetKey();
        if (k == NkKey::NK_UP) {
            fleches[0] = false;
        } else if (k == NkKey::NK_DOWN) {
            fleches[1] = false;
        } else if (k == NkKey::NK_LEFT) {
            fleches[2] = false;
        } else if (k == NkKey::NK_RIGHT) {
            fleches[3] = false;
        }
    });
    // On ADDITIONNE les deplacements bruts ; la boucle les lit une fois par
    // image puis les remet a zero (chapitre 7 : sinon la tete derive).
    evenements.AddEventCallback<NkMouseRawEvent>([&](NkMouseRawEvent *e) {
        accumX += e->GetDeltaX();
        accumY += e->GetDeltaY();
    });
    evenements.AddEventCallback<NkWindowFocusGainedEvent>([&](NkWindowFocusGainedEvent *) {
        window.ClipMouseToClient(true);
    });

    // La tete part au bout de l'atelier, cote x = 0, au milieu de la largeur,
    // et regarde dans la LONGUEUR (+X), un peu vers le bas. Avant (jusqu'au
    // 11 dec.), elle partait a 0,82 m du mur du fond en le regardant : un oeil
    // (640 px de large) ne voyait alors QUE ce mur, et ses images etaient unies.
    Tete tete;
    tete.lacet = -1.57079633f;  // Regard = (1, 0, 0)
    tete.tangage = -0.15f;      // environ 9 degres vers le bas
    tete.position = {MARGE_MUR + 0.10f, HAUTEUR_YEUX, atelier::LARGEUR * 0.5f};

    std::vector<float64> debuts;
    debuts.reserve(INTERVALLES_MESURES + 1);
    long long image = 0;
    bool capturesOk = false;
    Tete teteCapture;  // la tete a l'image capturee (diagnostic)
    bool retourneeCapture = true;
    float64 precedent = NkChrono::Now().nanoseconds;

    while (enMarche && window.IsOpen()) {
        // ── DEBUT DE L'IMAGE ──
        const float64 maintenant = NkChrono::Now().nanoseconds;
        if (image >= IMAGES_ECARTEES && (int)debuts.size() < INTERVALLES_MESURES + 1) {
            debuts.push_back(maintenant);
        }
        const float32 dt = Borner((float32)((maintenant - precedent) / 1.0e9), 0.f, PAS_DE_TEMPS_MAX);
        precedent = maintenant;
        ++image;
        if (imagesMax > 0 && image > imagesMax) {
            break;
        }

        evenements.PollEvents();
        if (!enMarche) {
            break;
        }
        if (titreAChanger) {
            titreAChanger = false;
            Titre(titre, sizeof(titre), ipd, mono);
            window.SetTitle(NkString(titre));
            logger.Info("[VR18] IPD = {0} mm", (int)std::lround(ipd * 1000.f));
        }

        // La souris : lue une fois, puis videe.
        tete.lacet += (float32)accumX * SENSIBILITE;
        // Souris vers le bas (dY > 0) : on regarde vers le bas.
        tete.tangage = Borner(tete.tangage - (float32)accumY * SENSIBILITE, -89.f / DEGRES_PAR_RADIAN,
                              89.f / DEGRES_PAR_RADIAN);
        accumX = 0;
        accumY = 0;

        // Les fleches : on marche a plat, et on reste dans l'atelier.
        const float32 avance = (fleches[0] ? 1.f : 0.f) - (fleches[1] ? 1.f : 0.f);
        const float32 cote = (fleches[3] ? 1.f : 0.f) - (fleches[2] ? 1.f : 0.f);
        const NkVec3f av = tete.Avant();
        const NkVec3f dr = tete.Droite();
        tete.position.x += (av.x * avance + dr.x * cote) * VITESSE * dt;
        tete.position.z += (av.z * avance + dr.z * cote) * VITESSE * dt;
        tete.position.x = Borner(tete.position.x, MARGE_MUR, atelier::LONGUEUR - MARGE_MUR);
        tete.position.z = Borner(tete.position.z, MARGE_MUR, atelier::LARGEUR - MARGE_MUR);

        // Les deux yeux, de part et d'autre de la tete, le long de sa droite.
        const float32 demiEcart = ipd * 0.5f;
        const NkVec3f positionGauche = {tete.position.x - dr.x * demiEcart, tete.position.y,
                                        tete.position.z - dr.z * demiEcart};
        const NkVec3f positionDroite = {tete.position.x + dr.x * demiEcart, tete.position.y,
                                        tete.position.z + dr.z * demiEcart};
        const NkVec3f regard = tete.Regard();

        if (!ecran->BeginFrame()) {
            continue;
        }

        if (mono) {
            // Le temoin : la tete elle-meme, dessinee plein cadre dans la fenetre.
            SoumettreAtelier(ecran->GetRender3D(), cubeSeul, blocs, tete.position, regard, avecPlafond,
                             (float32)largeur / (float32)hauteur);
            ecran->Present();
            ecran->EndFrame();
            continue;
        }

        NkICommandBuffer *cmd = ecran->GetCmd();

        DessinerOeil(oeilGauche, cmd, cubeGauche, blocs, positionGauche, regard, avecPlafond);
        DessinerOeil(oeilDroit, cmd, cubeDroit, blocs, positionDroite, regard, avecPlafond);

        // Les deux yeux copies dans la paire : l'oeil gauche en colonnes 0 a 637,
        // l'oeil droit en colonnes 642 a 1279 ; les 4 colonnes du milieu restent
        // noires. Le blit de l'ecran recopie ensuite la paire dans la fenetre.
        CopierOeil(cmd, oeilRhi[0], paireRhi, 0, 0, LARGEUR_OEIL - BANDE_MILIEU, retourner);
        CopierOeil(cmd, oeilRhi[1], paireRhi, BANDE_MILIEU, LARGEUR_OEIL + BANDE_MILIEU,
                   LARGEUR_OEIL - BANDE_MILIEU, retourner);

        ecran->Present();
        ecran->EndFrame();

        // Diagnostic : l'image posee dans la fenetre (la paire), relue a l'image
        // 20 (avant les images mesurees, qui commencent a la 31e).
        if (image == IMAGE_CAPTURE) {
            device->WaitIdle();
            capturesOk = paire->Capture("fenetre.png");
            teteCapture = tete;
            retourneeCapture = retourner;
            logger.Info("[VR18] capture de la fenetre : {0}", capturesOk ? "OK" : "ECHEC");
        }
    }

    // ── Les intervalles : mediane, maximum, moyenne, hors budget ──
    std::vector<double> intervalles;
    for (size_t i = 1; i < debuts.size(); ++i) {
        intervalles.push_back((debuts[i] - debuts[i - 1]) / 1.0e6);  // ns -> ms
    }
    if (sortie != nullptr) {
        std::fprintf(sortie, "api=%s\n", nomApi);
        std::fprintf(sortie, "affichage=%s\n", mono ? "un oeil (temoin)" : "deux yeux");
        std::fprintf(sortie, "fenetre=%ux%u\n", largeur, hauteur);
        if (!mono) {
            std::fprintf(sortie, "pose_yeux=copie + blit plein ecran\n");
            std::fprintf(sortie, "image_retournee=%s (a la capture), %s (a la fin)\n", retourneeCapture ? "oui" : "non",
                         retourner ? "oui" : "non");
            std::fprintf(sortie, "capture_fenetre=%s\n", capturesOk ? "fenetre.png" : "ECHEC");
            std::fprintf(sortie, "tete_capture=x %.2f y %.2f z %.2f m, lacet %.0f, tangage %.0f degres\n",
                         teteCapture.position.x, teteCapture.position.y, teteCapture.position.z,
                         teteCapture.lacet * DEGRES_PAR_RADIAN, teteCapture.tangage * DEGRES_PAR_RADIAN);
        }
        std::fprintf(sortie, "ambiance=%.2f\n", AMBIANCE);
        std::fprintf(sortie, "mode=%s\n", sansAttente ? "sans attente" : "ecran");
        std::fprintf(sortie, "ipd_mm=%.0f\n", ipd * 1000.f);
        std::fprintf(sortie, "intervalles=%d\n", (int)intervalles.size());
    }
    if (!intervalles.empty()) {
        double somme = 0.0;
        double maximum = 0.0;
        int hors90 = 0;
        int hors72 = 0;
        for (double t : intervalles) {
            somme += t;
            maximum = t > maximum ? t : maximum;
            hors90 += (t > 1000.0 / 90.0) ? 1 : 0;
            hors72 += (t > 1000.0 / 72.0) ? 1 : 0;
        }
        std::vector<double> tries = intervalles;
        std::sort(tries.begin(), tries.end());
        const size_t n = tries.size();
        const double mediane = (n % 2 == 1) ? tries[n / 2] : 0.5 * (tries[n / 2 - 1] + tries[n / 2]);
        if (sortie != nullptr) {
            std::fprintf(sortie, "mediane_ms=%.3f\n", mediane);
            std::fprintf(sortie, "max_ms=%.3f\n", maximum);
            std::fprintf(sortie, "moyenne_ms=%.3f\n", somme / (double)n);
            std::fprintf(sortie, "hors_budget_90hz=%d\n", hors90);
            std::fprintf(sortie, "hors_budget_72hz=%d\n", hors72);
        }
    }
    if (sortie != nullptr) {
        std::fclose(sortie);
    }

    // Le pointeur est toujours rendu avant de finir.
    window.ClipMouseToClient(false);
    window.CaptureMouse(false);
    window.ShowMouse(true);

    device->WaitIdle();
    if (!mono) {
        NkRenderer::Destroy(oeilGauche);
        NkRenderer::Destroy(oeilDroit);
        ecran->DestroyOffscreen(cibleGauche);
        ecran->DestroyOffscreen(cibleDroite);
        ecran->DestroyOffscreen(paire);
    }
    NkRenderer::Destroy(ecran);
    NkDeviceFactory::Destroy(device);
    window.Close();
    return cotesOk ? 0 : 6;
}
