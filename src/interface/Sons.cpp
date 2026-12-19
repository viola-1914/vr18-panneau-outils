// Sons.cpp — module src/interface : les sons places, avec NKAudio.

#include "Sons.h"

#include "NKAudio/NkAudio.h"

#include <cstdio>

namespace ihm {

namespace {

using namespace nkentseu::audio;

enum { SON_REFUS = 0, SON_RANGE = 1, SON_SOUFFLE = 2, NOMBRE_SONS = 3 };
AudioSample gSons[NOMBRE_SONS];

VoiceParams Place(const NkVec3f &ou, float32 volume) {
    VoiceParams p;
    p.volume = volume;
    p.source3d.positional = true;
    p.source3d.position[0] = ou.x;
    p.source3d.position[1] = ou.y;
    p.source3d.position[2] = ou.z;
    p.source3d.minDistance = SON_DISTANCE_MIN;
    p.source3d.maxDistance = SON_DISTANCE_MAX;
    p.source3d.rolloffFactor = 1.f;
    p.source3d.attenuationModel = AttenuationModel::INVERSE;
    p.source3d.useDoppler = false;  // rien ne bouge assez vite pour l'entendre
    return p;
}

}  // namespace

float32 GainInverse(float32 distance) {
    if (distance <= SON_DISTANCE_MIN) {
        return 1.f;
    }
    if (distance >= SON_DISTANCE_MAX) {
        distance = SON_DISTANCE_MAX;
    }
    return SON_DISTANCE_MIN / (SON_DISTANCE_MIN + (distance - SON_DISTANCE_MIN));
}

bool Sons::Demarrer(char *rapport, unsigned tailleRapport) {
    AudioEngineConfig cfg;
    cfg.enableDoppler = false;
    AudioEngine &moteur = AudioEngine::Instance();
    if (!moteur.IsInitialized() && !moteur.Initialize(cfg)) {
        std::snprintf(rapport, tailleRapport, "son : indisponible (NKAudio n'a pas demarre)");
        mActif = false;
        return false;
    }
    // Le refus : 160 Hz en dents de scie, 0,25 s. Le rangement : 1320 Hz pur,
    // 0,12 s. Le souffle : 2 s de bruit rose, joue en boucle.
    gSons[SON_REFUS] = AudioGenerator::GenerateTone(160.f, 0.25f, WaveformType::SAWTOOTH);
    gSons[SON_RANGE] = AudioGenerator::GenerateTone(1320.f, 0.12f, WaveformType::SINE);
    gSons[SON_SOUFFLE] = AudioGenerator::GenerateNoise(2.f, WaveformType::NOISE_PINK);
    int prets = 0;
    for (int i = 0; i < NOMBRE_SONS; ++i) {
        prets += gSons[i].IsValid() ? 1 : 0;
    }
    mActif = (prets == NOMBRE_SONS);
    std::snprintf(rapport, tailleRapport, "son : %s, %d Hz, %d/%d sons fabriques%s", moteur.GetBackendName(),
                  (int)moteur.GetSampleRate(), prets, NOMBRE_SONS, mActif ? "" : " (son coupe)");
    return mActif;
}

void Sons::Arreter() {
    AudioEngine &moteur = AudioEngine::Instance();
    if (moteur.IsInitialized()) {
        moteur.StopAll();
        moteur.Shutdown();
    }
    for (int i = 0; i < NOMBRE_SONS; ++i) {
        if (gSons[i].IsValid()) {
            AudioLoader::Free(gSons[i]);
        }
    }
    mActif = false;
}

void Sons::Ecouteur(const NkVec3f &position, const NkVec3f &avant, const NkVec3f &haut) {
    if (!mActif) {
        return;
    }
    AudioEngine &moteur = AudioEngine::Instance();
    moteur.SetListenerPosition(position.x, position.y, position.z);
    moteur.SetListenerOrientation(avant.x, avant.y, avant.z, haut.x, haut.y, haut.z);
}

void Sons::Jouer(int quel, const NkVec3f &ou, float32 volume) {
    if (!mActif) {
        return;
    }
    const AudioHandle h = AudioEngine::Instance().Play(gSons[quel], Place(ou, volume));
    mJoues += h.IsValid() ? 1 : 0;
}

void Sons::Refus(const NkVec3f &ou) {
    Jouer(SON_REFUS, ou, VOLUME_REFUS);
}

void Sons::Range(const NkVec3f &ou) {
    Jouer(SON_RANGE, ou, VOLUME_RANGE);
}

void Sons::Souffle(const NkVec3f &ou) {
    if (!mActif) {
        return;
    }
    AudioEngine &moteur = AudioEngine::Instance();
    AudioHandle h;
    h.id = mSouffle;
    if (!h.IsValid() || !moteur.IsPlaying(h)) {
        VoiceParams p = Place(ou, VOLUME_SOUFFLE);
        p.looping = true;
        p.fadeInTime = 1.f;
        h = moteur.Play(gSons[SON_SOUFFLE], p);
        mSouffle = h.id;
        mJoues += h.IsValid() ? 1 : 0;
        return;
    }
    moteur.SetSourcePosition(h, ou.x, ou.y, ou.z);
}

}  // namespace ihm
