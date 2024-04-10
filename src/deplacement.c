#include "deplacement.h"
#include <math.h>

/*Effectuer une rotation d'un angle donné*/
void Rotate(Deplacement *mouv, double angle)
{
    mouv->pos->posX = cos(angle) * mouv->pos->posX - sin(angle) * mouv->pos->posY;
    mouv->pos->posY = sin(angle) * mouv->pos->posX + cos(angle) * mouv->pos->posY;
}

Deplacement *create_deplacement()
{
    Position *pos = position_create();
    // Asteroid déplacement
    Deplacement *de = calloc(1, sizeof(Deplacement));
    de->direction = 0;
    de->vitesse = 0;
    de->angle_rotation = 0;
    de->pos = pos;
    return de;
}

Deplacement *create_a_deplacement(double direction, double vitesse, double angle_rotation, Position *pos)
{
    // Asteroid déplacement
    Deplacement *de = calloc(1, sizeof(Deplacement));
    de->direction = direction;
    de->vitesse = vitesse;
    de->angle_rotation = angle_rotation;
    de->pos = pos;
    return de;
}

Deplacement *deplacement_delete(Deplacement *mouv)
{
    if (mouv)
    {
        mouv->direction = 0;
        mouv->vitesse = 0;
        mouv->angle_rotation = 0;
        if (mouv->pos)
            position_delete(mouv->pos);
        free(mouv);
    }
    return (Deplacement *)NULL;
}
