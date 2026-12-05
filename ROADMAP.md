# ROADMAP — Le Jeu de la Vie

Plan de travail pour l'équipe (**Paco Simoes**, **Noan Lavice**, **Yahia Taouil**), aligné sur les spécifications de [Projet.html](./Projet.html), le diagramme de classes ([diagramme_classes.mmd](./doc/diagramme_classes.mmd)) et le diagramme de séquence ([diagramme_sequence.mmd](./doc/diagramme_sequence.mmd)).

> **Note :** Ce plan couvre uniquement le **cœur du projet** (aucune extension bonus n'est incluse dans les tâches principales ; les bonus sont listés tout en bas, à faire uniquement si tout le reste est terminé et validé).

## Contraintes techniques du projet

1. **Langage & Compilation** : C++17 (compilé avec `g++` sous Linux/WSL Ubuntu), découpage strict en fichiers d'en-tête (`.hpp` dans `include/`) et sources (`.cpp` dans `src/`), avec les tests dans `tests/`.
2. **Programmation Orientée Objet (POO — [Projet.html](./Projet.html))** :
   - `Jeu`, `Grille` et `Cellule` implémentés sous forme de classes.
   - Hiérarchie polymorphique pour l'état des cellules (`EtatCellule` → `EtatVivant`, `EtatMort`).
   - Hiérarchie indépendante pour les règles d'évolution (`Regle` → `RegleConway`).
   - Découplage strict entre logique métier (`Jeu`, `Grille`, `Cellule`, `Regle`) et interface visuelle (`GraphiqueSFML`).
3. **Gestion de la mémoire** : Pointeurs bruts (`*`) et gestion manuelle de la mémoire (`new` / `delete`) — **aucun pointeur intelligent** (`unique_ptr` / `shared_ptr`).
4. **Conteneurs & STL** : `std::vector` (notamment `std::vector<std::vector<Cellule>>` pour la grille 2D), `fstream` (`std::ifstream` / `std::ofstream`) pour charger et sauvegarder les grilles.
5. **Interface graphique** : Bibliothèque **SFML** pour l'affichage de la grille et la boucle d'événements (en complément du mode console).

**Règles Git pour toute l'équipe :**
- Mettre `#pragma once` en haut de chaque fichier `.hpp` dans `include/`.
- **Ne jamais coder directement sur `main`** : créer la branche dédiée pour chaque tâche, faire des commits propres, puis ouvrir une Pull Request vers `main`.

---

## Tâches de Paco Simoes *(3 branches — États, Règles, `Cellule` & `Fichier`)*

### Tâche 1 — Hiérarchies `EtatCellule` et `Regle`
- **Branche à créer :** `git checkout -b feature/etats-et-regles`
- **Fichiers :** `include/EtatCellule.hpp`, `src/EtatCellule.cpp`, `include/Regle.hpp`, `src/RegleConway.cpp`
  - [ ] Créer la classe abstraite `EtatCellule` (`virtual ~EtatCellule() = default;`, `virtual bool estVivante() const = 0;`) ainsi que `EtatVivant` (retourne `true`) et `EtatMort` (retourne `false`).
  - [ ] Créer la classe abstraite `Regle` (`virtual ~Regle() = default;`, `virtual EtatCellule* prochainEtat(EtatCellule* etat, int nbVoisinsVivants) const = 0;`).
  - [ ] Implémenter `RegleConway` : retourne `new EtatVivant()` si la cellule est morte avec `3` voisines vivantes ou vivante avec `2` ou `3` voisines vivantes, et `new EtatMort()` sinon.
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 2 — Classe `Cellule`
- **Branche à créer :** `git checkout -b feature/cellule`
- **Fichiers :** `include/Cellule.hpp`, `src/Cellule.cpp`
  - [ ] Ajouter l'attribut `-EtatCellule* etat;` (initialisé à `new EtatMort()` par défaut).
  - [ ] Implémenter `Cellule()`, `Cellule(EtatCellule* etat)`, le destructeur `~Cellule()` (`delete etat;`), le constructeur de copie et l'opérateur d'affectation `operator=` (pour éviter qu'une copie ne `delete` deux fois le même pointeur).
  - [ ] Implémenter `estVivante() const`, `getEtat() const` et `setEtat(EtatCellule* nouvelEtat)` (`delete` l'ancien état avant d'assigner le nouveau).
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 3 — Classe `Fichier`
- **Branche à créer :** `git checkout -b feature/fichier`
- **Fichiers :** `include/Fichier.hpp`, `src/Fichier.cpp`
  - [ ] Créer `Fichier` avec `-std::string nomFichier` et le constructeur `Fichier(std::string nomFichier)`.
  - [ ] Implémenter `chargerGrille()` avec `std::ifstream` : lire `hauteur` et `largeur`, créer `new Grille(largeur, hauteur)` et remplir les cellules avec `new EtatVivant()` (`1`) ou `new EtatMort()` (`0`) au format de [data/grille_initiale.txt](./data/grille_initiale.txt).
  - [ ] Implémenter `sauvegarderGrille(Grille& grille, int iteration)` avec `std::ofstream` et `std::filesystem::create_directories` dans le dossier `<nom_du_fichier_dentree>_out` (ex. `iteration_0.txt`, `iteration_1.txt`, etc.).
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

---

## Tâches de Noan Lavice *(3 branches — `Grille`, Tests unitaires & `main`)*

### Tâche 1 — Classe `Grille`
- **Branche à créer :** `git checkout -b feature/grille`
- **Fichiers :** `include/Grille.hpp`, `src/Grille.cpp`
  - [ ] Implémenter `Grille` avec `-std::vector<std::vector<Cellule>> cellules`, `-int largeur`, `-int hauteur` et le constructeur `Grille(int largeur, int hauteur)`.
  - [ ] Ajouter `getLargeur()`, `getHauteur()`, `getCellule(int x, int y)` et `setCellule(int x, int y, Cellule cellule)`.
  - [ ] Implémenter `compterVoisinsVivants(int x, int y)` : compter les voisines vivantes parmi les 8 cases adjacentes dans les bornes de la grille.
  - [ ] Implémenter `mettreAJour(Regle* regle)` : calculer tous les nouveaux états (`regle->prochainEtat(...)`) dans une structure temporaire avant de les appliquer avec `setEtat(...)` ; retourner `true` si au moins une cellule a changé, `false` si la grille est figée.
  - [ ] Implémenter `sontEgales(Grille& autre)` : comparer dimensions et états (`estVivante()`) de toutes les cellules.
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 2 — Tests unitaires
- **Branche à créer :** `git checkout -b feature/tests`
- **Fichier :** `tests/test_grille.cpp`
  - [ ] Écrire la fonction de test exigée par [Projet.html](./Projet.html) : elle prend une `Grille*` de départ, une `Grille*` attendue, une `Regle*` et un nombre d'itérations `N`, exécute `N` fois `mettreAJour(regle)` et vérifie l'égalité avec `sontEgales(...)`.
  - [ ] Ajouter au moins 3 tests concrets : planeur ([data/grille_initiale.txt](./data/grille_initiale.txt)) après 1 et 4 itérations, bloc 2×2 figé, et oscillateur *blinker* (période 2).
  - [ ] Compiler et lancer `./run_tests`, commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 3 — Point d'entrée `src/main.cpp`
- **Branche à créer :** `git checkout -b feature/main`
- **Fichier :** `src/main.cpp`
  - [ ] Récupérer le chemin du fichier d'entrée (`argv[1]`), le mode (`CONSOLE` ou `GRAPHIQUE`) et optionnellement `maxIterations`.
  - [ ] Instancier `RegleConway` (`new RegleConway()`) et `Jeu`, appeler `jeu.lancer()`, puis libérer proprement la mémoire (`delete`).
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

---

## Tâches de Yahia Taouil *(2 branches — `GraphiqueSFML` & `Jeu`)*

### Tâche 1 — Classe `GraphiqueSFML`
- **Branche à créer :** `git checkout -b feature/graphique-sfml`
- **Fichiers :** `include/GraphiqueSFML.hpp`, `src/GraphiqueSFML.cpp`
  - [ ] Adapter l'exemple SFML (`GUI-SFML/main.cpp`) en classe orientée objet `GraphiqueSFML` avec `-sf::RenderWindow fenetre`, `-float tailleCellule`, `-sf::RectangleShape ligneGrille`, `-sf::RectangleShape celluleVivante` (sans aucune logique de jeu dedans).
  - [ ] Implémenter `dessinerGrille(Grille&)`, `dessinerCellules(Grille&)`, `afficher(Grille&)`, `estOuverte()` et `gererEvenements(float vitesse)` (fermeture fenêtre + contrôle de la durée entre deux itérations au clavier, ex. flèches haut/bas).
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

### Tâche 2 — `ModeSimulation` et classe `Jeu`
- **Branche à créer :** `git checkout -b feature/jeu`
- **Fichiers :** `include/ModeSimulation.hpp`, `include/Jeu.hpp`, `src/Jeu.cpp`
  - [ ] Définir `enum class ModeSimulation { CONSOLE, GRAPHIQUE };`.
  - [ ] Implémenter `Jeu` avec `-Grille* grille`, `-Regle* regle`, `-ModeSimulation mode`, `-Fichier* fichier`, `-GraphiqueSFML* graphique`, `-int maxIterations`, `-float vitesseSimulation`.
  - [ ] Écrire le constructeur `Jeu(std::string cheminFichier, Regle* regle, ModeSimulation mode, int maxIterations = 100)` et le destructeur `~Jeu()` (`delete grille; delete fichier; delete graphique;`).
  - [ ] Implémenter `lancer()` conformément au [diagramme de séquence](./doc/diagramme_sequence.mmd) :
    - **Mode `CONSOLE`** : sauvegarde `iteration_0.txt`, puis boucle jusqu'à `maxIterations` ou grille figée (`!grille->mettreAJour(regle)`) en sauvegardant chaque itération via `fichier->sauvegarderGrille(*grille, iteration)`.
    - **Mode `GRAPHIQUE`** : initialise `GraphiqueSFML` (`new GraphiqueSFML(...)`), exécute automatiquement la simulation tant que la fenêtre est ouverte et que la grille évolue, met à jour l'affichage (`graphique->afficher(*grille)`) et la vitesse (`graphique->gererEvenements(vitesseSimulation)`).
  - [ ] Commiter, pousser et ouvrir une Pull Request vers `main`.

---

## Extensions bonus *(optionnelles — uniquement quand le projet de base est terminé)*

- [ ] **Grille torique** — rendre les bords opposés adjacents dans `Grille::compterVoisinsVivants`.
- [ ] **Cellules obstacles** — états vivants/morts dont l'état n'évolue pas au cours de l'exécution.
- [ ] **Placement de motifs au clavier** — placer des constructions pré-programmées au clavier dans `GraphiqueSFML`.
- [ ] **Parallélisation** — paralléliser le calcul des générations dans `Grille::mettreAJour` avec `std::thread`.

---

## Commandes utiles

### Compilation (Linux / WSL Ubuntu)
```bash
# Compilation complète (avec SFML)
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o jeu_de_la_vie -lsfml-graphics -lsfml-window -lsfml-system
```

### Compiler et lancer les tests unitaires
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/*.cpp src/EtatCellule.cpp src/RegleConway.cpp src/Cellule.cpp src/Grille.cpp src/Fichier.cpp -o run_tests && ./run_tests
```

### Workflow Git à répéter pour chaque tâche
1. `git checkout main && git pull origin main`
2. `git checkout -b feature/<nom-de-la-tache>`
3. `git add ... && git commit -m "feat(...): description"`
4. `git push -u origin feature/<nom-de-la-tache>` puis ouvrir une **Pull Request** sur GitHub et la faire valider par un coéquipier.
