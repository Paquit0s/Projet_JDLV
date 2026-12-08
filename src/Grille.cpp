#include "../include/Grille.hpp"

// Initialise la grille avec des cellules mortes par défaut
Grille::Grille(int largeur, int hauteur) {
    if (largeur > 0) {
        this->largeur = largeur;
    } else {
        this->largeur = 0;
    }

    if (hauteur > 0) {
        this->hauteur = hauteur;
    } else {
        this->hauteur = 0;
    }

    for (int y = 0; y < this->hauteur; ++y) {
        std::vector<Cellule> ligne;

        for (int x = 0; x < this->largeur; ++x) {
            ligne.push_back(Cellule());
        }

        cellules.push_back(ligne);
    }
}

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

    std::vector<std::vector<EtatCellule*>> prochainsEtats;
    for (int y = 0; y < hauteur; ++y) {
        std::vector<EtatCellule*> ligne;
        for (int x = 0; x < largeur; ++x) {
            ligne.push_back(nullptr);
        }
        prochainsEtats.push_back(ligne);
    }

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
