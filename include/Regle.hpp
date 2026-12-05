#pragma once

#include "EtatCellule.hpp"

// Classe abstraite pour les règles de transition des cellules
class Regle {
    public : 
        virtual ~Regle() = default;
        virtual EtatCellule* prochainEtat(EtatCellule* etat, int nbVoisinsVivants) const = 0;
};

// Règle de transition pour le jeu de la vie de Conway
class RegleConway : public Regle {
    public:
        RegleConway() = default;
        EtatCellule* prochainEtat(EtatCellule* etat, int nbVoisinsVivants) const override;
};