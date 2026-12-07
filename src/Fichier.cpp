#include "../include/Fichier.hpp"

#include "../include/Cellule.hpp"
#include "../include/EtatCellule.hpp"
#include "../include/Grille.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

// Enregistre le chemin du fichier d'entrée
Fichier::Fichier(std::string nomFichier) : nomFichier(nomFichier) {}

// Charge une grille depuis le fichier texte
Grille* Fichier::chargerGrille() {
    std::ifstream flux(nomFichier);
    if (!flux.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir " << nomFichier << std::endl;
        return nullptr;
    }

    int hauteur = 0;
    int largeur = 0;
    flux >> hauteur >> largeur;

    Grille* grille = new Grille(largeur, hauteur);

    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            int valeur = 0;
            flux >> valeur;

            if (valeur == 1) {
                grille->setCellule(x, y, Cellule(new EtatVivant()));
            } else {
                grille->setCellule(x, y, Cellule(new EtatMort()));
            }
        }
    }

    return grille;
}

// Sauvegarde la grille dans <nom_fichier>_out/iteration_<iteration>.txt
void Fichier::sauvegarderGrille(Grille& grille, int iteration) {
    // Récupère le nom du fichier sans l'extension pour créer le dossier de sortie
    std::string dossier = std::filesystem::path(nomFichier).stem().string() + "_out";
    std::filesystem::create_directories(dossier);

    std::string cheminSortie = dossier + "/iteration_" + std::to_string(iteration) + ".txt";
    std::ofstream flux(cheminSortie);
    if (!flux.is_open()) {
        std::cerr << "Erreur : impossible de créer " << cheminSortie << std::endl;
        return;
    }

    int hauteur = grille.getHauteur();
    int largeur = grille.getLargeur();

    // Écrit d'abord les dimensions
    flux << hauteur << " " << largeur << "\n";

    // Écrit ensuite 1 pour une cellule vivante et 0 pour une cellule morte
    for (int y = 0; y < hauteur; ++y) {
        for (int x = 0; x < largeur; ++x) {
            if (grille.getCellule(x, y).estVivante()) {
                flux << "1 ";
            } else {
                flux << "0 ";
            }
        }
        flux << "\n";
    }
}
