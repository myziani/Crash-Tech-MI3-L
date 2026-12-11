#ifndef AVL_ACCIDENT_H
#define AVL_ACCIDENT_H

#include "structures.h"

//L'AVL des accidents (méthode du cours Info3 - 05 AVL).
//Les noms finissent par _accident pour ne pas se mélanger avec arbre_id.c,
//qui contient l'AVL des numéros utilisé par YEAR_DATA.

//cle = annee * 100000000 + id_accident
long long creer_cle(int annee, int id_accident);

NoeudAccident* creer_noeud_accident(long long cle);
NoeudAccident* rotation_gauche_accident(NoeudAccident* a);
NoeudAccident* rotation_droite_accident(NoeudAccident* a);
NoeudAccident* double_rotation_gauche_accident(NoeudAccident* a);
NoeudAccident* double_rotation_droite_accident(NoeudAccident* a);
NoeudAccident* equilibrer_accident(NoeudAccident* a);

//On insère la clé dans l'AVL. Mettre *h à 0 avant l'appel.
NoeudAccident* insertion_accident(NoeudAccident* a, long long cle, int* h);

//Retourne le noeud qui a cette clé, ou NULL s'il n'existe pas
NoeudAccident* chercher_accident(NoeudAccident* a, long long cle);

int hauteur_accident(NoeudAccident* a);

//On libère tous les noeuds et leurs véhicules (parcours postfixe)
void liberer_accidents(NoeudAccident* a);

#endif
