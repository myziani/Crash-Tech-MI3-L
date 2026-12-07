#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "fonction.h"

void vider_buffer(){
  int c = getchar();
  while(c != '\n' && c != EOF){
    c = getchar();
  }
}

int lire_entier(int min, int max){
  int nombre;
  int resultat = scanf("%d", &nombre);
  while(resultat != 1 || nombre < min || nombre > max){
    if(resultat == EOF){       
      printf("\nBye !\n");
      exit(0);
    }
    vider_buffer();
    printf("Saisie invalide, entrez un nombre entre %d et %d : ", min, max);
    resultat = scanf("%d", &nombre);
  }
  vider_buffer();
  return nombre;
}

int max2(int a, int b){
  if(a > b){
    return a;
  }
  return b;
}

int min2(int a, int b){
  if(a < b){
    return a;
  }
  return b;
}
