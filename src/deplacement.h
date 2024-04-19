#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "position.h"

/*Déplacement*/
typedef struct deplacement
{
    double direction;
    double angle;
    double vitesse;
    double vitesse_rotation;
    Position *pos;
} Deplacement;

extern Deplacement *create_deplacement();
extern Deplacement *create_a_deplacement(double direction, double vitesse, double vitesse_rotation, double angle, Position *pos);
extern Deplacement *deplacement_delete(Deplacement *mouv);
extern void rotate(Deplacement *mouv, double angle);
extern void deplacement_update(Deplacement *mouv);

#endif
