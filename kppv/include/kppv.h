
#ifndef _KPPV_H_
#define _KPPV_H_

#include "point.h"

/*calcule la distance euclidienne entre deux points
sortie : (double) la distance euclidienne entre p1 et p2 */ 
double distance_euclidienne(point *p1, point *p2);

/*calcule la distance au carre entre deux points (sans racine carree)
  utilisee dans arbre_kd pour eviter les calculs de racine inutiles
  sortie : (double) la distance au carre entre p1 et p2 */
double dist2(point *p1, point *p2);

/*trouve les K plus proches voisins du point p
  dans le tableau tab par recherche exhaustive
  remplit le tableau indices_voisins avec les indices
  des K-PPV dans tab (tries par distance croissante).
 sortie : 0 si succes, -1 si k > tab->n ou erreur */
int trouver_kppv(tab_point *tab, point *p, int k, int *indices_voisins);

/*renvoie la classe majoritaire parmi les K-PPV
  en cas d'egalite, renvoie la classe de plus petit indice.
 sortie : (int) la classe majoritaire */
int classe_majoritaire(tab_point *tab, int *indices_voisins, int k);

/*renvoie la distance du K-ieme plus proche voisin
  (utile pour tracer le cercle de voisinage)
  sortie : (double) distance au K-ieme PPV */
double distance_kieme_voisin(tab_point *tab, point *p, int *indices_voisins, int k);

#endif 
