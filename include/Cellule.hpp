#pragma once

#include "EtatCellule.hpp"

// Représente une cellule de la grille avec son état actuel
class Cellule {
private:
    EtatCellule* etat;

public:
    // Crée une cellule morte par défaut
    Cellule();

    // Crée une cellule avec un état donné
    Cellule(EtatCellule* etat);

    // Copie une cellule en créant un nouvel état indépendant
    Cellule(const Cellule& autre);

    // Remplace l'état de la cellule par une copie de celui d'une autre cellule
    Cellule& operator=(const Cellule& autre);

    // Libère la mémoire de l'état à la destruction de la cellule
    ~Cellule();

    // Indique si la cellule est vivante
    bool estVivante() const;

    // Retourne l'état actuel de la cellule
    EtatCellule* getEtat() const;

    // Change l'état de la cellule et libère l'ancien
    void setEtat(EtatCellule* nouvelEtat);
};
