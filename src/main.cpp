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
              << " <chemin_fichier> [CONSOLE|GRAPHIQUE] [maxIterations]" << std::endl;
}

// Convertit une chaîne en majuscules
static std::string enMajuscules(std::string texte) {
    std::transform(texte.begin(), texte.end(), texte.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return texte;
}

// Demande à l'utilisateur de choisir le mode dans la console
static ModeSimulation demanderModeConsole() {
    while (true) {
        std::cout << "Choisissez le mode d'execution :" << std::endl;
        std::cout << "  1 - CONSOLE" << std::endl;
        std::cout << "  2 - GRAPHIQUE" << std::endl;
        std::cout << "Votre choix (1/2) : ";

        std::string reponse;
        if (!std::getline(std::cin, reponse)) {
            return ModeSimulation::CONSOLE;
        }

        std::string choix = enMajuscules(reponse);
        if (choix == "1" || choix == "CONSOLE") {
            return ModeSimulation::CONSOLE;
        }
        if (choix == "2" || choix == "GRAPHIQUE") {
            return ModeSimulation::GRAPHIQUE;
        }

        std::cerr << "Choix invalide. Entrez 1 (CONSOLE) ou 2 (GRAPHIQUE)." << std::endl;
    }
}

// Demande le nombre maximal d'itérations en mode console (Entrée = 100 par défaut)
static int demanderMaxIterations() {
    while (true) {
        std::cout << "Nombre d'iterations (Entree pour 100) : ";
        std::string reponse;
        if (!std::getline(std::cin, reponse) || reponse.empty()) {
            return 100;
        }

        try {
            int valeur = std::stoi(reponse);
            if (valeur > 0) {
                return valeur;
            }
        } catch (const std::exception&) {
        }

        std::cerr << "Veuillez entrer un entier strictement positif." << std::endl;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        afficherUsage(argv[0]);
        return 1;
    }

    std::string cheminFichier = argv[1];
    ModeSimulation mode = ModeSimulation::CONSOLE;
    int maxIterations = 100;

    if (argc >= 3) {
        std::string modeArg = enMajuscules(argv[2]);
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
    } else {
        mode = demanderModeConsole();
        if (mode == ModeSimulation::CONSOLE) {
            maxIterations = demanderMaxIterations();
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
