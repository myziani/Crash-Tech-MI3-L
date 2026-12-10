#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "structures.h"

NoeudAge* creer_noeud_age(int age);

NoeudAge* ajouter_personne_age(NoeudAge* tete, int age, int type_usager, int genre);

void liberer_liste_age(NoeudAge* tete);

NoeudAge* charger_ages(char* nom_fichier);

void afficher_pyramide(NoeudAge* tete, int mode, int filtre_type, int filtre_genre);

void age_data(char* nom_fichier);

#endif
