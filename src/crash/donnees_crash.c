#include "donnees_crash.h"
#include <stdio.h>
#include <stdlib.h>

// Calcul d'une cle unique a partir de l'annee et du numero d'accident

long long calculer_cle_accident(int annee, int id_accident) {
    return (long long)annee * 10000000000LL + id_accident;
}


// Creation d'une victime

Victime *creer_victime(int age, int type_usager, int genre, int gravite) {
    Victime *nouveau = malloc(sizeof(Victime));

    if (nouveau == NULL) {
        printf("Erreur : allocation memoire victime.\n");
        exit(1);
    }

    nouveau->age = age;
    nouveau->type_usager = type_usager;
    nouveau->genre = genre;
    nouveau->gravite = gravite;
    nouveau->suivant = NULL;

    return nouveau;
}


// Ordre d'affichage des usagers

int ordre_usager(int type) {
    if (type >= 1 && type <= 3) {
        return type;
    }

    return 4;
}


// Insertion triee d'une victime

Victime *ajouter_victime_vehicule(Victime *liste, int age,
                                  int type_usager, int genre, int gravite) {

    Victime *nouveau = creer_victime(age, type_usager, genre, gravite);
    Victime *courant = liste;
    Victime *precedent = NULL;

    while (courant != NULL &&
           ordre_usager(courant->type_usager) <= ordre_usager(type_usager)) {

        precedent = courant;
        courant = courant->suivant;
    }

    nouveau->suivant = courant;

    if (precedent == NULL) {
        return nouveau;
    }

    precedent->suivant = nouveau;

    return liste;
}

// Insertion triee ou mise a jour d'un vehicule

Vehicule *ajouter_vehicule_accident(Vehicule *liste, int id_vehicule, int motif,
                                    int age, int type_usager,
                                    int genre, int gravite) {

    Vehicule *courant = liste;
    Vehicule *precedent = NULL;
    Vehicule *nouveau;
    int priorite = 0;

    // Determination de la priorite du motif

    if (motif <= 0) {
        motif = 0;
    } else if (type_usager == 1) {
        priorite = 2;
    } else {
        priorite = 1;
    }

    // Recherche de la position du vehicule

    while (courant != NULL && courant->id_vehicule < id_vehicule) {
        precedent = courant;
        courant = courant->suivant;
    }

    // Si le vehicule existe deja

    if (courant != NULL && courant->id_vehicule == id_vehicule) {

        if (priorite > courant->priorite_motif ||
            (priorite == courant->priorite_motif
             && motif < courant->motif)) {

            courant->motif = motif;
            courant->priorite_motif = priorite;
        }

        courant->victimes = ajouter_victime_vehicule(
            courant->victimes, age, type_usager, genre, gravite);

        return liste;
    }

    // Creation d'un nouveau vehicule

    nouveau = malloc(sizeof(Vehicule));

    if (nouveau == NULL) {
        printf("Erreur : allocation memoire vehicule.\n");
        exit(1);
    }

    nouveau->id_vehicule = id_vehicule;
    nouveau->motif = motif;
    nouveau->priorite_motif = priorite;
    nouveau->victimes = creer_victime(age, type_usager, genre, gravite);

    // Insertion a la bonne position

    nouveau->suivant = courant;

    if (precedent == NULL) {
        return nouveau;
    }

    precedent->suivant = nouveau;

    return liste;
}

// Creation d'un noeud Accident pour l'AVL

Accident *creer_accident(long long cle, int id_vehicule, int motif,
                         int age, int type_usager, int genre, int gravite) {
    Accident *nouveau = malloc(sizeof(Accident));

    if (nouveau == NULL) {
        printf("Erreur : allocation memoire accident.\n");
        exit(1);
    }

    nouveau->cle = cle;
    nouveau->equilibre = 0;
    nouveau->vehicules = ajouter_vehicule_accident(
        NULL, id_vehicule, motif, age, type_usager, genre, gravite);
    nouveau->fg = NULL;
    nouveau->fd = NULL;

    return nouveau;
}


// Fonctions d'equilibrage de l'arbre AVL

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int min_int(int a, int b) {
    return (a < b) ? a : b;
}

Accident *rotation_gauche(Accident *a) {
    Accident *pivot = a->fd;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->fd = pivot->fg;
    pivot->fg = a;

    a->equilibre = eq_a - max_int(eq_p, 0) - 1;
    pivot->equilibre = min_int(eq_a - 2, min_int(eq_a + eq_p - 2, eq_p - 1));

    return pivot;
}

Accident *rotation_droite(Accident *a) {
    Accident *pivot = a->fg;
    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->fg = pivot->fd;
    pivot->fd = a;

    a->equilibre = eq_a - min_int(eq_p, 0) + 1;
    pivot->equilibre = max_int(eq_a + 2, max_int(eq_a + eq_p + 2, eq_p + 1));

    return pivot;
}

Accident *double_rotation_gauche(Accident *a) {
    a->fd = rotation_droite(a->fd);
    return rotation_gauche(a);
}

Accident *double_rotation_droite(Accident *a) {
    a->fg = rotation_gauche(a->fg);
    return rotation_droite(a);
}

Accident *equilibrer_avl(Accident *a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0) {
            return rotation_gauche(a);
        } else {
            return double_rotation_gauche(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) {
            return rotation_droite(a);
        } else {
            return double_rotation_droite(a);
        }
    }
    return a;
}


// Insertion recursive dans l'AVL

Accident *inserer_avl_crash(Accident *arbre, long long cle, int id_vehicule,
                            int motif, int age, int type_usager,
                            int genre, int gravite, int *h) {
    if (arbre == NULL) {
        *h = 1;
        return creer_accident(cle, id_vehicule, motif,
                              age, type_usager, genre, gravite);
    }

    if (cle < arbre->cle) {
        arbre->fg = inserer_avl_crash(arbre->fg, cle, id_vehicule, motif,
                                      age, type_usager, genre, gravite, h);
        *h = -(*h);
    } else if (cle > arbre->cle) {
        arbre->fd = inserer_avl_crash(arbre->fd, cle, id_vehicule, motif,
                                      age, type_usager, genre, gravite, h);
    } else {
        arbre->vehicules = ajouter_vehicule_accident(
            arbre->vehicules, id_vehicule, motif,
            age, type_usager, genre, gravite);
        *h = 0;
        return arbre;
    }

    if (*h != 0) {
        arbre->equilibre += *h;
        arbre = equilibrer_avl(arbre);
        if (arbre->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }

    return arbre;
}


// Fonction publique d'ajout d'une ligne CSV dans l'arbre

Accident *ajouter_donnees_crash(Accident *arbre, int annee, int id_accident,
                                int id_vehicule, int motif, int age,
                                int type_usager, int genre, int gravite) {
    int h = 0;
    long long cle = calculer_cle_accident(annee, id_accident);

    return inserer_avl_crash(arbre, cle, id_vehicule, motif,
                             age, type_usager, genre, gravite, &h);
}


// Recherche d'un accident par annee et identifiant

Accident *rechercher_accident(Accident *arbre, int annee, int id_accident) {
    long long cle = calculer_cle_accident(annee, id_accident);

    while (arbre != NULL) {
        if (cle == arbre->cle) {
            return arbre;
        } else if (cle < arbre->cle) {
            arbre = arbre->fg;
        } else {
            arbre = arbre->fd;
        }
    }

    return NULL;
}


// Liberation de la memoire de l'arbre et de ses listes

void liberer_arbre_crash(Accident *arbre) {
    Vehicule *vehicule, *vehicule_suiv;
    Victime *victime, *victime_suiv;

    if (arbre == NULL) {
        return;
    }

    liberer_arbre_crash(arbre->fg);
    liberer_arbre_crash(arbre->fd);

    vehicule = arbre->vehicules;
    while (vehicule != NULL) {
        victime = vehicule->victimes;
        while (victime != NULL) {
            victime_suiv = victime->suivant;
            free(victime);
            victime = victime_suiv;
        }
        vehicule_suiv = vehicule->suivant;
        free(vehicule);
        vehicule = vehicule_suiv;
    }

    free(arbre);
}
