/* mesure empirique du temps de calcul des K-PPV
methode tableau vs methode arbre k-d
moyenne sur 20 fichiers aleatoires par valeur de n
+ fichiers jeux de donnees */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "point.h"
#include "kppv.h"
#include "arbre_kd.h"

#define NB_FICHIERS 20  /* 20 fichiers differents par valeur de n */
#define NB_REPET    10  /* 10 repetitions par fichier */

int main(void)
{
    int n_vals[4];
    int k_vals[4];
    int ni;
    int kv;
    int f;
    int i;
    char nom[256];
    tab_point tab;
    arbre_kd arbre;
    double t_tab;
    double t_arb;
    double total_tab;
    double total_arb;
    double moy_tab;
    double moy_arb;
    point p_requete;
    int *indices;
    clock_t debut;
    clock_t fin;
    FILE *csv;

    /* fichiers jeux de donnees */
    char *fichiers_prof[7];
    int nb_fichiers_prof;

    fichiers_prof[0] = "exemple/sun_100.txt";
    fichiers_prof[1] = "exemple/sun_1000.txt";
    fichiers_prof[2] = "exemple/sun_10000.txt";
    fichiers_prof[3] = "exemple/sun_100000.txt";
    fichiers_prof[4] = "exemple/moons.txt";
    fichiers_prof[5] = "exemple/circles.txt";
    fichiers_prof[6] = "exemple/blobs.txt";
    nb_fichiers_prof = 7;

    /* valeurs de n et k a tester */
    n_vals[0] = 100;
    n_vals[1] = 1000;
    n_vals[2] = 10000;
    n_vals[3] = 100000;

    k_vals[0] = 1;
    k_vals[1] = 3;
    k_vals[2] = 10;
    k_vals[3] = 50;

    /* graine fixe pour reproductibilite */
    srand(42);

    /* creation du fichier CSV */
    csv = fopen("resultats_mesure.csv", "w");
    if (csv == NULL) {
        fprintf(stderr, "erreur creation CSV\n");
        return 1;
    }
    fprintf(csv, "jeu,n,k,moy_tableau_s,moy_arbre_s\n");

    /* PARTIE 1 : fichiers aleatoires (20 par n) */
    printf("\n FICHIERS ALEATOIRES \n");

    for (ni = 0; ni < 4; ni++) {
        for (kv = 0; kv < 4; kv++) {

            if (k_vals[kv] <= n_vals[ni]) {

                total_tab = 0.0;
                total_arb = 0.0;

                for (f = 0; f < NB_FICHIERS; f++) {

                    /* construction du nom du fichier */
                    sprintf(nom, "exemple/rand_%d_%d.txt", n_vals[ni], f);

                    if (init_tab(&tab) == 0) {
                        if (chargement_fichier(nom, &tab) == 0) {

                            /* construction de l'arbre */
                            init_arbre_kd(&arbre);
                            for (i = 0; i < tab.n; i++) {
                                inserer(&arbre, &tab.points[i]);
                            }

                            indices = (int *)malloc(tab.n * sizeof(int));
                            if (indices != NULL) {

                                /* mesure methode tableau */
                                t_tab = 0.0;
                                for (i = 0; i < NB_REPET; i++) {
                                    p_requete.x      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                    p_requete.y      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                    p_requete.classe = 0;
                                    debut = clock();
                                    trouver_kppv(&tab, &p_requete, k_vals[kv], indices);
                                    fin = clock();
                                    t_tab += (double)(fin - debut) / CLOCKS_PER_SEC;
                                }
                                /* moyenne sur NB_REPET repetitions */
                                total_tab += t_tab / NB_REPET;

                                /* mesure methode arbre k-d */
                                t_arb = 0.0;
                                for (i = 0; i < NB_REPET; i++) {
                                    p_requete.x      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                    p_requete.y      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                    p_requete.classe = 0;
                                    debut = clock();
                                    rechercher_kppv(&arbre, &tab, &p_requete, k_vals[kv], indices);
                                    fin = clock();
                                    t_arb += (double)(fin - debut) / CLOCKS_PER_SEC;
                                }
                                /* moyenne sur NB_REPET repetitions */
                                total_arb += t_arb / NB_REPET;

                                free(indices);
                            }
                            vider_arbre_kd(&arbre);
                        }
                        vider_tab(&tab);
                    }
                }

                /* moyenne sur les NB_FICHIERS fichiers */
                moy_tab = total_tab / NB_FICHIERS;
                moy_arb = total_arb / NB_FICHIERS;

                printf("aleatoire n=%d k=%d tableau=%.6f arbre=%.6f\n",
                       n_vals[ni], k_vals[kv], moy_tab, moy_arb);

                fprintf(csv, "aleatoire,%d,%d,%.6f,%.6f\n",
                        n_vals[ni], k_vals[kv], moy_tab, moy_arb);
            }
        }
    }

    /*  PARTIE 2 : fichiers jeux de donnees */
    printf("\nFICHIERS JEU DE DONNEES \n");

    for (f = 0; f < nb_fichiers_prof; f++) {

        if (init_tab(&tab) == 0) {
            if (chargement_fichier(fichiers_prof[f], &tab) == 0) {

                /* construction de l'arbre */
                init_arbre_kd(&arbre);
                for (i = 0; i < tab.n; i++) {
                    inserer(&arbre, &tab.points[i]);
                }

                for (kv = 0; kv < 4; kv++) {

                    if (k_vals[kv] <= tab.n) {

                        indices = (int *)malloc(tab.n * sizeof(int));
                        if (indices != NULL) {

                            /* mesure methode tableau */
                            t_tab = 0.0;
                            for (i = 0; i < NB_REPET; i++) {
                                p_requete.x      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                p_requete.y      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                p_requete.classe = 0;
                                debut = clock();
                                trouver_kppv(&tab, &p_requete, k_vals[kv], indices);
                                fin = clock();
                                t_tab += (double)(fin - debut) / CLOCKS_PER_SEC;
                            }
                            moy_tab = t_tab / NB_REPET;

                            /* mesure methode arbre k-d */
                            t_arb = 0.0;
                            for (i = 0; i < NB_REPET; i++) {
                                p_requete.x      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                p_requete.y      = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
                                p_requete.classe = 0;
                                debut = clock();
                                rechercher_kppv(&arbre, &tab, &p_requete, k_vals[kv], indices);
                                fin = clock();
                                t_arb += (double)(fin - debut) / CLOCKS_PER_SEC;
                            }
                            moy_arb = t_arb / NB_REPET;

                            printf("%s n=%d k=%d tableau=%.6f arbre=%.6f\n",
                                   fichiers_prof[f], tab.n, k_vals[kv], moy_tab, moy_arb);

                            fprintf(csv, "%s,%d,%d,%.6f,%.6f\n",
                                    fichiers_prof[f], tab.n, k_vals[kv], moy_tab, moy_arb);

                            free(indices);
                        }
                    }
                }

                vider_arbre_kd(&arbre);
            }
            vider_tab(&tab);
        }
    }

    fclose(csv);
    printf("\nresultats sauvegardes dans resultats_mesure.csv\n");
    return 0;
}
