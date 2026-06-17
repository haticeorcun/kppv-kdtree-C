#include <stdio.h>
#include <stdlib.h>
#include "interface.h"
#include "arbre_kd.h"

int main(int argc, char *argv[])
{
    tab_point tab; /* tableau des points charges */
    arbre_kd arbre; /* arbre k-d des points charges */
    char *nom_fichier; /* nom du fichier passe en argument */
    int i;

    /* initialisation du tableau dynamique de points */
    if (init_tab(&tab) == -1) {
        fprintf(stderr, "Erreur : impossible d'initialiser le tableau\n");
        exit(EXIT_FAILURE);
    }
    /* initialisation de l'arbre k-d vide */
    init_arbre_kd(&arbre);
    
    /* chargement d'un fichier de donnees si passe en argument */
    if (argc == 2) {
        nom_fichier = argv[1];
        if (chargement_fichier(nom_fichier, &tab) == -1) {
            fprintf(stderr, "Erreur : impossible de charger %s\n",
                    nom_fichier);
            vider_tab(&tab);
            exit(EXIT_FAILURE);
        }
        
        /* insertion de tous les points dans l'arbre k-d */
        for (i = 0; i < tab.n; i++) {
            inserer(&arbre, &tab.points[i]);
        }
    } else if (argc > 2) {
      /* trop d'arguments : affichage de l'usage correct */
        fprintf(stderr, "Usage : %s [fichier_donnees]\n", argv[0]);
        vider_tab(&tab);
        exit(EXIT_FAILURE);
    }
    
    /* lancement de l'interface graphique */
    lancer_interface(&tab, &arbre);
    
    /* liberation de la memoire avant de quitter */
    vider_arbre_kd(&arbre);
    vider_tab(&tab);

    exit(EXIT_SUCCESS);
}
