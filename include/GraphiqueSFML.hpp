#pragma once

#include "Grille.hpp"

#include <SFML/Graphics.hpp>

// Gère l'affichage graphique SFML de la grille et les événements utilisateur
class GraphiqueSFML {
private:
    sf::RenderWindow fenetre;
    float tailleCellule;
    sf::RectangleShape ligneGrille;
    sf::RectangleShape celluleVivante;

    // Dessine le quadrillage de la grille dans la fenêtre
    void dessinerGrille(Grille& grille);

    // Dessine toutes les cellules vivantes de la grille
    void dessinerCellules(Grille& grille);

public:
    // Initialise la fenêtre SFML et calcule la taille des cellules selon la grille
    GraphiqueSFML(Grille& grille, unsigned int largeur = 800, unsigned int hauteur = 600);

    // Efface la fenêtre, dessine la grille et les cellules puis met à jour l'affichage
    void afficher(Grille& grille);

    // Traite les événements SFML (fermeture et réglage de la vitesse au clavier)
    float gererEvenements(float vitesse);

    // Indique si la fenêtre graphique est toujours ouverte
    bool estOuverte() const;
};
