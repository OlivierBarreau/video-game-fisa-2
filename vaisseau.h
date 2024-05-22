#ifndef VAISSEAU_H
#define VAISSEAU_H
#include "mouvement.h"

typedef struct vaisseau
{
    char *png;
    int taille;
    Mouvement *mouv;
} Vaisseau;

extern Vaisseau *vaisseau_create(char *png, int taille, Mouvement *mouv);

extern Vaisseau *vaisseau_delete(Vaisseau *vaisseau);
#endif