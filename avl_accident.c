#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "fonction.h"
#include "vehicule.h"
#include "avl_accident.h"

//Le numéro d'accident recommence à 1 chaque année, donc on met l'année
//dans la clé pour ne pas confondre l'accident 1 de 2005 et celui de 2006
long long creer_cle(int annee, int id_accident){
  return (long long)annee * 100000000 + id_accident;
}

NoeudAccident* creer_noeud_accident(long long cle){
  NoeudAccident* noeud = malloc(sizeof(NoeudAccident));

  if(noeud == NULL){
    printf("Erreur : mémoire insuffisante\n");
    exit(3);
  }
  noeud->cle = cle;
  noeud->vehicules = NULL;     //pas encore de véhicule
  noeud->fg = NULL;            //pas de fils à la création
  noeud->fd = NULL;
  noeud->equilibre = 0;
  return noeud;
}

NoeudAccident* rotation_gauche_accident(NoeudAccident* a){
  NoeudAccident* pivot;
  int eq_a, eq_p;

  pivot = a->fd;
  a->fd = pivot->fg;
  pivot->fg = a;

  eq_a = a->equilibre;
  eq_p = pivot->equilibre;
  a->equilibre = eq_a - max2(eq_p, 0) - 1;
  pivot->equilibre = min2(min2(eq_a - 2, eq_a + eq_p - 2), eq_p - 1);

  a = pivot;
  return a;
}

NoeudAccident* rotation_droite_accident(NoeudAccident* a){
  NoeudAccident* pivot;
  int eq_a, eq_p;

  pivot = a->fg;
  a->fg = pivot->fd;
  pivot->fd = a;

  eq_a = a->equilibre;
  eq_p = pivot->equilibre;
  a->equilibre = eq_a - min2(eq_p, 0) + 1;
  pivot->equilibre = max2(max2(eq_a + 2, eq_a + eq_p + 2), eq_p + 1);

  a = pivot;
  return a;
}

NoeudAccident* double_rotation_gauche_accident(NoeudAccident* a){
  a->fd = rotation_droite_accident(a->fd);
  return rotation_gauche_accident(a);
}

NoeudAccident* double_rotation_droite_accident(NoeudAccident* a){
  a->fg = rotation_gauche_accident(a->fg);
  return rotation_droite_accident(a);
}

NoeudAccident* equilibrer_accident(NoeudAccident* a){
  if(a->equilibre >= 2){              //sous-arbre droit plus profond
    if(a->fd->equilibre >= 0){
      return rotation_gauche_accident(a);
    }
    else{
      return double_rotation_gauche_accident(a);
    }
  }
  else if(a->equilibre <= -2){        //sous-arbre gauche plus profond
    if(a->fg->equilibre <= 0){
      return rotation_droite_accident(a);
    }
    else{
      return double_rotation_droite_accident(a);
    }
  }
  return a;
}

NoeudAccident* insertion_accident(NoeudAccident* a, long long cle, int* h){
  if(a == NULL){
    *h = 1;
    return creer_noeud_accident(cle);
  }
  else if(cle < a->cle){
    a->fg = insertion_accident(a->fg, cle, h);
    *h = -*h;                         //différence de -1 si on insère à gauche
  }
  else if(cle > a->cle){
    a->fd = insertion_accident(a->fd, cle, h);
  }
  else{
    *h = 0;                           //déjà présent
    return a;
  }

  if(*h != 0){                        //s'il y a un changement
    a->equilibre = a->equilibre + *h;
    a = equilibrer_accident(a);
    if(a->equilibre == 0){            //l'arbre est rééquilibré :
      *h = 0;                         //ses ancêtres ne changent pas
    }
    else{
      *h = 1;
    }
  }
  return a;
}

NoeudAccident* chercher_accident(NoeudAccident* a, long long cle){
  if(a == NULL){
    return NULL;
  }
  else if(a->cle == cle){
    return a;
  }
  else if(cle < a->cle){
    return chercher_accident(a->fg, cle);
  }
  else{
    return chercher_accident(a->fd, cle);
  }
}

int hauteur_accident(NoeudAccident* a){
  if(a == NULL){
    return 0;
  }
  return 1 + max2(hauteur_accident(a->fg), hauteur_accident(a->fd));
}

//On libère les fils avant le noeud, sinon on perdrait leur adresse
void liberer_accidents(NoeudAccident* a){
  if(a != NULL){
    liberer_accidents(a->fg);
    liberer_accidents(a->fd);
    liberer_vehicules(a->vehicules);
    free(a);
  }
}
