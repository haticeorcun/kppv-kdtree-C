#ifndef _INTERFACE_H_
#define _INTERFACE_H_

#include <MLV/MLV_all.h>
#include "point.h"
#include "kppv.h"
#include "arbre_kd.h"

/* dimensions de la fenetre en pixels */
#define LARGEUR_FENETRE  1100
#define HAUTEUR_FENETRE   800

/* zone d'affichage des points : rectangle ou les points sont dessines */
#define ZONE_X      10    /* coin gauche de la zone */
#define ZONE_Y      60    /* coin haut de la zone */
#define ZONE_LARG   750   /* largeur de la zone */
#define ZONE_HAUT   720   /* hauteur de la zone */

/* panneau de controle a droite de la zone */
#define PANNEAU_X   775   /* position horizontale du panneau */
#define PANNEAU_Y    10   /* position verticale du panneau */

/* modes de l'interface */
#define MODE_CREATION  0  /* ajout de points manuellement ou via fichier */
#define MODE_KPPV      1  /* recherche des K plus proches voisins */

/* methode de calcul des K-PPV */
#define METHODE_TABLEAU  0  /* parcours lineaire du tableau */
#define METHODE_ARBRE    1  /* parcours de l'arbre k-d */

/* etat courant de l'interface : regroupe toutes les informations
   necessaires pour gerer l'affichage et les interactions */
typedef struct {
    int mode;               /* mode courant : MODE_CREATION ou MODE_KPPV */
    int k;                  /* valeur de K pour les K-PPV */
    int afficher_voisinage; /* 1 = afficher le cercle autour du point cible */
    int avec_decision;      /* 1 = colorier le point cible selon sa classe predite */
    int classe_courante;    /* classe selectionnee pour ajouter un point */
    int point_cible_actif;  /* 1 = un point cible est affiche */
    int methode;            /* methode de calcul : METHODE_TABLEAU ou METHODE_ARBRE */
    point point_cible;      /* le point dont on cherche les K-PPV */
    int *indices_voisins;   /* tableau des indices des K-PPV trouves */
} etat_interface;

/* convertit une coordonnee x dans [-1,1] en pixel horizontal */
int coords_vers_pixels_x(double x);

/* convertit une coordonnee y dans [-1,1] en pixel vertical */
int coords_vers_pixels_y(double y);

/* convertit des coordonnees pixel (px, py) en coordonnees [-1,1] */
void pixels_vers_coords(int px, int py, double *x, double *y);

/* dessine un point p sous forme de croix ou de cercle selon sa classe */
void dessiner_point(point *p, int taille);

/* dessine tous les points du tableau */
void dessiner_tous_points(tab_point *tab);

/* redessine toute l'interface : zone, points, panneau, voisins */
void dessiner_interface(tab_point *tab, etat_interface *etat);

/* lance la boucle principale de l'interface graphique */
void lancer_interface(tab_point *tab, arbre_kd *arbre);

#endif
