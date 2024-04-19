#include "position.h"

Position *position_create_default()
{
    Position *pos = calloc(1, sizeof(Position));

    if (pos)
    {
        pos->posX = 0;
        pos->posY = 0;
        return pos;
    }
    return (Position *)NULL;
}

Position *position_create(double x, double y)
{
    Position *pos = calloc(1, sizeof(Position));

    if (pos)
    {
        pos->posX = x;
        pos->posY = y;
        return pos;
    }
    return (Position *)NULL;
}

Position *position_delete(Position *pos)
{
    if (pos)
    {
        pos->posX = 0;
        pos->posY = 0;
        free(pos);
    }
    return (Position *)NULL;
}

void changeX(Position *pos, double x)
{
    pos->posX = x;
}

void changeY(Position *pos, double y)
{
    pos->posY = y;
}