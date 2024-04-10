#ifndef POSITION_H
#define POSITION_H

#include <stdlib.h>

typedef struct position
{
    int posX;
    int posY;
} Position;

extern Position *position_create();
extern Position *position_delete(Position *pos);

/*Modifie la valeur de x */
extern void changeX(Position *pos, int x);

/*Modifie la valeur de y */
extern void changeY(Position *pos, int y);

#endif