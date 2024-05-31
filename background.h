#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "mouvement.h"

typedef struct background
{
    char *image_path;
    Mouvement *mouv;
} Background;

extern Background *create_background(char *image_path);
extern Background *copy_background(Background *bg);
extern Background *delete_background(Background *background);

#endif
