#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "year_data.h"
#include "age_data.h"

int main(int argc, char** argv){
  if(argc != 3){
    printf("Erreur : il faut 2 arguments\n");
    printf("Utilisation : %s <YEAR_DATA | AGE_DATA | CRASH_DATA> <fichier.csv>\n", argv[0]);
    return 1;
  }

  if(strcmp(argv[1], "YEAR_DATA") == 0){
    year_data(argv[2]);
  }
  else if(strcmp(argv[1], "AGE_DATA") == 0){
    age_data(argv[2]);
  }
  else if(strcmp(argv[1], "CRASH_DATA") == 0){
    printf("Le traitement %s n'est pas encore disponible\n", argv[1]);
  }
  else{
    printf("Erreur : traitement \"%s\" inconnu\n", argv[1]);
    printf("Traitements possibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
    return 1;
  }
  return 0;
}
