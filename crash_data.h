#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "structures.h"

//On ajoute la victime de la ligne au bon véhicule de l'accident
void ajouter_ligne_accident(NoeudAccident* accident, LigneCSV* ligne);

//On lit le fichier et on construit l'AVL des accidents
NoeudAccident* charger_accidents(char* nom_fichier);

//On affiche le récapitulatif d'un accident
void afficher_accident(NoeudAccident* accident, int annee, int id_accident);

void crash_data(char* nom_fichier);

#endif
