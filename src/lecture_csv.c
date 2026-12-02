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

    
    if (fgets(ligne, TAILLE_LIGNE, fichier) == NULL) {
        printf("Erreur : le fichier %s est vide.\n", nom_fichier);
        fclose(fichier);
        exit(1);
    }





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

    
    int annee, id_accident, emplacement, type_usager, gravite, genre, annee_naissance, motif;
    int numero_ligne = 1;


    
    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        numero_ligne++;


        if (ligne[0] == '\n' || ligne[0] == '\r') {
            continue;
        }





        
        int nb_lus = sscanf(ligne, "%d;%d;%*[^;];%d;%d;%d;%d;%d;%d",
                            &annee, &id_accident, &emplacement, &type_usager,
                            &gravite, &genre, &annee_naissance, &motif);

        if (nb_lus != 8) {
            printf("Erreur de format dans le fichier a la ligne %d.\n", numero_ligne);
            fclose(fichier);
            exit(1);
        }

        
        if (annee >= ANNEE_MIN && annee <= ANNEE_MAX && id_accident >= 0) {
            int indice_annee = annee - ANNEE_MIN;

            
            if (id_accident >= taille_tab[indice_annee]) {
                int ancienne_taille = taille_tab[indice_annee];
                int nouvelle_taille = id_accident + 10000;

                int *temp = realloc(accidents_vus[indice_annee], nouvelle_taille * sizeof(int));
                if (temp == NULL) {
                    printf("Erreur : probleme d'allocation memoire.\n");
                    exit(1);
                }
                accidents_vus[indice_annee] = temp;

               
                for (int k = ancienne_taille; k < nouvelle_taille; k++) {
                    accidents_vus[indice_annee][k] = 0;
                }
                taille_tab[indice_annee] = nouvelle_taille;
            }

         
            if (accidents_vus[indice_annee][id_accident] == 0) {
                accidents_vus[indice_annee][id_accident] = 1;
                ajouter_accident(donnees, annee);
            }


            
            ajouter_victime(donnees, annee, gravite);
        }
    }

    
    for (int i = 0; i < NB_ANNEES; i++) {
        free(accidents_vus[i]);
    }
    fclose(fichier);

    return 1;
}
