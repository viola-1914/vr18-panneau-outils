#!/usr/bin/env python3
# generer_modeles.py - VR-18, jalon 2 : ecrit les modeles simplifies des cinq
# outils dans src/assets/outils/*.obj (Wavefront OBJ, metres).
#
# Pourquoi un script : aucun modele 3D de ces outils n'existe, et l'equipe ne
# peut plus retourner dans l'atelier. Chaque outil est assemble de boites et de
# cylindres aux tailles de docs/PIECE.md (estimees d'apres photo). Changer une
# taille ici, relancer le script : le fichier .obj suit, et le programme relit
# la taille du modele au chargement (ligne "outils" de mesures_sortie.txt).
#
# Repere de chaque modele : l'outil est POSE A PLAT sur une table.
#   +X : sa longueur     +Y : son epaisseur (vers le haut)     +Z : sa largeur
#   origine : le centre de sa boite englobante.
#
# Lancement, depuis la racine du depot :  python tools/generer_modeles.py

import math
import os

SORTIE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "src", "assets", "outils")


class Modele:
    def __init__(self, nom):
        self.nom = nom
        self.v = []   # sommets
        self.n = []   # normales
        self.f = []   # faces : listes de (iv, in), 1-based

    def boite(self, x0, y0, z0, x1, y1, z1):
        """Boite alignee sur les axes, donnee par deux coins (faces anti-horaires vues de dehors)."""
        coins = [(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
                 (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1)]
        base = len(self.v)
        self.v += coins
        faces = [((0, 3, 2, 1), (0, 0, -1)), ((4, 5, 6, 7), (0, 0, 1)),
                 ((0, 4, 7, 3), (-1, 0, 0)), ((1, 2, 6, 5), (1, 0, 0)),
                 ((0, 1, 5, 4), (0, -1, 0)), ((3, 7, 6, 2), (0, 1, 0))]
        for idx, normale in faces:
            self.n.append(normale)
            ni = len(self.n)
            self.f.append([(base + i + 1, ni) for i in idx])

    def cylindre_x(self, x0, x1, cy, cz, r, segments=16):
        """Cylindre couche le long de X (manche, tube), de x0 a x1."""
        base = len(self.v)
        for x in (x0, x1):
            for s in range(segments):
                a = 2 * math.pi * s / segments
                self.v.append((x, cy + r * math.cos(a), cz + r * math.sin(a)))
        for s in range(segments):
            a = 2 * math.pi * (s + 0.5) / segments
            self.n.append((0, math.cos(a), math.sin(a)))
            ni = len(self.n)
            s2 = (s + 1) % segments
            # ordre anti-horaire vu de l'exterieur (face avant)
            self.f.append([(base + s + 1, ni), (base + s2 + 1, ni),
                           (base + segments + s2 + 1, ni), (base + segments + s + 1, ni)])
        for bout, nx in ((0, -1), (1, 1)):
            self.n.append((nx, 0, 0))
            ni = len(self.n)
            anneau = [(base + bout * segments + s + 1, ni) for s in range(segments)]
            self.f.append(anneau if nx > 0 else list(reversed(anneau)))

    def centrer(self):
        """Ramene le centre de la boite englobante a l'origine."""
        mini = [min(p[i] for p in self.v) for i in range(3)]
        maxi = [max(p[i] for p in self.v) for i in range(3)]
        c = [(mini[i] + maxi[i]) / 2 for i in range(3)]
        self.v = [tuple(p[i] - c[i] for i in range(3)) for p in self.v]
        return [maxi[i] - mini[i] for i in range(3)]

    def ecrire(self, dossier):
        taille = self.centrer()
        chemin = os.path.join(dossier, self.nom + ".obj")
        with open(chemin, "w", encoding="ascii", newline="\n") as f:
            f.write("# VR-18 : %s, modele simplifie genere par tools/generer_modeles.py\n" % self.nom)
            f.write("# taille (m) : longueur %.3f, epaisseur %.3f, largeur %.3f\n" % tuple(taille))
            f.write("o %s\n" % self.nom)
            for p in self.v:
                f.write("v %.5f %.5f %.5f\n" % p)
            for n in self.n:
                f.write("vn %.5f %.5f %.5f\n" % n)
            for face in self.f:
                f.write("f " + " ".join("%d//%d" % c for c in face) + "\n")
        return chemin, taille


def station_air_chaud():
    # Boitier 22 x 18 cm (estime) ; hauteur 10 cm SUPPOSEE ; facade avec un
    # petit afficheur en relief.
    m = Modele("station_air_chaud")
    m.boite(0, 0, 0, 0.22, 0.10, 0.18)
    m.boite(0.05, 0.06, 0.18, 0.12, 0.09, 0.185)   # afficheur, en facade
    return m


def fer_a_souder():
    # Manche 12 cm (estime), diametre 2 cm ; panne de 6 cm SUPPOSEE.
    m = Modele("fer_a_souder")
    m.cylindre_x(0.00, 0.12, 0.01, 0.01, 0.010)     # manche
    m.cylindre_x(0.12, 0.18, 0.01, 0.01, 0.0025)    # panne
    return m


def multimetre():
    # Etui 14 x 9 cm (estime) ; epaisseur 3,5 cm SUPPOSEE ; ecran en relief.
    m = Modele("multimetre")
    m.boite(0, 0, 0, 0.14, 0.035, 0.09)
    m.boite(0.08, 0.035, 0.015, 0.125, 0.038, 0.075)  # ecran
    return m


def colle_t7000():
    # Tube 17 cm bouchon compris (estime), 6 cm de large ; 2,5 cm d'epaisseur
    # SUPPOSEE ; bouchon de 3 cm.
    m = Modele("colle_t7000")
    m.boite(0, 0, 0, 0.14, 0.025, 0.06)              # tube aplati
    m.cylindre_x(0.14, 0.17, 0.0125, 0.03, 0.0125)   # bouchon
    return m


def metre_ruban():
    # Boitier 8 x 7 cm (estime) ; epaisseur 4 cm SUPPOSEE ; languette du ruban.
    m = Modele("metre_ruban")
    m.boite(0, 0, 0, 0.08, 0.04, 0.07)
    m.boite(0.08, 0.0, 0.025, 0.09, 0.004, 0.045)    # bout du ruban
    return m


if __name__ == "__main__":
    os.makedirs(SORTIE, exist_ok=True)
    for fabrique in (station_air_chaud, fer_a_souder, multimetre, colle_t7000, metre_ruban):
        chemin, taille = fabrique().ecrire(SORTIE)
        print("%-50s %.3f x %.3f x %.3f m" % (os.path.relpath(chemin), *taille))
