#include "donnees_age.h"
#include <stdio.h>
#include <stdlib.h>

// Creation d'un chainon pour un nouvel age

ChainonAge *creer_chainon_age(int age) {
    ChainonAge *nouveau = malloc(sizeof(ChainonAge));
    int i, j;

    if (nouveau == NULL) {
        printf("Erreur : allocation memoire impossible.\n");
        exit(1);
    }

    nouveau->age = age;
    nouveau->suivant = NULL;

    for (i = 0; i < NB_TYPES_USAGERS; i++) {
        for (j = 0; j < NB_GENRES; j++) {
            nouveau->personnes[i][j] = 0;
        }
    }

    return nouveau;
}


// Ajout d'une personne dans la liste triee par age

ChainonAge *ajouter_personne_age(ChainonAge *liste, int age,
                                int type_usager, int genre) {

    ChainonAge *courant = liste;
    ChainonAge *precedent = NULL;
    ChainonAge *nouveau;

    if (type_usager < 1 || type_usager >= NB_TYPES_USAGERS) {
        type_usager = 0;
    }

    if (genre < 1 || genre >= NB_GENRES) {
        genre = 0;
    }

    // Recherche de l'age dans la liste

    while (courant != NULL && courant->age < age) {
        precedent = courant;
        courant = courant->suivant;
    }

    // Si l'age existe deja

    if (courant != NULL && courant->age == age) {
        courant->personnes[type_usager][genre]++;
    } else {

        // Creation et insertion du nouvel age

        nouveau = creer_chainon_age(age);
        nouveau->personnes[type_usager][genre]++;
        nouveau->suivant = courant;

        if (precedent == NULL) {
            liste = nouveau;
        } else {
            precedent->suivant = nouveau;
        }
    }

    return liste;
}


// Liberation de tous les chainons

void liberer_liste_age(ChainonAge *liste) {
    ChainonAge *temp;

    while (liste != NULL) {
        temp = liste;
        liste = liste->suivant;
        free(temp);
    }
}
