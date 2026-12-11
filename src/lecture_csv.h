#ifndef LECTURE_CSV_H
#define LECTURE_CSV_H

#include "annee/donnees_annee.h"
#include "age/donnees_age.h"
#include "crash/donnees_crash.h"

// Lecture de YEAR_DATA

int lire_csv_annees(char nom_fichier[], DonneesAnnees *donnees);

// Lecture de AGE_DATA

ChainonAge *lire_csv_ages(char nom_fichier[]);

// Lecture de CRASH_DATA

Accident *lire_csv_crash(char nom_fichier[]);

#endif
