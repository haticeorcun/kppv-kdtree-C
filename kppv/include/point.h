
#ifndef _POINT_H_
#define _POINT_H_

#include <stdio.h>
#include <stdlib.h>

/* capacite initiale du tableau dynamique de points */
#define CAPACITE_INITIALE 16

/* structure representant un point 2D avec sa classe */

typedef struct {
    double x; /*  les coordonnees x et y sont comprises entre -1 et 1*/
    double y;
    int classe; /*la classe est un entier compris entre 1 et nb_classes */
} point;


typedef struct {
    point *points; /*tableau de structures point*/
    int n;         /* nombre de points actuellement stockes */
    int taille;    /* capacite allouee du tableau */
    int nb_classes;/* nombre de classes dans le jeu de donnees */
} tab_point;

/*initialise un tableau dynamique de points vide
  sortie : 0 si succes, -1 si erreur d'allocation*/
int init_tab(tab_point *tab);

/*ajoute un point au tableau (realloc si besoin)
  sortie : 0 si succes, -1 si erreur*/
int ajouter_point(tab_point *tab, point p);

/* supprime le dernier point ajoute au tableau
   sortie : 0 si succes, -1 si tableau vide */
int supprimer_dernier_point(tab_point *tab);

/*libere la memoire du tableau et reinitialise*/
void vider_tab(tab_point *tab);


/* charge les points depuis un fichier de donnees
   sortie : 0 si succes, -1 si erreur*/
int chargement_fichier(char *nom_fichier, tab_point *tab);

/*sauvegarde les points dans un fichier de donnees au format
  attendu par chargement_fichier
  sortie : 0 si succes, -1 si erreur */
int sauvegarde_fichier(char *nom_fichier, tab_point *tab);

#endif
