#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "fonction.h"
#include "lecture.h"
#include "arbre_id.h"
#include "year_data.h"

#define NBR_CRITERES 6


//on met tous les compteurs d'une année à zéro
void initialiser_annee(DonneesAnnee* d){
  d->nbr_tot_accident = 0;
  d->nbr_indemnes = 0;
  d->nbr_tues = 0;
  d->nbr_blesses_graves = 0;
  d->nbr_blesses_legers = 0;
  d->nbr_gravite_inconnue = 0;
}

//on ajoute une personne dans le compteur correspondant à sa gravité
void compter_personne(DonneesAnnee* d, int gravite){
  if(gravite == 1){
    d->nbr_indemnes++;
  }
  else if(gravite == 2){
    d->nbr_tues++;
  }
  else if(gravite == 3){
    d->nbr_blesses_graves++;
  }
  else if(gravite == 4){
    d->nbr_blesses_legers++;
  }
  else{
    d->nbr_gravite_inconnue++;    
  }
}

//on compte l'accident que si il a jamais été vu.
//Le carnet est l'AVL des numéros d'accidents déjà comptés pour cette année.
NoeudId* compter_accident(NoeudId* carnet, int id_accident, DonneesAnnee* d){
  int h;

  if(recherche_id(carnet, id_accident) == 0){     // pas dans le carnet
    h = 0;
    carnet = insertion_avl(carnet, id_accident, &h);
    d->nbr_tot_accident++;                        //donc c'est un nouvel accident
  }
  return carnet;
}

//lire fichier

void charger_annees(char* nom_fichier, DonneesAnnee tab[NBR_ANNEES]){
  FILE* fichier;
  LigneCSV ligne;
 
  NoeudId* accidents_vus[NBR_ANNEES];
  int numero_ligne;
  int nbr_lignes = 0;
  int nbr_ignorees = 0;
  int i;

  for(i = 0; i < NBR_ANNEES; i++){
    initialiser_annee(&tab[i]);
    accidents_vus[i] = NULL;        //carnet vide
  }

  printf("Chargement du fichier \"%s\"...\n", nom_fichier);
  fichier = ouvrir_fichier(nom_fichier, &numero_ligne);

  while(lire_ligne(fichier, &ligne, &numero_ligne)){
    nbr_lignes++;
    i = ligne.annee - ANNEE_DEBUT;        //case du tableau pour cette année

    if(i < 0 || i >= NBR_ANNEES){
      nbr_ignorees++;                     //année hors de 2005-2024
    }
    else{
      compter_personne(&tab[i], ligne.gravite);
      accidents_vus[i] = compter_accident(accidents_vus[i], ligne.id_accident, &tab[i]);
    }
  }
  fclose(fichier);

  //les carnets ne servent plus donc on libère la mémoire 
  for(i = 0; i < NBR_ANNEES; i++){
    liberer_arbre_id(accidents_vus[i]);
  }

  if(nbr_lignes == 0){
    printf("Erreur : le fichier ne contient aucune donnée\n");
    exit(4);
  }
  printf("%d lignes lues.\n", nbr_lignes);
  if(nbr_ignorees > 0){
    printf("Attention : %d lignes ignorées (année hors de %d-%d).\n",
           nbr_ignorees, ANNEE_DEBUT, ANNEE_DEBUT + NBR_ANNEES - 1);
  }
}

//on affiche

//Nombre total de personnes impliquées dans une année
int total_victimes(DonneesAnnee* d){
  return d->nbr_indemnes + d->nbr_tues + d->nbr_blesses_graves
       + d->nbr_blesses_legers + d->nbr_gravite_inconnue;
}

//Affiche une ligne avec le nombre et le pourcentage
void afficher_stat(char* texte, int nombre, int total){
  printf("  %s %8d   (%5.1f %%)\n", texte, nombre, 100.0 * nombre / total);
}

void afficher_annee(DonneesAnnee tab[NBR_ANNEES], int annee){
  DonneesAnnee* d = &tab[annee - ANNEE_DEBUT];
  int total = total_victimes(d);

  printf("\n========== Année %d ==========\n", annee);
  if(total == 0){
    printf("  Aucun accident enregistré pour cette année.\n");
    return;
  }
  printf("  Nombre d'accidents     : %8d\n", d->nbr_tot_accident);
  printf("  Personnes impliquées   : %8d\n", total);
  printf("  ---------------------------------------\n");
  afficher_stat("Indemnes               :", d->nbr_indemnes, total);
  afficher_stat("Tués                   :", d->nbr_tues, total);
  afficher_stat("Blessés graves         :", d->nbr_blesses_graves, total);
  afficher_stat("Blessés légers         :", d->nbr_blesses_legers, total);
  if(d->nbr_gravite_inconnue > 0){
    afficher_stat("Gravité non renseignée :", d->nbr_gravite_inconnue, total);
  }
}

void afficher_toutes_annees(DonneesAnnee tab[NBR_ANNEES]){
  int i;

  printf("\n Année | Accidents | Victimes |  Tués | Bl. graves | Bl. légers | Indemnes\n");
  printf("-------+-----------+----------+-------+------------+------------+----------\n");
  for(i = 0; i < NBR_ANNEES; i++){
    printf("  %d | %9d | %8d | %5d | %10d | %10d | %8d\n", ANNEE_DEBUT + i,
           tab[i].nbr_tot_accident, total_victimes(&tab[i]), tab[i].nbr_tues,
           tab[i].nbr_blesses_graves, tab[i].nbr_blesses_legers, tab[i].nbr_indemnes);
  }
}

// Qst Bonus : meilleure et pire année 

//Valeur d'un critère pour une année
int valeur_critere(DonneesAnnee* d, int critere){
  if(critere == 0){
    return d->nbr_tot_accident;
  }
  else if(critere == 1){
    return d->nbr_tues;
  }
  else if(critere == 2){
    return d->nbr_blesses_graves;
  }
  else if(critere == 3){
    return d->nbr_blesses_legers;
  }
  else if(critere == 4){
    return d->nbr_blesses_graves + d->nbr_blesses_legers;
  }
  return d->nbr_indemnes;
}

//Cherche la case du tableau où le critère est le plus petit.
//Retourne -1 si aucune année n'a de données.
int case_minimum(DonneesAnnee tab[NBR_ANNEES], int critere){
  int i;
  int meilleure = -1;
  int valeur_min = 0;
  int valeur;

  for(i = 0; i < NBR_ANNEES; i++){
    if(total_victimes(&tab[i]) > 0){      //on ignore les années absentes du fichier
      valeur = valeur_critere(&tab[i], critere);
      if(meilleure == -1 || valeur < valeur_min){
        meilleure = i;
        valeur_min = valeur;
      }
    }
  }
  return meilleure;
}

//Cherche la case du tableau où le critère est le plus grand.
int case_maximum(DonneesAnnee tab[NBR_ANNEES], int critere){
  int i;
  int pire = -1;
  int valeur_max = 0;
  int valeur;

  for(i = 0; i < NBR_ANNEES; i++){
    if(total_victimes(&tab[i]) > 0){
      valeur = valeur_critere(&tab[i], critere);
      if(pire == -1 || valeur > valeur_max){
        pire = i;
        valeur_max = valeur;
      }
    }
  }
  return pire;
}

void afficher_meilleure_pire(DonneesAnnee tab[NBR_ANNEES]){
  char* noms[NBR_CRITERES] = {"Accidents       ", "Tués            ", "Blessés graves  ",
                              "Blessés légers  ", "Blessés (total) ", "Indemnes        "};
  int critere, meilleure, pire;

  printf("\n Critère          | Meilleure année (min) | Pire année (max)\n");
  printf("------------------+-----------------------+-----------------\n");
  for(critere = 0; critere < NBR_CRITERES; critere++){
    meilleure = case_minimum(tab, critere);
    pire = case_maximum(tab, critere);

    if(meilleure == -1){
      printf("  Aucune donnée.\n");
      return;
    }
    printf(" %s | %d : %-14d | %d : %d\n", noms[critere],
           ANNEE_DEBUT + meilleure, valeur_critere(&tab[meilleure], critere),
           ANNEE_DEBUT + pire, valeur_critere(&tab[pire], critere));
  }
}

//Menu

void year_data(char* nom_fichier){
  DonneesAnnee tab[NBR_ANNEES];     //tableau statique : une case par année
  int option = 1;
  int annee;

  charger_annees(nom_fichier, tab);

  while(option != 0){
    printf("\n========== YEAR_DATA ==========\n");
    printf(" 1 : Consulter une année\n");
    printf(" 2 : Voir toutes les années\n");
    printf(" 3 : Meilleure et pire année\n");
    printf(" 0 : Quitter\n");
    printf("Votre choix : ");
    option = lire_entier(0, 3);

    if(option == 1){
      printf("Année (%d-%d) : ", ANNEE_DEBUT, ANNEE_DEBUT + NBR_ANNEES - 1);
      annee = lire_entier(ANNEE_DEBUT, ANNEE_DEBUT + NBR_ANNEES - 1);
      afficher_annee(tab, annee);
    }
    else if(option == 2){
      afficher_toutes_annees(tab);
    }
    else if(option == 3){
      afficher_meilleure_pire(tab);
    }
  }
  printf("Bye !\n");
}
