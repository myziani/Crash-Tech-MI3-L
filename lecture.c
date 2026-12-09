#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "structures.h"
#include "lecture.h"

#define TAILLE_LIGNE 200

FILE* ouvrir_fichier(char* nom_fichier, int* numero_ligne){
  char premiere_ligne[TAILLE_LIGNE];
  FILE* fichier = fopen(nom_fichier, "r");

  if(fichier == NULL){
    printf("Ouverture du fichier \"%s\" impossible\n", nom_fichier);
    printf("Message d'erreur = %s\n", strerror(errno));
    exit(1);
  }

  *numero_ligne = 1;
 
  if(fgets(premiere_ligne, TAILLE_LIGNE, fichier) != NULL){
    if(premiere_ligne[0] >= '0' && premiere_ligne[0] <= '9'){
      rewind(fichier);
      *numero_ligne = 0;
    }
  }
  return fichier;
}

//Arrête le programme si valeur n'est pas entre min et max
void verifier_valeur(int valeur, int min, int max, char* colonne, int numero_ligne){
  if(valeur < min || valeur > max){
    printf("Erreur : ligne %d du fichier : valeur %d impossible pour la colonne %s (attendu entre %d et %d)\n",
           numero_ligne, valeur, colonne, min, max);
    exit(2);
  }
}

int lire_ligne(FILE* fichier, LigneCSV* ligne, int* numero_ligne){
  int resultat;
  int c;

  resultat = fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                    &ligne->annee, &ligne->id_accident, &ligne->id_vehicule,
                    &ligne->emplacement, &ligne->type_usager, &ligne->gravite,
                    &ligne->genre, &ligne->annee_naissance, &ligne->trajet);

  if(resultat == EOF){
    return 0;    //fin du fichier
  }
  (*numero_ligne)++;

  if(resultat != 9){
    printf("Erreur : ligne %d du fichier mal écrite (9 nombres séparés par ';' attendus)\n", *numero_ligne);
    exit(2);
  }

  //Après les 9 nombres, on doit trouver la fin de la ligne
  c = fgetc(fichier);
  if(c == '\r'){
    c = fgetc(fichier);
  }
  if(c != '\n' && c != EOF){
    printf("Erreur : ligne %d du fichier mal écrite (trop de colonnes)\n", *numero_ligne);
    exit(2);
  }

  verifier_valeur(ligne->annee, 1900, 2100, "year", *numero_ligne);
  verifier_valeur(ligne->id_accident, 0, 99999999, "collision_id", *numero_ligne);
  verifier_valeur(ligne->id_vehicule, 0, 1000, "vehicle_id", *numero_ligne);
  verifier_valeur(ligne->emplacement, -1, 99, "location", *numero_ligne);
  verifier_valeur(ligne->type_usager, -1, 99, "user_type", *numero_ligne);
  verifier_valeur(ligne->gravite, -1, 99, "severity", *numero_ligne);
  verifier_valeur(ligne->genre, -1, 99, "gender", *numero_ligne);
  verifier_valeur(ligne->annee_naissance, 0, 2100, "birth_year", *numero_ligne);
  verifier_valeur(ligne->trajet, -1, 99, "purpose", *numero_ligne);
  return 1;
}
