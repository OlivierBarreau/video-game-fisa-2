#include "asteroid.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h>

#define PI 3.14159265358979323846

double random_double(double min, double max)
{
    return min + (double)rand() / RAND_MAX * (max - min);
}

/*Création d'un astéroide
    Renvoie le pointeur de l'astéroide*/
Asteroid *create_asteroid(char *png, int texture_id, int taille, int dommage, Deplacement *mouv)
{
    Asteroid *asteroid = calloc(1, sizeof(Asteroid));
    asteroid->png = png;
    asteroid->texture_id = texture_id;
    asteroid->taille = taille;
    asteroid->dommage = dommage;
    asteroid->mouv = mouv;
    return asteroid;
}

/*Supprimer l'astéroide
    Renvoie NULL*/
Asteroid *delete_asteroid(Asteroid *asteroid)
{
    if (asteroid)
    {
        if (asteroid->mouv)
            deplacement_delete(asteroid->mouv);
        free(asteroid);
    }
    return (Asteroid *)NULL;
}

/*Insère n astéroides dans une liste donnée (même une liste vide)*/
Liste insert_n_asteroid_rand(Liste liste, int nb_asteroid, int nb_texture, char **png, double *x_intervalle,
                             double *y_intervalle, double *safezone_inter_x, double *safezone_inter_y,
                             double *vit_rot_inter, int *vitesse_inter, bool is_inside_w)
{
    int borne_inf_x = x_intervalle[0];
    int borne_sup_x = x_intervalle[1];

    int borne_inf_y = y_intervalle[0];
    int borne_sup_y = y_intervalle[1];

    double vitesse_rot = 0;
    int dommage = 0;
    double direction = 0;
    int taille_aste = 0;
    double vitesse = 0;

    // Déterminer la direction de l'astéroide en fonction de sa postion
    double direction_inter[2] = {0, 0};
    if (is_inside_w)
    {
        direction_inter[0] = 0;
        direction_inter[1] = 2 * PI;
    }

    srand(time(NULL));
    for (int i = 0; i < nb_asteroid; i++)
    {
        double x = random_double(borne_inf_x, borne_sup_x);
        double y;
        if (x < safezone_inter_x[0] || x > safezone_inter_x[1])
        {
            y = random_double(borne_inf_y, borne_sup_y);
        }
        else if (x > safezone_inter_x[0] && x < safezone_inter_x[1])
        {
            double borne_inf_p1;
            double borne_sup_p1;
            if (borne_inf_y < safezone_inter_y[0])
            {
                borne_inf_p1 = borne_inf_y;
                borne_sup_p1 = safezone_inter_y[0];
            }
            else
            {
                borne_inf_p1 = safezone_inter_y[0];
                borne_sup_p1 = borne_inf_y;
            }

            double borne_inf_p2;
            double borne_sup_p2;
            if (safezone_inter_y[1] < borne_sup_y)
            {
                borne_inf_p2 = safezone_inter_y[1];
                borne_sup_p2 = borne_sup_y;
            }
            else
            {
                borne_inf_p2 = borne_sup_y;
                borne_sup_p2 = safezone_inter_y[1];
            }

            double y_part_1 = random_double(borne_inf_p1, borne_sup_p1);
            double y_part_2 = random_double(borne_inf_p2, borne_sup_p2);
            y = (rand() % 2) ? y_part_1 : y_part_2;
        }

        vitesse_rot = random_double(vit_rot_inter[0], vit_rot_inter[1]);
        vitesse = random_double(vitesse_inter[0], vitesse_inter[1]);
        if (!is_inside_w)
        {
            printf("Outside");
            double *dir = definition_direction(x, y, x_intervalle[1], y_intervalle[1]);
            direction_inter[0] = dir[0];
            direction_inter[1] = dir[1];
            free(dir);
        }
        direction = random_double(direction_inter[0], direction_inter[1]);

        char *aste_png;

        switch (rand() % 4)
        {
        case 0:
            dommage = 25;
            taille_aste = 20;
            aste_png = png[0];
            break;

        case 1:
            dommage = 50;
            taille_aste = 30;
            aste_png = png[1];
            break;

        case 2:
            dommage = 75;
            taille_aste = 40;
            aste_png = png[3];
            break;

        case 3:
            dommage = 100;
            taille_aste = 50;
            aste_png = png[5];
            break;
        }
        int texture_id = rand() % nb_texture;

        // Asteroid déplacement
        Deplacement *de = create_a_deplacement(x, y, direction, vitesse, vitesse_rot, 0);
        Asteroid *aste = create_asteroid(aste_png, texture_id, taille_aste, dommage, de);
        if (de && aste)
        {
            liste = liste_insert(aste, liste);
        }
        else
        {
            if (de)
                deplacement_delete(de);
            if (aste)
                delete_asteroid(aste);
        }
    }

    if (liste)
        return liste_head(liste);
    return liste;
}

/*Création d'une liste d'astéroide*/
Liste create_asteroid_liste(int nb_asteroid, int nb_texture, char **png, Vaisseau *vaisseau,
                            int long_fenetre, int haut_fenetre, double *vit_rot_inter,
                            int *vitesse_inter)
{
    Liste liste = (Case *)NULL;

    double x_intervalle[] = {0, long_fenetre};
    double y_intervalle[] = {0, haut_fenetre};
    double safezone_inter_x[] = {vaisseau->mouv->posX - vaisseau->taille, vaisseau->mouv->posX + vaisseau->taille};
    double safezone_inter_y[] = {vaisseau->mouv->posY - vaisseau->taille, vaisseau->mouv->posY + vaisseau->taille};

    bool is_inside_w = true;

    liste = insert_n_asteroid_rand(liste, nb_asteroid, nb_texture, png, x_intervalle, y_intervalle,
                                   safezone_inter_x, safezone_inter_y, vit_rot_inter, vitesse_inter, is_inside_w);

    return liste_head(liste);
}

/* Supprime une astéroide de la liste
 * Désallocation de l'astéroide
 * Désallocation de la case contenant l'astéroide
 * Mise à jour de la table
 */
Liste asteroid_destroy(Liste liste)
{
    if (liste)
    {
        Liste previous = liste->previous;
        Liste next = liste->next;

        if (previous)
            previous->next = next;
        if (next)
            next->previous = previous;
        delete_asteroid((Asteroid *)liste->object);
        liste_delete_case(liste);
        // Return head of list
        if (previous)
        {
            return liste_head(previous);
        }
        else if (next)
        {
            return liste_head(next);
        }
        else
        {
            return (Liste)NULL;
        }
    }
    return liste;
}

/*Supprime l'astéroide stocké dans la case de la liste
    Renvoie le suivant à supprimer*/
Liste asteroid_l_del_next(Liste liste)
{
    if (liste)
    {
        delete_asteroid(get_liste_object(liste));
        return liste_delete_case(liste);
    }
    return liste;
}

Liste asteroid_liste_delete(Liste liste)
{
    if (liste)
    {
        liste = liste_head(liste);

        while (liste)
        {
            liste = asteroid_l_del_next(liste);
        }
        return liste;
    }
    return liste;
}
/*Different method of deletion*/
Liste asteroid_liste_delete_2(Liste liste)
{
    if (liste)
    {
        liste = liste_head(liste);

        while (liste)
        {
            delete_asteroid(get_liste_object(liste));
            liste = liste_next(liste);
        }
        liste = liste_delete(liste);
        if (liste == NULL)
        {
            return (Liste)NULL;
        }
    }
    return liste;
}

/*Met à jour la position de l'astéroide*/
void asteroid_update(Asteroid *asteroid)
{
    if (asteroid)
    {
        deplacement_update(asteroid->mouv);
    }
}

/*Met à jour la position des astéroides de la liste*/
Liste asteroid_liste_update(Liste liste, int nb_asteroid, int nb_texture, char **png, int long_fenetre,
                            int haut_fenetre, double *vit_rot_inter, int *vitesse_inter)
{
    if (liste)
    {
        Liste head;
        if (liste)
        {
            liste = liste_head(liste);
        }
        while (liste)
        {
            Liste next = liste->next;
            asteroid_update((Asteroid *)liste->object);
            head = check_existance(liste);

            liste = next;
        }

        if (head)
        {

            head = asteroid_fill_liste(head, nb_asteroid, nb_texture, png, long_fenetre, haut_fenetre,
                                       vit_rot_inter, vitesse_inter);
            return head;
        }
    }
    return liste;
}

Liste check_existance(Liste liste)
{
    if (liste)
    {
        Liste head;
        Asteroid *ast = liste->object;
        double deltaX = /*fabs(*/ ast->mouv->posX /*)*/;
        double deltaY = /*fabs(*/ ast->mouv->posY /*)*/;
        if (deltaX < -50 || deltaX > 1350 || deltaY > 700 || deltaY < -50)
        {
            head = asteroid_destroy(liste);
            return head;
        }
        head = liste_head(liste);
        return head;
    }
    return liste;
}

/*Remplissage de la liste d'astéroides au cours du jeu si besoin
 * Renvoie la tête de la liste
 */
Liste asteroid_fill_liste(Liste head, int nb_asteroid, int nb_texture, char **png, int long_fenetre,
                          int haut_fenetre, double *vit_rot_inter, int *vitesse_inter)
{
    int l_length = liste_length(head);
    // printf("taille liste : %d ; nb_asteroid :%d\n", l_length, nb_asteroid);
    Liste head_tmp = NULL;

    if (l_length < nb_asteroid)
    {
        int delta = nb_asteroid - l_length;

        double x_intervalle[] = {-50, long_fenetre + 50};
        double y_intervalle[] = {-50, haut_fenetre + 50};

        double safezone_inter_x[] = {0, long_fenetre};
        double safezone_inter_y[] = {0, haut_fenetre};
        bool is_inside_w = false;

        head = insert_n_asteroid_rand(head, delta, nb_texture, png, x_intervalle, y_intervalle,
                                      safezone_inter_x, safezone_inter_y, vit_rot_inter, vitesse_inter,
                                      is_inside_w);
    }

    if (head_tmp)
        return head_tmp;

    return head;
}

double *definition_direction(double x, double y, int long_fenetre, int haut_fenetre)
{
    double *direction = calloc(2, sizeof(double));
    double point_1[2];
    double point_2[2];
    if (x < 0 && y < haut_fenetre)
    {
        point_1[0] = 0;
        point_1[1] = 0;
        point_2[0] = 0;
        point_2[1] = haut_fenetre;
        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {0, -1};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho - PI / 2;
        direction[1] = angle_b_ortho + angle_a_b;
    }
    if (x < 0 && y > haut_fenetre)
    {
        point_1[0] = 0;
        point_1[1] = 0;
        point_2[0] = long_fenetre;
        point_2[1] = haut_fenetre;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {1, 0};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho;
        direction[1] = angle_b_ortho + angle_a_b;
    }
    if (x < 0 && y < 0)
    {
        point_1[0] = long_fenetre;
        point_1[1] = 0;
        point_2[0] = 0;
        point_2[1] = haut_fenetre;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {0, -1};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho - PI / 2;
        direction[1] = angle_b_ortho + angle_a_b;
    }

    if (x > 0 && x < long_fenetre && y < 0)
    {
        point_1[0] = long_fenetre;
        point_1[1] = 0;
        point_2[0] = 0;
        point_2[1] = 0;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {-1, 0};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho - PI;
        direction[1] = angle_b_ortho + angle_a_b;
    }
    if (x > long_fenetre && y < 0)
    {

        point_1[0] = long_fenetre;
        point_1[1] = haut_fenetre;
        point_2[0] = 0;
        point_2[1] = 0;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {-1, 0};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho - PI;
        direction[1] = angle_b_ortho + angle_a_b;
    }
    if (x > long_fenetre && y < haut_fenetre && y < 0)
    {
        point_1[0] = long_fenetre;
        point_1[1] = 0;
        point_2[0] = long_fenetre;
        point_2[1] = haut_fenetre;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {0, -1};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = -angle_b_ortho;
        direction[1] = angle_b_ortho - angle_a_b;
    }
    if (x > long_fenetre && y > haut_fenetre)
    {

        point_1[0] = 0;
        point_1[1] = haut_fenetre;
        point_2[0] = long_fenetre;
        point_2[1] = 0;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {0, 1};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho + PI / 2;
        direction[1] = angle_b_ortho + angle_a_b;
    }
    if (x > 0 && x < long_fenetre && y > haut_fenetre)
    {
        point_1[0] = 0;
        point_1[1] = haut_fenetre;
        point_2[0] = long_fenetre;
        point_2[1] = haut_fenetre;

        double vecteur_a[] = {point_1[0] - x, point_1[1] - y};
        double vecteur_b[] = {point_2[0] - x, point_2[1] - y};
        double vecteur_ortho[] = {1, 0};

        double norme_v_a = sqrt(pow(vecteur_a[0], 2) + pow(vecteur_a[1], 2));
        double norme_v_b = sqrt(pow(vecteur_b[0], 2) + pow(vecteur_b[1], 2));
        double norme_v_ortho = sqrt(pow(vecteur_ortho[0], 2) + pow(vecteur_ortho[1], 2));
        // produit scalaire entre vecteur_b et vecteur_ortho
        double prod_sca_b_ortho = (vecteur_b[0] * vecteur_ortho[0]) + (vecteur_b[1] * vecteur_ortho[1]);
        double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
        // produit scalaire entre vecteur_a et vecteur_b
        double prod_sca_a_b = (vecteur_a[0] * vecteur_b[0]) + (vecteur_a[1] * vecteur_b[1]);
        double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
        direction[0] = angle_b_ortho;
        direction[1] = angle_b_ortho + angle_a_b;
    }
    return direction;
}
