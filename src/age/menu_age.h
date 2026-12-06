#ifndef MENU_AGE_H
#define MENU_AGE_H

#include "donnees_age.h"

// Affichage de la pyramide des ages

void afficher_pyramide_age(ChainonAge *liste, int mode,
                           int type_usager, int genre);

// Menu de consultation des ages

void lancer_menu_ages(ChainonAge *liste);

#endif
