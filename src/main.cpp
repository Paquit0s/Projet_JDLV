#include "../include/Jeu.hpp"
#include "../include/ModeSimulation.hpp"
#include "../include/Regle.hpp"

#include <algorithm>
#include <cctype>
#include <exception>
#include <iostream>
#include <string>

// Affiche la syntaxe d'utilisation du programme
static void afficherUsage(const char* programme) {
    std::cerr << "Usage : " << programme
              << " <chemin_fichier> <CONSOLE|GRAPHIQUE> [maxIterations]" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        afficherUsage(argv[0]);
        return 1;
    }

    std::string cheminFichier = argv[1];
    std::string modeArg = argv[2];
    std::transform(modeArg.begin(), modeArg.end(), modeArg.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

    ModeSimulation mode;
    if (modeArg == "CONSOLE") {
        mode = ModeSimulation::CONSOLE;
    } else if (modeArg == "GRAPHIQUE") {
        mode = ModeSimulation::GRAPHIQUE;
    } else {
        std::cerr << "Erreur : mode invalide '" << argv[2]
                  << "' (attendu : CONSOLE ou GRAPHIQUE)." << std::endl;
        afficherUsage(argv[0]);
        return 1;
    }

    int maxIterations = 100;
    if (argc >= 4) {
        try {
            maxIterations = std::stoi(argv[3]);
        } catch (const std::exception&) {
            std::cerr << "Erreur : maxIterations doit etre un entier positif." << std::endl;
            return 1;
        }

        if (maxIterations <= 0) {
            std::cerr << "Erreur : maxIterations doit etre strictement positif." << std::endl;
            return 1;
        }
    }

    Regle* regle = new RegleConway();
    {
        Jeu jeu(cheminFichier, regle, mode, maxIterations);
        jeu.lancer();
    }
    delete regle;

    return 0;
}
