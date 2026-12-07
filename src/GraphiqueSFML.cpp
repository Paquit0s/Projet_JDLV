#include "GraphiqueSFML.hpp"

#include <algorithm>
#include <cmath>

#include "Cellule.hpp"
#include "Grille.hpp"

namespace {
    // Bornes et pas de réglage de la durée entre deux itérations (en millisecondes)
    const float VITESSE_MIN = 10.0f;
    const float VITESSE_MAX = 2000.0f;
    const float PAS_VITESSE = 20.0f;

    // Épaisseur des lignes de la grille (en pixels)
    const float EPAISSEUR_LIGNE = 1.0f;

    // Taille minimale d'une cellule : 1 pixel de ligne + au moins 1 pixel de cellule
    const float TAILLE_CELLULE_MIN = EPAISSEUR_LIGNE + 1.0f;
}

GraphiqueSFML::GraphiqueSFML(Grille& grille, unsigned int largeur, unsigned int hauteur)
    : fenetre(sf::VideoMode(largeur, hauteur), "Jeu de la Vie") {
    // On réserve la place de la dernière ligne (bord droit / bas) pour qu'elle reste dans la fenêtre
    float tailleLargeur = (static_cast<float>(largeur) - EPAISSEUR_LIGNE) / std::max(1, grille.getLargeur());
    float tailleHauteur = (static_cast<float>(hauteur) - EPAISSEUR_LIGNE) / std::max(1, grille.getHauteur());
    // Taille entière : toutes les lignes tombent sur des pixels entiers et ont la même épaisseur
    tailleCellule = std::floor(std::min(tailleLargeur, tailleHauteur));
    // Évite une taille de cellule nulle ou négative pour les très grandes grilles
    tailleCellule = std::max(TAILLE_CELLULE_MIN, tailleCellule);

    ligneGrille.setFillColor(sf::Color(60, 60, 60));
    celluleVivante.setFillColor(sf::Color::White);
    // La cellule laisse la place à la ligne de grille qui la précède
    celluleVivante.setSize(sf::Vector2f(tailleCellule - EPAISSEUR_LIGNE, tailleCellule - EPAISSEUR_LIGNE));
}

void GraphiqueSFML::dessinerGrille(Grille& grille) {
    float largeurTotale = grille.getLargeur() * tailleCellule;
    float hauteurTotale = grille.getHauteur() * tailleCellule;

    // Lignes verticales
    ligneGrille.setSize(sf::Vector2f(EPAISSEUR_LIGNE, hauteurTotale));
    for (int x = 0; x <= grille.getLargeur(); ++x) {
        ligneGrille.setPosition(x * tailleCellule, 0.0f);
        fenetre.draw(ligneGrille);
    }

    // Lignes horizontales
    ligneGrille.setSize(sf::Vector2f(largeurTotale, EPAISSEUR_LIGNE));
    for (int y = 0; y <= grille.getHauteur(); ++y) {
        ligneGrille.setPosition(0.0f, y * tailleCellule);
        fenetre.draw(ligneGrille);
    }
}

void GraphiqueSFML::dessinerCellules(Grille& grille) {
    for (int x = 0; x < grille.getLargeur(); ++x) {
        for (int y = 0; y < grille.getHauteur(); ++y) {
            if (grille.getCellule(x, y).estVivante()) {
                celluleVivante.setPosition(x * tailleCellule + EPAISSEUR_LIGNE,
                                           y * tailleCellule + EPAISSEUR_LIGNE);
                fenetre.draw(celluleVivante);
            }
        }
    }
}

void GraphiqueSFML::afficher(Grille& grille) {
    fenetre.clear(sf::Color::Black);
    dessinerGrille(grille);
    dessinerCellules(grille);
    fenetre.display();
}

float GraphiqueSFML::gererEvenements(float vitesse) {
    sf::Event evenement;
    while (fenetre.pollEvent(evenement)) {
        if (evenement.type == sf::Event::Closed) {
            fenetre.close();
        } else if (evenement.type == sf::Event::KeyPressed) {
            // Moins de temps entre deux itérations = simulation plus rapide
            if (evenement.key.code == sf::Keyboard::Up) {
                vitesse = std::max(VITESSE_MIN, vitesse - PAS_VITESSE);
            } else if (evenement.key.code == sf::Keyboard::Down) {
                vitesse = std::min(VITESSE_MAX, vitesse + PAS_VITESSE);
            }
        }
    }
    return vitesse;
}

bool GraphiqueSFML::estOuverte() const {
    return fenetre.isOpen();
}
