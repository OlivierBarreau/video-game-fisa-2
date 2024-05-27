
#include "environnement.h"
#include "liste.h"
#include "asteroid.h"
#include <stdio.h>
#include <stdbool.h>

/*Créer un environnement*/
Environnement *environnement_create(char *fond_img_path, char **ast_img_paths,
                                    Vaisseau *vaisseau, int long_fenetre, int haut_fenetre,
                                    int nb_asteroid, double *vit_rot_inter, int *vitesse_inter)
{
    Environnement *env = calloc(1, sizeof(Environnement));
    if (env)
    {
        // Background
        Background *bg = background_create(fond_img_path);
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
Environnement *environnement_delete(Environnement *env)
{
    if (env)
    {
        background_delete(env->fond);
        asteroid_liste_delete(env->asteroids);
        free(env);
    }
    return (Environnement *)NULL;
}

void environnement_update(Environnement *env, char **png, int long_fenetre,
                          int haut_fenetre, double *vit_rot_inter, int *vitesse_inter, Vaisseau *vaisseau)
{
    if (env)
    {
        env->asteroids = asteroid_liste_update(env->asteroids, env->nb_asteroid, png, long_fenetre,
                                               haut_fenetre, vit_rot_inter, vitesse_inter, vaisseau);
    }
}
