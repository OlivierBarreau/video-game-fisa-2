#include "position.h"

Position *position_create()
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

void changeX(Position *pos, int x)
{
    pos->posX = x;
}

void changeY(Position *pos, int y)
{
    pos->posY = y;
}