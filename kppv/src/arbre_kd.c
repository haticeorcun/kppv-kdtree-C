#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "arbre_kd.h"
#include "kppv.h"


static double borner(double val, double vmin, double vmax) {
  
    if (val < vmin) return vmin;
    if (val > vmax) return vmax;
    return val;
}


static noeud_kd *creer_noeud(point *p, int axe, int indice) {
  
    noeud_kd *n;

    if ((n = (noeud_kd *) malloc(sizeof(noeud_kd))) == NULL) {
        printf("Erreur d'allocation, Bye \n");
        return NULL;
    }

    n->p = *p;
    n->indice = indice; /* on stocke l'indice directement */
    n->axe = axe;
    n->gauche = NULL;
    n->droite = NULL;

    return n;
}


static noeud_kd *inserer_rec(noeud_kd *n, point *p, int profondeur, int indice) {
  
    int axe;        /* axe de comparaison : 0 = x, 1 = y */
    double val_p;   /* coordonnee du point a inserer selon l'axe */
    double val_n;   /* coordonnee du noeud courant selon l'axe */

    /* si on arrive sur un emplacement vide, on cree le nouveau noeud ici */
    if (n == NULL) {
        axe = profondeur % 2; /* niveau pair = axe x, niveau impair = axe y */
        if ((n = creer_noeud(p, axe, indice)) == NULL) {
            printf("Erreur d'allocation, Bye \n");
            return NULL;
        }
        return n; /* on retourne le nouveau noeud cree */
    }

    /* on recupere l'axe du noeud courant pour savoir sur quoi comparer */
    axe = n->axe;

    /* on extrait la coordonnee qui correspond a l'axe du noeud courant */
    if (axe == 0) {
        val_p = p->x;   /* comparaison sur x */
        val_n = n->p.x;
    } else {
        val_p = p->y;   /* comparaison sur y */
        val_n = n->p.y;
    }

    /* on descend a gauche si le point est plus petit, a droite sinon */
    if (val_p < val_n) {
        n->gauche = inserer_rec(n->gauche, p, profondeur + 1, indice);
    } else {
        n->droite = inserer_rec(n->droite, p, profondeur + 1, indice);
    }

    /* on retourne le noeud courant (seul un de ses fils a ete modifie) */
    return n;
}

/* liberation recursive de tous les noeuds (parcours post-fixe) */
static void liberer_rec(noeud_kd *n) {
    if (n == NULL) return;
    liberer_rec(n->gauche);
    liberer_rec(n->droite);
    free(n);
}



/* liste temporaire des K-PPV utilisee lors de la recherche dans l'arbre
   indices : indices dans tab_point
   dists   : distances au carre correspondantes
   k       : nombre de voisins cherches
   nb      : nombre de voisins trouves jusqu'ici */
typedef struct {
    int *indices;
    double *dists;
    int k;
    int nb;
} liste_kppv;

static double dist_max_liste(liste_kppv *l)
{
    int i;
    double dmax; /* distance maximale trouvee */

    /* si la liste n'est pas encore pleine, on accepte tout */
    if (l->nb < l->k) return DBL_MAX;

    /* sinon on cherche la plus grande distance parmi les voisins */
    dmax = l->dists[0]; /* on commence avec le premier comme reference */
    for (i = 1; i < l->nb; i++) {
        if (l->dists[i] > dmax) dmax = l->dists[i]; /* on met a jour si on trouve plus grand */
    }
    return dmax; /* on retourne la distance du voisin le plus loin */
}



static int indice_max_liste(liste_kppv *l) {
    int i;
    int imax;
    double dmax;
     /* on commence avec le premier voisin comme reference */
    imax = 0; 
    dmax = l->dists[0];
     /* on parcourt le reste de la liste pour trouver le voisin le plus loin */
    for (i = 1; i < l->nb; i++) {
        if (l->dists[i] > dmax) {
            dmax = l->dists[i]; /* nouvelle distance maximale */
            imax = i; /* nouvelle distance maximale */
        }
    }
    return imax; /* retourne indice du pire voisin : sera remplace si on trouve
                    un point + proche */
}



static void maj_liste(liste_kppv *l, tab_point *tab, int idx, point *p) {
  
    double d;  /* distance entre le point courant et p */
    int imax;  /* indice du voisin le plus loin */

    d = dist2(&tab->points[idx], p); /* calcul de la distance au carre */

    if (l->nb < l->k) {
        /* liste pas encore pleine : on ajoute directement */
        l->indices[l->nb] = idx;
        l->dists[l->nb] = d;
        l->nb++; /* un voisin de plus */
    } else {
        /* liste pleine : on remplace le plus loin si le nouveau est plus proche */
        imax = indice_max_liste(l);
        if (d < l->dists[imax]) {
            l->indices[imax] = idx; /* on remplace l'indice */
            l->dists[imax] = d;     /* on remplace la distance */
        }
    }
}



static zone zone_gauche(noeud_kd *n, zone z)
{
    zone zg;
    zg = z; /* on part de la zone du parent */

    if (n->axe == 0) {
        zg.x_max = n->p.x; /* coupe verticale : la zone s'arrete a gauche du
                              noeud */
    } else {
        zg.y_max = n->p.y; /* coupe horizontale : la zone s'arrete en dessous du
                              noeud */
    }
    return zg;
}

static zone zone_droite(noeud_kd *n, zone z)
{
    zone zd;
    zd = z; /* on part de la zone du parent */

    if (n->axe == 0) {
        zd.x_min = n->p.x; /* coupe verticale : la zone commence a droite du
                              noeud */
    } else {
        zd.y_min = n->p.y; /* coupe horizontale : la zone commence au dessus du
                              noeud */
    }
    return zd;
}




/* parcours recursif de l'arbre pour chercher les K-PPV */
static void rechercher_rec(noeud_kd *n, tab_point *tab, point *p,
                    liste_kppv *l, zone z_courante) {
    double val_p;
    double val_n;
    zone z_fils_pref;
    zone z_fils_autre;
    noeud_kd *fils_pref;
    noeud_kd *fils_autre;
    point pp_autre;
    double d_autre;

    if (n == NULL) return; /* arbre vide ou feuille atteinte */

    /* mise a jour de la liste avec le point du noeud courant
       on utilise directement n->indice, plus besoin de trouver_indice */
    maj_liste(l, tab, n->indice, p);

    /* Determiner quel fils explorer en premier le fils prefere est celui
       du cote ou se trouve p  */
    val_p = (n->axe == 0) ? p->x : p->y;
    val_n = (n->axe == 0) ? n->p.x : n->p.y;

    if (val_p < val_n) {
        fils_pref  = n->gauche;
        fils_autre = n->droite;
        z_fils_pref  = zone_gauche(n, z_courante);
        z_fils_autre = zone_droite(n, z_courante);
    } else {
        fils_pref  = n->droite;
        fils_autre = n->gauche;
        z_fils_pref  = zone_droite(n, z_courante);
        z_fils_autre = zone_gauche(n, z_courante);
    }

    /* explorer le fils prefere en premier car p est dans sa zone */
    if (est_dans_zone(p, z_fils_pref)) {
        rechercher_rec(fils_pref, tab, p, l, z_fils_pref);
    } else if (fils_pref != NULL) {
      /* p n'est pas dans la zone mais elle peut contenir un voisin
           plus proche que le pire voisin actuel */
        pp_autre = point_proche_dans_zone(p, z_fils_pref);
        d_autre  = dist2(&pp_autre, p);
        if (d_autre < dist_max_liste(l)) {
            rechercher_rec(fils_pref, tab, p, l, z_fils_pref);
        }
    }

    /* on explore l'autre fils seulement si sa zone est
          assez proche pour contenir un meilleur voisin */
    if (fils_autre != NULL) {
        pp_autre = point_proche_dans_zone(p, z_fils_autre);
        d_autre  = dist2(&pp_autre, p);
        if (d_autre < dist_max_liste(l)) {
            rechercher_rec(fils_autre, tab, p, l, z_fils_autre);
        }
    }
}

void init_arbre_kd(arbre_kd *a) {
    a->racine = NULL;
    a->nb_points = 0; /* aucun point au depart */
}

int est_vide_arbre_kd(arbre_kd *a) {
  
    return (a->racine == NULL); /* 1 si vide, 0 sinon */
}

arbre_kd *inserer(arbre_kd *a, point *p) {
    noeud_kd *nouveau;
    /* on insere en utilisant nb_points comme indice du nouveau point */
    nouveau = inserer_rec(a->racine, p, 0, a->nb_points);
    if (nouveau == NULL) {
        return NULL; /* echec : on ne touche pas a l'arbre */
    }
    a->racine = nouveau;
    a->nb_points++; /* on incremente le compteur de points */
    return a;
}

void vider_arbre_kd(arbre_kd *a) {
    liberer_rec(a->racine);
    a->racine = NULL;
    a->nb_points = 0; /* remise a zero du compteur */
}

int est_dans_zone(point *p, zone z) {
  /* on verifie que x et y sont dans les bornes de la zone */
    return (p->x >= z.x_min && p->x <= z.x_max &&
            p->y >= z.y_min && p->y <= z.y_max);
}

point point_proche_dans_zone(point *p, zone z) {
  
    point res;
    /* on ramene les coordonnees de p dans les bornes de la zone */
    res.x = borner(p->x, z.x_min, z.x_max);
    res.y = borner(p->y, z.y_min, z.y_max);
    res.classe = 0;
    return res;
}

int rechercher_kppv(arbre_kd *a, tab_point *tab, point *p, int k,
                    int *indices_voisins) {
    liste_kppv l;
    zone z_racine;
    int i;
    int j;
    int imax;
    double dmax;
    int tmp_idx;
    double tmp_d;
    
    /* verification des parametres */
    if (a == NULL || tab == NULL || p == NULL || indices_voisins == NULL) {
        return -1;
    }
    if (k <= 0 || k > tab->n) return -1;

    /* allocation de la liste des K-PPV */
    l.indices = (int *)malloc(k * sizeof(int));
    l.dists   = (double *)malloc(k * sizeof(double));
    if (l.indices == NULL || l.dists == NULL) {
        free(l.indices);
        free(l.dists);
        return -1;
    }
    l.k  = k;
    l.nb = 0;

    /* Zone initiale : tout l'espace [-1, 1] x [-1, 1] */
    z_racine.x_min = -1.0;
    z_racine.x_max =  1.0;
    z_racine.y_min = -1.0;
    z_racine.y_max =  1.0;

    
    /* on lance la recherche recursive depuis la racine */
    rechercher_rec(a->racine, tab, p, &l, z_racine);

    /* tri des voisins par distance croissante (tri par selection) */
    for (i = 0; i < l.nb - 1; i++) {
        imax = i;
        dmax = l.dists[i];
        for (j = i + 1; j < l.nb; j++) {
            if (l.dists[j] < dmax) {
                dmax = l.dists[j];
                imax = j;
            }
        }
        if (imax != i) {
            /* on echange les deux voisins */
            tmp_idx = l.indices[i];
            tmp_d   = l.dists[i];
            l.indices[i] = l.indices[imax];
            l.dists[i]   = l.dists[imax];
            l.indices[imax] = tmp_idx;
            l.dists[imax]   = tmp_d;
        }
    }
    /* on copie les indices des voisins dans le tableau de sortie */
    for (i = 0; i < l.nb; i++) {
        indices_voisins[i] = l.indices[i];
    }

    free(l.indices);
    free(l.dists);
    return 0;
}
