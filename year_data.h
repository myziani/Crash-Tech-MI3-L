#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "structures.h"

void initialiser_annee(DonneesAnnee* d);

void compter_personne(DonneesAnnee* d, int gravite);


NoeudId* compter_accident(NoeudId* carnet, int id_accident, DonneesAnnee* d);

void charger_annees(char* nom_fichier, DonneesAnnee tab[NBR_ANNEES]);

void afficher_annee(DonneesAnnee tab[NBR_ANNEES], int annee);

void afficher_toutes_annees(DonneesAnnee tab[NBR_ANNEES]);

void afficher_meilleure_pire(DonneesAnnee tab[NBR_ANNEES]);

void year_data(char* nom_fichier);

#endif
