#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

#include "position.h"

/*Déplacement*/
typedef struct deplacement
{
    double direction;
    double vitesse;
    double angle_rotation;
    Position *pos;
} Deplacement;

extern Deplacement *create_deplacement();
extern Deplacement *create_a_deplacement(double direction, double vitesse, double angle_rotation, Position *pos);
extern Deplacement *deplacement_delete(Deplacement *mouv);
extern void Rotate(Deplacement *mouv, double angle);

#endif
