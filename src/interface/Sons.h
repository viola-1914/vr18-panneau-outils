// Sons.h — module src/interface : les sons places dans l'atelier (VR-18,
// jalon 3), avec NKAudio.
//
// Trois sons, tous fabriques par le programme (aucun fichier, rien a
// declarer) et tous PLACES : on les entend de l'endroit d'ou ils viennent.
//   - le refus : un bourdonnement grave et court, joue a la silhouette ou
//     l'outil a ete presente (le son « au panneau » du sujet) ;
//   - le rangement : un tintement aigu, joue a la place de l'outil range ;
//   - le souffle de la station a air chaud : un bruit doux, en boucle, qui
//     part de la station et la suit quand on la deplace. C'est lui qui montre
//     le mieux le son place : en tournant la tete, il passe d'une oreille a
//     l'autre (chapitre 14, exercices 6 et 7).
//
// L'auditeur est la tete : sa position, son avant ET son haut sont remis a
// jour a chaque image (exercice 7 : sans le haut, gauche et droite
// s'inversent quand on penche la tete). L'attenuation est la loi inverse,
// avec une distance minimale de 30 cm (exercice 9).
//
// Si le son ne demarre pas (pas de carte son), l'application continue sans
// lui, et mesures_sortie.txt le dit.

#pragma once

#include "NKMath/NkMat.h"

namespace ihm {

using namespace nkentseu;
using math::NkVec3f;

// Les reglages, en dehors du code qui les utilise (voir DECISIONS.md, S3).
static const float32 SON_DISTANCE_MIN = 0.3f;  // metres : en deca, volume plein
static const float32 SON_DISTANCE_MAX = 8.f;   // au-dela, plus de baisse
static const float32 VOLUME_REFUS = 0.9f;
static const float32 VOLUME_RANGE = 0.6f;
static const float32 VOLUME_SOUFFLE = 0.12f;

// Le gain de la loi inverse, pour le test hors moteur et la ligne de mesure :
// min / (min + chute * (d - min)), avec chute = 1 ; 1 en deca de min.
float32 GainInverse(float32 distance);

class Sons {
   public:
    // Demarre NKAudio et fabrique les trois sons. Ecrit une ligne de compte
    // rendu dans rapport. Rend false si le son est indisponible.
    bool Demarrer(char *rapport, unsigned tailleRapport);
    void Arreter();
    bool Actif() const { return mActif; }

    // La tete : position, avant et haut, dans le repere du monde.
    void Ecouteur(const NkVec3f &position, const NkVec3f &avant, const NkVec3f &haut);

    void Refus(const NkVec3f &ou);
    void Range(const NkVec3f &ou);
    // Le souffle de la station, place ou elle est (a appeler a chaque image).
    void Souffle(const NkVec3f &ou);

    int Joues() const { return mJoues; }

   private:
    void Jouer(int quel, const NkVec3f &ou, float32 volume);

    bool mActif = false;
    int mJoues = 0;
    unsigned mSouffle = 0;  // la voix du souffle (0 : pas encore lancee)
};

}  // namespace ihm
