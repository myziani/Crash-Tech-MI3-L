#ifndef STRUCTURES_H
#define STRUCTURES_H

#define ANNEE_DEBUT 2005 
#define NBR_ANNEES 20
#define AGE_MAX 120

//Format des données fournies
typedef struct{
    int id_accident;                      
    int annee;                           
    int annee_naissance;                 
    int id_vehicule;  
    int emplacement;                      
    int type_usager;   //usagers noter comme des int (plus facile a gerer)              
    int gravite;                          
    int genre;  //pareil pour type_usagers                         
    int trajet;                          
} LigneCSV;

//Represente les statistiques pour une année donnée 
typedef struct{
    int nbr_tot_accident;
    int nbr_indemnes;
    int nbr_tues;
    int nbr_blesses_graves;
    int nbr_blesses_legers;
    int nbr_gravite_inconnue;   //gravité 0 ou -1 dans le fichier (non renseignée)
} DonneesAnnee;

// Represente les statistiques pour un âge donne
typedef struct{
    int nbr_total;
    int nbr_indemnes;
    int nbr_tues;
    int nbr_blesses_graves;
    int nbr_blesses_legers;
} DonneesAge;

typedef struct Victime{
    struct Victime* suivant;
    int annee;

} Victime;

typedef struct Vehicule{
    struct Victime* v;
    int identifiant;
} Vehicule;

typedef struct NoeudId{
    struct NoeudId* fg;
    struct NoeudId* fd;
    int id;
    int equilibre;     //hauteur sous-arbre droit - hauteur sous-arbre gauche
} NoeudId;

#endif
