#ifndef ENVIRONNEMENT_H
#define ENVIRONNEMENT_H

#include "liste.h"
#include "background.h"
#include "vaisseau.h"

typedef struct environnement
{
    Background *fond;
    Liste asteroids;
    int nb_asteroid;
} Environnement;

extern Environnement *environnement_create(int nb_texture, char *fond_img_path, char **aste_img_path,
                                           Vaisseau *vaisseau, int long_fenetre, int haut_fenetre,
                                           int nb_asteroid, double *vit_rot_inter, int *vitesse_inter);

/*Supprimer les éléments de l'environnement et l'environnement*/
extern Environnement *environnement_delete(Environnement *env);

extern void environnement_update(Environnement *env, int nb_texture, char **png, int long_fenetre,
                                 int haut_fenetre, double *vit_rot_inter, int *vitesse_inter);

#endif
