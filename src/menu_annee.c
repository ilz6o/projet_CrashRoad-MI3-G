#include "menu_annee.h"
#include <stdio.h>


void afficher_statistiques_annee(StatistiquesAnnee stats) {
    int total_victimes = stats.victimes[0] + stats.victimes[1] + stats.victimes[2]
                       + stats.victimes[3] + stats.victimes[4];

    printf("\n========================================\n");
    printf("   STATISTIQUES DE L'ANNEE %d\n", stats.annee);
    printf("========================================\n");
    printf("Nombre total d'accidents : %d\n", stats.nombre_accidents);
    printf("Nombre total de personnes impliquees : %d\n", total_victimes);
    printf("  - Indemnes         : %d\n", stats.victimes[1]);
    printf("  - Tues             : %d\n", stats.victimes[2]);
    printf("  - Blesses graves   : %d\n", stats.victimes[3]);
    printf("  - Blesses legers   : %d\n", stats.victimes[4]);

    if (stats.victimes[0] > 0) {
        printf("  - Non renseigne    : %d\n", stats.victimes[0]);
    }
    printf("========================================\n");
}


void lancer_menu_annees(DonneesAnnees *donnees) {
    int choix = -1;

    while (choix != 0) {
        printf("\n--- Menu YEAR_DATA (%d - %d) ---\n", ANNEE_MIN, ANNEE_MAX);
        printf("Entrez une annee a consulter (ou 0 pour quitter) : ");


        if (scanf("%d", &choix) != 1) {
            printf("Erreur : veuillez entrer un nombre valide.\n");

          
            while (getchar() != '\n') {
            }
            choix = -1;
            continue;
        }

        if (choix == 0) {
            printf("Fin de la consultation. Au revoir !\n");
        } else if (choix >= ANNEE_MIN && choix <= ANNEE_MAX) {
            int indice = choix - ANNEE_MIN;
            afficher_statistiques_annee(donnees->annees[indice]);
        } else {
            printf("Erreur : l'annee doit etre comprise entre %d et %d.\n",
                   ANNEE_MIN, ANNEE_MAX);
        }
    }
}
