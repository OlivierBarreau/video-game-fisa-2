#include "background.h"
#include "deplacement.h"
#include <stdlib.h>
#include <string.h>

Background *background_create(char *image_path)
{
    Background *fond = calloc(1, sizeof(Background));

    if (fond)
    {
        Deplacement *dep = create_deplacement();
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

Background *background_delete(Background *background)
{
    if (background)
    {
        if (background->image_path)
            free(background->image_path);
        if (background->mouv)
            deplacement_delete(background->mouv);
        free(background);
    }
    return (Background *)NULL;
}