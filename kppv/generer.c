
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*  Genere un double aleatoire entre -1 et 1  */
static double aleatoire() {
  
    return ((double)rand() / (double)RAND_MAX) * 2.0 - 1.0;
}


/* genere un fichier de jeu de donnees aleatoires selon les parametres
   donnes en argument*/
int main(int argc, char *argv[]) {
  
    FILE *f;
    int nb_points;
    int nb_classes;
    int i;
    int classe;
    double x;
    double y;
    char *nom_fichier;

    if (argc != 4) {
        fprintf(stderr, "Usage : %s nom_fichier nb_points nb_classes\n",
                argv[0]);
        fprintf(stderr, "Exemple : %s test.txt 1000 3\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    nom_fichier = argv[1];
    nb_points   = atoi(argv[2]);
    nb_classes  = atoi(argv[3]);

    if (nb_points <= 0) {
        fprintf(stderr, "Erreur : nb_points doit etre > 0\n");
        exit(EXIT_FAILURE);
    }
    if (nb_classes <= 0) {
        fprintf(stderr, "Erreur : nb_classes doit etre > 0\n");
        exit(EXIT_FAILURE);
    }

    f = fopen(nom_fichier, "w");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible de creer %s\n", nom_fichier);
        exit(EXIT_FAILURE);
    }

    /* initialisation du generateur aleatoire */
    srand((unsigned int)time(NULL));

    /* premiere ligne : nb_points dimension nb_classes */
    fprintf(f, "%d 2 %d\n", nb_points, nb_classes);

    /* generation des points */
    for (i = 0; i < nb_points; i++) {
        classe = (rand() % nb_classes) + 1; /* entre 1 et nb_classes */
        x = aleatoire();
        y = aleatoire();
        fprintf(f, "%d %f %f\n", classe, x, y);
    }

    fclose(f);
    printf("Fichier '%s' genere : %d points, %d classes\n",
           nom_fichier, nb_points, nb_classes);

    return 0;
}
