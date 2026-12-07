#include "../include/Cellule.hpp"

// Par défaut, une cellule commence morte
Cellule::Cellule() : etat(new EtatMort()) {}

// Si aucun état n'est fourni, la cellule commence morte
Cellule::Cellule(EtatCellule* etat) {
    if (etat != nullptr) {
        this->etat = etat;
    } else {
        this->etat = new EtatMort();
    }
}

// Crée un nouvel état identique pour éviter de partager le même pointeur
Cellule::Cellule(const Cellule& autre) {
    if (autre.estVivante()) {
        etat = new EtatVivant();
    } else {
        etat = new EtatMort();
    }
}

// Copie l'état d'une autre cellule après avoir libéré l'ancien
Cellule& Cellule::operator=(const Cellule& autre) {
    if (this == &autre) {
        return *this;
    }

    delete etat;
    if (autre.estVivante()) {
        etat = new EtatVivant();
    } else {
        etat = new EtatMort();
    }

    return *this;
}

// Libère la mémoire de l'état
Cellule::~Cellule() {
    delete etat;
}

// Vérifie si la cellule est vivante
bool Cellule::estVivante() const {
    return etat != nullptr && etat->estVivante();
}

// Retourne le pointeur vers l'état actuel
EtatCellule* Cellule::getEtat() const {
    return etat;
}

// Remplace l'état actuel par un nouvel état
void Cellule::setEtat(EtatCellule* nouvelEtat) {
    if (etat == nouvelEtat) {
        return;
    }

    delete etat;
    if (nouvelEtat != nullptr) {
        etat = nouvelEtat;
    } else {
        etat = new EtatMort();
    }
}
