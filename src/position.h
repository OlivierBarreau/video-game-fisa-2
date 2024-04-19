#ifndef POSITION_H
#define POSITION_H

#include <stdlib.h>

typedef struct position
{
    double posX;
    double posY;
} Position;

extern Position *position_create_default();
extern Position *position_create(double x, double y);
extern Position *position_delete(Position *pos);

/*Modifie la valeur de x */
extern void changeX(Position *pos, double x);

/*Modifie la valeur de y */
extern void changeY(Position *pos, double y);

#endif