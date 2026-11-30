#include <stdio.h>
#include <structures.h>
#include <stdlib.h>

int choix(){
  int choix;
  printf("Choisissez un nombre parmis les suivants: \n 1: Years data \n2: AGE_DATA \n 3:CRASH_DATA \n")
  scanf("%d",&choix)
  do{
  printf("Le chiffre rentré n'est pas possible merci de choisir parmis les possibilités suivantes: \n 1: Years data \n2: AGE_DATA \n 3:CRASH_DATA \n")
  scanf("%d",&choix)
  }while(choix != 1 || choix != 2 || choix !=3)
  return choix;
}
