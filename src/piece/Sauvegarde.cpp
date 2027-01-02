// Sauvegarde.cpp — module src/piece : ecrire et relire la piece sur le disque.

#include "Sauvegarde.h"

#include "NKFileSystem/NkDirectory.h"
#include "NKFileSystem/NkFile.h"
#include "NKFileSystem/NkPath.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace atelier {

namespace {

// Les identifiants stables, dans l'ordre de OUTILS (Outils.cpp) : le nom du
// fichier .obj de chaque outil. Ils ne changent jamais, meme si l'ordre des
// outils change un jour.
const char *const IDENTIFIANTS[NOMBRE_OUTILS] = {
    "station_air_chaud", "fer_a_souder", "multimetre", "colle_t7000", "metre_ruban",
};

const int LIGNES_MAX = 64;

char gChemin[512] = "";
char gCheminSecours[520] = "";

BornesPiece Bornes() {
    return BornesPiece{0.f, LONGUEUR, 0.f, HAUTEUR, 0.f, LARGEUR};
}

bool LireFichier(const char *chemin, ResultatChargement &r, EtatOutil etat[NOMBRE_OUTILS],
                 bool repris[NOMBRE_OUTILS]) {
    NkFile fichier;
    if (!fichier.Open(chemin, NkFileMode::NK_READ)) {
        return false;
    }
    const NkVector<NkString> lignes = fichier.ReadLines();
    fichier.Close();

    const char *texte[LIGNES_MAX];
    int n = 0;
    for (usize i = 0; i < lignes.Size() && n < LIGNES_MAX; ++i) {
        texte[n++] = lignes[i].CStr();
    }
    OutilDansFichier lus[NOMBRE_OUTILS];
    r.bilan = LireTextePiece(texte, n, IDENTIFIANTS, NOMBRE_OUTILS, Bornes(), lus);
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        if (r.bilan.verdict != VerdictFichier::LU || !lus[i].present) {
            continue;
        }
        repris[i] = true;
        etat[i].range = lus[i].range;
        etat[i].pose.position = NkVec3f(lus[i].p[0], lus[i].p[1], lus[i].p[2]);
        etat[i].pose.orientation = NkQuatf(lus[i].q[0], lus[i].q[1], lus[i].q[2], lus[i].q[3]);
    }
    return true;
}

}  // namespace

const char *IdentifiantOutil(int i) {
    return IDENTIFIANTS[i];
}

const char *CheminPiece() {
    if (gChemin[0] != '\0') {
        return gChemin;
    }
    const char *env = std::getenv("VR18_PIECE");
    if (env != nullptr && env[0] != '\0') {
        std::snprintf(gChemin, sizeof(gChemin), "%s", env);
    } else {
        const NkPath donnees = NkDirectory::GetAppDataDirectory();
        if (!donnees.ToString().Empty()) {
            const NkPath dossier = donnees / "PanneauOutils";
            if (!NkDirectory::Exists(dossier)) {
                NkDirectory::CreateRecursive(dossier);
            }
            if (NkDirectory::Exists(dossier)) {
                const NkPath fichier = dossier / "piece.txt";
                std::snprintf(gChemin, sizeof(gChemin), "%s", fichier.CStr());
            }
        }
        if (gChemin[0] == '\0') {
            // Le systeme ne donne pas de dossier de donnees : en dernier recours,
            // le dossier de lancement (le compte rendu le dit).
            std::snprintf(gChemin, sizeof(gChemin), "piece.txt");
        }
    }
    std::snprintf(gCheminSecours, sizeof(gCheminSecours), "%s.tmp", gChemin);
    return gChemin;
}

bool SauverPiece(const EtatOutil etat[NOMBRE_OUTILS]) {
    OutilDansFichier outils[NOMBRE_OUTILS];
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        outils[i].present = true;
        outils[i].range = etat[i].range;
        outils[i].p[0] = etat[i].pose.position.x;
        outils[i].p[1] = etat[i].pose.position.y;
        outils[i].p[2] = etat[i].pose.position.z;
        outils[i].q[0] = etat[i].pose.orientation.x;
        outils[i].q[1] = etat[i].pose.orientation.y;
        outils[i].q[2] = etat[i].pose.orientation.z;
        outils[i].q[3] = etat[i].pose.orientation.w;
    }
    char texte[2048];
    if (EcrireTextePiece(outils, IDENTIFIANTS, NOMBRE_OUTILS, texte, (int)sizeof(texte)) < 0) {
        return false;
    }
    const char *chemin = CheminPiece();
    // D'abord le .tmp, complet ; puis il prend la place de l'ancien fichier.
    if (!NkFile::WriteAllText(gCheminSecours, texte)) {
        return NkFile::WriteAllText(chemin, texte);
    }
    if (NkFile::Exists(chemin)) {
        NkFile::Delete(chemin);
    }
    if (NkFile::Move(gCheminSecours, chemin)) {
        return true;
    }
    // Le renommage a echoue : on ecrit directement (le .tmp reste, lisible).
    return NkFile::WriteAllText(chemin, texte);
}

ResultatChargement ChargerPiece(EtatOutil etat[NOMBRE_OUTILS], bool repris[NOMBRE_OUTILS]) {
    ResultatChargement r;
    for (int i = 0; i < NOMBRE_OUTILS; ++i) {
        repris[i] = false;
    }
    const char *chemin = CheminPiece();
    if (NkFile::Exists(chemin)) {
        r.trouve = LireFichier(chemin, r, etat, repris);
    } else if (NkFile::Exists(gCheminSecours)) {
        // Arrete entre l'effacement et le renommage : le .tmp est complet.
        r.trouve = LireFichier(gCheminSecours, r, etat, repris);
        r.secours = r.trouve;
    }
    return r;
}

void DecrireChargement(const ResultatChargement &r, char *texte, usize taille) {
    if (!r.trouve) {
        std::snprintf(texte, taille, "piece_chargement=aucun fichier, piece par defaut (%s)", CheminPiece());
        return;
    }
    if (r.bilan.verdict != VerdictFichier::LU) {
        std::snprintf(texte, taille, "piece_chargement=%s, piece par defaut (%s)", NomVerdict(r.bilan.verdict),
                      CheminPiece());
        return;
    }
    std::snprintf(texte, taille, "piece_chargement=lu%s, %d repris, %d ignore(s)%s%s%s, %d corrige(s) (%s)",
                  r.secours ? " (depuis le .tmp)" : "", r.bilan.charges, r.bilan.ignores,
                  r.bilan.detail[0] != '\0' ? " [" : "", r.bilan.detail, r.bilan.detail[0] != '\0' ? "]" : "",
                  r.bilan.corriges, CheminPiece());
}

}  // namespace atelier
