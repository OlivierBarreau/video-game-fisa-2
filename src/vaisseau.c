#include "vaisseau.h"
#include <stdlib.h>

Vaisseau *vaisseau_create(char *png, int taille, Deplacement *mouv)
{
    Vaisseau *vaisseau = calloc(1, sizeof(Vaisseau));
    vaisseau->png = png;
    vaisseau->taille = taille;
    vaisseau->mouv = mouv;
    return vaisseau;
}

Vaisseau *vaisseau_delete(Vaisseau *vaisseau)
{
    if (vaisseau)
    {
        vaisseau->png = "";
        vaisseau->taille = 0;
        deplacement_delete(vaisseau->mouv);
        free(vaisseau);
        return (Vaisseau *)NULL;
    }
    return vaisseau;
}