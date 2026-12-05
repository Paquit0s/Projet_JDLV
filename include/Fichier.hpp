#pragma once

#include <string>

class Grille;

// Gère le chargement et la sauvegarde des grilles dans des fichiers texte
class Fichier {
private:
    std::string nomFichier;

public:
    // Initialise le gestionnaire avec le chemin du fichier d'entrée
    Fichier(std::string nomFichier);

    // Lit le fichier et crée la grille correspondante en mémoire
    Grille* chargerGrille();

    // Enregistre l'état de la grille pour une itération donnée dans <nom_fichier>_out
    void sauvegarderGrille(Grille& grille, int iteration);
};
