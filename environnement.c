
#include "environnement.h"
#include "liste.h"
#include "asteroid.h"
#include <stdio.h>
#include <stdbool.h>

/*Créer un environnement*/
Environnement *create_environnement(char *fond_img_path, char **ast_img_paths,
                                    Vaisseau *vaisseau, int long_fenetre, int haut_fenetre,
                                    int nb_asteroid, double *vit_rot_inter, int *vitesse_inter)
{
    Environnement *env = calloc(1, sizeof(Environnement));
    if (env)
    {
        // Background
        Background *bg = create_background(fond_img_path);
        if (bg)
            env->fond = bg;

        // Asteroid
        Liste astes = create_asteroid_liste(nb_asteroid, ast_img_paths, vaisseau, long_fenetre,
                                            haut_fenetre, vit_rot_inter, vitesse_inter);
        if (astes)
        {
            env->asteroids = astes;
            env->nb_asteroid = nb_asteroid;
            env->ast_img_paths = ast_img_paths;
            env->vit_rot_inter = vit_rot_inter;
            env->vitesse_inter = vitesse_inter;
        }
        return env;
    }
    return (Environnement *)NULL;
}

/*Supprimer les éléments de l'environnement et l'environnement*/
Environnement *delete_environnement(Environnement *env)
{
    if (env)
    {
        // delete_background(env->fond);
        delete_asteroid_liste(env->asteroids);
        free(env);
    }
    return (Environnement *)NULL;
}

void update_environnement(Environnement *env, char **png, int long_fenetre,
                          int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau)
{
    if (env)
    {
        env->asteroids = update_asteroid_liste(env->asteroids, env->nb_asteroid, png, long_fenetre,
                                               haut_fenetre, vit_rot_inter, vitesse_inter, vaisseau);
    }
}
