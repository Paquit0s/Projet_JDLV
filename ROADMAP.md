# ROADMAP — Le Jeu de la Vie

Plan de travail rééquilibré pour l'équipe (**Paco Simoes**, **Noan Lavice**, **Yahia Taouil**), basé sur le diagramme de classes déjà prêt ([diagramme_classes.mmd](./doc/diagramme_classes.mmd)) et le sujet ([Projet.html](./Projet.html)).

**Règles simples pour tout le monde :**
- Mettre `#pragma once` en haut de chaque fichier `.hpp` dans `include/`.
- **Ne jamais coder directement sur `main`** : créer la branche indiquée pour chaque tâche, faire **1 à 2 commits propres par branche** (ex. un commit pour le `.hpp` et un pour le `.cpp`), puis ouvrir une Pull Request vers `main`.

---

## Tâches de Paco Simoes *(4 branches — socle POO + fichiers + `main`)*

### Tâche 1 — États d'une cellule (`EtatCellule`, `EtatVivant`, `EtatMort`)
- **Branche à créer :** `git checkout -b feature/etats-cellule`
- **Fichier :** `include/EtatCellule.hpp`
  - [ ] Créer la classe abstraite `EtatCellule` avec un destructeur virtuel (`virtual ~EtatCellule() = default;`) et `virtual bool estVivante() const = 0;`
  - [ ] Créer `EtatVivant` (retourne `true`) et `EtatMort` (retourne `false`) qui héritent de `EtatCellule`
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 2 — Règles du jeu (`Regle`, `RegleConway`)
- **Branche à créer :** `git checkout -b feature/regles`
- **Fichier :** `include/Regle.hpp` *(+ `src/RegleConway.cpp` si tu préfères séparer)*
  - [ ] Créer la classe abstraite `Regle` avec un destructeur virtuel et `virtual EtatCellule* prochainEtat(EtatCellule* etat, int nbVoisins) const = 0;`
  - [ ] Créer `RegleConway` qui retourne `new EtatVivant()` si la cellule est morte avec `3` voisins ou vivante avec `2` ou `3` voisins, et `new EtatMort()` sinon
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 3 — Classe `Cellule`
- **Branche à créer :** `git checkout -b feature/cellule`
- **Fichiers :** `include/Cellule.hpp` et `src/Cellule.cpp`
  - [ ] Ajouter l'attribut `EtatCellule* etat;` (initialisé à `new EtatMort()` par défaut)
  - [ ] Écrire `Cellule(EtatCellule* etat)`, le destructeur `~Cellule()` (`delete etat;`) et la gestion de la copie (pour éviter qu'une copie ne supprime deux fois le même pointeur)
  - [ ] Implémenter `estVivante()`, `getEtat()` et `setEtat(EtatCellule* nouvelEtat)` (qui `delete` l'ancien état avant d'assigner le nouveau)
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 4 — Classe `GestionFichier` et `src/main.cpp`
- **Branche à créer :** `git checkout -b feature/gestion-fichier`
- **Fichiers :** `include/GestionFichier.hpp`, `src/GestionFichier.cpp` et `src/main.cpp`
  - [ ] Implémenter `lire(string chemin)` : ouvrir avec `std::ifstream` (vérifier l'ouverture), lire `lignes` et `colonnes`, puis lire les `0`/`1` (format [data/glider.txt](./data/glider.txt)) pour retourner une `Grille`
  - [ ] Implémenter `ecrire(string chemin, Grille grille)` (`std::ofstream` au même format) et `creerDossier(string chemin)` (`std::filesystem::create_directories`)
  - [ ] Écrire `src/main.cpp` : récupérer le fichier d'entrée dans `argv[1]`, charger la grille avec `GestionFichier`, créer `RegleConway` et `Jeu`, puis lancer `AffichageConsole` *(à finaliser dès que `Grille` et `Jeu` sont sur `main`)*
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

---

## Tâches de Noan Lavice *(3 branches — UML activité + `Grille` + tests)*

### Tâche 1 — Diagramme d'activité UML *(pendant que Paco code le socle)*
- **Branche à créer :** `git checkout -b feature/diagramme-activite`
- **Fichier :** `doc/diagramme_activite.mmd`
  - [ ] Rédiger le diagramme d'activité en Mermaid montrant le déroulement complet du programme (lecture du fichier → boucle d'itérations → calcul des voisins et mise à jour → export/affichage → arrêt si grille figée ou N itérations atteintes)
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 2 — Classe `Grille` *(dès que les `.hpp` de Paco sont sur `main`)*
- **Branche à créer :** `git checkout -b feature/grille`
- **Fichiers :** `include/Grille.hpp` et `src/Grille.cpp`
  - [ ] Ajouter les attributs `int lignes`, `int colonnes` et `std::vector<std::vector<Cellule>> cellules`
  - [ ] Écrire `Grille(int lignes, int colonnes)` (remplit la matrice de cellules mortes) et `getLignes()`, `getColonnes()`, `getCellule(int x, int y)`, `setCellule(int x, int y, Cellule cellule)`
  - [ ] Implémenter `compterVoisinsVivants(int x, int y)` : vérifier les 8 cases voisines sans sortir des bords de la grille
  - [ ] Implémenter `mettreAJour(Regle* regle)` : calculer tous les nouveaux états dans une matrice temporaire avant de les appliquer, retourner `true` si au moins une cellule a changé ou `false` si la grille est figée
  - [ ] Implémenter `estEgale(Grille autre)` : comparer dimensions et états de toutes les cellules
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 3 — Tests unitaires
- **Branche à créer :** `git checkout -b feature/tests`
- **Fichier :** `tests/test_grille.cpp`
  - [ ] Écrire la fonction de test exigée par le sujet : elle prend une `Grille` de départ, une `Grille` attendue et un nombre d'itérations `N`, fait évoluer la grille `N` fois et compare avec `estEgale(...)`
  - [ ] Ajouter au moins 3 tests concrets : planeur ([data/glider.txt](./data/glider.txt)) après 1 et 4 itérations, bloc 2×2 figé, et *blinker* (période 2)
  - [ ] Compiler, lancer `./run_tests` pour vérifier que tout passe, commiter, pousser et ouvrir une Pull Request vers `main`

---

## Tâches de Yahia Taouil *(4 branches — UML séquence + `Jeu` + affichages)*

### Tâche 1 — Diagramme de séquence UML *(pendant que Paco code le socle)*
- **Branche à créer :** `git checkout -b feature/diagramme-sequence`
- **Fichier :** `doc/diagramme_sequence.mmd`
  - [ ] Rédiger le diagramme de séquence en Mermaid montrant les appels entre `AffichageConsole`, `Jeu`, `Grille`, `RegleConway`, `Cellule` et `GestionFichier` lors d'une itération
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 2 — Classe `Jeu`
- **Branche à créer :** `git checkout -b feature/jeu`
- **Fichiers :** `include/Jeu.hpp` et `src/Jeu.cpp`
  - [ ] Ajouter les attributs `Grille grille`, `Regle* regle`, `int maxIterations`, `int iteration` (`0`) et `bool estFige` (`false`)
  - [ ] Écrire le constructeur `Jeu(Grille grille, Regle* regle, int maxIterations)`
  - [ ] Implémenter `executerIteration()` (appelle `grille.mettreAJour(regle)` ; passe `estFige = true` si aucun changement, sinon fait `iteration++`), `estTermine()` (`estFige || iteration >= maxIterations`), `getGrille()` et `getIteration()`
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 3 — Classe `AffichageConsole`
- **Branche à créer :** `git checkout -b feature/affichage-console`
- **Fichiers :** `include/AffichageConsole.hpp` et `src/AffichageConsole.cpp`
  - [ ] Implémenter `afficher(Grille grille)` : afficher la grille dans le terminal avec `std::cout`
  - [ ] Implémenter `lancer(Jeu jeu, string dossierSortie)` : créer `<nom_fichier>_out` via `GestionFichier::creerDossier`, afficher et sauvegarder `iteration_0.txt`, puis boucler tant que `!jeu.estTermine()` pour exécuter une itération, afficher la grille et sauvegarder `iteration_X.txt`
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

### Tâche 4 — Interface graphique SFML *(à faire une fois que le mode console marche)*
- **Branche à créer :** `git checkout -b feature/affichage-graphique`
- **Fichiers :** `include/AffichageGraphique.hpp` et `src/AffichageGraphique.cpp`
  - [ ] Créer une fenêtre SFML (`sf::RenderWindow`) qui affiche `jeu.getGrille()` sans mettre aucune logique de jeu dedans
  - [ ] Démarrer la simulation automatiquement au lancement et contrôler la vitesse entre deux itérations au clavier (ex. flèches haut/bas pour accélérer/ralentir, `Espace` pour pause)
  - [ ] Commiter, pousser la branche et ouvrir une Pull Request vers `main`

---

## Étape finale — Extensions bonus *(quand toute la base fonctionne)*

- [ ] **Cellules obstacles** *(Paco)* — `feature/bonus-obstacles` : états vivants/morts qui ne changent jamais d'état
- [ ] **Grille torique** *(Noan)* — `feature/bonus-grille-torique` : les bords opposés se touchent dans `Grille::compterVoisinsVivants`
- [ ] **Motifs au clavier** *(Yahia)* — `feature/bonus-motifs-clavier` : placer des formes prédéfinies au clavier dans SFML
- [ ] **Parallélisation** *(équipe / libre)* — `feature/bonus-parallelisation` : calcul des lignes en parallèle avec `std::thread`

---

## Commandes utiles

### Compilation
```bash
# Mode console (tant qu'AffichageGraphique n'est pas encore ajoutée)
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o jeu_de_la_vie

# Avec l'interface graphique SFML
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o jeu_de_la_vie -lsfml-graphics -lsfml-window -lsfml-system
```

### Compiler et lancer les tests unitaires
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/*.cpp src/Cellule.cpp src/Grille.cpp src/GestionFichier.cpp src/Jeu.cpp -o run_tests && ./run_tests
```

### Workflow Git à répéter pour chaque tâche
1. `git checkout main && git pull origin main`
2. `git checkout -b feature/<nom-de-la-tache>`
3. `git add ... && git commit -m "feat(...): description"` *(1 à 2 commits par branche)*
4. `git push -u origin feature/<nom-de-la-tache>` puis ouvrir une **Pull Request** sur GitHub et la faire valider par un coéquipier.
