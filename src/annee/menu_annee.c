
#include "menu_annee.h"
#include <stdio.h>

// Affichage des statistiques d'une annee

void afficher_statistiques_annee(StatistiquesAnnee stats) {
    int total_victimes = 0;
    int i;

    for (i = 0; i < NB_GRAVITES; i++) {
        total_victimes += stats.victimes[i];
    }

    printf("\n\033[38;5;183m01 / STATISTIQUES ANNUELLES\033[0m\n");
    printf("Annee %d\n", stats.annee);
    printf("----------------------------------------\n\n");

    printf("%-25s : %d\n", "Accidents", stats.nombre_accidents);
    printf("%-25s : %d\n", "Personnes impliquees", total_victimes);

    printf("\n----------------------------------------\n");

    printf("\033[38;5;151m%-25s : %d\033[0m\n",
           "Indemnes", stats.victimes[1]);

    printf("\033[38;5;222m%-25s : %d\033[0m\n",
           "Blesses legers", stats.victimes[4]);

    printf("\033[38;5;216m%-25s : %d\033[0m\n",
           "Blesses graves", stats.victimes[3]);

    printf("\033[38;5;210m%-25s : %d\033[0m\n",
           "Tues", stats.victimes[2]);

    if (stats.victimes[0] > 0) {
        printf("\033[38;5;245m%-25s : %d\033[0m\n",
               "Non renseigne", stats.victimes[0]);
    }

    printf("----------------------------------------\n");
}


// Lecture et verification d'un entier

static int lire_entier_annee(int *valeur) {
    int caractere;
    int nombre;
    int nb_chiffres;
    int valide;

    while (1) {
        nombre = 0;
        nb_chiffres = 0;
        valide = 1;

        while ((caractere = getchar()) != '\n'
               && caractere != EOF) {

            if (caractere >= '0' && caractere <= '9'
                && nb_chiffres < 8) {

                nombre = nombre * 10 + (caractere - '0');
                nb_chiffres++;

            } else {
                valide = 0;
            }
        }

        if (caractere == EOF) {
            return 0;
        }

        if (valide == 1 && nb_chiffres > 0) {
            *valeur = nombre;
            return 1;
        }

        printf("\033[38;5;210mSaisie invalide.\033[0m Entrez un entier : ");
    }
}


// Menu de consultation des annees

void lancer_menu_annees(DonneesAnnees *donnees) {
    int choix;
    int indice;

    while (1) {

        printf("\n\033[38;5;183mCrashRoad | MI3-G\033[0m\n");
        printf("Analyse des accidents routiers\n");
        printf("\033[38;5;183m----------------------------------------\033[0m\n");

        printf("YEAR_DATA | %d - %d\n", ANNEE_MIN, ANNEE_MAX);
        printf("\033[38;5;245m0 - Quitter\033[0m\n");
        printf("\033[38;5;183mAnnee a consulter : \033[0m");

        if (!lire_entier_annee(&choix)) {
            return;
        }

        if (choix == 0) {
            printf("Fin de la consultation. Au revoir !\n");
            return;
        }

        if (choix >= ANNEE_MIN && choix <= ANNEE_MAX) {
            indice = choix - ANNEE_MIN;
            afficher_statistiques_annee(donnees->annees[indice]);
        } else {
            printf("\033[38;5;210mErreur : l'annee doit etre comprise entre %d et %d.\033[0m\n",
                   ANNEE_MIN, ANNEE_MAX);
        }
    }
}
