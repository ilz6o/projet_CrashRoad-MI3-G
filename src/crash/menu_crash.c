#include "menu_crash.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>
// Libelles textuels pour l'affichage



const char *libelle_type_usager(int type) {
    switch (type) {
        case 1: return "Conducteur";
        case 2: return "Passager";
        case 3: return "Pieton";
        default: return "Inconnu";
    }
}

const char *libelle_genre(int genre) {
    switch (genre) {
        case 1: return "Homme";
        case 2: return "Femme";
        default: return "Inconnu";
    }
}

const char *libelle_gravite(int gravite) {
    switch (gravite) {
        case 1: return "Indemne";
        case 2: return "Tue";
        case 3: return "Blesse hospitalise";
        case 4: return "Blesse leger";
        default: return "Non renseigne";
    }
}

const char *libelle_motif(int motif) {
    switch (motif) {
        case 1: return "Domicile - travail";
        case 2: return "Domicile - ecole";
        case 3: return "Courses - achats";
        case 4: return "Utilisation professionnelle";
        case 5: return "Promenade - loisirs";
        case 9: return "Autre";
        default: return "Non renseigne";
    }
}






void afficher_details_accident(Accident *accident, int annee, int id_accident) {
    Vehicule *vehicule;
    Victime *victime;
    int num_personne;

    printf("\n=================================================\n");
    printf("   DETAILS DE L'ACCIDENT %d (ANNEE %d)\n", id_accident, annee);
    printf("=================================================\n");

    vehicule = accident->vehicules;

    while (vehicule != NULL) {
        if (vehicule->id_vehicule == 0) {
            printf("\n[ Usagers sans vehicule / Pietons ]\n");
        } else {
            printf("\n[ Vehicule #%d | Motif : %s ]\n",
                   vehicule->id_vehicule, libelle_motif(vehicule->motif));
        }

        victime = vehicule->victimes;
        num_personne = 1;

        while (victime != NULL) {
            printf("  %d. %s | %s | ",
                   num_personne,
                   libelle_type_usager(victime->type_usager),
                   libelle_genre(victime->genre));

            if (victime->age >= 0) {
                printf("%d ans | ", victime->age);
            } else {
                printf("Age inconnu | ");
            }

            printf("Etat : %s\n", libelle_gravite(victime->gravite));

            victime = victime->suivant;
            num_personne++;
        }

        vehicule = vehicule->suivant;
    }

    printf("\n=================================================\n");
}




int lire_entier_crash(int *valeur) {
    char saisie[100];
    char *fin;
    long nombre;
    int caractere;

    while (1) {
        if (fgets(saisie, sizeof(saisie), stdin) == NULL) {
            return 0;
        }

        // Refuser une saisie trop longue
        if (strchr(saisie, '\n') == NULL && !feof(stdin)) {
            while ((caractere = getchar()) != '\n'
                   && caractere != EOF) {
            }

            printf("Saisie trop longue. Recommencez : ");
            continue;
        }

        // Convertir la saisie en nombre
        errno = 0;
        nombre = strtol(saisie, &fin, 10);

        if (fin != saisie && errno == 0
            && nombre >= INT_MIN && nombre <= INT_MAX) {

            // Ignorer les espaces en fin de saisie
            while (isspace((unsigned char)*fin)) {
                fin++;
            }

            // Verifier que toute la saisie est correcte
            if (*fin == '\0') {
                *valeur = (int)nombre;
                return 1;
            }
        }

        printf("Saisie invalide. Entrez un entier : ");
    }
}






void lancer_menu_crash(Accident *arbre) {
    int annee, id_accident;
    Accident *trouve;

    while (1) {
        printf("\n===== MENU CRASH_DATA =====\n");
        printf("Entrez l'annee de l'accident (ou 0 pour quitter) : ");

        if (!lire_entier_crash(&annee) || annee == 0) {
            printf("Fin de la consultation. Au revoir !\n");
            return;
        }

        // Verification de l'annee
        if (annee < 2005 || annee > 2024) {
            printf("Annee invalide. Choisissez entre 2005 et 2024.\n");
            continue;
        }

        printf("Entrez le numero d'identifiant de l'accident : ");

        if (!lire_entier_crash(&id_accident)) {
            return;
        }

        // Verification de l'identifiant
        if (id_accident <= 0) {
            printf("Identifiant invalide. Entrez un entier positif.\n");
            continue;
        }

        trouve = rechercher_accident(arbre, annee, id_accident);

        if (trouve == NULL) {
            printf("Aucun accident trouve pour l'annee %d avec l'identifiant %d.\n",
                   annee, id_accident);
        } else {
            afficher_details_accident(trouve, annee, id_accident);
        }
    }
}