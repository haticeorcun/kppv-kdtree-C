
#include <math.h>
#include "kppv.h"


double distance_euclidienne(point *p1, point *p2) {
    double dx;
    double dy;
    dx = p1->x - p2->x; /* ecart horizontal */
    dy = p1->y - p2->y; /* ecart vertical */
    return sqrt(dx * dx + dy * dy);
}

double dist2(point *p1, point *p2) {
    double dx;
    double dy;
    dx = p1->x - p2->x; /* ecart horizontal */
    dy = p1->y - p2->y; /* ecart vertical */
    return dx * dx + dy * dy; /* distance au carre, sans racine carree */
}


int trouver_kppv(tab_point *tab, point *p, int k, int *indices_voisins) {
    double *distances;
    int i;
    int j;
    int min_idx;
    int tmp_idx;
    double tmp_dist;

    if (k > tab->n || k <= 0) {
        fprintf(stderr, "Erreur : k=%d invalide (n=%d points)\n", k, tab->n);
        return -1;
    }

    /* allocation du tableau des distances */
    distances = (double *)malloc(tab->n * sizeof(double));
    if (distances == NULL) {
        fprintf(stderr, "Erreur : allocation distances\n");
        return -1;
    }

    /* initialisation du tableau d'indices et calcul des distances */
    for (i = 0; i < tab->n; i++) {
        indices_voisins[i] = i;
        distances[i] = distance_euclidienne(&tab->points[i], p);
    }

    /* tri par selection sur les k premiers elements */
    for (i = 0; i < k; i++) {
        min_idx = i;
        for (j = i + 1; j < tab->n; j++) {
            if (distances[j] < distances[min_idx]) {
                min_idx = j;
            }
        }
        /* echanger indices */
        tmp_idx = indices_voisins[i];
        indices_voisins[i] = indices_voisins[min_idx];
        indices_voisins[min_idx] = tmp_idx;
        /* echanger distances */
        tmp_dist = distances[i];
        distances[i] = distances[min_idx];
        distances[min_idx] = tmp_dist;
    }

    free(distances);
    return 0;
}


int classe_majoritaire(tab_point *tab, int *indices_voisins, int k) {
    int *compteur;
    int nb_classes;
    int i;
    int max_count;
    int classe_gagnante;

    /* on suppose que les classes vont de 1 a nb_classes */
    nb_classes = tab->nb_classes;

    compteur = (int *)malloc((nb_classes + 1) * sizeof(int));
    if (compteur == NULL) {
        fprintf(stderr, "Erreur : allocation compteur\n");
        return 1;
    }

    for (i = 0; i <= nb_classes; i++) {
        compteur[i] = 0;
    }

    for (i = 0; i < k; i++) {
        compteur[tab->points[indices_voisins[i]].classe]++;
    }

    /* recherche du maximum (en cas d'egalite : classe de plus petit indice) */
    max_count = 0;
    classe_gagnante = 1;
    for (i = 1; i <= nb_classes; i++) {
        if (compteur[i] > max_count) {
            max_count = compteur[i];
            classe_gagnante = i;
        }
    }

    free(compteur);
    return classe_gagnante;
}




double distance_kieme_voisin(tab_point *tab, point *p, int *indices_voisins, int k) {
    return distance_euclidienne(p, &tab->points[indices_voisins[k - 1]]);
}
