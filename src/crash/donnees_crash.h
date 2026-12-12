#ifndef DONNEES_CRASH_H
#define DONNEES_CRASH_H

// Structure d'une victime

typedef struct victime {
    int age;
    int type_usager;
    int genre;
    int gravite;
    struct victime *suivant;
} Victime;

// Structure d'un vehicule

typedef struct vehicule {
    int id_vehicule;
    int motif;
    int priorite_motif;
    Victime *victimes;
    struct vehicule *suivant;
} Vehicule;

// Structure d'un accident (noeud de l'AVL)

typedef struct accident {
    long long cle;
    int equilibre;
    Vehicule *vehicules;
    struct accident *fg;
    struct accident *fd;
} Accident;

// Prototypes des fonctions

Accident *ajouter_donnees_crash(Accident *arbre, int annee, int id_accident,
                                int id_vehicule, int motif, int age,
                                int type_usager, int genre, int gravite);

Accident *rechercher_accident(Accident *arbre, int annee, int id_accident);

void liberer_arbre_crash(Accident *arbre);

#endif
