#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "mouvement.h"

typedef struct background
{
    char *image_path;
    Mouvement *mouv;
} Background;

extern Background *background_create(char *image_path);
extern Background *background_delete(Background *background);

#endif