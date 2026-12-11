#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "vehicule.h"

//On crée une victime à partir d'une ligne du fichier
Victime* creer_victime(LigneCSV* ligne){
  Victime* v = malloc(sizeof(Victime));

  if(v == NULL){
    printf("Erreur : mémoire insuffisante\n");
    exit(3);
  }
  v->annee_naissance = ligne->annee_naissance;
  v->emplacement = ligne->emplacement;
  v->type_usager = ligne->type_usager;
  v->gravite = ligne->gravite;
  v->genre = ligne->genre;
  v->suivant = NULL;
  return v;
}

//On ajoute la victime à la fin, pour garder l'ordre du fichier
Victime* ajouter_victime(Victime* tete, Victime* nouvelle){
  Victime* p1;

  if(tete == NULL){              //liste vide : la victime devient la tête
    return nouvelle;
  }
  p1 = tete;
  while(p1->suivant != NULL){    //on va jusqu'au dernier maillon
    p1 = p1->suivant;
  }
  p1->suivant = nouvelle;
  return tete;
}

Vehicule* creer_vehicule(int identifiant){
  Vehicule* v = malloc(sizeof(Vehicule));

  if(v == NULL){
    printf("Erreur : mémoire insuffisante\n");
    exit(3);
  }
  v->identifiant = identifiant;
  v->trajet = 0;
  v->victimes = NULL;
  v->suivant = NULL;
  return v;
}

Vehicule* chercher_vehicule(Vehicule* tete, int identifiant){
  Vehicule* p1 = tete;

  while(p1 != NULL){
    if(p1->identifiant == identifiant){
      return p1;
    }
    p1 = p1->suivant;
  }
  return NULL;
}

//On insère le véhicule à sa place pour que la liste reste triée par identifiant
Vehicule* ajouter_vehicule(Vehicule* tete, int identifiant){
  Vehicule* nouveau;

  if(tete == NULL || identifiant < tete->identifiant){
    nouveau = creer_vehicule(identifiant);
    nouveau->suivant = tete;
    return nouveau;
  }
  if(identifiant == tete->identifiant){     //déjà là, on ne fait rien
    return tete;
  }
  tete->suivant = ajouter_vehicule(tete->suivant, identifiant);
  return tete;
}

void liberer_vehicules(Vehicule* tete){
  Vehicule* suivant;
  Victime* v;

  while(tete != NULL){
    while(tete->victimes != NULL){     //d'abord les victimes du véhicule
      v = tete->victimes;
      tete->victimes = v->suivant;
      free(v);
    }
    suivant = tete->suivant;           //puis le véhicule lui-même
    free(tete);
    tete = suivant;
  }
}
