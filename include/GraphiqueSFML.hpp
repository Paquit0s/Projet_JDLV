#pragma once

#include <SFML/Graphics.hpp>

class Grille;

// Affiche la grille dans une fenêtre SFML (aucune logique de jeu ici)
class GraphiqueSFML {
private:
    sf::RenderWindow fenetre;
    float tailleCellule;
    sf::RectangleShape ligneGrille;
    sf::RectangleShape celluleVivante;

    // Dessine les lignes verticales et horizontales de la grille
    void dessinerGrille(Grille& grille);

    // Dessine uniquement les cellules vivantes
    void dessinerCellules(Grille& grille);

public:
    // Crée la fenêtre (largeur x hauteur en pixels) et calcule la taille d'une cellule pour que la grille y tienne
    GraphiqueSFML(Grille& grille, unsigned int largeur, unsigned int hauteur);

    // Efface la fenêtre, dessine la grille et ses cellules vivantes, puis affiche le tout
    void afficher(Grille& grille);

    // Traite les événements : ferme la fenêtre, flèche haut = plus rapide, flèche bas = plus lent.
    // Prend la durée actuelle entre deux itérations (en millisecondes) et retourne la nouvelle durée.
    float gererEvenements(float vitesse);

    // Indique si la fenêtre est toujours ouverte
    bool estOuverte() const;
};
