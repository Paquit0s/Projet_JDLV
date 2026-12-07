#include "../include/Grille.hpp"

// Initialise la grille avec des cellules mortes par défaut
Grille::Grille(int largeur, int hauteur)
    : cellules(hauteur > 0 ? hauteur : 0, std::vector<Cellule>(largeur > 0 ? largeur : 0)),
      largeur(largeur > 0 ? largeur : 0),
      hauteur(hauteur > 0 ? hauteur : 0) {}

// Retourne la largeur de la grille
int Grille::getLargeur() const {
    return largeur;
}

// Retourne la hauteur de la grille
int Grille::getHauteur() const {
    return hauteur;
}

// Retourne la cellule demandée (ou une cellule morte si hors bornes)
Cellule Grille::getCellule(int x, int y) const {
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur) {
        return Cellule();
    }
    return cellules[y][x];
}

// Met à jour la cellule aux coordonnées (x, y) si elles sont dans les bornes
void Grille::setCellule(int x, int y, Cellule cellule) {
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur) {
        return;
    }
    cellules[y][x] = cellule;
}

// Compte les cellules vivantes parmi les 8 voisines adjacentes dans les bornes de la grille
int Grille::compterVoisinsVivants(int x, int y) const {
    int voisins = 0;

    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }

            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur) {
                if (cellules[ny][nx].estVivante()) {
                    ++voisins;
                }
            }
        }
    }

    return voisins;
}

// Calcule tous les nouveaux états avant de les appliquer pour éviter d'altérer les calculs en cours
bool Grille::mettreAJour(Regle* regle) {
    if (regle == nullptr) {
        return false;
    }

    std::vector<std::vector<EtatCellule*>> prochainsEtats(
        hauteur,
        std::vector<EtatCellule*>(largeur, nullptr)
    );

    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            int nbVoisins = compterVoisinsVivants(x, y);
            prochainsEtats[y][x] = regle->prochainEtat(cellules[y][x].getEtat(), nbVoisins);
        }
    }

    bool aChange = false;
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            bool etaitVivante = cellules[y][x].estVivante();
            cellules[y][x].setEtat(prochainsEtats[y][x]);
            if (cellules[y][x].estVivante() != etaitVivante) {
                aChange = true;
            }
        }
    }

    return aChange;
}

// Compare les dimensions et l'état vivant/mort de chaque cellule
bool Grille::sontEgales(const Grille& autre) const {
    if (largeur != autre.largeur || hauteur != autre.hauteur) {
        return false;
    }

    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            if (cellules[y][x].estVivante() != autre.cellules[y][x].estVivante()) {
                return false;
            }
        }
    }

    return true;
}
