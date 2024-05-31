#include "background.h"
#include "mouvement.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Background *create_background(char *image_path)
{
    Background *fond = calloc(1, sizeof(Background));

    if (fond)
    {
        Mouvement *dep = create_mouvement();
        if (image_path)
        {
            int taille_chemin = strlen(image_path);
            fond->image_path = calloc(taille_chemin, sizeof(char));
            if (fond->image_path)
                strcpy(fond->image_path, image_path);
        }

        if (dep)
            fond->mouv = dep;
        return fond;
    }

    return (Background *)NULL;
}

Background *copy_background(Background *bg)
{
    Background *fond = calloc(1, sizeof(Background));

    if (fond)
    {
        if (bg)
        {
            int taille_chemin = strlen(bg->image_path);
            fond->image_path = calloc(taille_chemin, sizeof(char));
            if (fond->image_path)
                strcpy(fond->image_path, bg->image_path);
            fond->mouv = copy_mouvement(bg->mouv);
            return fond;
        }
    }

    return (Background *)NULL;
}

Background *delete_background(Background *background)
{
    if (background)
    {
        if (strlen(background->image_path) > 0)
            free(background->image_path);
        if (background->mouv)
            delete_mouvement(background->mouv);
        free(background);
    }
    return (Background *)NULL;
}
