
#include "menu_age.h"
#include <stdio.h>

// Compter les personnes d'un age selon les filtres

int compter_personnes_age(ChainonAge *chainon, int type, int genre) {
    int i, j;
    int total = 0;

    for (i = 0; i < NB_TYPES_USAGERS; i++) {
        for (j = 0; j < NB_GENRES; j++) {
            if ((type == -1 || type == i) &&
                (genre == -1 || genre == j)) {

                total += chainon->personnes[i][j];
            }
        }
    }

    return total;
}


// Affichage de la pyramide des ages

void afficher_pyramide_age(ChainonAge *liste, int mode,
                           int type_usager, int genre) {

    const char *types[] = {"Type inconnu", "Conducteurs",
                           "Passagers", "Pietons"};

    const char *genres[] = {"Genre inconnu", "Hommes", "Femmes"};

    ChainonAge *courant;

    int i, categorie, nb_categories, type, sexe;
    int total, nombre, j;
    float pourcentage;
    const char *couleur;

    if (mode == 1) {
        nb_categories = NB_TYPES_USAGERS;
    } else {
        nb_categories = NB_GENRES;
    }

    // Afficher les categories inconnues en dernier

    for (i = 1; i <= nb_categories; i++) {
        categorie = i % nb_categories;

        if (categorie == 0) {
            couleur = "\033[38;5;245m";
        } else {
            couleur = "\033[38;5;183m";
        }

        type = type_usager;
        sexe = genre;

        if (type == 0) type = -1;
        if (sexe == 0) sexe = -1;

        if (mode == 1) {

            if (type_usager != 0 && categorie != type_usager) {
                continue;
            }

            type = categorie;
            printf("\n%s%s\033[0m\n", couleur, types[categorie]);

        } else {

            if (genre != 0 && categorie != genre) {
                continue;
            }

            sexe = categorie;
            printf("\n%s%s\033[0m\n", couleur, genres[categorie]);
        }

        printf("----------------------------------------\n");

        // Premier parcours : calcul du total

        total = 0;
        courant = liste;

        while (courant != NULL) {
            total += compter_personnes_age(courant, type, sexe);
            courant = courant->suivant;
        }

        if (total == 0) {
            printf("\033[38;5;245mAucune personne pour cette categorie.\033[0m\n");
            continue;
        }

        printf("Nombre de personnes : %d\n", total);
        printf("Une etoile = environ 1 %%\n\n");

        // Second parcours : affichage des pourcentages

        courant = liste;

        while (courant != NULL) {

            nombre = compter_personnes_age(courant, type, sexe);

            if (nombre > 0) {

                pourcentage = 100.0f * nombre / total;

                printf("%3d ans | %6.2f %% | ",
                       courant->age, pourcentage);

                printf("%s", couleur);

                for (j = 0; j < (int)(pourcentage + 0.5f); j++) {
                    printf("*");
                }

                printf("\033[0m\n");
            }

            courant = courant->suivant;
        }
    }
}


// Lecture et verification d'un choix

int lire_choix_age(int max) {
    int choix, caractere, valide;

    while (1) {
        choix = -1;
        valide = 1;

        while ((caractere = getchar()) != '\n'
               && caractere != EOF) {

            if (choix == -1 && caractere >= '0'
                && caractere <= '9') {

                choix = caractere - '0';

            } else {
                valide = 0;
            }
        }

        if (caractere == EOF) {
            return -1;
        }

        if (valide == 1 && choix >= 0 && choix <= max) {
            return choix;
        }

        printf("\033[38;5;210mChoix invalide.\033[0m Reessayez : ");
    }
}


// Choix du type d'usager

static int choisir_type_usager() {
    printf("\n\033[38;5;183mFILTRE PAR TYPE D'USAGER\033[0m\n");
    printf("0. Tous\n");
    printf("1. Conducteurs\n");
    printf("2. Passagers\n");
    printf("3. Pietons\n");
    printf("\033[38;5;183mType d'usager : \033[0m");

    return lire_choix_age(3);
}


// Choix du genre

static int choisir_genre() {
    printf("\n\033[38;5;183mFILTRE PAR GENRE\033[0m\n");
    printf("0. Tous\n");
    printf("1. Hommes\n");
    printf("2. Femmes\n");
    printf("\033[38;5;183mGenre : \033[0m");

    return lire_choix_age(2);
}


// Menu de consultation des ages

void lancer_menu_ages(ChainonAge *liste) {
    int mode, type_usager, genre;

    while (1) {

        printf("\n\033[38;5;183mCrashRoad | MI3-G\033[0m\n");
        printf("Analyse des accidents routiers\n");
        printf("\033[38;5;183m----------------------------------------\033[0m\n");

        printf("\033[38;5;183m02 / STATISTIQUES PAR AGE\033[0m\n\n");

        printf("1. Statistiques par type d'usager\n");
        printf("2. Statistiques par genre\n");
        printf("\033[38;5;245m0. Quitter\033[0m\n");
        printf("\033[38;5;183mVotre choix : \033[0m");

        mode = lire_choix_age(2);

        if (mode <= 0) {
            return;
        }

        if (mode == 1) {

            type_usager = choisir_type_usager();

            if (type_usager == -1) {
                return;
            }

            genre = choisir_genre();

            if (genre == -1) {
                return;
            }

        } else {

            genre = choisir_genre();

            if (genre == -1) {
                return;
            }

            type_usager = choisir_type_usager();

            if (type_usager == -1) {
                return;
            }
        }

        afficher_pyramide_age(liste, mode, type_usager, genre);
    }
}
