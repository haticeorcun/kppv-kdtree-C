
#include "point.h"

/*initialise un tableau de points vide*/
int init_tab(tab_point *tab) {
    /* on alloue la memoire pour 16 points au depart*/
    tab->points = (point *)malloc(CAPACITE_INITIALE * sizeof(point));
    if (tab->points == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer le tableau de points\n");
        return -1;
    }
    /* tab vide au depart*/
    tab->n = 0;
    tab->taille = CAPACITE_INITIALE;
    tab->nb_classes = 2;
    return 0;
}


int ajouter_point(tab_point *tab, point p) {
    point *nouveau;
    if (tab->n == tab->taille) {
        nouveau = (point *)realloc(tab->points, tab->taille * 2 * sizeof(point));
        if (nouveau == NULL) {
            fprintf(stderr, "Erreur : Allocation memoire impossible\n");
            return -1;
        }
        /*on met a jour le pointeur et la capacite*/
        tab->points = nouveau;
        tab->taille = tab->taille * 2;
    }
    tab->points[tab->n] = p; /* on place le nouveau point a la case libre*/
    tab->n = tab->n + 1; /*mise a jour compteur de points*/
    return 0;
}


int supprimer_dernier_point(tab_point *tab) {
    if (tab->n == 0) { /* cas tab vide*/
        return -1;
    }
    tab->n = tab->n - 1;
    return 0;
}


void vider_tab(tab_point *tab) {
    free(tab->points);
    tab->points = NULL;
    tab->n = 0;
    tab->taille = 0;
    tab->nb_classes = 0;
}


int chargement_fichier(char *nom_fichier, tab_point *tab) {
    FILE *f;
    int n;
    int d;
    int c;
    int i;
    point p;

    f = fopen(nom_fichier, "r");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        return -1;
    }

    /* lecture de la premiere ligne : n d c */
    if (fscanf(f, "%d %d %d", &n, &d, &c) != 3) {
        fprintf(stderr, "Erreur : format invalide (premiere ligne)\n");
        fclose(f);
        return -1;
    }

    /* reinitialisation du tableau avant chargement */
    vider_tab(tab);/* si le tableau avait deja des points on les efface avant de charger le nouveau fichier */
    if (init_tab(tab) == -1) {
        fclose(f);
        return -1;
    }
    tab->nb_classes = c; /* mise a jour des classes selon le fichier*/ 

    /* lecture des n points */
    for (i = 0; i < n; i++) {
        if (fscanf(f, "%d %lf %lf", &p.classe, &p.x, &p.y) != 3) {
            fprintf(stderr, "Erreur : format invalide (point %d)\n", i + 1);
            fclose(f);
            return -1;
        }
        if (ajouter_point(tab, p) == -1) {
            fclose(f);
            return -1;
        }
    }

    fclose(f);
    return 0;
}


int sauvegarde_fichier(char *nom_fichier, tab_point *tab) {
    FILE *f;
    int i;

    f = fopen(nom_fichier, "w");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible de creer le fichier %s\n", nom_fichier);
        return -1;
    }

    /* premiere ligne : n d c (dimension toujours 2 dans ce projet) */
    fprintf(f, "%d 2 %d\n", tab->n, tab->nb_classes);

    /* une ligne par point : classe x y */
    for (i = 0; i < tab->n; i++) {
        fprintf(f, "%d %f %f\n",
                tab->points[i].classe,
                tab->points[i].x,
                tab->points[i].y);
    }

    fclose(f);
    return 0;
}
