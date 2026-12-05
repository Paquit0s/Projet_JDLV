#pragma once

// Représente l'état possible d'une cellule (vivante ou morte)
class EtatCellule {
    public:
        virtual ~EtatCellule() = default;

        // Indique si la cellule est vivante
        virtual bool estVivante() const = 0;
};

// État d'une cellule vivante
class EtatVivant : public EtatCellule {
    public:
        bool estVivante() const override;
};

// État d'une cellule morte
class EtatMort : public EtatCellule {
    public:
        bool estVivante() const override;
};
