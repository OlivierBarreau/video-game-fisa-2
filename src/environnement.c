
#include "environnement.h"
#include "liste.h"
#include "asteroid.h"
#include "background.h"
#include <stdio.h>

Environnement *environnement_create(int nb_texture, char *fond_img_path, char **aste_img_path, Position *vaisseau,
                                    int long_fenetre, int haut_fenetre, int nb_asteroid)
{
    Environnement *env = calloc(1, sizeof(Environnement));
    if (env)
    {
        // Background
        Background *bg = background_create(fond_img_path);
        if (bg)
            env->fond = bg;

        // Asteroid
        Liste astes = create_asteroid_liste(nb_texture, aste_img_path, nb_asteroid, vaisseau, long_fenetre, haut_fenetre);
        if (astes)
            env->asteroids = astes;
        return env;
    }
    return (Environnement *)NULL;
}

// void *update(Environnement *env){

// }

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

void environnement_update(Environnement *env)
{
    if (env)
    {
        env->asteroids = asteroid_liste_update(env->asteroids);
    }
}