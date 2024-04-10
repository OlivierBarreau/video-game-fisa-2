#ifndef ASTEROID_H
#define ASTEROID_H

#include "deplacement.h"
#include "liste.h"

/*Astéroid*/
typedef struct asteroid
{
    char *png;
    int taille;
    int dommage;
    Deplacement *mouv;
} Asteroid;

/*Créer une instance de type Asteroid*/
extern Asteroid *create_asteroid(char *png, int taille, int dommage, Deplacement *mouv);

/*Créer aléatoirement une liste d'instance de type Astéroid*/
extern Liste create_asteroid_liste(char *png, int taille, Position *vaisseau, int long_fenetre, int haut_fenetre);

/*Supprime l'instance de type Asteroid*/
extern Asteroid *delete_asteroid(Asteroid *asteroid);

extern Liste asteroid_destroy(Liste liste);

extern Liste asteroid_liste_delete(Liste liste);

#endif // MACRO
