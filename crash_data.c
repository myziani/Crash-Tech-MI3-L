#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash_data.h"
#include "csv.h"

/* Construit la cle unique "annee + id_collision", ex: "200500000001" */
static void construire_cle(int annee, const char *id_collision, char cle[TAILLE_CLE_AVL]) {
    snprintf(cle, TAILLE_CLE_AVL, "%d%s", annee, id_collision);
}

/* Calcule l'age au moment de l'accident */
static int calculer_age(int annee, int annee_naissance) {
    if (annee_naissance <= 0 || annee < annee_naissance) {
        return -1;
    }
    return annee - annee_naissance;
}

/* Renvoie la hauteur d'un noeud AVL (0 si NULL) */
static int hauteur_noeud(const NoeudAVL *noeud) {
    if (noeud == NULL) {
        return 0;
    }
    return noeud->hauteur;
}

/* Renvoie le maximum de deux entiers */
static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

/* Met a jour la hauteur d'un noeud AVL */
static void maj_hauteur(NoeudAVL *noeud) {
    if (noeud != NULL) {
        noeud->hauteur = 1 + max_int(hauteur_noeud(noeud->gauche), hauteur_noeud(noeud->droite));
    }
}

/* Facteur d'equilibre : hauteur droite - hauteur gauche (comme dans le cours) */
static int facteur_equilibre(const NoeudAVL *noeud) {
    if (noeud == NULL) {
        return 0;
    }
    return hauteur_noeud(noeud->droite) - hauteur_noeud(noeud->gauche);
}

/* Rotation simple droite */
static NoeudAVL *rotation_droite(NoeudAVL *y) {
    NoeudAVL *x = y->gauche;
    NoeudAVL *t2 = x->droite;

    x->droite = y;
    y->gauche = t2;

    maj_hauteur(y);
    maj_hauteur(x);

    return x;
}

/* Rotation simple gauche */
static NoeudAVL *rotation_gauche(NoeudAVL *x) {
    NoeudAVL *y = x->droite;
    NoeudAVL *t2 = y->gauche;

    y->gauche = x;
    x->droite = t2;

    maj_hauteur(x);
    maj_hauteur(y);

    return y;
}

/* Equilibre un noeud AVL si necessaire */
static NoeudAVL *equilibrer_noeud(NoeudAVL *noeud) {
    int eq;

    if (noeud == NULL) {
        return NULL;
    }

    maj_hauteur(noeud);
    eq = facteur_equilibre(noeud);

    /* Desequilibre a gauche (eq < -1) */
    if (eq < -1) {
        if (facteur_equilibre(noeud->gauche) > 0) {
            noeud->gauche = rotation_gauche(noeud->gauche);
        }
        return rotation_droite(noeud);
    }

    /* Desequilibre a droite (eq > 1) */
    if (eq > 1) {
        if (facteur_equilibre(noeud->droite) < 0) {
            noeud->droite = rotation_droite(noeud->droite);
        }
        return rotation_gauche(noeud);
    }

    return noeud;
}

/* Cree un chainon Victime */
static Victime *creer_victime(const LigneCSV *ligne) {
    Victime *v = (Victime *)malloc(sizeof(Victime));
    if (v == NULL) {
        return NULL;
    }
    v->age = calculer_age(ligne->annee, ligne->annee_naissance);
    v->type_usager = ligne->type_usager;
    v->genre = ligne->genre;
    v->gravite = ligne->gravite;
    v->suivant = NULL;
    return v;
}

/* Ajoute une victime en fin de liste pour un vehicule */
static int ajouter_victime_vehicule(Vehicule *vehicule, const LigneCSV *ligne) {
    Victime *nouvelle = creer_victime(ligne);
    Victime *courant;

    if (nouvelle == NULL) {
        return 0;
    }

    if (vehicule->victimes == NULL) {
        vehicule->victimes = nouvelle;
        return 1;
    }

    courant = vehicule->victimes;
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouvelle;
    return 1;
}

/* Cree un chainon Vehicule */
static Vehicule *creer_vehicule(const char *id_vehicule, int trajet) {
    Vehicule *veh = (Vehicule *)malloc(sizeof(Vehicule));
    if (veh == NULL) {
        return NULL;
    }
    snprintf(veh->id_vehicule, TAILLE_ID_VEHICULE, "%s", id_vehicule);
    veh->trajet = trajet;
    veh->victimes = NULL;
    veh->suivant = NULL;
    return veh;
}

/* Recherche un vehicule dans la liste d'un accident, ou le cree s'il n'existe pas */
static Vehicule *trouver_ou_creer_vehicule(NoeudAVL *accident, const LigneCSV *ligne) {
    Vehicule *courant = accident->vehicules;
    Vehicule *precedent = NULL;
    Vehicule *nouveau;

    while (courant != NULL) {
        if (strcmp(courant->id_vehicule, ligne->id_vehicule) == 0) {
            return courant;
        }
        precedent = courant;
        courant = courant->suivant;
    }

    nouveau = creer_vehicule(ligne->id_vehicule, ligne->trajet);
    if (nouveau == NULL) {
        return NULL;
    }

    if (precedent == NULL) {
        accident->vehicules = nouveau;
    } else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}

/* Cree un nouveau noeud AVL pour un accident */
static NoeudAVL *creer_noeud_avl(const char *cle) {
    NoeudAVL *noeud = (NoeudAVL *)malloc(sizeof(NoeudAVL));
    if (noeud == NULL) {
        return NULL;
    }
    snprintf(noeud->cle, TAILLE_CLE_AVL, "%s", cle);
    noeud->hauteur = 1;
    noeud->vehicules = NULL;
    noeud->gauche = NULL;
    noeud->droite = NULL;
    return noeud;
}

/* Insere une ligne CSV dans l'AVL (cree l'accident si besoin, puis vehicule et victime) */
static NoeudAVL *inserer_ligne_avl(NoeudAVL *racine, const char *cle, const LigneCSV *ligne, int *ok) {
    int cmp;
    NoeudAVL *cible = NULL;
    Vehicule *veh = NULL;

    if (racine == NULL) {
        NoeudAVL *nouveau = creer_noeud_avl(cle);
        if (nouveau == NULL) {
            *ok = 0;
            return NULL;
        }
        veh = trouver_ou_creer_vehicule(nouveau, ligne);
        if (veh == NULL || !ajouter_victime_vehicule(veh, ligne)) {
            *ok = 0;
        }
        return nouveau;
    }

    cmp = strcmp(cle, racine->cle);
    if (cmp < 0) {
        racine->gauche = inserer_ligne_avl(racine->gauche, cle, ligne, ok);
        return equilibrer_noeud(racine);
    } else if (cmp > 0) {
        racine->droite = inserer_ligne_avl(racine->droite, cle, ligne, ok);
        return equilibrer_noeud(racine);
    } else {
        cible = racine;
        veh = trouver_ou_creer_vehicule(cible, ligne);
        if (veh == NULL || !ajouter_victime_vehicule(veh, ligne)) {
            *ok = 0;
        }
        return racine;
    }
}

/* Recherche un accident dans l'AVL par sa cle */
static const NoeudAVL *rechercher_accident(const NoeudAVL *racine, const char *cle) {
    int cmp;

    while (racine != NULL) {
        cmp = strcmp(cle, racine->cle);
        if (cmp == 0) {
            return racine;
        } else if (cmp < 0) {
            racine = racine->gauche;
        } else {
            racine = racine->droite;
        }
    }
    return NULL;
}

/* Affiche le recapitulatif d'un accident trouve */
static void afficher_accident(const NoeudAVL *accident) {
    const Vehicule *veh;
    const Victime *vic;
    int num_veh = 1;
    int num_vic;

    printf("\n=== Accident trouve (cle : %s) ===\n", accident->cle);

    veh = accident->vehicules;
    while (veh != NULL) {
        printf("\nVehicule #%d | ID : %s | Type de trajet (purpose) : %d\n",
               num_veh, veh->id_vehicule, veh->trajet);

        vic = veh->victimes;
        num_vic = 1;
        if (vic == NULL) {
            printf("  Aucune victime associee.\n");
        }
        while (vic != NULL) {
            printf("  - Victime #%d : age = %d | genre = %d | type = %d | gravite = %d\n",
                   num_vic, vic->age, vic->genre, vic->type_usager, vic->gravite);
            vic = vic->suivant;
            num_vic++;
        }

        veh = veh->suivant;
        num_veh++;
    }
}

/* Libere la liste des victimes d'un vehicule */
static void liberer_victimes(Victime *tete) {
    Victime *temp;
    while (tete != NULL) {
        temp = tete->suivant;
        free(tete);
        tete = temp;
    }
}

/* Libere la liste des vehicules d'un accident */
static void liberer_vehicules(Vehicule *tete) {
    Vehicule *temp;
    while (tete != NULL) {
        temp = tete->suivant;
        liberer_victimes(tete->victimes);
        free(tete);
        tete = temp;
    }
}

/* Libere entierement l'arbre AVL */
static void liberer_avl(NoeudAVL *racine) {
    if (racine == NULL) {
        return;
    }
    liberer_avl(racine->gauche);
    liberer_avl(racine->droite);
    liberer_vehicules(racine->vehicules);
    free(racine);
}

/* Vide la fin de ligne sur stdin */
static void vider_ligne_entree(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

/* Menu de recherche par annee et collision_id */
static void menu_recherche_crash(const NoeudAVL *racine) {
    int annee = 0;
    char id_collision[TAILLE_ID_COLLISION];
    char cle[TAILLE_CLE_AVL];
    const NoeudAVL *trouve;

    while (1) {
        printf("\nEntrez l'annee de l'accident (ou 0 pour quitter) : ");
        if (scanf("%d", &annee) != 1) {
            printf("Saisie invalide.\n");
            vider_ligne_entree();
            continue;
        }
        vider_ligne_entree();

        if (annee == 0) {
            printf("Fin de la consultation CRASH_DATA.\n");
            break;
        }

        printf("Entrez l'ID de l'accident (collision_id) : ");
        if (scanf("%15s", id_collision) != 1) {
            printf("Saisie invalide.\n");
            vider_ligne_entree();
            continue;
        }
        vider_ligne_entree();

        construire_cle(annee, id_collision, cle);
        trouve = rechercher_accident(racine, cle);

        if (trouve == NULL) {
            printf("Aucun accident trouve pour l'annee %d et l'ID %s.\n", annee, id_collision);
        } else {
            afficher_accident(trouve);
        }
    }
}

void executer_crash_data(FILE *fichier) {
    NoeudAVL *racine = NULL;
    LigneCSV ligne;
    char cle[TAILLE_CLE_AVL];
    int statut;
    int ok = 1;

    while ((statut = lire_ligne_csv(fichier, &ligne)) != 0) {
        if (statut == -1) {
            fprintf(stderr, "Erreur : ligne CSV mal formee.\n");
            ok = 0;
            break;
        }
        if (statut == 1 && ligne.annee != 0) {
            construire_cle(ligne.annee, ligne.id_collision, cle);
            racine = inserer_ligne_avl(racine, cle, &ligne, &ok);
            if (!ok) {
                fprintf(stderr, "Erreur : echec d'allocation memoire pendant CRASH_DATA.\n");
                break;
            }
        }
    }

    if (ok) {
        menu_recherche_crash(racine);
    }

    liberer_avl(racine);
}
