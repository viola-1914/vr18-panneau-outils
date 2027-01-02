// Saisie.cpp — module src/interaction : saisir, poser, ranger un outil.

#include "Saisie.h"

#include "NKMath/NkFunctions.h"

namespace interaction {

using atelier::BoiteMonde;
using atelier::Outil;
using atelier::PoseDepart;
using atelier::PoseRangee;
using atelier::PoseSurSupport;

NkQuatf MelangerRotations(const NkQuatf &a, const NkQuatf &b, float32 t) {
    // Le plus court chemin : q et -q sont la meme rotation.
    NkQuatf c = b;
    if (a.Dot(b) < 0.f) {
        c = NkQuatf(-b.x, -b.y, -b.z, -b.w);
    }
    return a.NLerp(c, t);
}

xr::NkXrPose MelangerPoses(const xr::NkXrPose &a, const xr::NkXrPose &b, float32 t) {
    xr::NkXrPose p;
    p.position = a.position + (b.position - a.position) * t;
    p.orientation = MelangerRotations(a.orientation, b.orientation, t);
    return p;
}

namespace {

float32 Lisse(float32 x) {  // smoothstep sur [0, 1]
    x = math::NkClamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

// Distance d'un point a une boite (0 si dedans).
float32 DistanceBoite(const NkAABB &b, const NkVec3f &p) {
    const float32 dx = math::NkMax(math::NkMax(b.min.x - p.x, 0.f), p.x - b.max.x);
    const float32 dy = math::NkMax(math::NkMax(b.min.y - p.y, 0.f), p.y - b.max.y);
    const float32 dz = math::NkMax(math::NkMax(b.min.z - p.z, 0.f), p.z - b.max.z);
    return math::NkSqrt(dx * dx + dy * dy + dz * dz);
}

// Rayon contre boite (methode des tranches). Rend la distance d'entree, ou
// une valeur negative si le rayon manque la boite.
float32 RayonBoite(const NkAABB &b, const NkVec3f &o, const NkVec3f &d) {
    float32 tMin = 0.f;
    float32 tMax = 1e30f;
    const float32 orig[3] = {o.x, o.y, o.z};
    const float32 dir[3] = {d.x, d.y, d.z};
    const float32 bmin[3] = {b.min.x, b.min.y, b.min.z};
    const float32 bmax[3] = {b.max.x, b.max.y, b.max.z};
    for (int a = 0; a < 3; ++a) {
        if (math::NkAbs(dir[a]) < 1e-8f) {
            if (orig[a] < bmin[a] || orig[a] > bmax[a]) {
                return -1.f;
            }
            continue;
        }
        float32 t1 = (bmin[a] - orig[a]) / dir[a];
        float32 t2 = (bmax[a] - orig[a]) / dir[a];
        if (t1 > t2) {
            const float32 t = t1;
            t1 = t2;
            t2 = t;
        }
        tMin = math::NkMax(tMin, t1);
        tMax = math::NkMin(tMax, t2);
        if (tMin > tMax) {
            return -1.f;
        }
    }
    return tMin;
}

bool Arrive(const xr::NkXrPose &a, const xr::NkXrPose &b) {
    const NkVec3f d = b.position - a.position;
    const float32 cosDemi = math::NkAbs(a.orientation.Dot(b.orientation));
    return d.LenSq() < 1e-6f && cosDemi > 0.99999f;  // 1 mm et ~0,5 degre
}

}  // namespace

Saisie::Saisie() {
    Reinitialiser();
}

void Saisie::Reinitialiser() {
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        mPose[i] = PoseDepart(i);
        mCible[i] = mPose[i];
        mEtat[i] = Etat::LIBRE;
        mCibleEstSaPlace[i] = false;
    }
    mTenu = -1;
    mSilhouetteProche = -1;
    mRefuse = false;
    mVise = -1;
    mFermeeAvant = false;
    mAttire = false;
}

void Saisie::Restaurer(int i, const xr::NkXrPose &pose, bool range) {
    if (i < 0 || i >= NOMBRE_OUTILS || i == mTenu) {
        return;
    }
    mPose[i] = pose;
    mCible[i] = pose;
    mEtat[i] = range ? Etat::RANGE : Etat::LIBRE;
    mCibleEstSaPlace[i] = range;
}

void Saisie::PlaceStable(int i, xr::NkXrPose &pose, bool &range) const {
    switch (mEtat[i]) {
        case Etat::TENU:
            pose = mAvantSaisie;  // il n'est pas encore pose ailleurs
            range = mAvantSaisieRange;
            break;
        case Etat::VERS_SA_PLACE:
        case Etat::RETOUR:
        case Etat::DESCEND:
            pose = mCible[i];  // la ou il va s'arreter
            range = mCibleEstSaPlace[i];
            break;
        case Etat::RANGE:
        case Etat::LIBRE:
            pose = mPose[i];
            range = (mEtat[i] == Etat::RANGE);
            break;
    }
}

int Saisie::Candidat(const EntreesMain &main) const {
    // D'abord a la main : l'outil le plus proche de la paume, a 15 cm au plus.
    int meilleur = -1;
    float32 meilleureDistance = RAYON_PAUME;
    if (main.paumeValide) {
        for (int i = 0; i < NOMBRE_OUTILS; ++i) {
            const float32 d = DistanceBoite(BoiteMonde(i, mPose[i]), main.paume.position);
            if (d <= meilleureDistance) {
                meilleureDistance = d;
                meilleur = i;
            }
        }
    }
    if (meilleur >= 0 || !main.viseeValide) {
        return meilleur;
    }
    // Sinon de loin : le premier outil que touche le rayon de visee.
    float32 plusPres = PORTEE_VISEE;
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        const float32 t = RayonBoite(BoiteMonde(i, mPose[i]), main.origineVisee, main.directionVisee);
        if (t >= 0.f && t <= plusPres) {
            plusPres = t;
            meilleur = i;
        }
    }
    return meilleur;
}

void Saisie::Lacher(Evenements &ev) {
    const int i = mTenu;
    mTenu = -1;
    mAttire = false;
    if (mSilhouetteProche == i) {
        // Dans SA zone : il glisse a sa place exacte.
        mEtat[i] = Etat::VERS_SA_PLACE;
        mCible[i] = PoseRangee(i);
        mCibleEstSaPlace[i] = true;
    } else if (mRefuse) {
        // Devant une autre silhouette : il revient d'ou on l'a pris.
        mEtat[i] = Etat::RETOUR;
        mCible[i] = mAvantSaisie;
        mCibleEstSaPlace[i] = mAvantSaisieRange;
    } else {
        // Ailleurs : il se pose a plat sur ce qu'il y a dessous.
        mEtat[i] = Etat::DESCEND;
        mCible[i] = PoseSurSupport(i, mPose[i]);
        mCibleEstSaPlace[i] = false;
        ev.pose = i;
    }
    mSilhouetteProche = -1;
    mRefuse = false;
}

void Saisie::Animer(int i, float32 dt) {
    const float32 tau = (mEtat[i] == Etat::VERS_SA_PLACE) ? TAU_RANGEMENT : TAU_RETOUR;
    // Approche exponentielle : la meme part du chemin restant a chaque
    // instant, quel que soit le nombre d'images par seconde.
    const float32 k = 1.f - math::NkExp(-dt / tau);
    mPose[i] = MelangerPoses(mPose[i], mCible[i], k);
    if (Arrive(mPose[i], mCible[i])) {
        mPose[i] = mCible[i];  // la place EXACTE, au dernier millimetre
        mEtat[i] = mCibleEstSaPlace[i] ? Etat::RANGE : Etat::LIBRE;
    }
}

Evenements Saisie::MettreAJour(const EntreesMain &main) {
    Evenements ev;
    const bool vientDeFermer = main.fermee && !mFermeeAvant;
    const bool vientDOuvrir = !main.fermee && mFermeeAvant;
    mFermeeAvant = main.fermee;

    mVise = (mTenu < 0) ? Candidat(main) : -1;

    if (vientDeFermer && mTenu < 0 && mVise >= 0 && main.paumeValide) {
        const int i = mVise;
        mTenu = i;
        // L'attache : l'outil reste exactement ou il est par rapport a la main.
        mAttache = main.paume.Inverted() * mPose[i];
        // Saisi de loin : l'outil viendra dans la main, en gardant son
        // orientation par rapport a elle.
        const float32 ecart = DistanceBoite(BoiteMonde(i, mPose[i]), main.paume.position);
        mAttire = ecart > RAYON_PAUME;
        mAttacheDepart = mAttache;
        mAttacheCible = mAttache;
        mAttacheCible.position = NkVec3f(0.f, 0.f, -DEVANT_PAUME);
        mProgres = 0.f;
        // On se souvient d'ou il vient, pour le refus.
        mAvantSaisieRange = (mEtat[i] == Etat::RANGE) || (mEtat[i] == Etat::VERS_SA_PLACE) ||
                            (mEtat[i] == Etat::RETOUR && mCibleEstSaPlace[i]);
        mAvantSaisie = (mEtat[i] == Etat::LIBRE || mEtat[i] == Etat::RANGE) ? mPose[i] : mCible[i];
        mEtat[i] = Etat::TENU;
        mVise = -1;
        ev.pris = i;
    }

    if (mTenu >= 0) {
        const int i = mTenu;
        if (mAttire) {
            mProgres = math::NkMin(mProgres + main.dt / DUREE_ATTRACTION, 1.f);
            mAttache = MelangerPoses(mAttacheDepart, mAttacheCible, Lisse(mProgres));
            if (mProgres >= 1.f) {
                mAttache = mAttacheCible;
                mAttire = false;
            }
        }
        if (main.paumeValide) {
            const xr::NkXrPose dansLaMain = main.paume * mAttache;
            // La silhouette la plus proche, dans sa zone.
            int proche = -1;
            float32 dProche = RAYON_AIMANT;
            for (int j = 0; j < NOMBRE_OUTILS; ++j) {
                const float32 d = (PoseRangee(j).position - dansLaMain.position).Len();
                if (d < dProche) {
                    dProche = d;
                    proche = j;
                }
            }
            const bool refuse = (proche >= 0 && proche != i);
            if (refuse && !(mRefuse && mSilhouetteProche == proche)) {
                ev.refuse = i;
            }
            mSilhouetteProche = proche;
            mRefuse = refuse;
            if (proche == i) {
                // Poids nul au bord de la zone, qui monte doucement vers le
                // centre : l'outil n'a jamais de saut, il est seulement tire.
                const float32 w = POIDS_AIMANT_MAX * Lisse(1.f - dProche / RAYON_AIMANT);
                mPose[i] = MelangerPoses(dansLaMain, PoseRangee(i), w);
            } else {
                mPose[i] = dansLaMain;
            }
        }
        if (vientDOuvrir || !main.paumeValide) {
            Lacher(ev);  // RANGE seulement a l'arrivee, dans la boucle ci-dessous
        }
    }

    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        if (mEtat[i] == Etat::VERS_SA_PLACE || mEtat[i] == Etat::RETOUR || mEtat[i] == Etat::DESCEND) {
            const Etat avant = mEtat[i];
            Animer(i, main.dt);
            if (avant != Etat::RANGE && mEtat[i] == Etat::RANGE) {
                ev.range = i;
            } else if (mEtat[i] == Etat::LIBRE) {
                ev.arrete = i;  // semaine 5 : pose (ou revenu) et immobile
            }
        }
    }
    return ev;
}

int Saisie::Inventaire(int *manquants) const {
    int n = 0;
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        if (mEtat[i] != Etat::RANGE) {
            manquants[n++] = i;
        }
    }
    return n;
}

}  // namespace interaction
