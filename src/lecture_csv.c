#include "lecture_csv.h"
#include <stdio.h>
#include <stdlib.h>

#define TAILLE_LIGNE 256
#define MAX_ID_ACCIDENT 100000

int lire_csv_annees(char nom_fichier[], DonneesAnnees *donnees) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s.\n", nom_fichier);
        exit(1);
    }

    char ligne[TAILLE_LIGNE];

    /* 1. On lit la premiere ligne (l'en-tete des colonnes) pour la sauter */
    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : le fichier %s est vide.\n", nom_fichier);
        fclose(fichier);
        exit(1);
    }

    /*
     * 2. Pour chaque annee (20 cases), on cree un tableau de marqueurs :
     *    accidents_vus[indice_annee][id_accident] vaut :
     *      - 0 si cet accident n'a pas encore ete compte
     *      - 1 s'il a deja ete compte
     *    calloc initialise toutes les cases a 0 automatiquement.
     */
    int *accidents_vus[NB_ANNEES];
    int taille_tab[NB_ANNEES];

    for (int i = 0; i < NB_ANNEES; i++) {
        taille_tab[i] = MAX_ID_ACCIDENT;
        accidents_vus[i] = calloc(taille_tab[i], sizeof(int));
        if (accidents_vus[i] == NULL) {
            printf("Erreur : probleme d'allocation memoire.\n");
            exit(1);
        }
    }

    /* Variables temporaires pour stocker les colonnes d'une ligne */
    int annee, id_accident, emplacement, type_usager, gravite, genre, annee_naissance, motif;
    int numero_ligne = 1;

    /* 3. Lecture du fichier ligne par ligne jusqu'a la fin */
    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        numero_ligne++;

        /* On ignore une eventuelle ligne vide a la fin du fichier */
        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }

        /*
         * sscanf decoupe la ligne autour des ';' :
         * %*[^;] permet d'ignorer la 3e colonne (vehicle_id) qu'elle contienne
         * des chiffres ou des lettres (comme A01).
         * On verifie que les 8 nombres attendus ont bien ete lus.
         */
        int nb_lus = sscanf(ligne, "%d;%d;%*[^;];%d;%d;%d;%d;%d;%d",
                            &annee, &id_accident, &emplacement, &type_usager,
                            &gravite, &genre, &annee_naissance, &motif);

        if (nb_lus != 8) {
            printf("Erreur de format dans le fichier a la ligne %d.\n", numero_ligne);
            fclose(fichier);
            exit(1);
        }

        /* On verifie que l'annee est bien entre 2005 et 2024 */
        if (annee >= ANNEE_MIN && annee <= ANNEE_MAX && id_accident >= 0) {
            int indice_annee = annee - ANNEE_MIN;

            /* Si jamais un fichier contient un ID plus grand que 100 000, on agrandit */
            if (id_accident >= taille_tab[indice_annee]) {
                int ancienne_taille = taille_tab[indice_annee];
                int nouvelle_taille = id_accident + 10000;

                int *temp = realloc(accidents_vus[indice_annee], nouvelle_taille * sizeof(int));
                if (temp == NULL) {
                    printf("Erreur : probleme d'allocation memoire.\n");
                    exit(1);
                }
                accidents_vus[indice_annee] = temp;

                /* On met les nouvelles cases a 0 */
                for (int k = ancienne_taille; k < nouvelle_taille; k++) {
                    accidents_vus[indice_annee][k] = 0;
                }
                taille_tab[indice_annee] = nouvelle_taille;
            }

            /* Si cet accident n'a pas encore ete vu cette annee-la, on le compte */
            if (accidents_vus[indice_annee][id_accident] == 0) {
                accidents_vus[indice_annee][id_accident] = 1;
                ajouter_accident(donnees, annee);
            }

            /* Dans tous les cas, chaque ligne represente une victime a ajouter */
            ajouter_victime(donnees, annee, gravite);
        }
    }

    /* 4. On libere toute la memoire allouee et on ferme le fichier */
    for (int i = 0; i < NB_ANNEES; i++) {
        free(accidents_vus[i]);
    }
    fclose(fichier);

    return 1;
}
