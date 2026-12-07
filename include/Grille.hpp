#pragma once

#include "Cellule.hpp"
#include "Regle.hpp"

#include <vector>

// Représente la grille 2D du Jeu de la Vie
class Grille {
private:
    std::vector<std::vector<Cellule>> cellules;
    int largeur;
    int hauteur;

public:
    // Crée une grille de dimensions données remplie de cellules mortes
    Grille(int largeur, int hauteur);

    // Retourne la largeur de la grille (nombre de colonnes)
    int getLargeur() const;

    // Retourne la hauteur de la grille (nombre de lignes)
    int getHauteur() const;

    // Retourne la cellule aux coordonnées (x, y)
    Cellule getCellule(int x, int y) const;

    // Remplace la cellule aux coordonnées (x, y)
    void setCellule(int x, int y, Cellule cellule);

    // Compte le nombre de cellules voisines vivantes autour de (x, y)
    int compterVoisinsVivants(int x, int y) const;

    // Met à jour la grille selon la règle donnée ; retourne true si au moins une cellule a changé
    bool mettreAJour(Regle* regle);

    // Vérifie si deux grilles ont les mêmes dimensions et les mêmes états de cellules
    bool sontEgales(const Grille& autre) const;
};
