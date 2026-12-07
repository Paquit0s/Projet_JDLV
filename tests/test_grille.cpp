#include "../include/Cellule.hpp"
#include "../include/EtatCellule.hpp"
#include "../include/Fichier.hpp"
#include "../include/Grille.hpp"
#include "../include/Regle.hpp"

#include <iostream>
#include <string>
#include <vector>

// Construit une grille à partir d'une matrice de 0 (mort) et 1 (vivant)
static Grille* creerGrilleDepuisMatrice(const std::vector<std::vector<int>>& matrice) {
    int hauteur = static_cast<int>(matrice.size());
    int largeur = hauteur > 0 ? static_cast<int>(matrice[0].size()) : 0;

    Grille* grille = new Grille(largeur, hauteur);
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            if (matrice[y][x] == 1) {
                grille->setCellule(x, y, Cellule(new EtatVivant()));
            } else {
                grille->setCellule(x, y, Cellule(new EtatMort()));
            }
        }
    }
    return grille;
}

// Fonction de test unitaire exigée par le cahier des charges :
// exécute nbIterations mises à jour sur depart et compare avec attendue
bool testerGrille(Grille* depart, Grille* attendue, Regle* regle, int nbIterations) {
    if (depart == nullptr || attendue == nullptr || regle == nullptr) {
        return false;
    }

    for (int i = 0; i < nbIterations; ++i) {
        depart->mettreAJour(regle);
    }

    return depart->sontEgales(*attendue);
}

// Affiche le résultat d'un test et met à jour le compteur d'échecs
static void verifierTest(const std::string& nom, bool resultat, int& echecs) {
    if (resultat) {
        std::cout << "[OK] " << nom << std::endl;
    } else {
        std::cerr << "[ECHEC] " << nom << std::endl;
        ++echecs;
    }
}

int main() {
    int echecs = 0;
    Regle* regle = new RegleConway();

    // Test 1a : Planeur (data/grille_initiale.txt) après 1 itération
    {
        Fichier fichier("data/grille_initiale.txt");
        Grille* depart = fichier.chargerGrille();
        Grille* attendue = creerGrilleDepuisMatrice({
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
            {0, 0, 1, 1, 0, 0, 0, 0, 0, 0},
            {0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
        });

        verifierTest("Planeur apres 1 iteration", testerGrille(depart, attendue, regle, 1), echecs);

        delete depart;
        delete attendue;
    }

    // Test 1b : Planeur (data/grille_initiale.txt) après 4 itérations (translation +1, +1)
    {
        Fichier fichier("data/grille_initiale.txt");
        Grille* depart = fichier.chargerGrille();
        Grille* attendue = creerGrilleDepuisMatrice({
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
            {0, 0, 1, 1, 1, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
        });

        verifierTest("Planeur apres 4 iterations", testerGrille(depart, attendue, regle, 4), echecs);

        delete depart;
        delete attendue;
    }

    // Test 2 : Bloc 2x2 figé (ne change pas au fil des itérations)
    {
        std::vector<std::vector<int>> matriceBloc = {
            {0, 0, 0, 0},
            {0, 1, 1, 0},
            {0, 1, 1, 0},
            {0, 0, 0, 0}
        };
        Grille* depart = creerGrilleDepuisMatrice(matriceBloc);
        Grille* attendue = creerGrilleDepuisMatrice(matriceBloc);

        bool aChange = depart->mettreAJour(regle);
        bool resteEgal = testerGrille(depart, attendue, regle, 4);
        verifierTest("Bloc 2x2 fige (etat stable)", !aChange && resteEgal, echecs);

        delete depart;
        delete attendue;
    }

    // Test 3 : Oscillateur blinker (période 2)
    {
        std::vector<std::vector<int>> horizontal = {
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0},
            {0, 1, 1, 1, 0},
            {0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0}
        };
        std::vector<std::vector<int>> vertical = {
            {0, 0, 0, 0, 0},
            {0, 0, 1, 0, 0},
            {0, 0, 1, 0, 0},
            {0, 0, 1, 0, 0},
            {0, 0, 0, 0, 0}
        };

        Grille* depart1 = creerGrilleDepuisMatrice(horizontal);
        Grille* attendue1 = creerGrilleDepuisMatrice(vertical);
        verifierTest("Blinker apres 1 iteration (vertical)", testerGrille(depart1, attendue1, regle, 1), echecs);
        delete depart1;
        delete attendue1;

        Grille* depart2 = creerGrilleDepuisMatrice(horizontal);
        Grille* attendue2 = creerGrilleDepuisMatrice(horizontal);
        verifierTest("Blinker apres 2 iterations (retour horizontal)", testerGrille(depart2, attendue2, regle, 2), echecs);
        delete depart2;
        delete attendue2;
    }

    delete regle;

    if (echecs == 0) {
        std::cout << "Tous les tests unitaires ont reussi !" << std::endl;
        return 0;
    }

    std::cerr << echecs << " test(s) en echec." << std::endl;
    return 1;
}
