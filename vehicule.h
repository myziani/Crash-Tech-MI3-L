#ifndef VEHICULE_H
#define VEHICULE_H

#include "structures.h"

//Les listes chainées utilisées par CRASH_DATA :
//un accident a une liste de véhicules, un véhicule a une liste de victimes.

Victime* creer_victime(LigneCSV* ligne);

//On ajoute la victime à la fin de la liste. Retourne la tête.
Victime* ajouter_victime(Victime* tete, Victime* nouvelle);

Vehicule* creer_vehicule(int identifiant);

//On cherche un véhicule dans la liste. Retourne NULL s'il n'y est pas.
Vehicule* chercher_vehicule(Vehicule* tete, int identifiant);

//On ajoute un véhicule en gardant la liste triée par identifiant.
Vehicule* ajouter_vehicule(Vehicule* tete, int identifiant);

//On libère tous les véhicules de la liste et leurs victimes.
void liberer_vehicules(Vehicule* tete);

#endif
