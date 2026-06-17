#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"

/* tableau des couleurs associees a chaque classe (indices 1 a 6) */
static MLV_Color couleurs_classes[7];

/* couleurs fixes pour la classe 1 (rouge) et la classe 2 (bleu) */
#define COL_C1  MLV_rgba(230,  30,  30, 255)
#define COL_C2  MLV_rgba( 30,  80, 230, 255)

/* initialise le tableau des couleurs pour chaque classe */
static void init_couleurs(void)
{
    couleurs_classes[0] = MLV_rgba( 80,  80,  80, 255);
    couleurs_classes[1] = COL_C1;                        /* rouge  */
    couleurs_classes[2] = COL_C2;                        /* bleu   */
    couleurs_classes[3] = MLV_rgba( 20, 180,  80, 255);  /* vert   */
    couleurs_classes[4] = MLV_rgba(180,  40, 220, 255);  /* violet */
    couleurs_classes[5] = MLV_rgba( 20, 180, 200, 255);  /* cyan   */
    couleurs_classes[6] = MLV_rgba(200, 120,  20, 255);  /* ocre   */
}


int coords_vers_pixels_x(double x)
{
    return (int)(ZONE_X + (x + 1.0) / 2.0 * ZONE_LARG);
}

int coords_vers_pixels_y(double y)
{
    return (int)(ZONE_Y + (1.0 - y) / 2.0 * ZONE_HAUT);
}

void pixels_vers_coords(int px, int py, double *x, double *y)
{
    *x = ((double)(px - ZONE_X) / (double)ZONE_LARG) * 2.0 - 1.0;
    *y = 1.0 - ((double)(py - ZONE_Y) / (double)ZONE_HAUT) * 2.0;
}

/* retourne 1 si le clic (cx, cy) est dans le rectangle defini */
static int clic_dans_rect(int cx, int cy,
                           int x, int y, int larg, int haut)
{
    return (cx >= x && cx <= x + larg && cy >= y && cy <= y + haut);
}

/* retourne 1 si le clic (cx, cy) est dans la zone d'affichage des points */
static int clic_dans_zone(int cx, int cy)
{
    return (cx >= ZONE_X && cx <= ZONE_X + ZONE_LARG &&
            cy >= ZONE_Y && cy <= ZONE_Y + ZONE_HAUT);
}

/* dessine un point sous forme de croix diagonale (classe 1),
   croix droite (classe 2) ou cercle plein (autres classes) */
void dessiner_point(point *p, int taille)
{
    int px;
    int py;
    MLV_Color col;
    int c;
    int t;

    px = coords_vers_pixels_x(p->x);
    py = coords_vers_pixels_y(p->y);
    c  = p->classe;
    col = (c >= 1 && c <= 6) ? couleurs_classes[c] : couleurs_classes[0];
    t = taille + 2; /* un peu plus grand pour la visibilite */

    if (c == 1) {
        /* croix diagonale epaisse */
        MLV_draw_line(px - t, py - t, px + t, py + t, col);
        MLV_draw_line(px - t + 1, py - t, px + t + 1, py + t, col);
        MLV_draw_line(px + t, py - t, px - t, py + t, col);
        MLV_draw_line(px + t + 1, py - t, px - t + 1, py + t, col);
    } else if (c == 2) {
        /* croix droite epaisse */
        MLV_draw_line(px - t, py, px + t, py, col);
        MLV_draw_line(px - t, py + 1, px + t, py + 1, col);
        MLV_draw_line(px, py - t, px, py + t, col);
        MLV_draw_line(px + 1, py - t, px + 1, py + t, col);
    } else {
        MLV_draw_filled_circle(px, py, taille, col);
    }
}

/* dessine tous les points du tableau tab dans la zone d'affichage */
void dessiner_tous_points(tab_point *tab)
{
    int i;
    for (i = 0; i < tab->n; i++) {
        dessiner_point(&tab->points[i], 5);
    }
}

/* dessine un bouton avec fond uni, bordure et texte centre */
static void dessiner_bouton(int x, int y, int larg, int haut,
                             MLV_Color fond, MLV_Color col_texte,
                             char *texte)
{
    int tw;
    int th;
    MLV_draw_filled_rectangle(x, y, larg, haut, fond);
    MLV_draw_rectangle(x, y, larg, haut, MLV_rgba(80, 80, 80, 255));
    MLV_get_size_of_text(texte, &tw, &th);
    MLV_draw_text(x + (larg - tw) / 2, y + (haut - th) / 2,
                  texte, col_texte);
}

/* dessine le fond de la zone d'affichage avec les axes */
static void dessiner_zone(void)
{
    int cx;
    int cy;
    MLV_draw_filled_rectangle(ZONE_X, ZONE_Y, ZONE_LARG, ZONE_HAUT,
                               MLV_rgba(255, 235, 243, 255));
    MLV_draw_rectangle(ZONE_X, ZONE_Y, ZONE_LARG, ZONE_HAUT,
                        MLV_rgba(180, 100, 130, 255));
    cy = coords_vers_pixels_y(0.0);
    MLV_draw_line(ZONE_X, cy, ZONE_X + ZONE_LARG, cy,
                  MLV_rgba(200, 160, 180, 255));
    cx = coords_vers_pixels_x(0.0);
    MLV_draw_line(cx, ZONE_Y, cx, ZONE_Y + ZONE_HAUT,
                  MLV_rgba(200, 160, 180, 255));
}

/* positions des boutons mode (Creation / K-PPV) en haut a gauche */
#define BARRE_Y      5
#define BTN_CREAT_X  5
#define BTN_KPPV_X   165
#define BTN_MODE_W   155
#define BTN_MODE_H    35

/* dessine le panneau de controle a droite :
   boutons mode, valeur de K, options, actions */
static void dessiner_panneau(etat_interface *etat, int n_points)
{
    int y;
    char buf[64];
    MLV_Color col_creation;
    MLV_Color col_kppv;
    MLV_Color fond_panneau;

    /* fond panneau droit */
    fond_panneau = MLV_rgba(250, 230, 238, 255);
    MLV_draw_filled_rectangle(PANNEAU_X - 5, ZONE_Y,
                               LARGEUR_FENETRE - PANNEAU_X + 5,
                               HAUTEUR_FENETRE,
                               fond_panneau);
    MLV_draw_line(PANNEAU_X - 5, ZONE_Y,
                  PANNEAU_X - 5, HAUTEUR_FENETRE,
                  MLV_rgba(180, 120, 150, 255));

    /*  boutons mode en haut a gauche  */
    col_creation = (etat->mode == MODE_CREATION)
                   ? MLV_rgba(210, 60, 110, 255)
                   : MLV_rgba(200, 180, 190, 255);
    col_kppv = (etat->mode == MODE_KPPV)
               ? MLV_rgba(80, 60, 200, 255)
               : MLV_rgba(190, 180, 210, 255);

    dessiner_bouton(BTN_CREAT_X, BARRE_Y, BTN_MODE_W, BTN_MODE_H,
                    col_creation, MLV_COLOR_WHITE, "Creation");
    dessiner_bouton(BTN_KPPV_X, BARRE_Y, BTN_MODE_W, BTN_MODE_H,
                    col_kppv, MLV_COLOR_WHITE, "Mode K-PPV");

    /*panneau droit */
    y = PANNEAU_Y;

    /* valeur de K */
    MLV_draw_text(PANNEAU_X, y, "Valeur de K :", MLV_rgba(80, 30, 55, 255));
    y += 20;
    sprintf(buf, "K = %d  [cliquer pour changer]", etat->k);
    dessiner_bouton(PANNEAU_X, y, 305, 30,
                    MLV_rgba(235, 210, 225, 255),
                    MLV_rgba(80, 30, 55, 255), buf);
    y += 45;

    /* classe a ajouter (mode creation) */
    if (etat->mode == MODE_CREATION) {
        MLV_draw_text(PANNEAU_X, y, "Classe a ajouter :",
                      MLV_rgba(80, 30, 55, 255));
        y += 20;
        /* bouton - couleur classe 1 */
        dessiner_bouton(PANNEAU_X, y, 60, 30,
                        COL_C1, MLV_COLOR_WHITE, "-");
        /* affichage C = x en couleur de la classe courante */
        sprintf(buf, "C = %d", etat->classe_courante);
        MLV_draw_text(PANNEAU_X + 70, y + 8, buf,
                      couleurs_classes[etat->classe_courante]);
        /* bouton + couleur classe 2 */
        dessiner_bouton(PANNEAU_X + 130, y, 60, 30,
                        COL_C2, MLV_COLOR_WHITE, "+");
        y += 45;
    }

    /* options d'affichage (mode K-PPV) */
    if (etat->mode == MODE_KPPV) {
        MLV_draw_text(PANNEAU_X, y, "Options d'affichage :",
                      MLV_rgba(80, 30, 55, 255));
        y += 22;

        MLV_draw_filled_rectangle(PANNEAU_X, y, 16, 16,
                                   MLV_COLOR_WHITE);
        MLV_draw_rectangle(PANNEAU_X, y, 16, 16,
                           MLV_rgba(100, 50, 80, 255));
        if (etat->afficher_voisinage)
            MLV_draw_filled_rectangle(PANNEAU_X + 2, y + 2, 12, 12,
                                       MLV_rgba(200, 60, 110, 255));
        MLV_draw_text(PANNEAU_X + 22, y, "Voisinage",
                      MLV_rgba(60, 20, 45, 255));
        y += 24;

        MLV_draw_filled_rectangle(PANNEAU_X, y, 16, 16,
                                   MLV_COLOR_WHITE);
        MLV_draw_rectangle(PANNEAU_X, y, 16, 16,
                           MLV_rgba(100, 50, 80, 255));
        if (etat->avec_decision)
            MLV_draw_filled_rectangle(PANNEAU_X + 2, y + 2, 12, 12,
                                       MLV_rgba(200, 60, 110, 255));
        MLV_draw_text(PANNEAU_X + 22, y, "Avec decision",
                      MLV_rgba(60, 20, 45, 255));
        y += 24;

        MLV_draw_filled_rectangle(PANNEAU_X, y, 16, 16,
                                   MLV_COLOR_WHITE);
        MLV_draw_rectangle(PANNEAU_X, y, 16, 16,
                           MLV_rgba(80, 60, 180, 255));
        if (etat->methode == METHODE_TABLEAU)
            MLV_draw_filled_rectangle(PANNEAU_X + 2, y + 2, 12, 12,
                                       MLV_rgba(80, 60, 200, 255));
        MLV_draw_text(PANNEAU_X + 22, y, "Methode : Tableau",
                      MLV_rgba(60, 20, 45, 255));
        y += 24;

        MLV_draw_filled_rectangle(PANNEAU_X, y, 16, 16,
                                   MLV_COLOR_WHITE);
        MLV_draw_rectangle(PANNEAU_X, y, 16, 16,
                           MLV_rgba(80, 60, 180, 255));
        if (etat->methode == METHODE_ARBRE)
            MLV_draw_filled_rectangle(PANNEAU_X + 2, y + 2, 12, 12,
                                       MLV_rgba(80, 60, 200, 255));
        MLV_draw_text(PANNEAU_X + 22, y, "Methode : Arbre k-d",
                      MLV_rgba(60, 20, 45, 255));
        y += 30;
    }

    /* annuler / effacer */
    if (etat->mode == MODE_CREATION) {
        dessiner_bouton(PANNEAU_X, y, 305, 35,
                        MLV_rgba(210, 50, 80, 255), MLV_COLOR_WHITE,
                        "Annuler dernier point");
    } else {
        dessiner_bouton(PANNEAU_X, y, 305, 35,
                        MLV_rgba(210, 50, 80, 255), MLV_COLOR_WHITE,
                        "Effacer point cible");
    }
    y += 50;

    /* charger / sauver (mode creation) */
    if (etat->mode == MODE_CREATION) {
        dessiner_bouton(PANNEAU_X, y, 305, 35,
                        MLV_rgba(80, 110, 210, 255), MLV_COLOR_WHITE,
                        "Charger fichier");
        y += 50;
        dessiner_bouton(PANNEAU_X, y, 305, 35,
                        MLV_rgba(40, 160, 100, 255), MLV_COLOR_WHITE,
                        "Sauvegarder");
        y += 50;
    }

    /* reinitialiser */
    dessiner_bouton(PANNEAU_X, y, 305, 35,
                    MLV_rgba(150, 100, 180, 255), MLV_COLOR_WHITE,
                    "Reinitialiser");
    y += 50;

    /* quitter */
    dessiner_bouton(PANNEAU_X, y, 305, 35,
                    MLV_rgba(70, 35, 55, 255), MLV_COLOR_WHITE,
                    "Quitter");
    y += 50;

    /* compteur points */
    sprintf(buf, "Points : %d", n_points);
    MLV_draw_text(PANNEAU_X, y, buf, MLV_rgba(100, 50, 75, 255));

    /* classe predite */
    if (etat->mode == MODE_KPPV && etat->avec_decision
            && etat->point_cible_actif
            && etat->point_cible.classe > 0) {
        y += 22;
        sprintf(buf, "Classe predite : %d", etat->point_cible.classe);
        MLV_draw_text(PANNEAU_X, y, buf,
                      couleurs_classes[etat->point_cible.classe]);
    }
}

/* redessine toute la fenetre : zone, points, voisins, cercle, panneau */
void dessiner_interface(tab_point *tab, etat_interface *etat)
{
    int i;
    int px;
    int py;
    int rayon_pixels;
    double dist;
    MLV_Color col_voisin;

    MLV_clear_window(MLV_rgba(255, 243, 248, 255));
    dessiner_zone();
    dessiner_tous_points(tab);

    if (etat->mode == MODE_KPPV && etat->point_cible_actif) {

        if (etat->indices_voisins != NULL) {
            col_voisin = MLV_rgba(30, 200, 30, 255);
            for (i = 0; i < etat->k; i++) {
                px = coords_vers_pixels_x(
                    tab->points[etat->indices_voisins[i]].x);
                py = coords_vers_pixels_y(
                    tab->points[etat->indices_voisins[i]].y);
                MLV_draw_circle(px, py,  9, col_voisin);
                MLV_draw_circle(px, py, 11, MLV_rgba(30, 200, 30, 140));
            }
            if (etat->afficher_voisinage) {
                dist = distance_kieme_voisin(tab, &etat->point_cible,
                                              etat->indices_voisins,
                                              etat->k);
                rayon_pixels = (int)(dist * ZONE_LARG / 2.0);
                px = coords_vers_pixels_x(etat->point_cible.x);
                py = coords_vers_pixels_y(etat->point_cible.y);
                MLV_draw_circle(px, py, rayon_pixels,
                                MLV_rgba(150, 40, 100, 200));
            }
        }

        px = coords_vers_pixels_x(etat->point_cible.x);
        py = coords_vers_pixels_y(etat->point_cible.y);
        if (etat->avec_decision && etat->indices_voisins != NULL
                && etat->point_cible.classe > 0) {
            MLV_draw_filled_circle(px, py, 8,
                couleurs_classes[etat->point_cible.classe]);
            MLV_draw_circle(px, py, 8, MLV_rgba(60, 20, 40, 255));
        } else {
            MLV_draw_filled_circle(px, py, 8, MLV_rgba(60, 20, 40, 255));
            MLV_draw_circle(px, py, 8, MLV_COLOR_WHITE);
        }
    }

    dessiner_panneau(etat, tab->n);
    MLV_actualise_window();
}

/* calcule les K-PPV du point cible et met a jour etat->indices_voisins
   utilise la methode tableau ou arbre selon etat->methode */
static void calculer_kppv(tab_point *tab, arbre_kd *arbre,
                           etat_interface *etat)
{
    int classe;
    int ret;

    if (tab->n == 0 || etat->k <= 0) return;

    if (etat->indices_voisins != NULL) {
        free(etat->indices_voisins);
        etat->indices_voisins = NULL;
    }

    etat->indices_voisins = (int *)malloc(tab->n * sizeof(int));
    if (etat->indices_voisins == NULL) {
        fprintf(stderr, "Erreur : allocation indices_voisins\n");
        return;
    }

    if (etat->methode == METHODE_ARBRE && !est_vide_arbre_kd(arbre)) {
        ret = rechercher_kppv(arbre, tab, &etat->point_cible,
                               etat->k, etat->indices_voisins);
    } else {
        ret = trouver_kppv(tab, &etat->point_cible,
                            etat->k, etat->indices_voisins);
    }

    if (ret == -1) {
        free(etat->indices_voisins);
        etat->indices_voisins = NULL;
        return;
    }

    if (etat->avec_decision) {
        classe = classe_majoritaire(tab, etat->indices_voisins, etat->k);
        etat->point_cible.classe = classe;
    }
}

/* lance la boucle principale de l'interface :
   gere les clics, les boutons et rafraichit l'affichage */
void lancer_interface(tab_point *tab, arbre_kd *arbre)
{
    etat_interface etat;
    int cx;
    int cy;
    int y;
    double coord_x;
    double coord_y;
    point p;
    char *texte;
    int nouveau_k;
    int i;
    MLV_Event evt;
    MLV_Keyboard_button touche;
    MLV_Mouse_button bouton_souris;
    MLV_Button_state etat_bouton;

    int y_k_btn;
    int y_classe_btn;
    int y_cb_vois;
    int y_cb_dec;
    int y_cb_tab;
    int y_cb_arb;
    int y_annuler;
    int y_charger;
    int y_sauver;
    int y_reinit;
    int y_quitter;

    init_couleurs();

    etat.mode               = MODE_CREATION;
    etat.k                  = 3;
    etat.afficher_voisinage = 0;
    etat.avec_decision      = 0;
    etat.classe_courante    = 1;
    etat.point_cible_actif  = 0;
    etat.methode            = METHODE_TABLEAU;
    etat.point_cible.x      = 0.0;
    etat.point_cible.y      = 0.0;
    etat.point_cible.classe = 0;
    etat.indices_voisins    = NULL;

    MLV_create_window("K Plus Proches Voisins", "K-PPV",
                      LARGEUR_FENETRE, HAUTEUR_FENETRE);
    dessiner_interface(tab, &etat);

    while (1) {
        evt = MLV_wait_event_or_seconds(
            &touche, NULL, NULL,
            NULL, NULL,
            &cx, &cy, &bouton_souris, &etat_bouton,
            1
        );

        if (evt == MLV_NONE) {
            dessiner_interface(tab, &etat);
            continue;
        }

        if (evt == MLV_KEY && etat_bouton == MLV_PRESSED) {
            if (touche == MLV_KEYBOARD_ESCAPE) break;
        }

        if (evt != MLV_MOUSE_BUTTON || etat_bouton != MLV_PRESSED) {
            continue;
        }

        /* clic sur les boutons mode en haut a gauche */
        if (clic_dans_rect(cx, cy, BTN_CREAT_X, BARRE_Y,
                           BTN_MODE_W, BTN_MODE_H)) {
            etat.mode = MODE_CREATION;
            etat.point_cible_actif = 0;
            if (etat.indices_voisins != NULL) {
                free(etat.indices_voisins);
                etat.indices_voisins = NULL;
            }
        }
        if (clic_dans_rect(cx, cy, BTN_KPPV_X, BARRE_Y,
                           BTN_MODE_W, BTN_MODE_H)) {
            etat.mode = MODE_KPPV;
        }

        /* recalcul des positions des elements du panneau droit */
        y = PANNEAU_Y;

        /* label K */
        y += 20;
        y_k_btn = y;
        y += 45;

        y_classe_btn = -1;
        if (etat.mode == MODE_CREATION) {
            y += 20;
            y_classe_btn = y;
            y += 45;
        }

        y_cb_vois = -1;
        y_cb_dec  = -1;
        y_cb_tab  = -1;
        y_cb_arb  = -1;
        if (etat.mode == MODE_KPPV) {
            y += 22;
            y_cb_vois = y; y += 24;
            y_cb_dec  = y; y += 24;
            y_cb_tab  = y; y += 24;
            y_cb_arb  = y; y += 30;
        }

        y_annuler = y; y += 50;

        y_charger = -1;
        y_sauver  = -1;
        if (etat.mode == MODE_CREATION) {
            y_charger = y; y += 50;
            y_sauver  = y; y += 50;
        }

        y_reinit  = y; y += 50;
        y_quitter = y;

        /* quitter : on sort de la boucle */
        if (clic_dans_rect(cx, cy, PANNEAU_X, y_quitter, 305, 35))
            break;

        /* K : saisie d'une nouvelle valeur via une boite de texte */
        if (clic_dans_rect(cx, cy, PANNEAU_X, y_k_btn, 305, 30)) {
            texte = NULL;
            MLV_wait_input_box(
                PANNEAU_X, y_k_btn + 35, 305, 30,
                MLV_rgba(150, 60, 100, 255),
                MLV_rgba(255, 240, 245, 255),
                MLV_rgba(60, 20, 45, 255),
                "K = ", &texte
            );
            if (texte != NULL) {
                nouveau_k = atoi(texte);
                if (nouveau_k >= 1 && nouveau_k <= tab->n) {
                    etat.k = nouveau_k;
                    if (etat.mode == MODE_KPPV && etat.point_cible_actif)
                        calculer_kppv(tab, arbre, &etat);
                }
            }
        }

        /* boutons - et + pour changer la classe a ajouter */
        if (etat.mode == MODE_CREATION && y_classe_btn >= 0) {
            if (clic_dans_rect(cx, cy, PANNEAU_X, y_classe_btn, 60, 30)) {
                if (etat.classe_courante > 1) etat.classe_courante--;
            }
            if (clic_dans_rect(cx, cy,
                               PANNEAU_X + 130, y_classe_btn, 60, 30)) {
                if (etat.classe_courante < tab->nb_classes)
                    etat.classe_courante++;
            }
        }

        /* cases a cocher : voisinage, decision, methode tableau/arbre */
        if (etat.mode == MODE_KPPV) {
            if (y_cb_vois >= 0 &&
                clic_dans_rect(cx, cy, PANNEAU_X, y_cb_vois, 16, 16))
                etat.afficher_voisinage = 1 - etat.afficher_voisinage;

            if (y_cb_dec >= 0 &&
                clic_dans_rect(cx, cy, PANNEAU_X, y_cb_dec, 16, 16)) {
                etat.avec_decision = 1 - etat.avec_decision;
                if (etat.point_cible_actif)
                    calculer_kppv(tab, arbre, &etat);
            }
            if (y_cb_tab >= 0 &&
                clic_dans_rect(cx, cy, PANNEAU_X, y_cb_tab, 16, 16)) {
                etat.methode = METHODE_TABLEAU;
                if (etat.point_cible_actif)
                    calculer_kppv(tab, arbre, &etat);
            }
            if (y_cb_arb >= 0 &&
                clic_dans_rect(cx, cy, PANNEAU_X, y_cb_arb, 16, 16)) {
                etat.methode = METHODE_ARBRE;
                if (etat.point_cible_actif)
                    calculer_kppv(tab, arbre, &etat);
            }
        }

        /* annuler le dernier point (creation) ou effacer le point cible (kppv) */
        if (clic_dans_rect(cx, cy, PANNEAU_X, y_annuler, 305, 35)) {
            if (etat.mode == MODE_CREATION) {
                supprimer_dernier_point(tab);
            } else {
                etat.point_cible_actif = 0;
                if (etat.indices_voisins != NULL) {
                    free(etat.indices_voisins);
                    etat.indices_voisins = NULL;
                }
            }
        }

        /* charger un fichier de donnees */
        if (etat.mode == MODE_CREATION && y_charger >= 0 &&
            clic_dans_rect(cx, cy, PANNEAU_X, y_charger, 305, 35)) {
            texte = NULL;
            MLV_wait_input_box(
                PANNEAU_X, y_charger + 45, 305, 30,
                MLV_rgba(150, 60, 100, 255),
                MLV_rgba(255, 240, 245, 255),
                MLV_rgba(60, 20, 45, 255),
                "Fichier : ", &texte
            );
            if (texte != NULL && chargement_fichier(texte, tab) == 0) {
                vider_arbre_kd(arbre);
                for (i = 0; i < tab->n; i++)
                    inserer(arbre, &tab->points[i]);
                etat.classe_courante = 1;
                if (etat.k > tab->n) etat.k = tab->n;
            }
        }

        /* sauvegarder les points dans un fichier */
        if (etat.mode == MODE_CREATION && y_sauver >= 0 &&
            clic_dans_rect(cx, cy, PANNEAU_X, y_sauver, 305, 35)) {
            texte = NULL;
            MLV_wait_input_box(
                PANNEAU_X, y_sauver + 45, 305, 30,
                MLV_rgba(150, 60, 100, 255),
                MLV_rgba(255, 240, 245, 255),
                MLV_rgba(60, 20, 45, 255),
                "Fichier : ", &texte
            );
            if (texte != NULL)
                sauvegarde_fichier(texte, tab);
        }

        /* reinitialiser : vide le tableau, l'arbre et l'etat */
        if (clic_dans_rect(cx, cy, PANNEAU_X, y_reinit, 305, 35)) {
            vider_tab(tab);
            init_tab(tab);
            vider_arbre_kd(arbre);
            etat.point_cible_actif = 0;
            if (etat.indices_voisins != NULL) {
                free(etat.indices_voisins);
                etat.indices_voisins = NULL;
            }
        }

        /* clic dans la zone d'affichage : ajouter un point ou chercher les K-PPV */
        if (clic_dans_zone(cx, cy)) {
            pixels_vers_coords(cx, cy, &coord_x, &coord_y);
            if (etat.mode == MODE_CREATION) {
                p.x = coord_x;
                p.y = coord_y;
                p.classe = etat.classe_courante;
                ajouter_point(tab, p);
                inserer(arbre, &tab->points[tab->n - 1]);
            } else {
                if (!etat.point_cible_actif) {
                    etat.point_cible.x = coord_x;
                    etat.point_cible.y = coord_y;
                    etat.point_cible.classe = 0;
                    etat.point_cible_actif = 1;
                    if (tab->n > 0)
                        calculer_kppv(tab, arbre, &etat);
                }
            }
        }

        dessiner_interface(tab, &etat);
    }

    if (etat.indices_voisins != NULL) {
        free(etat.indices_voisins);
        etat.indices_voisins = NULL;
    }

    MLV_free_window();
}
