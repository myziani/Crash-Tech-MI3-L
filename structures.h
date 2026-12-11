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

//Un maillon de la liste chainée = un age.
//comptes[type][genre] : nombre de personnes de cet age
//  type  : 0 conducteur, 1 passager, 2 piéton, 3 autre
//  genre : 0 masculin,   1 féminin,   2 autre
typedef struct NoeudAge{
    struct NoeudAge* suivant;
    unsigned char age;          //de 0 à AGE_MAX, tient dans un unsigned char
    int comptes[4][3];
} NoeudAge;

//Une victime d'un vehicule (CRASH_DATA).
//On prend des petits types parce qu'il y a presque 3 millions de victimes :
//la structure fait 16 octets au lieu de 32.
typedef struct Victime{
    struct Victime* suivant;
    short annee_naissance;      //0 = non renseignee
    signed char emplacement;
    signed char type_usager;
    signed char gravite;
    signed char genre;
} Victime;

//Un vehicule implique dans un accident (CRASH_DATA).
//Il contient la liste chainee de ses victimes.
typedef struct Vehicule{
    struct Victime* victimes;
    struct Vehicule* suivant;
    short identifiant;
    signed char trajet;         //0 ou -1 = non renseigne
} Vehicule;

//Un noeud de l'AVL des accidents (CRASH_DATA).
//cle = annee * 100000000 + id_accident (exemple : 200500000001)
//comme ca l'accident 1 de 2005 et l'accident 1 de 2006 sont bien differents.
typedef struct NoeudAccident{
    long long cle;
    Vehicule* vehicules;
    struct NoeudAccident* fg;
    struct NoeudAccident* fd;
    signed char equilibre;     //hauteur sous-arbre droit - hauteur sous-arbre gauche
} NoeudAccident;

typedef struct NoeudId{
    struct NoeudId* fg;
    struct NoeudId* fd;
    int id;
    int equilibre;     //hauteur sous-arbre droit - hauteur sous-arbre gauche
} NoeudId;

#endif
