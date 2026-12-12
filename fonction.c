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

//Lit un entier entre min et max. On relit tant que la saisie n'est pas valide.
//On lit le nombre PUIS le caractère juste après : on n'accepte que si c'est la fin
//de la ligne, comme ça "1.2", "12abc" ou "5 x" sont refusés.
int lire_entier(int min, int max){
  int nombre;
  char c;
  int resultat;
  int valide;

  do{
    valide = 0;
    resultat = scanf("%d%c", &nombre, &c);

    if(resultat == EOF){                     //plus rien à lire (Ctrl+D) : on quitte
      printf("\nBye !\n");
      exit(0);
    }
    if(resultat == 2 && c == '\n' && nombre >= min && nombre <= max){
      valide = 1;                            //un entier dans l'intervalle, rien d'autre sur la ligne
    }
    else{
      if(resultat == 0 || (resultat == 2 && c != '\n')){
        vider_buffer();                      //il reste des caractères sur la ligne : on les jette
      }
      printf("Saisie invalide, entrez un nombre entier entre %d et %d : ", min, max);
    }
  }while(valide == 0);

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
