
#include "environnement.h"
#include "liste.h"
#include "asteroid.h"
#include "background.h"

Environnement *environnement_create(char *fond_img_path, char *aste_img_path, Position *vaisseau,
                                    int long_fenetre, int haut_fenetre)
{
    Environnement *env = calloc(1, sizeof(Environnement));
    if (env)
    {
        // Background
        Background *bg = background_create(fond_img_path);
        if (bg)
            env->fond = bg;

        // // Asteroid
        int taille_liste_asteroid = 100;
        Liste astes = create_asteroid_liste(aste_img_path, taille_liste_asteroid, vaisseau, long_fenetre, haut_fenetre);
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