#ifndef VAISSEAU_H
#define VAISSEAU_H
#include "deplacement.h"

typedef struct vaisseau
{
    char *png;
    int taille;
    Deplacement *mouv;
} Vaisseau;

extern Vaisseau *vaisseau_create(char *png, int taille, Deplacement *mouv);

extern Vaisseau *vaisseau_delete(Vaisseau *vaisseau);
#endif