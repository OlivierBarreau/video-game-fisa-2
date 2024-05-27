#include "asteroid.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h>
#include "tool_box.h"

#define PI 3.14159265358979323846

double random_double(double min, double max)
{
    return min + (double)rand() / RAND_MAX * (max - min);
}

/*Création d'un astéroide
    Renvoie le pointeur de l'astéroide*/
Asteroid *create_asteroid(char *png, int taille, int dommage, Mouvement *mouv, int texture_id, int life_point)
{
    Asteroid *asteroid = calloc(1, sizeof(Asteroid));
    asteroid->png = png;
    asteroid->taille = taille;
    asteroid->dommage = dommage;
    asteroid->mouv = mouv;
    asteroid->texture_id = texture_id;
    asteroid->life_point = life_point;
    asteroid->show_lifebar = false;
    asteroid->lifebar_time_alive = 0;

    // vitesse du x et y
    asteroid->mouv->speedX = asteroid->mouv->vitesse * cos(asteroid->mouv->direction);
    asteroid->mouv->speedY = asteroid->mouv->vitesse * sin(asteroid->mouv->direction);

    return asteroid;
}

/*Supprimer l'astéroide
    Renvoie NULL*/
Asteroid *delete_asteroid(Asteroid *asteroid)
{
    if (asteroid)
    {
        if (asteroid->mouv)
            delete_mouvement(asteroid->mouv);
        free(asteroid);
    }
    return (Asteroid *)NULL;
}

/*Insère n astéroides dans une liste donnée (même une liste vide)*/
Liste insert_n_asteroid_rand(Liste liste, int nb_asteroid, char **png, double *x_intervalle,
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
    int life_point = 0;

    // Déterminer la direction de l'astéroide en fonction de sa postion
    double direction_inter[2] = {0, 0};
    if (is_inside_w)
    {
        direction_inter[0] = 0;
        direction_inter[1] = 2 * PI;
    }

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

            double *dir = definition_direction(x, y, safezone_inter_x, safezone_inter_y);
            direction_inter[0] = dir[0];
            direction_inter[1] = dir[1];
            free(dir);
        }
        direction = random_double(direction_inter[0], direction_inter[1]);
        char *aste_png;

        int ast_id = rand() % 5;
        switch (ast_id)
        {
        case 0:
            dommage = 20;
            taille_aste = 20;
            life_point = 2;
            break;

        case 1:
            dommage = 40;
            taille_aste = 30;
            life_point = 4;
            break;

        case 2:
            dommage = 60;
            taille_aste = 40;
            life_point = 6;
            break;

        case 3:
            dommage = 80;
            taille_aste = 50;
            life_point = 8;
            break;
        case 4:
            dommage = 100;
            taille_aste = 60;
            life_point = 10;
            break;
        }
        aste_png = png[ast_id];

        // Asteroid déplacement
        Mouvement *de = create_a_mouvement(x, y, direction, vitesse, vitesse_rot, 0);
        Asteroid *aste = create_asteroid(aste_png, taille_aste, dommage, de, ast_id, life_point);
        if (de && aste)
        {
            liste = insert_liste(aste, liste);
        }
        else
        {
            if (de)
                delete_mouvement(de);
            if (aste)
                delete_asteroid(aste);
        }
    }

    if (liste)
        return liste_head(liste);
    return liste;
}

/*Création d'une liste d'astéroide*/
Liste create_asteroid_liste(int nb_asteroid, char **png, Vaisseau *vaisseau,
                            int long_fenetre, int haut_fenetre, double *vit_rot_inter,
                            int *vitesse_inter)
{
    Liste liste = (Case *)NULL;

    double x_intervalle[] = {0, long_fenetre};
    double y_intervalle[] = {0, haut_fenetre};
    double space_btw_env = 100;
    double safezone_inter_x[] = {vaisseau->mouv->posX - vaisseau->taille - space_btw_env, vaisseau->mouv->posX + vaisseau->taille + space_btw_env};
    double safezone_inter_y[] = {vaisseau->mouv->posY - vaisseau->taille - space_btw_env, vaisseau->mouv->posY + vaisseau->taille + space_btw_env};

    bool is_inside_w = true;

    liste = insert_n_asteroid_rand(liste, nb_asteroid, png, x_intervalle, y_intervalle,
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
        delete_liste_case(liste);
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
        return delete_liste_case(liste);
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
        liste = delete_liste(liste);
        if (liste == NULL)
        {
            return (Liste)NULL;
        }
    }
    return liste;
}

/*Met à jour la position de l'astéroide*/
void asteroid_update(Asteroid *asteroid, Liste liste)
{
    if (asteroid)
    {
        if (asteroid->show_lifebar)
        {
            asteroid->lifebar_time_alive += DELTATIME;
        }
        if (asteroid->lifebar_time_alive > LIFEBAR_LIFETIME)
        {
            asteroid->show_lifebar = false;
            asteroid->lifebar_time_alive = 0;
        }

        update_mouvement(asteroid->mouv, liste);
    }
}

/*Met à jour la position des astéroides de la liste*/
Liste asteroid_liste_update(Liste liste, int nb_asteroid, char **png, int long_fenetre,
                            int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau)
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
            asteroid_update((Asteroid *)liste->object, liste);
            head = check_existance(liste, vaisseau);
            liste = next;
        }

        if (head)
        {
            head = asteroid_fill_liste(head, nb_asteroid, png, long_fenetre, haut_fenetre,
                                       vit_rot_inter, vitesse_inter, vaisseau);
            return head;
        }
    }
    return liste;
}

Liste check_existance(Liste liste, Vaisseau *vaisseau)
{
    if (liste)
    {
        Liste head;
        Asteroid *ast = liste->object;
        double deltaX = ast->mouv->posX;
        double deltaY = ast->mouv->posY;
        if (ast->life_point <= 0)
        {
            head = asteroid_destroy(liste);
            return head;
        }

        if (deltaX < vaisseau->mouv->posX - 1000 || deltaX > vaisseau->mouv->posX + 1000 || deltaY > vaisseau->mouv->posY + 1000 || deltaY < vaisseau->mouv->posY - 1000)
        {
            printf("destruction reelle\n");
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
Liste asteroid_fill_liste(Liste head, int nb_asteroid, char **png, int long_fenetre,
                          int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau)
{
    int l_length = liste_length(head);
    Liste head_tmp = NULL;

    if (l_length < nb_asteroid)
    {
        int delta = nb_asteroid - l_length;

        double x_intervalle[] = {-50 + vaisseau->mouv->posX - long_fenetre / 2, vaisseau->mouv->posX + long_fenetre / 2 + 50};
        double y_intervalle[] = {-50 + vaisseau->mouv->posY - haut_fenetre / 2, vaisseau->mouv->posY + haut_fenetre / 2 + 50};

        double safezone_inter_x[] = {vaisseau->mouv->posX - long_fenetre / 2, vaisseau->mouv->posX + long_fenetre / 2};
        double safezone_inter_y[] = {vaisseau->mouv->posY - haut_fenetre / 2, vaisseau->mouv->posY + haut_fenetre / 2};
        bool is_inside_w = false;

        printf("x_intervalle %f %f\n", x_intervalle[0], x_intervalle[1]);
        printf("y_intervalle %f %f\n", y_intervalle[0], y_intervalle[1]);

        head = insert_n_asteroid_rand(head, delta, png, x_intervalle, y_intervalle,
                                      safezone_inter_x, safezone_inter_y, vit_rot_inter, vitesse_inter,
                                      is_inside_w);
    }

    if (head_tmp)
    {
        return head_tmp;
    }

    return head;
}

/*  Renvoie un tableau avec un intervalle d'angle en fonction de la position de l'objet
    double x : abscisse de l'objet,
    double y : ordonné de l'objet,
    double *safezone_inter_x :Tableau qui contient les bornes inférieur et supérieur de la zone safe en x,
    double *safezone_inter_y :Tableau qui contient les bornes inférieur et supérieur de la zone safe en y

*/
double *definition_direction(double x, double y, double *safezone_inter_x, double *safezone_inter_y)
{
    double *direction = calloc(2, sizeof(double));
    double point_1[2];
    double point_2[2];
    // partie 1
    if (x < safezone_inter_x[0] && y > safezone_inter_y[1])
    {
        // Points
        point_1[0] = safezone_inter_x[0];
        point_1[1] = safezone_inter_y[0];
        point_2[0] = safezone_inter_x[1];
        point_2[1] = safezone_inter_y[1];
        double vect_ortho[] = {1, 0};
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 1);
    }
    // partie 2
    if (x < safezone_inter_x[0] && y > safezone_inter_y[0] && y < safezone_inter_y[1])
    {
        // Points
        point_1[0] = safezone_inter_x[0];
        point_1[1] = safezone_inter_y[0];
        point_2[0] = safezone_inter_x[0];
        point_2[1] = safezone_inter_y[1];
        double vect_ortho[] = {0, -1};
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 2);
    }
    // partie 3
    if (x < safezone_inter_x[0] && y < safezone_inter_y[0])
    {
        // Points
        point_1[0] = safezone_inter_x[1];
        point_1[1] = safezone_inter_y[0];
        point_2[0] = safezone_inter_x[0];
        point_2[1] = safezone_inter_y[1];
        double vect_ortho[] = {0, -1};
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 3);
    }
    // partie 4
    if (x > safezone_inter_x[0] && x < safezone_inter_x[1] && y < safezone_inter_y[0])
    {
        // Points
        point_1[0] = safezone_inter_x[1];
        point_1[1] = safezone_inter_y[0];
        point_2[0] = safezone_inter_x[0];
        point_2[1] = safezone_inter_y[0];
        double vect_ortho[] = {-1, 0};

        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 4);
        direction[0] = -direction[0];
        direction[1] = -direction[1];
    }
    // partie 5
    if (x > safezone_inter_x[1] && y < safezone_inter_y[0])
    {
        // Points
        point_1[0] = safezone_inter_x[1];
        point_1[1] = safezone_inter_y[1];
        point_2[0] = safezone_inter_x[0];
        point_2[1] = safezone_inter_y[0];
        double vect_ortho[] = {-1, 0};
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 5);
    }
    // partie 6
    if (x > safezone_inter_x[1] && y > safezone_inter_y[0] && y < safezone_inter_y[1])
    {
        // Points
        point_1[0] = safezone_inter_x[1];
        point_1[1] = safezone_inter_y[1];
        point_2[0] = safezone_inter_x[1];
        point_2[1] = safezone_inter_y[0];
        double vect_ortho[] = {0, 1};
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 6);
    }
    // partie 7
    if (x > safezone_inter_x[1] && y > safezone_inter_y[1])
    {
        // Points
        point_1[0] = 0;
        point_1[1] = safezone_inter_y[1];
        point_2[0] = safezone_inter_x[1];
        point_2[1] = 0;
        double vect_ortho[] = {0, 1};
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 7);
    }
    // partie 8
    if (x > safezone_inter_x[0] && x < safezone_inter_x[1] && y > safezone_inter_y[1])
    {
        point_1[0] = safezone_inter_x[0];
        point_1[1] = safezone_inter_y[1];
        point_2[0] = safezone_inter_x[1];
        point_2[1] = safezone_inter_y[1];
        double vect_ortho[] = {1, 0};
        // direction[0] = -PI / 2;
        // direction[1] = -PI / 2;
        find_angle_dot_prod(x, y, point_1, point_2, vect_ortho, direction, 8);
        direction[0] = -direction[0];
        direction[1] = -direction[1];
    }
    return direction;
}

/*  Trouve l'angle entre deux vecteurs
    Trouve l'angle entre les deux vecteurs construits avec la position de l'objet et les deux points fournis
    en utilisant le produit scalaire
    double x : abscisse de l'objet,
    double y : ordonné de l'objet,
    double *point_1 : Tableau représentant la première extrémité de la zone safe (x, y),
    double *point_2 : Tableau représentant la deuxième extrémité de la zone safe (x, y),
    vect_ortho : Tableau représentant un des vecteurs orthonormés formant un plan,
    direction : tableau de taille 2 à remplir,
    int part : identifiant de la partie dans laquelle se trouve l'objet qui nous permettra d'appliquer une
    correction
*/
void find_angle_dot_prod(double x, double y, double *point_1, double *point_2, double *vect_ortho,
                         double *direction, int part)
{
    // Vecteurs
    double vect_a[] = {point_1[0] - x, point_1[1] - y};
    double vect_b[] = {point_2[0] - x, point_2[1] - y};

    // Normes
    double norme_v_a = sqrt(pow(vect_a[0], 2) + pow(vect_a[1], 2));
    double norme_v_b = sqrt(pow(vect_b[0], 2) + pow(vect_b[1], 2));
    double norme_v_ortho = sqrt(pow(vect_ortho[0], 2) + pow(vect_ortho[1], 2));

    // Normalisation
    double vect_a_norm[] = {vect_a[0] / norme_v_a, vect_a[1] / norme_v_a};
    double vect_b_norm[] = {vect_b[0] / norme_v_b, vect_b[1] / norme_v_b};

    // produit scalaire entre vect_b et vect_ortho
    double prod_sca_b_ortho = (vect_b_norm[0] * vect_ortho[0]) + (vect_b_norm[1] * vect_ortho[1]);
    double angle_b_ortho = acos(prod_sca_b_ortho / (norme_v_b * norme_v_ortho));
    angle_b_ortho = fmin(fmax(angle_b_ortho, -1.0), 1.0);

    // produit scalaire entre vect_a et vect_b
    double prod_sca_a_b = (vect_a_norm[0] * vect_b_norm[0]) + (vect_a_norm[1] * vect_b_norm[1]);
    // S'assurer que le produit scalaire est entre [-1, 1]
    prod_sca_a_b = fmin(fmax(prod_sca_a_b, -1.0), 1.0);

    double angle_a_b = acos(prod_sca_a_b / (norme_v_a * norme_v_b));
    double correction;

    switch (part)
    {
    case 1:
        correction = 0;
        break;
    case 2:
        correction = -PI / 2;
        break;
    case 3:
        correction = -PI / 2;
        break;
    case 4:
        correction = -PI;
        break;
    case 5:
        correction = -PI;
        break;
    case 6:
        correction = PI / 2;
        break;
    case 7:
        correction = PI / 2;
        break;
    case 8:
        correction = 0;
        break;
    }

    direction[0] = angle_b_ortho + correction;
    direction[1] = direction[0] + angle_a_b;
}