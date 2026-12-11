#include "menu_crash.h"
#include <stdio.h>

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
    int caractere, resultat;

    while (1) {
        resultat = scanf("%d", valeur);

        if (resultat == EOF) {
            return 0;
        }

        if (resultat == 1) {
            return 1;
        }

        while ((caractere = getchar()) != '\n' && caractere != EOF) {
        }

        if (caractere == EOF) {
            return 0;
        }

        printf("Saisie invalide. Entrez un nombre : ");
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

        printf("Entrez le numero d'identifiant de l'accident : ");

        if (!lire_entier_crash(&id_accident)) {
            return;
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
