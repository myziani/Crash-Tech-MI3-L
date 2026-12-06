#ifndef ARBRE_ID_H
#define ARBRE_ID_H

#include "structures.h"

NoeudId* creer_noeud_id(int id);
NoeudId* rotation_gauche(NoeudId* a);
NoeudId* rotation_droite(NoeudId* a);
NoeudId* double_rotation_gauche(NoeudId* a);
NoeudId* double_rotation_droite(NoeudId* a);
NoeudId* equilibrer_avl(NoeudId* a);

NoeudId* insertion_avl(NoeudId* a, int id, int* h);

int recherche_id(NoeudId* a, int id);

void liberer_arbre_id(NoeudId* a);

#endif
