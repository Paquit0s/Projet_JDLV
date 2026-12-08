#include "../include/GraphiqueSFML.hpp"

#include <algorithm>
#include <optional>

// Initialise la fenêtre SFML et prépare les formes graphiques
GraphiqueSFML::GraphiqueSFML(Grille& grille, unsigned int largeur, unsigned int hauteur)
    : fenetre(sf::VideoMode({largeur, hauteur}), "Jeu de la Vie"), tailleCellule(10.0f) {
    float tailleX = (grille.getLargeur() > 0) ? static_cast<float>(largeur) / grille.getLargeur() : 10.0f;
    float tailleY = (grille.getHauteur() > 0) ? static_cast<float>(hauteur) / grille.getHauteur() : 10.0f;

    tailleCellule = std::max(1.0f, std::min(tailleX, tailleY));

    float cote = std::max(1.0f, tailleCellule - 1.0f);
    celluleVivante.setSize(sf::Vector2f(cote, cote));
    celluleVivante.setFillColor(sf::Color::White);
    ligneGrille.setFillColor(sf::Color(50, 50, 50));
}

// Dessine les lignes verticales et horizontales du quadrillage
void GraphiqueSFML::dessinerGrille(Grille& grille) {
    float largTotale = grille.getLargeur() * tailleCellule;
    float hautTotale = grille.getHauteur() * tailleCellule;

    ligneGrille.setSize(sf::Vector2f(1.0f, hautTotale));
    for (int x = 0; x <= grille.getLargeur(); ++x) {
        ligneGrille.setPosition(sf::Vector2f(x * tailleCellule, 0.0f));
        fenetre.draw(ligneGrille);
    }

    ligneGrille.setSize(sf::Vector2f(largTotale, 1.0f));
    for (int y = 0; y <= grille.getHauteur(); ++y) {
        ligneGrille.setPosition(sf::Vector2f(0.0f, y * tailleCellule));
        fenetre.draw(ligneGrille);
    }
}

// Dessine chaque cellule vivante à sa position dans la grille
void GraphiqueSFML::dessinerCellules(Grille& grille) {
    for (int y = 0; y < grille.getHauteur(); ++y) {
        for (int x = 0; x < grille.getLargeur(); ++x) {
            if (grille.getCellule(x, y).estVivante()) {
                celluleVivante.setPosition(sf::Vector2f(x * tailleCellule, y * tailleCellule));
                fenetre.draw(celluleVivante);
            }
        }
    }
}

// Met à jour le rendu complet de la fenêtre
void GraphiqueSFML::afficher(Grille& grille) {
    fenetre.clear(sf::Color::Black);
    dessinerGrille(grille);
    dessinerCellules(grille);
    fenetre.display();
}

// Gère la fermeture de la fenêtre et l'ajustement de la durée entre deux itérations
float GraphiqueSFML::gererEvenements(float vitesse) {
    while (const std::optional<sf::Event> event = fenetre.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const auto* touche = event->getIf<sf::Event::KeyPressed>()) {
            if (touche->code == sf::Keyboard::Key::Escape) {
                fenetre.close();
            } else if (touche->code == sf::Keyboard::Key::Up || touche->code == sf::Keyboard::Key::Add) {
                vitesse = std::max(0.02f, vitesse - 0.05f);
            } else if (touche->code == sf::Keyboard::Key::Down || touche->code == sf::Keyboard::Key::Subtract) {
                vitesse = std::min(2.0f, vitesse + 0.05f);
            }
        }
    }
    return vitesse;
}

// Indique si la fenêtre est ouverte
bool GraphiqueSFML::estOuverte() const {
    return fenetre.isOpen();
}
