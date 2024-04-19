#ifndef ENVIRONNEMENT_H
#define ENVIRONNEMENT_H

#include "liste.h"
#include "background.h"

typedef struct environnement
{
    Background *fond;
    Liste asteroids;
} Environnement;

extern Environnement *environnement_create(int nb_texture, char *fond_img_path, char **aste_img_path, Position *vaisseau, int long_fenetre, int haut_fenetre, int nb_asteroid);

/*Supprimer les éléments de l'environnement et l'environnement*/
extern Environnement *environnement_delete(Environnement *env);

extern void environnement_update(Environnement *env);

#endif
