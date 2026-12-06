#ifndef DONNEES_AGE_H
#define DONNEES_AGE_H

#define NB_TYPES_USAGERS 4
#define NB_GENRES 3

// Statistiques pour un age

typedef struct chainon_age {
    int age;
    int personnes[NB_TYPES_USAGERS][NB_GENRES];
    struct chainon_age *suivant;
} ChainonAge;


// Prototypes des fonctions

ChainonAge *creer_chainon_age(int age);

ChainonAge *ajouter_personne_age(ChainonAge *liste, int age,
                                int type_usager, int genre);

void liberer_liste_age(ChainonAge *liste);

#endif
