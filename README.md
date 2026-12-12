# projet_CrashRoad-MI3-G# CrashTech (CrashRoad — MI3-G)

Programme en C qui analyse un fichier CSV d'accidents de la route en France (2005 à 2024) directement depuis le terminal.

## Prérequis

- Compilateur `gcc`
- Utilitaire `make`
- Un terminal (Linux / macOS)

## Compilation et lancement

Compiler le projet :
```sh
make
```

Nettoyer l'exécutable généré :
```sh
make clean
```

Exécuter le programme avec l'un des trois modes disponibles :
```sh
./crashTech YEAR_DATA fichier.csv
./crashTech AGE_DATA fichier.csv
./crashTech CRASH_DATA fichier.csv
```

## Modes et structures de données

Le fichier CSV contient une ligne par personne impliquée. Selon le mode choisi au lancement, le programme charge les données dans une structure adaptée :

- **`YEAR_DATA` (Statistiques annuelles)** : utilise un tableau statique de 20 cases (années 2005 à 2024) couplé à des tableaux dynamiques de marqueurs pour éviter les doublons d'accidents. Affiche, pour une année saisie, le nombre total d'accidents, le nombre de personnes impliquées et le détail par gravité (indemnes, blessés légers, blessés graves, tués). Taper `0` pour quitter.
- **`AGE_DATA` (Pyramide des âges)** : utilise une liste chaînée triée par âge croissant où chaque maillon contient une matrice croisée (type d'usager × genre). Affiche la répartition des âges en pourcentage sous forme d'histogramme visuel, avec filtres combinables par type d'usager (conducteur, passager, piéton) et par genre (homme, femme). Taper `0` pour quitter.
- **`CRASH_DATA` (Détail d'un accident)** : utilise un arbre AVL équilibré indexé par une clé unique combinant l'année et l'identifiant d'accident (`O(log n)`). Chaque nœud contient la liste chaînée des véhicules impliqués (avec leur motif de déplacement) et la liste chaînée de leurs victimes (type d'usager, genre, âge, gravité). Taper `0` pour quitter.

## Organisation des fichiers

```text
.
├── makefile
├── README.md
└── src/
    ├── main.c
    ├── lecture_csv.c / .h
    ├── annee/
    │   ├── donnees_annee.c / .h
    │   └── menu_annee.c / .h
    ├── age/
    │   ├── donnees_age.c / .h
    │   └── menu_age.c / .h
    └── crash/
        ├── donnees_crash.c / .h
        └── menu_crash.c / .h
```

- `src/main.c` : vérifie les arguments de la ligne de commande et lance le mode demandé.
- `src/lecture_csv.c / .h` : lit, vérifie et charge les lignes du fichier CSV pour chacun des trois modes.
- `src/annee/` : gestion des structures et du menu interactif du mode `YEAR_DATA`.
- `src/age/` : gestion de la liste chaînée triée et de l'affichage en pyramide des âges pour `AGE_DATA`.
- `src/crash/` : gestion de l'arbre AVL, des listes de véhicules/victimes et de la recherche d'accident pour `CRASH_DATA`.
- `makefile` : automatisation de la compilation (`-Wall -Wextra`) et du nettoyage.

## Auteurs

- Mermouda Ilyes
- Srinivasan Simon
- Ameur Mourad
