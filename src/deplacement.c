#include "deplacement.h"
#include <math.h>

/*Effectuer une rotation d'un angle donné*/
void rotate(Deplacement *mouv, double angle)
{
    double x = mouv->pos->posX;
    double y = mouv->pos->posY;

    mouv->pos->posX = cos(angle) * x - sin(angle) * y;
    mouv->pos->posY = sin(angle) * x + cos(angle) * y;
}

Deplacement *create_deplacement()
{
    Position *pos = position_create_default();
    // Asteroid déplacement
    Deplacement *de = calloc(1, sizeof(Deplacement));
    de->direction = 0;
    de->vitesse = 0;
    de->angle = 0;
    de->vitesse_rotation = 0;
    de->pos = pos;
    return de;
}

Deplacement *create_a_deplacement(double direction, double vitesse, double vitesse_rotation, double angle, Position *pos)
{
    // Asteroid déplacement
    Deplacement *de = calloc(1, sizeof(Deplacement));
    de->direction = direction;
    de->vitesse = vitesse;
    de->vitesse_rotation = vitesse_rotation;
    de->angle = angle;
    de->pos = pos;
    return de;
}

Deplacement *deplacement_delete(Deplacement *mouv)
{
    if (mouv)
    {
        mouv->direction = 0;
        mouv->vitesse = 0;
        mouv->angle = 0;
        if (mouv->pos)
            position_delete(mouv->pos);
        free(mouv);
    }
    return (Deplacement *)NULL;
}

void deplacement_update(Deplacement *mouv)
{
    double temps = 0.5; // secondes
    if (mouv)
    {
        mouv->pos->posX += mouv->vitesse * temps * cos(mouv->direction) / 6;
        mouv->pos->posY += mouv->vitesse * temps * sin(mouv->direction) / 6;
        mouv->angle += mouv->vitesse_rotation;
    }
}
