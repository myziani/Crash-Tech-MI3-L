#ifndef LECTURE_H
#define LECTURE_H

#include <stdio.h>
#include "structures.h"


FILE* ouvrir_fichier(char* nom_fichier, int* numero_ligne);

int lire_ligne(FILE* fichier, LigneCSV* ligne, int* numero_ligne);

#endif
