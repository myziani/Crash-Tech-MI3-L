#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "fonction.h"
#include "lecture.h"
#include "vehicule.h"
#include "avl_accident.h"
#include "crash_data.h"

void ajouter_ligne_accident(NoeudAccident* accident, LigneCSV* ligne){
  Vehicule* vehicule;

  //on cherche le véhicule dans la liste de l'accident
  vehicule = chercher_vehicule(accident->vehicules, ligne->id_vehicule);
  if(vehicule == NULL){          //pas encore dans la liste : on l'ajoute
    accident->vehicules = ajouter_vehicule(accident->vehicules, ligne->id_vehicule);
    vehicule = chercher_vehicule(accident->vehicules, ligne->id_vehicule);
  }

  //le trajet est donné pour chaque victime dans le fichier,
  //donc on garde la première valeur renseignée pour le véhicule
  if(vehicule->trajet <= 0 && ligne->trajet > 0){
    vehicule->trajet = ligne->trajet;
  }

  vehicule->victimes = ajouter_victime(vehicule->victimes, creer_victime(ligne));
}

//lire fichier

NoeudAccident* charger_accidents(char* nom_fichier){
  FILE* fichier;
  LigneCSV ligne;
  NoeudAccident* arbre = NULL;
  NoeudAccident* accident = NULL;    //accident de la ligne précédente
  long long cle;
  int numero_ligne;
  int nbr_lignes = 0;
  int nbr_accidents = 0;
  int h;

  printf("Chargement du fichier \"%s\"...\n", nom_fichier);
  fichier = ouvrir_fichier(nom_fichier, &numero_ligne);

  while(lire_ligne(fichier, &ligne, &numero_ligne)){
    nbr_lignes++;
    cle = creer_cle(ligne.annee, ligne.id_accident);

    //si c'est le même accident qu'à la ligne d'avant on a déjà le noeud,
    //ça évite une recherche dans l'AVL (très frequent dans un fichier trié)
    if(accident == NULL || accident->cle != cle){
      accident = chercher_accident(arbre, cle);
      if(accident == NULL){          //nouvel accident : on l'ajoute dans l'AVL
        h = 0;
        arbre = insertion_accident(arbre, cle, &h);
        accident = chercher_accident(arbre, cle);
        nbr_accidents++;
      }
    }
    ajouter_ligne_accident(accident, &ligne);
  }
  fclose(fichier);

  if(nbr_lignes == 0){
    printf("Erreur : le fichier ne contient aucune donnée\n");
    exit(4);
  }
  printf("%d lignes lues, %d accidents rangés dans l'AVL (hauteur %d).\n",
         nbr_lignes, nbr_accidents, hauteur_accident(arbre));
  return arbre;
}

//on affiche

char* texte_trajet(int trajet){
  if(trajet == 1){
    return "Domicile - travail";
  }
  else if(trajet == 2){
    return "Domicile - école";
  }
  else if(trajet == 3){
    return "Courses";
  }
  else if(trajet == 4){
    return "Déplacement professionnel";
  }
  else if(trajet == 5){
    return "Loisirs";
  }
  else if(trajet >= 6){
    return "Autre";
  }
  return "Non renseigné";
}

char* texte_emplacement(int emplacement){
  if(emplacement == 1){
    return "Conducteur    ";
  }
  else if(emplacement == 2){
    return "Passager avant";
  }
  else if(emplacement == 10){
    return "Piéton        ";
  }
  else if(emplacement <= 0){
    return "Non renseigné ";
  }
  return "Autre place   ";
}

char* texte_type_usager(int type){
  if(type == 1){
    return "Conducteur   ";
  }
  else if(type == 2){
    return "Passager     ";
  }
  else if(type == 3){
    return "Piéton       ";
  }
  return "Non renseigné";
}

char* texte_genre(int genre){
  if(genre == 1){
    return "Homme        ";
  }
  else if(genre == 2){
    return "Femme        ";
  }
  return "Non renseigné";
}

char* texte_gravite(int gravite){
  if(gravite == 1){
    return "Indemne";
  }
  else if(gravite == 2){
    return "Tué";
  }
  else if(gravite == 3){
    return "Blessé grave";
  }
  else if(gravite == 4){
    return "Blessé léger";
  }
  return "Non renseignée";
}

void afficher_accident(NoeudAccident* accident, int annee, int id_accident){
  Vehicule* vehicule;
  Victime* victime;
  int nbr_vehicules = 0;
  int nbr_victimes = 0;

  //on compte les véhicules et les victimes
  for(vehicule = accident->vehicules; vehicule != NULL; vehicule = vehicule->suivant){
    nbr_vehicules++;
    for(victime = vehicule->victimes; victime != NULL; victime = victime->suivant){
      nbr_victimes++;
    }
  }

  printf("\n========== Accident n°%08d - année %d ==========\n", id_accident, annee);
  printf(" %d véhicule(s) impliqué(s), %d personne(s) impliquée(s)\n", nbr_vehicules, nbr_victimes);

  //pour chaque véhicule, son trajet puis la liste de ses victimes
  for(vehicule = accident->vehicules; vehicule != NULL; vehicule = vehicule->suivant){
    printf("\n Véhicule %d - trajet : %s\n", vehicule->identifiant, texte_trajet(vehicule->trajet));
    printf("   Place          | Usager        | Genre         | Age     | Gravité\n");
    printf("   ---------------+---------------+---------------+---------+---------------\n");

    for(victime = vehicule->victimes; victime != NULL; victime = victime->suivant){
      printf("   %s | %s | %s | ", texte_emplacement(victime->emplacement),
             texte_type_usager(victime->type_usager), texte_genre(victime->genre));
      if(victime->annee_naissance > 0 && victime->annee_naissance <= annee){
        printf("%3d ans | ", annee - victime->annee_naissance);
      }
      else{
        printf("inconnu | ");
      }
      printf("%s\n", texte_gravite(victime->gravite));
    }
  }
}

//Menu

void crash_data(char* nom_fichier){
  NoeudAccident* arbre = charger_accidents(nom_fichier);
  NoeudAccident* accident;
  int annee = 1;
  int id_accident;

  //on peut chercher autant d'accidents qu'on veut, on tape 0 pour quitter
  while(annee != 0){
    printf("\n========== CRASH_DATA ==========\n");
    printf("Année de l'accident (0 pour quitter) : ");
    annee = lire_entier(0, 2100);

    if(annee != 0){
      printf("Numéro de l'accident (collision_id) : ");
      id_accident = lire_entier(0, 99999999);

      accident = chercher_accident(arbre, creer_cle(annee, id_accident));
      if(accident == NULL){
        printf("\n Aucun accident ne correspond à l'année %d et au numéro %08d.\n", annee, id_accident);
      }
      else{
        afficher_accident(accident, annee, id_accident);
      }
    }
  }
  liberer_accidents(arbre);
  printf("Bye !\n");
}
