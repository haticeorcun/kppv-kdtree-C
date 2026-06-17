#ifndef _ARBRE_KD_H_
#define _ARBRE_KD_H_

#include "point.h"

/* Zone rectangulaire associee a un noeud de l'arbre
   x_min, x_max : bornes sur l'axe x
   y_min, y_max : bornes sur l'axe y */
typedef struct {
    double x_min;
    double x_max;
    double y_min;
    double y_max;
} zone;

/* noeud de l'arbre k-d
   p      : le point stocke dans ce noeud
   indice : indice du point dans tab (evite un parcours lineaire)
   axe    : 0 = coupe sur x, 1 = coupe sur y
   gauche : sous-arbre gauche (a < valeur de l'axe)
   droite : sous-arbre droit  (a >= valeur de l'axe) */
typedef struct noeud_kd {
    point p;
    int indice;
    int axe;
    struct noeud_kd *gauche;
    struct noeud_kd *droite;
} noeud_kd;

/* arbre k-d : pointeur vers la racine
   nb_points : compteur de points inseres, sert d'indice automatique */
typedef struct {
    noeud_kd *racine;
    int nb_points;
} arbre_kd;

/* initialise un arbre k-d vide */
void init_arbre_kd(arbre_kd *a);

/* teste si l'arbre est vide
   sortie : 1 si vide, 0 sinon */
int est_vide_arbre_kd(arbre_kd *a);

/* insere le point p dans l'arbre a
   l'indice est gere automatiquement via a->nb_points
   sortie : pointeur vers l'arbre mis a jour, NULL si erreur */
arbre_kd *inserer(arbre_kd *a, point *p);

/* libere toute la memoire de l'arbre */
void vider_arbre_kd(arbre_kd *a);

/* retourne 1 si le point p est dans la zone z, 0 sinon */
int est_dans_zone(point *p, zone z);

/* calcule le point le plus proche de p appartenant a la zone z */
point point_proche_dans_zone(point *p, zone z);

/* recherche les K-PPV du point p dans l'arbre a
   remplit indices_voisins avec les indices des K-PPV dans tab
   sortie : 0 si succes, -1 si erreur */
int rechercher_kppv(arbre_kd *a, tab_point *tab, point *p, int k,
                    int *indices_voisins);

#endif
