#include "../include/EtatCellule.hpp"

// Une cellule vivante retourne vrai
bool EtatVivant::estVivante() const {
    return true;
}

// Une cellule morte retourne faux
bool EtatMort::estVivante() const {
    return false;
}
