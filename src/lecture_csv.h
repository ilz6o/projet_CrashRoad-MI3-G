#ifndef LECTURE_CSV_H
#define LECTURE_CSV_H

#include "annee/donnees_annee.h"
#include "age/donnees_age.h"

// Lecture du CSV pour le mode YEAR_DATA

int lire_csv_annees(char nom_fichier[], DonneesAnnees *donnees);

// Lecture du CSV pour le mode AGE_DATA

ChainonAge *lire_csv_ages(char nom_fichier[]);

#endif


