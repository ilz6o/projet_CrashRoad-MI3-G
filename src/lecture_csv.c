#include "lecture_csv.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define TAILLE_LIGNE 256

int lire_csv_annees(char nom_fichier[], DonneesAnnees *donnees) {

    FILE *fichier = fopen(nom_fichier, "r");
    char ligne[TAILLE_LIGNE];

    int tailles[NB_ANNEES] = {0};
    char *accidents_vus[NB_ANNEES] = {NULL};

    int annee, id_accident, gravite, indice, i, j;
    int vehicule, emplacement, type_usager, genre, naissance, motif;

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir %s.\n", nom_fichier);
        exit(1);
    }

    initialiser_donnees_annees(donnees);

    // Ignorer la ligne des noms de colonnes
    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : fichier vide ou illisible.\n");
        exit(1);
    }

    // Premier parcours : trouver la taille de chaque tableau
    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {

        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }

        if (sscanf(ligne, "%d;%d", &annee, &id_accident) != 2 ||
            annee < ANNEE_MIN || annee > ANNEE_MAX ||
            id_accident < 0 || id_accident == INT_MAX) {

            printf("Erreur : annee ou identifiant invalide.\n");
            exit(1);
        }

        indice = annee - ANNEE_MIN;

        if (id_accident + 1 > tailles[indice]) {
            tailles[indice] = id_accident + 1;
        }
    }

    if (ferror(fichier)) {
        printf("Erreur : lecture du fichier.\n");
        exit(1);
    }

    // Allocation et initialisation des tableaux
    for (i = 0; i < NB_ANNEES; i++) {

        if (tailles[i] > 0) {

            accidents_vus[i] = malloc(tailles[i] * sizeof(char));

            if (accidents_vus[i] == NULL) {
                printf("Erreur : allocation memoire.\n");
                exit(1);
            }

            for (j = 0; j < tailles[i]; j++) {
                accidents_vus[i][j] = 0;
            }
        }
    }

    // Revenir au debut et ignorer de nouveau l'en-tete
    if (fseek(fichier, 0, SEEK_SET) != 0 ||
        fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {

        printf("Erreur : impossible de relire le fichier.\n");
        exit(1);
    }

    // Second parcours : compter les accidents et les victimes
    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {

        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }

        if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                   &annee, &id_accident, &vehicule, &emplacement,
                   &type_usager, &gravite, &genre, &naissance, &motif) != 9 ||
            annee < ANNEE_MIN || annee > ANNEE_MAX) {

            printf("Erreur : format du CSV invalide.\n");
            exit(1);
        }

        indice = annee - ANNEE_MIN;

        if (id_accident < 0 || id_accident >= tailles[indice]) {
            printf("Erreur : identifiant invalide.\n");
            exit(1);
        }

        if (accidents_vus[indice][id_accident] == 0) {
            ajouter_accident(donnees, annee);
            accidents_vus[indice][id_accident] = 1;
        }

        ajouter_victime(donnees, annee, gravite);
    }

    if (ferror(fichier)) {
        printf("Erreur : lecture du fichier.\n");
        exit(1);
    }

    // Liberer la memoire et fermer le fichier
    for (i = 0; i < NB_ANNEES; i++) {
        free(accidents_vus[i]);
    }

    fclose(fichier);

    return 1;
}


// Lecture du CSV pour le mode AGE_DATA

ChainonAge *lire_csv_ages(char nom_fichier[]) {

    FILE *fichier = fopen(nom_fichier, "r");
    char ligne[TAILLE_LIGNE];

    ChainonAge *liste = NULL;

    int annee, id_accident, vehicule, emplacement;
    int type_usager, gravite, genre, naissance, motif;
    int age;

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        exit(1);
    }

    // Ignorer la premiere ligne du CSV

    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : fichier vide ou illisible.\n");
        exit(1);
    }

    // Lecture du fichier ligne par ligne

    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {

        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }

        if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                   &annee, &id_accident, &vehicule, &emplacement,
                   &type_usager, &gravite, &genre, &naissance,
                   &motif) != 9) {

            printf("Erreur : format du CSV invalide.\n");
            exit(1);
        }

        if (annee < ANNEE_MIN || annee > ANNEE_MAX ||
            naissance < 0 || naissance > annee) {

            printf("Erreur : annee invalide.\n");
            exit(1);
        }

        // Calcul de l'age et ajout dans la liste

        if (naissance != 0) {

            age = annee - naissance;

            liste = ajouter_personne_age(liste, age,
                                         type_usager, genre);
        }
    }

    if (ferror(fichier)) {
        printf("Erreur : lecture du fichier.\n");
        exit(1);
    }

    fclose(fichier);

    return liste;
}


// Lecture du CSV pour le mode CRASH_DATA

Accident *lire_csv_crash(char nom_fichier[]) {

    FILE *fichier = fopen(nom_fichier, "r");
    char ligne[TAILLE_LIGNE];

    Accident *arbre = NULL;

    int annee, id_accident, vehicule, emplacement;
    int type_usager, gravite, genre, naissance, motif;
    int age;

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir %s.\n", nom_fichier);
        exit(1);
    }

    // Ignorer la premiere ligne du CSV

    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : fichier vide ou illisible.\n");
        exit(1);
    }

    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {

        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }

        if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                   &annee, &id_accident, &vehicule, &emplacement,
                   &type_usager, &gravite, &genre, &naissance,
                   &motif) != 9) {

            printf("Erreur : format du CSV invalide.\n");
            exit(1);
        }

        if (annee < ANNEE_MIN || annee > ANNEE_MAX ||
            naissance < 0 || naissance > annee) {

            printf("Erreur : annee invalide.\n");
            exit(1);
        }

        if (naissance != 0) {
            age = annee - naissance;
        } else {
            age = -1;
        }

        arbre = ajouter_donnees_crash(arbre, annee, id_accident, vehicule,
                                      motif, age, type_usager, genre, gravite);
    }

    if (ferror(fichier)) {
        printf("Erreur : lecture du fichier.\n");
        exit(1);
    }

    fclose(fichier);

    return arbre;
}


        
 
