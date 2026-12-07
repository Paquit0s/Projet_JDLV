#include "../include/Regle.hpp"

// Calcule le prochain état d'une cellule selon les règles de Conway
EtatCellule* RegleConway::prochainEtat(EtatCellule* etat, int nbVoisinsVivants) const {
    bool vivante = (etat != nullptr && etat->estVivante()); //nullptr indique un pointeur vide soit une cellule motre

    // Une cellule vivante survie si elle a 2 ou 3 voisines vivantes sinon elle meurt
    if (vivante && (nbVoisinsVivants == 2 || nbVoisinsVivants == 3)) {
        return new EtatVivant();
    }
    // Une cellule née si elle est morte avec exactement 3 voisines vivantes
    else if (!vivante && nbVoisinsVivants == 3) {
        return new EtatVivant();
    }
    // La cellule meurt ou reste morte
    else {
        return new EtatMort();
    }
}
