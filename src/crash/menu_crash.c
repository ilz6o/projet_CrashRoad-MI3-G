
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

        default:
            if (motif >= 6) {
                return "Autre";
            }
            return "Non renseigne";
    }
}


// Couleur selon la gravite

const char *couleur_gravite(int gravite) {
    switch (gravite) {
        case 1: return "\033[38;5;151m";
        case 2: return "\033[38;5;210m";
        case 3: return "\033[38;5;216m";
        case 4: return "\033[38;5;222m";
        default: return "\033[38;5;245m";
    }
}


// Affichage des details d'un accident

void afficher_details_accident(Accident *accident,
                               int annee, int id_accident) {
    Vehicule *vehicule;
    Victime *victime;
    int num_personne;

    printf("\n----------------------------------------\n");
    printf("\033[38;5;183m03 / DETAILS DE L'ACCIDENT\033[0m\n");
    printf("Accident #%d | Annee %d\n", id_accident, annee);
    printf("----------------------------------------\n");

    vehicule = accident->vehicules;

    while (vehicule != NULL) {

        if (vehicule->id_vehicule == 0) {
            printf("\n\033[38;5;183mUsagers sans vehicule / Pietons\033[0m\n");
        } else {
            printf("\n\033[38;5;183mVehicule #%d\033[0m\n",
                   vehicule->id_vehicule);

            printf("Motif : %s\n",
                   libelle_motif(vehicule->motif));
        }

        victime = vehicule->victimes;
        num_personne = 1;

        while (victime != NULL) {

            printf("  %d. %s | %s | ",
                   num_personne,
                   libelle_type_usager(victime->type_usager),
                   libelle_genre(victime->genre));

            if (victime->age >= 0) {
                printf("%d ans", victime->age);
            } else {
                printf("Age inconnu");
            }

            printf("\n     %sEtat : %s\033[0m\n",
                   couleur_gravite(victime->gravite),
                   libelle_gravite(victime->gravite));

            victime = victime->suivant;
            num_personne++;
        }

        vehicule = vehicule->suivant;
    }

    printf("\n----------------------------------------\n");
}


// Lecture et verification d'un entier

int lire_entier_crash(int *valeur) {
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

        printf("\033[38;5;210mSaisie invalide.\033[0m Entrez un entier positif ou nul : ");
    }
}


// Menu de consultation des accidents

void lancer_menu_crash(Accident *arbre) {
    int annee, id_accident;
    Accident *trouve;

    while (1) {

        printf("\n\033[38;5;183mCrashRoad | MI3-G\033[0m\n");
        printf("Analyse des accidents routiers\n");
        printf("\033[38;5;183m----------------------------------------\033[0m\n");

        printf("CRASH_DATA | 2005 - 2024\n");
        printf("\033[38;5;245m0 - Quitter\033[0m\n");
        printf("\033[38;5;183mAnnee de l'accident : \033[0m");

        if (!lire_entier_crash(&annee) || annee == 0) {
            printf("Fin de la consultation. Au revoir !\n");
            return;
        }

        if (annee < 2005 || annee > 2024) {
            printf("\033[38;5;210mErreur : annee comprise entre 2005 et 2024.\033[0m\n");
            continue;
        }

        printf("\033[38;5;183mIdentifiant de l'accident : \033[0m");

        if (!lire_entier_crash(&id_accident)) {
            return;
        }

        if (id_accident <= 0) {
            printf("\033[38;5;210mErreur : identifiant invalide.\033[0m\n");
            continue;
        }

        trouve = rechercher_accident(arbre, annee, id_accident);

        if (trouve == NULL) {
            printf("\033[38;5;210mAucun accident trouve pour l'annee %d avec l'identifiant %d.\033[0m\n",
                   annee, id_accident);
        } else {
            afficher_details_accident(trouve, annee, id_accident);
        }
    }
}
