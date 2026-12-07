#pragma once

#include "Fichier.hpp"
#include "GraphiqueSFML.hpp"
#include "Grille.hpp"
#include "ModeSimulation.hpp"
#include "Regle.hpp"

#include <string>

// Orchestre la simulation du Jeu de la Vie en mode console ou graphique
class Jeu {
private:
    Grille* grille;
    Regle* regle;
    ModeSimulation mode;
    Fichier* fichier;
    GraphiqueSFML* graphique;
    int maxIterations;
    float vitesseSimulation;

public:
    // Initialise la partie en chargeant la grille depuis le fichier d'entrée
    Jeu(std::string cheminFichier, Regle* regle, ModeSimulation mode, int maxIterations = 100);

    // Libère les ressources allouées par Jeu (grille, fichier et interface graphique)
    ~Jeu();

    // Lance la simulation dans le mode choisi
    void lancer();
};
