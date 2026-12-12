# Crash-Tech-MI3-L

Projet Crash Tech - préING2 2026-2027.

Programme en C qui calcule des statistiques sur les accidents de la route en
France entre 2005 et 2024, à partir d'un fichier CSV dont les colonnes sont
séparées par des points-virgules.

## Compilation

```bash
make          # compile le programme et crée l'exécutable ./crashTech
make clean    # supprime les fichiers .o et l'exécutable
```

Il faut `gcc` et `make`. Le programme compile sans aucun avertissement.

## Exécution

```bash
./crashTech <TRAITEMENT> <fichier.csv>
```

| Traitement   | Structure utilisée                               |
|--------------|--------------------------------------------------|
| `YEAR_DATA`  | tableau statique (une case par année)            |
| `AGE_DATA`   | liste chaînée (un maillon par âge)               |
| `CRASH_DATA` | AVL → liste de véhicules → liste de victimes     |

Exemples :

```bash
./crashTech YEAR_DATA cy_crash_tech_big_sorted.csv
./crashTech AGE_DATA cy_crash_tech_big_sorted.csv
./crashTech CRASH_DATA cy_crash_tech_big_sorted.csv
```

Les deux fichiers de données utilisés pour les tests sont **inclus dans ce dépôt**,
à côté du code, il n'y a donc rien à télécharger :

- `cy_crash_tech_big_sorted.csv` : le jeu de données complet (2 887 353
  personnes impliquées), lignes triées ;
- `cy_crash_tech_big_shuffled.csv` : les mêmes données, lignes dans le désordre.

Dans les trois cas le fichier n'est lu qu'une seule fois au démarrage, puis on
peut faire autant de consultations qu'on veut. On tape `0` pour quitter. Si la
saisie est invalide (une lettre, un nombre hors limites), le programme redemande
au lieu de s'arrêter.

## YEAR_DATA

```
========== YEAR_DATA ==========
 1 : Consulter une année
 2 : Voir toutes les années
 3 : Meilleure et pire année
 0 : Quitter
```

- **1** : le programme demande une année entre 2005 et 2024, puis affiche le
  nombre d'accidents, le nombre de personnes impliquées, et le nombre
  d'indemnes, de tués, de blessés graves et de blessés légers avec leur
  pourcentage.
- **2** : affiche les 20 années dans un tableau récapitulatif.
- **3** : affiche la meilleure et la pire année pour chaque critère (bonus).

## AGE_DATA

```
========== AGE_DATA ==========
 1 : Pyramide par type de personne (conducteur / passager / piéton)
 2 : Pyramide par genre (hommes / femmes)
 0 : Quitter
```

Le programme demande ensuite un filtre sur le type de personne (tous,
conducteurs, passagers, piétons), puis un filtre sur le genre (tous, hommes,
femmes), et affiche la pyramide des âges avec les pourcentages.

Exemple du sujet, la répartition des femmes qui étaient piétonnes :
taper `2` (genre), `3` (piétons), `2` (femmes).

Les pourcentages sont calculés **colonne par colonne** : chaque côté de la
pyramide fait 100 %, comme dans une pyramide des âges classique.

## CRASH_DATA

```
========== CRASH_DATA ==========
Année de l'accident (0 pour quitter) : 2005
Numéro de l'accident (collision_id) : 1
```

Le programme affiche les véhicules impliqués avec leur type de trajet, et pour
chaque véhicule la liste de ses victimes avec leur place, leur type d'usager,
leur genre, leur âge et la gravité de leurs blessures. Si aucun accident ne
correspond, il l'indique.

## Organisation du code

| Fichier             | Contenu |
|---------------------|---------|
| `main.c`            | vérifie les arguments et lance le traitement |
| `structures.h`      | les structures et les constantes du projet |
| `fonction.c/.h`     | saisie d'un entier au clavier, `max2` et `min2` |
| `lecture.c/.h`      | ouverture du fichier et lecture d'une ligne du CSV |
| `arbre_id.c/.h`     | AVL des numéros d'accidents (pour YEAR_DATA) |
| `year_data.c/.h`    | traitement YEAR_DATA |
| `age_data.c/.h`     | traitement AGE_DATA |
| `vehicule.c/.h`     | listes chaînées des véhicules et des victimes |
| `avl_accident.c/.h` | AVL des accidents (pour CRASH_DATA) |
| `crash_data.c/.h`   | traitement CRASH_DATA |

## Comment ça marche

### YEAR_DATA

- Le nombre d'années est connu d'avance (20), donc les statistiques sont rangées
  dans un **tableau statique** `DonneesAnnee tab[NBR_ANNEES]`. La case `i`
  correspond à l'année `ANNEE_DEBUT + i` : on trouve la bonne case avec
  `annee - 2005`.
- Une ligne du fichier = **une personne**, pas un accident : un accident avec six
  personnes occupe six lignes avec le même `collision_id`. Compter les personnes
  est immédiat, mais il ne faut pas compter deux fois le même accident.
- Le fichier peut être trié **ou mélangé**, donc on ne peut pas juste regarder si
  le numéro change par rapport à la ligne d'avant. Le programme garde pour chaque
  année un **AVL des numéros déjà comptés** : si `recherche_id` ne trouve pas le
  numéro, c'est un nouvel accident. Ces AVL sont libérés dès la fin de la lecture.
- Un AVL plutôt qu'une liste parce qu'il y a 1,3 million d'accidents : une
  recherche prend une vingtaine d'étapes au lieu de plusieurs centaines de
  milliers.

### AGE_DATA

- Le nombre d'âges différents n'est pas connu d'avance, donc on utilise une
  **liste chaînée** où chaque maillon (`NoeudAge`) représente un âge. La liste est
  triée par âge croissant.
- Chaque maillon contient `comptes[type][genre]`, ce qui permet de combiner les
  deux filtres (par exemple les femmes piétonnes).
- L'âge vaut `annee - annee_naissance`. Les personnes dont l'année de naissance
  est absente (0) ou dont l'âge est impossible ne sont pas comptées, et leur
  nombre est affiché.

### CRASH_DATA

- Les accidents sont rangés dans un **AVL**. La clé vaut
  `annee * 100000000 + id_accident` (exemple : `200500000001`), comme ça
  l'accident 1 de 2005 et celui de 2006 sont bien différents.
- Chaque nœud contient une **liste chaînée de véhicules**, et chaque véhicule une
  **liste chaînée de victimes**.
- Le type de trajet est donné pour chaque victime dans le fichier : on garde la
  première valeur renseignée pour le véhicule.
- Les champs de `Victime` et `Vehicule` sont des `short` et des `signed char`
  pour limiter la mémoire, car il y a près de 3 millions de victimes.

## Robustesse

Le programme s'arrête avec un message explicite dans ces cas :

- mauvais nombre d'arguments, ou traitement inconnu ;
- fichier introuvable ou illisible (le message système est affiché) ;
- ligne mal écrite dans le fichier (le numéro de la ligne est indiqué) ;
- valeur impossible dans une colonne (ligne, colonne et bornes attendues) ;
- fichier vide.

La ligne d'en-tête est détectée automatiquement, les fins de ligne Windows
(`\r\n`) sont acceptées, et les lignes dont l'année est en dehors de 2005-2024
sont ignorées et comptées.

Le programme ne contient **aucune variable globale** et toutes les allocations
dynamiques sont libérées. Vérifié avec valgrind sur les trois traitements :
0 octet perdu, 0 erreur.

## Bonus réalisé

- Dans YEAR_DATA : consulter la meilleure et la pire année pour chaque critère
  (accidents, tués, blessés graves, blessés légers, blessés au total, indemnes).

## Limitations

- Dans YEAR_DATA, les lignes dont l'année est en dehors de 2005-2024 sont
  ignorées (leur nombre est affiché), conformément au sujet.
- Un nombre trop grand pour un `int` (plus de 10 chiffres) est détecté comme une
  valeur impossible, mais la valeur affichée dans le message d'erreur est fausse,
  car `fscanf` ne permet pas de détecter ce débordement.
