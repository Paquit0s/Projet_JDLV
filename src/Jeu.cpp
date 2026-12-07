#include "Jeu.hpp"

#include <chrono>
#include <iostream>
#include <thread>

#include "Fichier.hpp"
#include "GraphiqueSFML.hpp"
#include "Grille.hpp"
#include "Regle.hpp"

namespace {
    // Taille de la fenêtre graphique (en pixels)
    const unsigned int LARGEUR_FENETRE = 800;
    const unsigned int HAUTEUR_FENETRE = 800;

    // Durée par défaut entre deux itérations (en millisecondes)
    const float VITESSE_PAR_DEFAUT = 100.0f;

    // Durée d'une tranche d'attente : la fenêtre reste réactive pendant l'attente
    const int TRANCHE_ATTENTE_MS = 10;

    // Attend `vitesse` millisecondes par petites tranches en traitant les événements de la fenêtre.
    // La vitesse peut être modifiée au clavier pendant l'attente.
    void attendre(GraphiqueSFML& graphique, float& vitesse) {
        float ecoule = 0.0f;
        while (graphique.estOuverte() && ecoule < vitesse) {
            vitesse = graphique.gererEvenements(vitesse);
            std::this_thread::sleep_for(std::chrono::milliseconds(TRANCHE_ATTENTE_MS));
            ecoule += TRANCHE_ATTENTE_MS;
        }
    }
}

Jeu::Jeu(std::string cheminFichier, Regle* regle, ModeSimulation mode, int maxIterations)
    : grille(nullptr),
      regle(regle),
      mode(mode),
      fichier(new Fichier(cheminFichier)),
      graphique(nullptr),
      maxIterations(maxIterations),
      vitesseSimulation(VITESSE_PAR_DEFAUT) {
    // Renvoie nullptr si le fichier ne peut pas être ouvert : vérifié dans lancer()
    grille = fichier->chargerGrille();
}

Jeu::~Jeu() {
    delete grille;
    delete fichier;
    delete graphique;
}

void Jeu::lancer() {
    if (grille == nullptr) {
        std::cerr << "Erreur : aucune grille chargée, simulation annulée." << std::endl;
        return;
    }
    if (regle == nullptr) {
        std::cerr << "Erreur : aucune règle fournie, simulation annulée." << std::endl;
        return;
    }

    if (mode == ModeSimulation::CONSOLE) {
        // Sauvegarde de l'état initial puis de chaque itération jusqu'à maxIterations ou grille figée
        fichier->sauvegarderGrille(*grille, 0);
        for (int iteration = 1; iteration <= maxIterations; ++iteration) {
            if (!grille->mettreAJour(regle)) {
                break;
            }
            fichier->sauvegarderGrille(*grille, iteration);
        }
    } else {
        delete graphique;  // Au cas où lancer() serait appelée plusieurs fois
        graphique = new GraphiqueSFML(*grille, LARGEUR_FENETRE, HAUTEUR_FENETRE);

        bool evolue = true;
        int iteration = 0;
        // Tant que la fenêtre est ouverte : on affiche, on attend, puis on fait évoluer la grille.
        // Une fois la grille figée ou maxIterations atteint, la dernière grille reste affichée
        // jusqu'à ce que l'utilisateur ferme la fenêtre.
        while (graphique->estOuverte()) {
            graphique->afficher(*grille);
            attendre(*graphique, vitesseSimulation);

            if (graphique->estOuverte() && evolue && iteration < maxIterations) {
                evolue = grille->mettreAJour(regle);
                ++iteration;
            }
        }
    }
}
