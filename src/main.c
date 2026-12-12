#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lecture_csv.h"
#include "annee/donnees_annee.h"
#include "annee/menu_annee.h"
#include "age/donnees_age.h"
#include "age/menu_age.h"
#include "crash/donnees_crash.h"
#include "crash/menu_crash.h"



int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("\033[38;5;210mErreur : nombre d'arguments incorrect.\033[0m\n");
        printf("Usage : %s <MODE> <fichier.csv>\n", argv[0]);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }

    char *mode = argv[1];
    char *nom_fichier = argv[2];

    if (strcmp(mode, "YEAR_DATA") == 0) {
        DonneesAnnees donnees;

        initialiser_donnees_annees(&donnees);
        lire_csv_annees(nom_fichier, &donnees);
        lancer_menu_annees(&donnees);

    } else if (strcmp(mode, "AGE_DATA") == 0) {
        ChainonAge *liste_ages = lire_csv_ages(nom_fichier);

        lancer_menu_ages(liste_ages);
        liberer_liste_age(liste_ages);

    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        Accident *arbre_crash = lire_csv_crash(nom_fichier);

        lancer_menu_crash(arbre_crash);
        liberer_arbre_crash(arbre_crash);

    } else {
       printf("\033[38;5;210mErreur : mode '%s' inconnu.\033[0m\n", mode);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }

    return 0;
}
