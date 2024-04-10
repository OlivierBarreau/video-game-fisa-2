#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "environnement.h"
#include "asteroid.h"

#define PI 3.14159265358979323846

int main(int argc, char **argv)
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Surface *picture = NULL;
    SDL_Texture *texture = NULL;
    SDL_Event event;
    int long_fenetre = 1350;
    int haut_fenetre = 700;

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Création de la fenêtre
    window = SDL_CreateWindow("Fenêtre", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              long_fenetre, haut_fenetre, SDL_WINDOW_SHOWN);
    if (window == NULL)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Création du renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL)
    {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    int squareX = 675; // Position initiale du carré
    int squareY = 350;
    char *fond_img_path = "";
    char *aste_img_path = "asteroid.png";
    Position *vaisseau = position_create();
    vaisseau->posX = squareX;
    vaisseau->posY = squareY;
    Environnement *env = environnement_create(fond_img_path, aste_img_path, vaisseau, long_fenetre, haut_fenetre);

    if (env == NULL)
    {
        environnement_delete(NULL);
        exit(EXIT_FAILURE);
    }

    // Picture
    picture = IMG_Load("asteroid.png");
    if (picture == NULL)
    {
        SDL_Log("ERREUR > %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Texture
    texture = SDL_CreateTextureFromSurface(renderer, picture);
    SDL_FreeSurface(picture);

    if (texture == NULL)
    {
        SDL_Log("ERREUR > %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Boucle principale
    int running = 1;
    int SQUARE_SIZE = 15;
    int ASTE_SIZE = 30;

    SDL_Rect tab[100];
    double angle_tab[100];
    int compt = 0;
    Liste compteurP = env->asteroids;

    while (compteurP)
    {
        int x = ((Asteroid *)get_liste_object(compteurP))->mouv->pos->posX;
        int y = ((Asteroid *)get_liste_object(compteurP))->mouv->pos->posY;
        printf("asteroid %d : (x: %d, y: %d)\n", compt, x, y);
        SDL_Rect rect = {x - ASTE_SIZE / 2, y - ASTE_SIZE / 2, ASTE_SIZE, ASTE_SIZE};
        tab[compt] = rect;
        angle_tab[compt] = ((Asteroid *)get_liste_object(compteurP))->mouv->angle_rotation;
        compt++;
        compteurP = liste_next(compteurP);
    }
    double angle[100];
    memset(angle, 0, sizeof(angle));

    while (running)
    {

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
                    squareY -= SQUARE_SIZE / 2;
                    break;
                case SDLK_DOWN:
                    squareY += SQUARE_SIZE / 2;
                    break;
                case SDLK_LEFT:
                    squareX -= SQUARE_SIZE / 2;
                    break;
                case SDLK_RIGHT:
                    squareX += SQUARE_SIZE / 2;
                    break;
                case SDLK_SPACE:
                    SQUARE_SIZE += 1;
                    break;
                default:
                    break;
                }
            }
        }

        // Efface le contenu précédent
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Dessine le carré à sa nouvelle position

        SDL_Rect rect = {squareX - 1 / 2, squareY - 1 / 2, SQUARE_SIZE * 2, SQUARE_SIZE * 2};

        SDL_SetRenderDrawColor(renderer, 255, 255, 145, 255);
        SDL_RenderDrawRect(renderer, &rect);
        for (size_t i = 0; i < 100; i++)
        {
            if (SDL_QueryTexture(texture, NULL, NULL, &ASTE_SIZE, &ASTE_SIZE) != 0)
            {
                SDL_Log("ERREUR > %s\n", SDL_GetError());
                exit(EXIT_FAILURE);
            }

            // Render the texture with rotation
            angle[i] += angle_tab[i];
            if (SDL_RenderCopyEx(renderer, texture, NULL, &tab[i], angle[i], NULL, SDL_FLIP_NONE) != 0)
            {
                SDL_Log("ERREUR > %s\n", SDL_GetError());
                exit(EXIT_FAILURE);
            }

            // if (SDL_RenderCopy(renderer, texture, NULL, &tab[i]) != 0)
            // {
            //     SDL_Log("ERREUR > %s\n", SDL_GetError());
            //     exit(EXIT_FAILURE);
            // }
        }

        // Rafraîchissement de l'écran
        SDL_RenderPresent(renderer);
        SDL_Delay(30);
    }

    // Suppression de l'environnement du jeu
    if (environnement_delete(env) != NULL)
    {
        SDL_Log("ERREUR > %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Libération de la mémoire et fermeture de SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
    // return 0;
}

// gcc game.c -o bin/game -I include -L lib -lmingw32 -lSDL2main -lSDL2