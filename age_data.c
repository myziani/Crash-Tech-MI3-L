#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "fonction.h"
#include "lecture.h"
#include "age_data.h"

#define LARGEUR_BARRE 20     //longueur maximale d'une barre de la pyramide
#define MODE_TYPE 1
#define MODE_GENRE 2

//On crée un maillon pour un age, avec tous les compteurs à zéro
NoeudAge* creer_noeud_age(int age){
  int t, g;
  NoeudAge* noeud = malloc(sizeof(NoeudAge));

  if(noeud == NULL){
    printf("Erreur : mémoire insuffisante\n");
    exit(3);
  }
  noeud->age = age;
  noeud->suivant = NULL;
  for(t = 0; t < 4; t++){
    for(g = 0; g < 3; g++){
      noeud->comptes[t][g] = 0;
    }
  }
  return noeud;
}

//Transforme le user_type du fichier en ligne du tableau comptes
int indice_type(int type_usager){
  if(type_usager >= 1 && type_usager <= 3){
    return type_usager - 1;      //1 conducteur, 2 passager, 3 piéton
  }
  return 3;                      //autre
}

//Transforme le gender du fichier en colonne du tableau comptes
int indice_genre(int genre){
  if(genre == 1 || genre == 2){
    return genre - 1;            //1 masculin, 2 féminin
  }
  return 2;                      //autre / non relevé
}

//On ajoute une personne dans le maillon de son age.
//Si l'age n'existe pas encore on crée le maillon, à sa place pour que la liste reste triée.
NoeudAge* ajouter_personne_age(NoeudAge* tete, int age, int type_usager, int genre){
  NoeudAge* nouveau;

  if(tete == NULL || age < tete->age){        //l'age n'existe pas : on l'insère ici
    nouveau = creer_noeud_age(age);
    nouveau->suivant = tete;
    nouveau->comptes[indice_type(type_usager)][indice_genre(genre)]++;
    return nouveau;
  }
  else if(age == tete->age){                  //maillon trouvé
    tete->comptes[indice_type(type_usager)][indice_genre(genre)]++;
  }
  else{
    tete->suivant = ajouter_personne_age(tete->suivant, age, type_usager, genre);
  }
  return tete;
}

void liberer_liste_age(NoeudAge* tete){
  NoeudAge* suivant;

  while(tete != NULL){
    suivant = tete->suivant;
    free(tete);
    tete = suivant;
  }
}

//lire fichier

NoeudAge* charger_ages(char* nom_fichier){
  FILE* fichier;
  LigneCSV ligne;
  NoeudAge* tete = NULL;
  int numero_ligne;
  int nbr_lignes = 0;
  int nbr_ignorees = 0;
  int age;

  printf("Chargement du fichier \"%s\"...\n", nom_fichier);
  fichier = ouvrir_fichier(nom_fichier, &numero_ligne);

  while(lire_ligne(fichier, &ligne, &numero_ligne)){
    nbr_lignes++;
    age = ligne.annee - ligne.annee_naissance;

    //année de naissance non renseignée (0) ou age impossible : on ignore la ligne
    if(ligne.annee_naissance == 0 || age < 0 || age > AGE_MAX){
      nbr_ignorees++;
    }
    else{
      tete = ajouter_personne_age(tete, age, ligne.type_usager, ligne.genre);
    }
  }
  fclose(fichier);

  if(nbr_lignes == 0){
    printf("Erreur : le fichier ne contient aucune donnée\n");
    exit(4);
  }
  printf("%d lignes lues.\n", nbr_lignes);
  if(nbr_ignorees > 0){
    printf("Attention : %d lignes ignorées (age inconnu ou impossible).\n", nbr_ignorees);
  }
  return tete;
}

//on affiche

//Nombre de personnes d'un age pour une colonne de la pyramide, en tenant compte des filtres.
//Mode type : la colonne est un type d'usager. Mode genre : la colonne est un genre.
//filtre = 0 : pas de filtre, sinon 1, 2, 3 = valeur de type_usager / 1, 2 = valeur de gender
int compter_colonne(NoeudAge* a, int mode, int colonne, int filtre_type, int filtre_genre){
  int t, g;
  int somme = 0;

  for(t = 0; t < 4; t++){
    for(g = 0; g < 3; g++){
      if(mode == MODE_TYPE && t != colonne){
        continue;
      }
      if(mode == MODE_GENRE && g != colonne){
        continue;
      }
      if(filtre_type != 0 && t != filtre_type - 1){
        continue;
      }
      if(filtre_genre != 0 && g != filtre_genre - 1){
        continue;
      }
      somme = somme + a->comptes[t][g];
    }
  }
  return somme;
}

//Pourcentage d'un age dans une colonne
double pourcentage(int nombre, int total){
  if(total == 0){
    return 0.0;
  }
  return 100.0 * nombre / total;
}

//Longueur de la barre pour un pourcentage (la plus grande valeur donne LARGEUR_BARRE)
int longueur_barre(double pct, double pct_max){
  if(pct_max <= 0){
    return 0;
  }
  return (int)(pct / pct_max * LARGEUR_BARRE + 0.5);
}

//Barre alignée à gauche : ####......
void afficher_barre_gauche(int longueur){
  int i;

  for(i = 0; i < LARGEUR_BARRE; i++){
    if(i < longueur){
      printf("#");
    }
    else{
      printf(" ");
    }
  }
}

//Barre alignée à droite : ......####
void afficher_barre_droite(int longueur){
  int i;

  for(i = 0; i < LARGEUR_BARRE; i++){
    if(i < LARGEUR_BARRE - longueur){
      printf(" ");
    }
    else{
      printf("#");
    }
  }
}

//Affiche la pyramide des ages selon le mode et les filtres choisis
void afficher_pyramide(NoeudAge* tete, int mode, int filtre_type, int filtre_genre){
  char* noms_type[3] = {"Conducteurs", "Passagers", "Piétons"};
  char* noms_genre[2] = {"Hommes", "Femmes"};
  int nbr_colonnes = 3;
  int totaux[3] = {0, 0, 0};
  double pct_max = 0;
  double pct;
  int col;
  NoeudAge* a;

  if(mode == MODE_GENRE){
    nbr_colonnes = 2;
  }

  //1er parcours : total de chaque colonne (pour calculer les pourcentages)
  for(a = tete; a != NULL; a = a->suivant){
    for(col = 0; col < nbr_colonnes; col++){
      totaux[col] += compter_colonne(a, mode, col, filtre_type, filtre_genre);
    }
  }

  if(totaux[0] + totaux[1] + totaux[2] == 0){
    printf("\n  Aucune personne ne correspond à ces filtres.\n");
    return;
  }

  //2ème parcours : plus grand pourcentage (pour que les barres soient comparables)
  for(a = tete; a != NULL; a = a->suivant){
    for(col = 0; col < nbr_colonnes; col++){
      pct = pourcentage(compter_colonne(a, mode, col, filtre_type, filtre_genre), totaux[col]);
      if(pct > pct_max){
        pct_max = pct;
      }
    }
  }

  printf("\n========== Pyramide des ages ==========\n");
  printf("(pourcentage de chaque catégorie présent à chaque age)\n\n");

  if(mode == MODE_GENRE){
    //pyramide : hommes à gauche, femmes à droite
    printf("  %-*s | Age | %s\n", LARGEUR_BARRE + 8, noms_genre[0], noms_genre[1]);
    for(a = tete; a != NULL; a = a->suivant){
      double pct_h = pourcentage(compter_colonne(a, mode, 0, filtre_type, filtre_genre), totaux[0]);
      double pct_f = pourcentage(compter_colonne(a, mode, 1, filtre_type, filtre_genre), totaux[1]);

      printf("  %6.2f%% ", pct_h);
      afficher_barre_droite(longueur_barre(pct_h, pct_max));
      printf(" | %3d | ", a->age);
      afficher_barre_gauche(longueur_barre(pct_f, pct_max));
      printf(" %6.2f%%\n", pct_f);
    }
    printf("\n  Total : %d hommes, %d femmes\n", totaux[0], totaux[1]);
  }
  else{
    //une colonne par type d'usager
    printf("  Age");
    for(col = 0; col < 3; col++){
      printf(" | %-*s", LARGEUR_BARRE + 8, noms_type[col]);
    }
    printf("\n");
    for(a = tete; a != NULL; a = a->suivant){
      printf("  %3d", a->age);
      for(col = 0; col < 3; col++){
        pct = pourcentage(compter_colonne(a, mode, col, filtre_type, filtre_genre), totaux[col]);
        printf(" | %6.2f%% ", pct);
        afficher_barre_gauche(longueur_barre(pct, pct_max));
      }
      printf("\n");
    }
    printf("\n  Total : %d conducteurs, %d passagers, %d piétons\n", totaux[0], totaux[1], totaux[2]);
  }
}

//Menu

void age_data(char* nom_fichier){
  NoeudAge* tete;
  int option = 1;
  int filtre_type, filtre_genre;

  tete = charger_ages(nom_fichier);

  while(option != 0){
    printf("\n========== AGE_DATA ==========\n");
    printf(" 1 : Pyramide par type de personne (conducteur / passager / piéton)\n");
    printf(" 2 : Pyramide par genre (hommes / femmes)\n");
    printf(" 0 : Quitter\n");
    printf("Votre choix : ");
    option = lire_entier(0, 2);

    if(option != 0){
      printf("\nFiltre sur le type de personne :\n");
      printf(" 0 : Tous   1 : Conducteurs   2 : Passagers   3 : Piétons\n");
      printf("Votre choix : ");
      filtre_type = lire_entier(0, 3);

      printf("\nFiltre sur le genre :\n");
      printf(" 0 : Tous   1 : Hommes   2 : Femmes\n");
      printf("Votre choix : ");
      filtre_genre = lire_entier(0, 2);

      afficher_pyramide(tete, option, filtre_type, filtre_genre);
    }
  }
  liberer_liste_age(tete);
  printf("Bye !\n");
}
