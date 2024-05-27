#ifndef ASTEROID_H
#define ASTEROID_H

#include "mouvement.h"
#include "liste.h"
#include "vaisseau.h"
#include <stdbool.h>

/*Astéroid*/
typedef struct asteroid
{
    char *png;
    int taille;
    int dommage;
    Mouvement *mouv;
    int masse;
    int texture_id;
    int life_point;
    bool show_lifebar;
    float lifebar_time_alive;
} Asteroid;

/*Créer une instance de type Asteroid*/
extern Asteroid *create_asteroid(char *png, int taille, int dommage, Mouvement *mouv, int texture_id, int life_point);

/*Créer aléatoirement une liste d'instance de type Astéroid*/
extern Liste create_asteroid_liste(int nb_asteroid, char **png, Vaisseau *vaisseau,
                                   int long_fenetre, int haut_fenetre, double *vit_rot_inter,
                                   int *vitesse_inter);

/*Supprime l'instance de type Asteroid*/
extern Asteroid *delete_asteroid(Asteroid *asteroid);

/**/
extern Liste asteroid_destroy(Liste liste);

extern Liste asteroid_l_del_next(Liste liste);

/*Supprime la liste des asteroides*/
extern Liste asteroid_liste_delete(Liste liste);

/*Met à jour une astéroide*/
extern void asteroid_update(Asteroid *asteroid, Liste liste);

/*Met à jour la liste des astéroides*/
extern Liste asteroid_liste_update(Liste liste, int nb_asteroid, char **png, int long_fenetre,
                                   int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau);

extern Liste check_existance(Liste liste, Vaisseau *vaisseau);

extern Liste insert_n_asteroid_rand(Liste liste, int nb_asteroid, char **png, double *x_intervalle,
                                    double *y_intervalle, double *safezone_inter_x, double *safezone_inter_y,
                                    double *vit_rot_inter, int *vitesse_inter, bool is_inside_w);

extern Liste asteroid_fill_liste(Liste head, int nb_asteroid, char **png, int long_fenetre,
                                 int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau);

extern double *definition_direction(double x, double y, double *safezone_inter_x, double *safezone_inter_y);
extern void find_angle_dot_prod(double x, double y, double *point_1, double *point_2, double *vect_ortho,
                                double *direction, int part);

#endif // MACRO
