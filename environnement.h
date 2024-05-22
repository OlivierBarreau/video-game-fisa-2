#ifndef ENVIRONNEMENT_H
#define ENVIRONNEMENT_H

#include "liste.h"
#include "background.h"
#include "vaisseau.h"
#include "graphic.h"

typedef struct environnement
{
    Background *fond;
    Liste asteroids; // Liste d'astéroides
    int nb_asteroid;
} Environnement;

extern Environnement *environnement_create(char *fond_img_path, char **ast_img_path,
                                           Vaisseau *vaisseau, int long_fenetre, int haut_fenetre,
                                           int nb_asteroid, double *vit_rot_inter, int *vitesse_inter,
                                           Graphic *graphic);

/*Supprimer les éléments de l'environnement et l'environnement*/
extern Environnement *environnement_delete(Environnement *env);

extern void environnement_update(Environnement *env, char **png, int long_fenetre,
                                 int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Graphic *graphic);

#endif
