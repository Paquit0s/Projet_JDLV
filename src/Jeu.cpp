#include "../include/Jeu.hpp"

#include <chrono>
#include <iostream>
#include <thread>

// Initialise le jeu et charge la grille initiale depuis le fichier
Jeu::Jeu(std::string cheminFichier, Regle* regle, ModeSimulation mode, int maxIterations)
    : grille(nullptr),
      regle(regle),
      mode(mode),
      fichier(new Fichier(cheminFichier)),
      graphique(nullptr),
      maxIterations(maxIterations),
      vitesseSimulation(0.2f) {
    grille = fichier->chargerGrille();
}

// Libère la mémoire des objets possédés par Jeu
Jeu::~Jeu() {
    delete grille;
    delete fichier;
    delete graphique;
}

// Exécute la simulation en mode console ou graphique
void Jeu::lancer() {
    if (grille == nullptr || regle == nullptr) {
        std::cerr << "Erreur : impossible de lancer la simulation (grille ou regle invalide)." << std::endl;
        return;
    }

    if (mode == ModeSimulation::CONSOLE) {
        fichier->sauvegarderGrille(*grille, 0);

        for (int iteration = 1; iteration <= maxIterations; ++iteration) {
            if (!grille->mettreAJour(regle)) {
                std::cout << "Grille figee a l'iteration " << iteration << "." << std::endl;
                break;
            }
            fichier->sauvegarderGrille(*grille, iteration);
        }

        std::cout << "Simulation console terminee." << std::endl;
    } else {
        delete graphique;
        graphique = new GraphiqueSFML(*grille, 800, 600);

        bool grilleEvolue = true;
        auto dernierPas = std::chrono::steady_clock::now();

        graphique->afficher(*grille);

        while (graphique->estOuverte() && grilleEvolue) {
            vitesseSimulation = graphique->gererEvenements(vitesseSimulation);
            if (!graphique->estOuverte()) {
                break;
            }

            auto maintenant = std::chrono::steady_clock::now();
            float ecoule = std::chrono::duration<float>(maintenant - dernierPas).count();

            if (ecoule >= vitesseSimulation) {
                grilleEvolue = grille->mettreAJour(regle);
                graphique->afficher(*grille);
                dernierPas = maintenant;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}
