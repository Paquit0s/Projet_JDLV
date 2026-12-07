#include "../include/GraphiqueSFML.hpp"

#include <algorithm>

#if SFML_VERSION_MAJOR >= 3
#include <optional>
#endif

// Initialise la fenêtre SFML et prépare les formes graphiques
GraphiqueSFML::GraphiqueSFML(Grille& grille, unsigned int largeur, unsigned int hauteur)
#if SFML_VERSION_MAJOR >= 3
    : fenetre(sf::VideoMode({largeur, hauteur}), "Jeu de la Vie"),
#else
    : fenetre(sf::VideoMode(largeur, hauteur), "Jeu de la Vie"),
#endif
      tailleCellule(10.0f) {
    float tailleX = (grille.getLargeur() > 0)
                        ? static_cast<float>(largeur) / static_cast<float>(grille.getLargeur())
                        : 10.0f;
    float tailleY = (grille.getHauteur() > 0)
                        ? static_cast<float>(hauteur) / static_cast<float>(grille.getHauteur())
                        : 10.0f;

    tailleCellule = std::max(1.0f, std::min(tailleX, tailleY));

    float coteCellule = std::max(1.0f, tailleCellule - 1.0f);
    celluleVivante.setSize(sf::Vector2f(coteCellule, coteCellule));
    celluleVivante.setFillColor(sf::Color::White);

    ligneGrille.setFillColor(sf::Color(50, 50, 50));
}

// Dessine les lignes verticales et horizontales du quadrillage
void GraphiqueSFML::dessinerGrille(Grille& grille) {
    int largeurGrille = grille.getLargeur();
    int hauteurGrille = grille.getHauteur();
    float largeurTotale = static_cast<float>(largeurGrille) * tailleCellule;
    float hauteurTotale = static_cast<float>(hauteurGrille) * tailleCellule;

    ligneGrille.setSize(sf::Vector2f(1.0f, hauteurTotale));
    for (int x = 0; x <= largeurGrille; ++x) {
        ligneGrille.setPosition(sf::Vector2f(static_cast<float>(x) * tailleCellule, 0.0f));
        fenetre.draw(ligneGrille);
    }

    ligneGrille.setSize(sf::Vector2f(largeurTotale, 1.0f));
    for (int y = 0; y <= hauteurGrille; ++y) {
        ligneGrille.setPosition(sf::Vector2f(0.0f, static_cast<float>(y) * tailleCellule));
        fenetre.draw(ligneGrille);
    }
}

// Dessine chaque cellule vivante à sa position dans la grille
void GraphiqueSFML::dessinerCellules(Grille& grille) {
    int largeurGrille = grille.getLargeur();
    int hauteurGrille = grille.getHauteur();

    for (int y = 0; y < hauteurGrille; ++y) {
        for (int x = 0; x < largeurGrille; ++x) {
            if (grille.getCellule(x, y).estVivante()) {
                celluleVivante.setPosition(
                    sf::Vector2f(static_cast<float>(x) * tailleCellule,
                                 static_cast<float>(y) * tailleCellule));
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
    constexpr float PAS_VITESSE = 0.05f;
    constexpr float VITESSE_MIN = 0.02f;
    constexpr float VITESSE_MAX = 2.0f;

#if SFML_VERSION_MAJOR >= 3
    while (const std::optional<sf::Event> event = fenetre.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            fenetre.close();
        } else if (const auto* touche = event->getIf<sf::Event::KeyPressed>()) {
            if (touche->code == sf::Keyboard::Key::Escape) {
                fenetre.close();
            } else if (touche->code == sf::Keyboard::Key::Up ||
                       touche->code == sf::Keyboard::Key::Add) {
                vitesse = std::max(VITESSE_MIN, vitesse - PAS_VITESSE);
            } else if (touche->code == sf::Keyboard::Key::Down ||
                       touche->code == sf::Keyboard::Key::Subtract) {
                vitesse = std::min(VITESSE_MAX, vitesse + PAS_VITESSE);
            }
        }
    }
#else
    sf::Event event;
    while (fenetre.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            fenetre.close();
        } else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                fenetre.close();
            } else if (event.key.code == sf::Keyboard::Up ||
                       event.key.code == sf::Keyboard::Add) {
                vitesse = std::max(VITESSE_MIN, vitesse - PAS_VITESSE);
            } else if (event.key.code == sf::Keyboard::Down ||
                       event.key.code == sf::Keyboard::Subtract) {
                vitesse = std::min(VITESSE_MAX, vitesse + PAS_VITESSE);
            }
        }
    }
#endif

    return vitesse;
}

// Indique si la fenêtre est ouverte
bool GraphiqueSFML::estOuverte() const {
    return fenetre.isOpen();
}
