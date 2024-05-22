#include <stdio.h>
#include <stdlib.h>
#include "environnement.h"
#include "asteroid.h"
#include "string.h"
#include "vaisseau.h"
#include <time.h>
#include "graphic.h"

#define PI 3.14159265358979323846

int main(int argc, char **argv)
{
    printf("%d; %s\n", argc, *argv);

    srand(time(NULL));
    int long_fenetre = 1350;
    int haut_fenetre = 700;
    Graphic *graphic = NULL;
    Environnement *env = NULL;
    Vaisseau *vaisseau = NULL;
    SDL_Event event;

    graphic = graphic_create(long_fenetre, haut_fenetre);

    int squareX = 675; // Position initiale du carré
    int squareY = 350;
    int nb_asteroid = 20;
    char *fond_img_path = "";
    char *aste_img_tab[] = {"asteroid_1.png", "asteroid_2.svg", "asteroid_3.svg", "asteroid_4.png",
                            "asteroid_5.png", "asteroid_6.png"};

    Mouvement *vaisseau_dep = create_deplacement();
    vaisseau_dep->posX = (double)squareX;
    vaisseau_dep->posY = (double)squareY;
    vaisseau = vaisseau_create("", 15, vaisseau_dep);
    double vit_rot_inter[] = {PI / 5, PI / 2};
    int vitesse_inter[] = {20, 50};
    env = environnement_create(fond_img_path, aste_img_tab, vaisseau, long_fenetre,
                               haut_fenetre, nb_asteroid, vit_rot_inter, vitesse_inter, graphic);

    if (env == NULL)
    {
        exit(EXIT_FAILURE);
    }

    // Boucle principale
    int running = 1;
    int square_size = 15;

    while (running)
    {

        environnement_update(env, aste_img_tab, long_fenetre, haut_fenetre, vit_rot_inter, vitesse_inter, graphic);
        // updateTab(env->asteroids, graphic->ast_tab);
        window_refresh(graphic);

        // Gestion des événements
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            { // Quitter la fenetre
                running = 0;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                // Déplacer le carré selon les touches directionnelles
                switch (event.key.keysym.sym)
                {
                case SDLK_UP:
                    squareY -= square_size / 2;
                    break;
                case SDLK_DOWN:
                    squareY += square_size / 2;
                    break;
                case SDLK_LEFT:
                    squareX -= square_size / 2;
                    break;
                case SDLK_RIGHT:
                    squareX += square_size / 2;
                    break;
                case SDLK_SPACE:
                    square_size += 1;
                    break;
                default:
                    break;
                }
            }
        }

        // Dessine le carré
        rectangle_draw(graphic->renderer, squareX, squareY, square_size, square_size);

        ast_liste_draw(env->asteroids, graphic);

        // Rafraîchissement de l'écran
        SDL_RenderPresent(graphic->renderer);
        SDL_Delay(16);
    }

    vaisseau_delete(vaisseau);
    // Suppression de l'environnement du jeu
    if (environnement_delete(env) != NULL)
    {
        SDL_Log("ERREUR > Suppression environnement a échoué\n");
        exit(EXIT_FAILURE);
    }

    // Libération de la mémoire et fermeture de SDL
    graphic_delete(graphic);

    return EXIT_SUCCESS;
}

// gcc game.c -o bin/game -I include -L lib -lmingw32 -lSDL2main -lSDL2