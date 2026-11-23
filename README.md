# Projet POO : Le Jeu de la Vie

Implémentation en **C++ orienté objet** du **Jeu de la Vie** (*Conway's Game of Life*), un automate cellulaire imaginé par le mathématicien John Conway.

## Équipe

Ce projet est réalisé par un groupe de 3 étudiants :

- **Paco Simoes**
- **Noan Lavice**
- **Yahia Taouil**

---

## Présentation & Règles du jeu

Le Jeu de la Vie modélise l'évolution d'une population de cellules placées sur une grille rectangulaire bidimensionnelle au fil d'itérations discrètes.

Chaque cellule possède deux états possibles : **vivante (`1`)** ou **morte (`0`)**. Hors bordures, le voisinage d'une cellule est constitué de ses **8 cellules directement adjacentes**.

Pour passer d'une itération $t$ à l'itération $t + 1$, l'état de chaque cellule évolue selon les règles suivantes :

- **Naissance** : une cellule morte possédant exactement **3** voisines vivantes devient vivante.
- **Survie** : une cellule vivante possédant **2 ou 3** voisines vivantes reste vivante.
- **Mort** : dans tous les autres cas (sous-population ou surpopulation), une cellule vivante meurt.

---

## Spécifications techniques & Architecture POO

Le programme est conçu en **C++ standard** en appliquant les principes de la programmation orientée objet (POO) et les principes **SOLID** :

- **Modélisation par classes** : le jeu, la grille et les cellules sont représentés par des classes dédiées.
- **Polymorphisme d'héritage pour les états** : l'état des cellules est géré via une hiérarchie de classes polymorphique.
- **Extensibilité des règles** : les règles de calcul d'évolution d'une cellule sont encapsulées dans une hiérarchie de classes indépendante afin de pouvoir être redéfinies ultérieurement.
- **Séparation des responsabilités** : découplage strict entre la logique métier (simulation de l'automate) et l'interface visuelle (GUI).
- **Efficacité et fiabilité** : appui sur la bibliothèque standard **C++ STL** et gestion robuste des cas limites.

### Conception UML

La phase de conception comprend les diagrammes suivants :

- [ ] Diagramme de classes
- [ ] Diagramme d'activité
- [ ] Diagramme de séquence

### Technologies utilisées

- **Langage** : C++ standard (STL)
- **Interface graphique** : [SFML](https://www.sfml-dev.org/)
- **Gestion de version** : Git & GitHub

---

## Spécifications fonctionnelles

### Format du fichier d'entrée

Le programme prend en paramètre le chemin d'un fichier texte décrivant l'état initial de la grille :

- **Première ligne** : dimensions de la grille (`<lignes> <colonnes>`).
- **Lignes suivantes** : matrice de booléens indiquant l'état initial de chaque cellule (`1` = vivante, `0` = morte).

Exemple (planeur sur une grille $5 \times 10$) :

```text
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

### Conditions d'arrêt

La simulation s'arrête lorsque :
- l'automate n'évolue plus (état stable), ou
- un nombre maximal d'itérations fixé arbitrairement est atteint.

### Modes de fonctionnement

- [ ] **Mode console** : calcule les $n$ premières itérations et écrit l'état de chaque itération dans un fichier au même format que l'entrée, enregistré dans un dossier nommé `<nom_du_fichier_dentree>_out`.
- [ ] **Mode graphique (SFML)** : affiche la grille et l'état des cellules en temps réel dans une fenêtre orientée objet. La simulation démarre automatiquement au lancement et la durée entre deux itérations est contrôlable.

### Tests unitaires

- [ ] Mise en place de fonctions de tests unitaires capables de vérifier l'état de la grille après un nombre arbitraire d'itérations, paramétrées par la grille attendue et le nombre d'itérations.

---

## Extensions (Bonus)

- [ ] **Grille torique** : les bordures opposées sont adjacentes (la colonne `0` est voisine de la colonne `N - 1`, et de même pour les lignes).
- [ ] **Cellules obstacles** : ajout de cellules vivantes ou mortes dont l'état reste figé au cours du temps, sans altérer le fonctionnement de base.
- [ ] **Placement de motifs pré-programmés** : intégration dynamique de structures prédéfinies sur la grille à l'aide du clavier pendant la simulation.
- [ ] **Parallélisation** : parallélisation du calcul de mise à jour des cellules d'une génération à l'autre.

---

## Prérequis & Prise en main

### Prérequis

- Un compilateur C++ moderne (`g++` ou `clang++`, C++17 ou supérieur)
- La bibliothèque graphique **SFML**

Sur Ubuntu / Debian (ou WSL) :

```bash
sudo apt update
sudo apt install build-essential libsfml-dev
```

### Cloner le dépôt

```bash
git clone https://github.com/Paquit0s/Projet_JDLV.git
cd Projet_JDLV
```

> **Note** : Le projet est en cours de développement. Les instructions de compilation, d'exécution (mode console / mode graphique) et de lancement des tests unitaires seront ajoutées ici dès la mise en place du code source.

---

## Structure du dépôt

- `Projet.html` : énoncé complet du projet.
- `README.md` : présentation et documentation du projet.
