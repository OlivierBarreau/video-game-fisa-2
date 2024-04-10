#include "asteroid.h"
#include <stdlib.h>
#include <time.h>
#define PI 3.14159265358979323846

Asteroid *create_asteroid(char *png, int taille, int dommage, Deplacement *mouv)
{
    Asteroid *asteroid = calloc(1, sizeof(Asteroid));
    asteroid->png = png;
    asteroid->taille = taille;
    asteroid->dommage = dommage;
    asteroid->mouv = mouv;
    return asteroid;
}

Liste create_asteroid_liste(char *png, int taille, Position *vaisseau, int long_fenetre, int haut_fenetre)
{
    Liste liste = (Case *)NULL;

    int x_before_v = 0;
    int y_upside_v = 0;

    int x_after_v = 0;
    int y_below_v = 0;

    int x = 0;
    int y = 0;
    int angle_rand = 1;

    int dommage = 100;
    srand(time(NULL));
    for (int i = 0; i < taille; i++)
    {
        x_before_v = rand() % (vaisseau->posX - 10 + 1);
        y_upside_v = rand() % (vaisseau->posY - 10 + 1);

        x_after_v = rand() % (long_fenetre - vaisseau->posX + 1) + vaisseau->posX + 10;
        y_below_v = rand() % (haut_fenetre - vaisseau->posY + 1) + vaisseau->posY + 10;

        x = (rand() % 2) ? x_before_v : x_after_v;
        y = (rand() % 2) ? y_upside_v : y_below_v;

        angle_rand = rand() % (4 - 1 / 10 + 1) + 1 / 10;

        // Asteroid déplacement
        Deplacement *de = create_deplacement();
        de->angle_rotation = PI * angle_rand;
        de->pos->posX = x;
        de->pos->posY = y;

        Asteroid *aste = create_asteroid(png, taille, dommage, de);
        liste = liste_insert(aste, liste);
    }
    return liste_head(liste);
}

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

Liste asteroid_destroy(Liste liste)
{
    if (liste)
    {
        Liste next = liste->next;
        delete_asteroid(get_liste_object(liste));
        return next;
    }
    return (Case *)NULL;
}

Liste asteroid_liste_delete(Liste liste)
{
    if (liste)
    {
        liste = liste_head(liste);
    }

    while (liste->next)
    {
        liste = asteroid_destroy(liste);
    }
    return liste;
}