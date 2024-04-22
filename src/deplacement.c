#include "deplacement.h"
#include <stdlib.h>
#include <math.h>

/*Effectuer une rotation d'un angle donné*/
void rotate(Deplacement *mouv, double angle)
{
    double x = mouv->posX;
    double y = mouv->posY;

    mouv->posX = cos(angle) * x - sin(angle) * y;
    mouv->posY = sin(angle) * x + cos(angle) * y;
}

Deplacement *create_deplacement()
{
    // Asteroid déplacement
    Deplacement *de = calloc(1, sizeof(Deplacement));
    de->posX = 0;
    de->posY = 0;
    de->direction = 0;
    de->vitesse = 0;
    de->angle = 0;
    de->vitesse_rotation = 0;
    return de;
}

Deplacement *create_a_deplacement(double posX, double posY, double direction, double vitesse, double vitesse_rotation, double angle)
{
    // Asteroid déplacement
    Deplacement *de = calloc(1, sizeof(Deplacement));
    de->posX = posX;
    de->posY = posY;
    de->direction = direction;
    de->vitesse = vitesse;
    de->vitesse_rotation = vitesse_rotation;
    de->angle = angle;
    return de;
}

Deplacement *deplacement_delete(Deplacement *mouv)
{
    if (mouv)
    {
        mouv->posX = 0;
        mouv->posY = 0;
        mouv->direction = 0;
        mouv->vitesse = 0;
        mouv->angle = 0;
        free(mouv);
    }
    return (Deplacement *)NULL;
}

void deplacement_update(Deplacement *mouv)
{
    double temps = 0.5; // secondes
    if (mouv)
    {
        mouv->posX += mouv->vitesse * temps * cos(mouv->direction) / 6;
        mouv->posY += mouv->vitesse * temps * sin(mouv->direction) / 6;
        mouv->angle += mouv->vitesse_rotation;
    }
}
