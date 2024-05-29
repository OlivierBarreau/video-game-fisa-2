#ifndef ENVIRONNEMENT_H
#define ENVIRONNEMENT_H

#include "liste.h"
#include "background.h"
#include "vaisseau.h"

typedef struct environnement
{
    Background *fond;
    Liste asteroids; // Liste d'astéroides
    int nb_asteroid;
    char **ast_img_paths;
    double *vit_rot_inter;
    int *vitesse_inter;
} Environnement;

extern Environnement *create_environnement(char *fond_img_path, char **ast_img_paths,
                                           Vaisseau *vaisseau, int long_fenetre, int haut_fenetre,
                                           int nb_asteroid, double *vit_rot_inter, int *vitesse_inter);

/*Supprimer les éléments de l'environnement et l'environnement*/
extern Environnement *delete_environnement(Environnement *env);

extern void update_environnement(Environnement *env, char **png, int long_fenetre,
                                 int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau);

#endif
