# ROADMAP — Le Jeu de la Vie

Plan de travail pour l'équipe (**Paco Simoes**, **Noan Lavice**, **Yahia Taouil**), aligné sur le diagramme de classes simplifié ([diagramme\_classes.mmd](./doc/diagramme_classes.mmd)), le diagramme de séquence ([diagramme\_sequence.mmd](./doc/diagramme_sequence.mmd)) et le sujet ([Projet.html](./Projet.html)).

## Contraintes techniques du projet

1. **Langage & Compilation** : C++17 (compilé avec `g++` sous Linux/WSL Ubuntu), découpage strict en fichiers d'en-tête (`.hpp` dans `include/`) et sources (`.cpp` dans `src/`), avec les tests dans `tests/`.
2. **Programmation Orientée Objet (POO)** : Architecture basée sur l'héritage et le polymorphisme (`Cellule` → `CelluleClassique` / `CelluleObstacle`, plus `Grille`, `Fichier`, `GraphiqueSFML`, `ModeSimulation`, `Jeu`), encapsulation, constructeurs et destructeurs virtuels.
3. **Gestion de la mémoire** : Pointeurs bruts (`*`) et gestion manuelle de la mémoire (`new` / `delete`) — **aucun pointeur intelligent** (`unique_ptr` / `shared_ptr`).
4. **Conteneurs & STL** : `std::vector` (notamment `std::vector<std::vector<Cellule*>>` pour la grille 2D), `fstream` (`std::ifstream` / `std::ofstream`) pour charger et sauvegarder les grilles.
5. **Interface graphique** : Bibliothèque **SFML** pour l'affichage de la grille et la boucle d'événements (en complément du mode console).

**Règles Git pour toute l'équipe :**

* Mettre `#pragma once` en haut de chaque fichier `.hpp` dans `include/`.
* **Ne jamais coder directement sur** **`main`** : créer la branche dédiée pour chaque tâche, faire des commits propres, puis ouvrir une Pull Request vers `main`.

***

## Tâches de Paco Simoes *(2 branches — Cellules & Fichier)*

### Tâche 1 — Hiérarchie `Cellule` (`Cellule`, `CelluleClassique`, `CelluleObstacle`)

* **Branche à créer :** `git checkout -b feature/cellules`
* **Fichiers :** `include/Cellule.hpp`, `src/Cellule.cpp`, `include/CelluleClassique.hpp`, `src/CelluleClassique.cpp`, `include/CelluleObstacle.hpp`, `src/CelluleObstacle.cpp`
  * [ ] Créer la classe abstraite `Cellule` avec `#bool vivante`, constructeur `Cellule(bool vivante)`, destructeur virtuel `virtual ~Cellule() = default;`, `estVivante() const` et les méthodes virtuelles pures `mettreAJourEtat(bool vivante)` et `getProchainEtat(int nbVoisinsVivants) const`.
  * [ ] Implémenter `CelluleClassique` (hérite de `Cellule`) : appliquer les règles de Conway dans `getProchainEtat(int nbVoisinsVivants)` (naissance si morte avec 3 voisines vivantes, survie si vivante avec 2 ou 3 voisines, mort sinon) et mettre à jour `vivante` dans `mettreAJourEtat(bool)`.
  * [ ] Implémenter `CelluleObstacle` (hérite de `Cellule`) : `getProchainEtat(...)` retourne toujours `vivante` (état figé) et `mettreAJourEtat(bool)` ne modifie pas l'état.
  * [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 2 — Classe `Fichier`

* **Branche à créer :** `git checkout -b feature/fichier`
* **Fichiers :** `include/Fichier.hpp`, `src/Fichier.cpp`
  * [ ] Créer `Fichier` avec `-std::string nomFichier` et le constructeur `Fichier(std::string nomFichier)`.
  * [ ] Implémenter `chargerGrille()` avec `std::ifstream` : lire `hauteur` et `largeur`, allouer les cellules (`new CelluleClassique(...)` / `new CelluleObstacle(...)`) dans `std::vector<std::vector<Cellule*>>` et retourner `new Grille(largeur, hauteur, cellules)`.
  * [ ] Implémenter `sauvegarderGrille(Grille& grille, int iteration)` avec `std::ofstream` et `std::filesystem::create_directories` dans le dossier `<nom_fichier>_out` (format compatible avec [data/grille\_initiale.txt](./data/grille_initiale.txt)).
  * [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

***

## Tâches de Noan Lavice *(2 branches —* *`Grille`* *& Tests unitaires)*

### Tâche 1 — Classe `Grille`

* **Branche à créer :** `git checkout -b feature/grille`
* **Fichiers :** `include/Grille.hpp`, `src/Grille.cpp`
  * [ ] Implémenter `Grille` avec `-std::vector<std::vector<Cellule*>> cellules`, `-int largeur`, `-int hauteur`, le constructeur `Grille(int largeur, int hauteur, std::vector<std::vector<Cellule*>> cellules)` et le destructeur `~Grille()` qui `delete` chaque `Cellule*` de `cellules`.
  * [ ] Ajouter les getters `getCellules()`, `getLargeur()`, `getHauteur()`.
  * [ ] Implémenter `compterVoisinsVivants(int x, int y)` : compter les voisines vivantes parmi les 8 cases adjacentes dans les bornes de la grille.
  * [ ] Implémenter `mettreAJour()` : calculer les prochains états dans un `std::vector<std::vector<bool>>` temporaire via `cellule->getProchainEtat(compterVoisinsVivants(x, y))`, puis appliquer `cellule->mettreAJourEtat(...)` ; retourner `true` si au moins une cellule a changé, `false` si la grille est figée.
  * [ ] Implémenter `sontEgales(Grille& autre)` : comparer dimensions et états (`estVivante()`) de toutes les cellules.
  * [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 2 — Tests unitaires

* **Branche à créer :** `git checkout -b feature/tests`
* **Fichier :** `tests/test_grille.cpp`
  * [ ] Écrire la fonction de test exigée par le sujet : elle prend une `Grille*` de départ, une `Grille*` attendue et un nombre d'itérations `N`, exécute `N` fois `mettreAJour()`, vérifie l'égalité avec `sontEgales(...)`, et libère proprement la mémoire (`delete`).
  * [ ] Ajouter au moins 3 tests concrets : planeur ([data/grille\_initiale.txt](./data/grille_initiale.txt)) après 1 et 4 itérations, bloc 2×2 figé, oscillateur *blinker* (période 2), et test de `CelluleObstacle`.
  * [ ] Compiler et lancer `./run_tests`, commiter, pousser et ouvrir une Pull Request vers `main`.

***

## Tâches de Yahia Taouil *(3 branches —* *`GraphiqueSFML`,* *`Jeu`* *&* *`main`)*

### Tâche 1 — Classe `GraphiqueSFML`

* **Branche à créer :** `git checkout -b feature/graphique-sfml`
* **Fichiers :** `include/GraphiqueSFML.hpp`, `src/GraphiqueSFML.cpp`
  * [ ] Implémenter `GraphiqueSFML` avec `-sf::RenderWindow fenetre`, `-float tailleCellule`, `-sf::RectangleShape ligneGrille`, `-sf::RectangleShape celluleVivante`.
  * [ ] Implémenter `dessinerGrille(Grille&)`, `dessinerCellules(Grille&)`, `afficher(Grille&)`, `estOuverte()` et `gererEvenements(float vitesse)` (fermeture fenêtre + modification de la vitesse d'itération au clavier, ex. flèches haut/bas).
  * [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 2 — `ModeSimulation` et classe `Jeu`

* **Branche à créer :** `git checkout -b feature/jeu`
* **Fichiers :** `include/ModeSimulation.hpp`, `include/Jeu.hpp`, `src/Jeu.cpp`
  * [ ] Définir `enum class ModeSimulation { CONSOLE, GRAPHIQUE };`.
  * [ ] Implémenter `Jeu` avec `-Grille* grille`, `-ModeSimulation mode`, `-Fichier* fichier`, `-GraphiqueSFML* graphique`, `-int maxIterations`, `-float vitesseSimulation`.
  * [ ] Écrire le constructeur `Jeu(std::string cheminFichier, ModeSimulation mode, int maxIterations = 100)` et le destructeur `~Jeu()` (`delete grille; delete fichier; delete graphique;`).
  * [ ] Implémenter `lancer()` conformément au [diagramme de séquence](./doc/diagramme_sequence.mmd) :
    * **Mode** **`CONSOLE`** : boucle jusqu'à `maxIterations` ou grille figée (`!grille->mettreAJour()`), sauvegarde chaque itération via `fichier->sauvegarderGrille(*grille, iteration)`.
    * **Mode** **`GRAPHIQUE`** : initialise `GraphiqueSFML` (`new GraphiqueSFML(...)`), exécute la boucle d'itérations tant que la fenêtre est ouverte et que la grille évolue, met à jour l'affichage (`graphique->afficher(*grille)`) et la vitesse (`graphique->gererEvenements(vitesseSimulation)`).
  * [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 3 — Point d'entrée `src/main.cpp`

* **Branche à créer :** `git checkout -b feature/main`
* **Fichier :** `src/main.cpp`
  * [ ] Récupérer le chemin du fichier d'entrée (`argv[1]`), le mode (`CONSOLE` ou `GRAPHIQUE`) et optionnellement `maxIterations`.
  * [ ] Instancier `Jeu` et appeler `jeu.lancer()`.
  * [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

***

## Étape finale — Extensions bonus *(quand toute la base fonctionne)*

* [ ] **Grille torique** *(Noan)* — `feature/bonus-grille-torique` : rendre les bords opposés adjacents dans `Grille::compterVoisinsVivants` (via un paramètre ou un héritage de `Grille`).
* [ ] **Motifs au clavier** *(Yahia)* — `feature/bonus-motifs-clavier` : placer des formes prédéfinies au clavier dans `GraphiqueSFML::gererEvenements`.
* [ ] **Parallélisation** *(équipe)* — `feature/bonus-parallelisation` : paralléliser le calcul des lignes dans `Grille::mettreAJour()` avec `std::thread`.

***

## Commandes utiles

### Compilation (Linux / WSL Ubuntu)

```Shell
# Compilation complète (avec SFML)
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o jeu_de_la_vie -lsfml-graphics -lsfml-window -lsfml-system
```

### Compiler et lancer les tests unitaires

```Shell
g++ -std=c++17 -Wall -Wextra -Iinclude tests/*.cpp src/Cellule.cpp src/CelluleClassique.cpp src/CelluleObstacle.cpp src/Grille.cpp src/Fichier.cpp -o run_tests && ./run_tests
```

### Workflow Git à répéter pour chaque tâche

1. `git checkout main && git pull origin main`
2. `git checkout -b feature/<nom-de-la-tache>`
3. `git add ... && git commit -m "feat(...): description"`
4. `git push -u origin feature/<nom-de-la-tache>` puis ouvrir une **Pull Request** sur GitHub et la faire valider par un coéquipier.

