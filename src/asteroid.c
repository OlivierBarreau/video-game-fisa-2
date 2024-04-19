#include "asteroid.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdio.h> // à enlever :  que pour les printf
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

/*Création d'une liste d'astéroide*/
Liste create_asteroid_liste(int nb_texture, char **png, int taille, Position *vaisseau, int long_fenetre, int haut_fenetre)
{
    Liste liste = (Case *)NULL;

    int x_before_v = 0;
    int y_upside_v = 0;

    int x_after_v = 0;
    int y_below_v = 0;

    int x = 0;
    int y = 0;
    int angle_rand = 1;

    int dommage = 0;
    double direction = 0.0;
    int taille_aste = 0;
    double vitesse = 0.0;

    srand(time(NULL));

    for (int i = 0; i < taille; i++)
    {
        x_before_v = random_double(1, vaisseau->posX - 10);
        y_upside_v = random_double(1, vaisseau->posY - 10);

        x_after_v = random_double(vaisseau->posX + 10, long_fenetre);
        y_below_v = random_double(vaisseau->posY + 10, haut_fenetre);

        x = (rand() % 2) ? x_before_v : x_after_v;
        y = (rand() % 2) ? y_upside_v : y_below_v;

        angle_rand = random_double(PI / 5, PI / 2);
        vitesse = random_double(30, 50);
        direction = random_double(0, 2 * PI);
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
        Deplacement *de = create_a_deplacement(direction, vitesse, angle_rand, 0, position_create(x, y));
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
Liste asteroid_liste_update(Liste liste)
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
            return head;
    }
    return liste;
}

Liste check_existance(Liste liste)
{
    if (liste)
    {
        Liste head;
        Asteroid *ast = liste->object;
        double deltaX = fabs(ast->mouv->pos->posX);
        double deltaY = fabs(ast->mouv->pos->posY);
        if (deltaX > 1500 || deltaY > 1500)
        {
            head = asteroid_destroy(liste);
            return head;
        }
        head = liste_head(liste);
        return head;
    }
    return liste;
}