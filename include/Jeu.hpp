#pragma once

#include <string>

#include "ModeSimulation.hpp"

class Grille;
class Regle;
class Fichier;
class GraphiqueSFML;

// Orchestre la simulation : charge la grille, la fait évoluer et l'envoie vers les fichiers ou la fenêtre
class Jeu {
private:
    Grille* grille;
    Regle* regle;               // Non possédée : libérée par celui qui l'a créée
    ModeSimulation mode;
    Fichier* fichier;
    GraphiqueSFML* graphique;   // Créée uniquement en mode graphique
    int maxIterations;
    float vitesseSimulation;    // Durée entre deux itérations, en millisecondes

public:
    // Charge la grille depuis le fichier donné
    Jeu(std::string cheminFichier, Regle* regle, ModeSimulation mode, int maxIterations = 100);

    // Libère la grille, le fichier et la fenêtre (pas la règle)
    ~Jeu();

    // Interdit la copie : deux Jeu libéreraient les mêmes pointeurs
    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    // Lance la simulation jusqu'à maxIterations ou jusqu'à ce que la grille n'évolue plus
    void lancer();
};
