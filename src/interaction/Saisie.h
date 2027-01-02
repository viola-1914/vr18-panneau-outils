// Saisie.h — module src/interaction : saisir, poser, ranger un outil
// (VR-18, jalon 2).
//
// La saisie est celle du chapitre 9, exercice 7 : au moment ou la main se
// ferme, on retient l'ATTACHE = inverse(paume) * outil ; tant qu'elle reste
// fermee, outil = paume * attache. L'outil ne saute donc jamais dans la main :
// il garde exactement l'ecart qu'il avait. On saisit avec la PAUME (la pose
// qui tient), on designe de loin avec la VISEE (la pose qui pointe) :
// chapitre 9, exercice 8.
//
// L'aimantation, sans saut dans la main (le point dur du sujet) :
//   - tenu a moins de RAYON_AIMANT de SA silhouette, l'outil est tire vers
//     elle d'un poids qui part de 0 au bord de la zone (lisse, pas de marche) ;
//   - lache dans la zone, il glisse jusqu'a sa place EXACTE en quelques
//     centiemes de seconde (approche exponentielle), puis il est RANGE ;
//   - presente a une AUTRE silhouette, il n'est pas attire : il est refuse
//     (teinte rouge, vibration) et, lache, il revient d'ou on l'a pris.
//   - lache ailleurs, il descend se poser a plat sur le poste ou le sol.
//
// Semaine 5 : la piece se garde (src/piece/Sauvegarde.*). Saisie dit quand
// un outil s'est arrete (range, ou pose et immobile : ce sont les gestes a
// enregistrer), donne pour chaque outil sa derniere place STABLE (jamais une
// pose en plein vol), et sait remettre un outil a une place relue.
// Tous les mouvements passent par le pas de temps borne de la boucle
// (chapitre 13, exercice 4).
//
// Semaine 3 : un outil saisi DE LOIN (au rayon) vient dans la main. Au
// jalon 2, il gardait sa distance (l'attache exacte du chapitre 9), et il
// etait presque impossible de l'amener a 10 cm de sa silhouette. Maintenant,
// l'attache part de l'ecart exact (aucun saut a la saisie), puis glisse vers
// la paume en DUREE_ATTRACTION secondes, avec un depart et une arrivee doux
// (smoothstep) : l'outil vole vers la main sans saut, ni au depart ni a
// l'arrivee.

#pragma once

#include "../piece/Outils.h"

namespace interaction {

using atelier::NOMBRE_OUTILS;

static const float32 RAYON_PAUME = 0.15f;    // saisie a la main (chap. 9, exo 7)
static const float32 PORTEE_VISEE = 1.50f;   // saisie de loin, au rayon de visee
static const float32 RAYON_AIMANT = 0.10f;   // zone d'aimantation d'une silhouette
static const float32 POIDS_AIMANT_MAX = 0.6f;
static const float32 TAU_RANGEMENT = 0.06f;  // secondes : glisse vers la place
static const float32 TAU_RETOUR = 0.10f;     // secondes : retour, ou pose a plat
static const float32 DUREE_ATTRACTION = 0.30f; // secondes : l'outil saisi de loin vient dans la main
static const float32 DEVANT_PAUME = 0.05f;   // metres : ou l'outil se tient, devant la paume

enum class Etat { LIBRE, TENU, VERS_SA_PLACE, RANGE, RETOUR, DESCEND };

struct EntreesMain {
    float32 dt = 0.f;               // deja borne par la boucle
    bool paumeValide = false;
    xr::NkXrPose paume;             // monde
    bool viseeValide = false;
    NkVec3f origineVisee;           // monde
    NkVec3f directionVisee;         // monde, normee
    bool fermee = false;            // le bouton de saisie est tenu
};

// Ce qui s'est passe pendant cette image (indice d'outil, ou -1).
struct Evenements {
    int pris = -1;
    int range = -1;
    int refuse = -1;       // vient d'etre presente a une mauvaise silhouette
    int pose = -1;         // lache hors de toute silhouette
    int arrete = -1;       // semaine 5 : pose ou revenu, il ne bouge plus (hors silhouette)
};

class Saisie {
   public:
    Saisie();

    // Remet les cinq outils a leur place de depart, sur le poste.
    void Reinitialiser();

    // Semaine 5 : remet un outil a une place relue dans le fichier de la
    // piece, immobile (range sur sa silhouette, ou libre ailleurs).
    void Restaurer(int i, const xr::NkXrPose &pose, bool range);

    // Semaine 5 : la derniere place stable de l'outil, celle a enregistrer.
    // Tenu : la ou on l'a pris ; en mouvement : la ou il va s'arreter.
    void PlaceStable(int i, xr::NkXrPose &pose, bool &range) const;

    Evenements MettreAJour(const EntreesMain &main);

    const xr::NkXrPose &Pose(int i) const { return mPose[i]; }
    Etat EtatDe(int i) const { return mEtat[i]; }
    int Tenu() const { return mTenu; }
    // Pendant la saisie : la silhouette dont l'outil tenu est le plus pres
    // (dans la zone), -1 sinon ; et si c'est la mauvaise.
    int SilhouetteProche() const { return mSilhouetteProche; }
    bool Refuse() const { return mRefuse; }
    // Outil vise par le rayon (pour le surligner), -1 sinon.
    int Vise() const { return mVise; }
    // L'outil tenu vient-il encore vers la main (saisi de loin) ?
    bool Attire() const { return mAttire; }

    // Inventaire de fin de journee : les outils qui ne sont pas a leur place.
    // Ecrit leurs indices dans manquants (taille NOMBRE_OUTILS), rend leur
    // nombre.
    int Inventaire(int *manquants) const;

   private:
    int Candidat(const EntreesMain &main) const;
    void Lacher(Evenements &ev);
    void Animer(int i, float32 dt);

    xr::NkXrPose mPose[NOMBRE_OUTILS];
    xr::NkXrPose mCible[NOMBRE_OUTILS];
    Etat mEtat[NOMBRE_OUTILS];
    bool mCibleEstSaPlace[NOMBRE_OUTILS];

    int mTenu = -1;
    xr::NkXrPose mAttache;
    xr::NkXrPose mAttacheDepart;  // l'ecart exact au moment de la saisie
    xr::NkXrPose mAttacheCible;   // dans la main : devant la paume, meme orientation
    bool mAttire = false;
    float32 mProgres = 0.f;       // de 0 a 1 pendant DUREE_ATTRACTION
    xr::NkXrPose mAvantSaisie;
    bool mAvantSaisieRange = false;
    int mSilhouetteProche = -1;
    bool mRefuse = false;
    int mVise = -1;
    bool mFermeeAvant = false;
};

// Petits outils de pose, partages avec le deplacement.
NkQuatf MelangerRotations(const NkQuatf &a, const NkQuatf &b, float32 t);
xr::NkXrPose MelangerPoses(const xr::NkXrPose &a, const xr::NkXrPose &b, float32 t);

}  // namespace interaction
