#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "arbre_id.h"
#include "fonction.h"

NoeudId* creer_noeud_id(int id){
  NoeudId* noeud = malloc(sizeof(NoeudId));
  if(noeud == NULL){
    printf("Erreur : mémoire insuffisante\n");
    exit(3);
  }
  noeud->id = id;
  noeud->fg = NULL;        
  noeud->fd = NULL;
  noeud->equilibre = 0;     
  return noeud;
}

NoeudId* rotation_gauche(NoeudId* a){
  NoeudId* pivot;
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

NoeudId* rotation_droite(NoeudId* a){
  NoeudId* pivot;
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

NoeudId* double_rotation_gauche(NoeudId* a){
  a->fd = rotation_droite(a->fd);
  return rotation_gauche(a);
}

NoeudId* double_rotation_droite(NoeudId* a){
  a->fg = rotation_gauche(a->fg);
  return rotation_droite(a);
}

NoeudId* equilibrer_avl(NoeudId* a){
  if(a->equilibre >= 2){              //sous-arbre droit plus profond
    if(a->fd->equilibre >= 0){
      return rotation_gauche(a);
    }
    else{
      return double_rotation_gauche(a);
    }
  }
  else if(a->equilibre <= -2){        //sous-arbre gauche plus profond
    if(a->fg->equilibre <= 0){
      return rotation_droite(a);
    }
    else{
      return double_rotation_droite(a);
    }
  }
  return a;
}

NoeudId* insertion_avl(NoeudId* a, int id, int* h){
  if(a == NULL){
    *h = 1;
    return creer_noeud_id(id);
  }
  else if(id < a->id){
    a->fg = insertion_avl(a->fg, id, h);
    *h = -*h;                         //différence de -1 si on insère à gauche
  }
  else if(id > a->id){
    a->fd = insertion_avl(a->fd, id, h);
  }
  else{
    *h = 0;                           //déjà présent
    return a;
  }

  if(*h != 0){                        //s'il y a un changement
    a->equilibre = a->equilibre + *h;
    a = equilibrer_avl(a);
    if(a->equilibre == 0){            //arbre équilibré à nouveau :
      *h = 0;                         //ses ancêtres ne changent pas
    }
    else{
      *h = 1;
    }
  }
  return a;
}

int recherche_id(NoeudId* a, int id){
  if(a == NULL){
    return 0;
  }
  else if(a->id == id){
    return 1;
  }
  else if(id < a->id){
    return recherche_id(a->fg, id);
  }
  else{
    return recherche_id(a->fd, id);
  }
}

void liberer_arbre_id(NoeudId* a){
  if(a != NULL){
    liberer_arbre_id(a->fg);
    liberer_arbre_id(a->fd);
    free(a);
  }
}
