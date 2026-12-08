#include "../include/Jeu.hpp"
#include "../include/ModeSimulation.hpp"
#include "../include/Regle.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage : " << argv[0]
                  << " <chemin_fichier> [CONSOLE|GRAPHIQUE] [maxIterations]" << std::endl;
        return 1;
    }

    std::string cheminFichier = argv[1];
    ModeSimulation mode = ModeSimulation::CONSOLE;
    int maxIterations = 100;

    if (argc >= 3) {
        std::string modeArg = argv[2];
        if (modeArg == "CONSOLE" || modeArg == "console") {
            mode = ModeSimulation::CONSOLE;
        } else if (modeArg == "GRAPHIQUE" || modeArg == "graphique") {
            mode = ModeSimulation::GRAPHIQUE;
        } else {
            std::cerr << "Erreur : mode invalide (CONSOLE ou GRAPHIQUE attendu)." << std::endl;
            return 1;
        }

        if (argc >= 4) {
            maxIterations = std::atoi(argv[3]);
            if (maxIterations <= 0) {
                std::cerr << "Erreur : maxIterations doit etre strictement positif." << std::endl;
                return 1;
            }
        }
    } else {
        std::string choix;
        while (true) {
            std::cout << "Mode (1 - CONSOLE, 2 - GRAPHIQUE) : ";
            if (!std::getline(std::cin, choix) || choix == "1" || choix == "CONSOLE" || choix == "console") {
                mode = ModeSimulation::CONSOLE;
                break;
            }
            if (choix == "2" || choix == "GRAPHIQUE" || choix == "graphique") {
                mode = ModeSimulation::GRAPHIQUE;
                break;
            }
            std::cerr << "Choix invalide." << std::endl;
        }

        if (mode == ModeSimulation::CONSOLE) {
            std::cout << "Nombre d'iterations (Entree pour 100) : ";
            std::string rep;
            if (std::getline(std::cin, rep) && !rep.empty()) {
                int val = std::atoi(rep.c_str());
                if (val > 0) {
                    maxIterations = val;
                }
            }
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
