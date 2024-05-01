#include <SDL.h>
#include <SDL_image.h>
#include <stdio.h>
#include <stdlib.h>
#include "environnement.h"
#include "asteroid.h"
#include "string.h"
#include "vaisseau.h"
#include <time.h>

#define PI 3.14159265358979323846

SDL_Texture **getTextures(SDL_Renderer *renderer, char *aste_img_tab[], int length)
{
    SDL_Surface *picture = NULL;
    SDL_Texture *texture = NULL;
    SDL_Texture **tab_textures = calloc(length, 8);
    for (int i = 0; i < length; i++)
    {
        char *fullpath = calloc(23, sizeof(char));
        strcpy(fullpath, "./images/");
        strcat(fullpath, aste_img_tab[i]);
        picture = IMG_Load(fullpath);
        if (picture)
        {
            texture = SDL_CreateTextureFromSurface(renderer, picture);
            if (texture == NULL)
            {
                SDL_Log("ERREUR > %s\n", SDL_GetError());
                exit(EXIT_FAILURE);
            }
            tab_textures[i] = texture;
            SDL_FreeSurface(picture);
        }
        else if (picture == NULL)
        {
            SDL_Log("ERREUR > %s\n", SDL_GetError());
            exit(EXIT_FAILURE);
        }
        free(fullpath);
    }
    return tab_textures;
}

SDL_Rect *create_rect_table(Liste asteroids)
{
    int nb_asteroid = liste_length(asteroids);
    SDL_Rect *tab = calloc(nb_asteroid, sizeof(SDL_Rect));
    int cpt = 0;
    while (asteroids)
    {
        Asteroid *asteroid = asteroids->object;
        if (asteroid)
        {
            double x = asteroid->mouv->posX;
            double y = asteroid->mouv->posY;
            int taille = asteroid->taille;
            SDL_Rect rect = {x, y, taille, taille};
            tab[cpt] = rect;
            cpt++;
        }
        asteroids = asteroids->next;
    }
    return tab;
}

void updateTab(Liste asteroids, SDL_Rect *tab)
{
    int nb_asteroid = liste_length(asteroids);
    tab = realloc(tab, nb_asteroid * sizeof(SDL_Rect));
    int cpt = 0;
    while (asteroids)
    {
        Asteroid *asteroid = asteroids->object;
        if (asteroid)
        {
            double x = asteroid->mouv->posX;
            double y = asteroid->mouv->posY;
            int taille = asteroid->taille;
            SDL_Rect rect = {x, y, taille, taille};
            tab[cpt] = rect;
            cpt++;
        }
        asteroids = asteroids->next;
    }
}

void drawRectangle(SDL_Renderer *renderer, int squareX, int squareY, int square_w, int square_h)
{
    SDL_Rect rect = {squareX - 1 / 2, squareY - 1 / 2, square_w, square_h};
    SDL_SetRenderDrawColor(renderer, 255, 255, 145, 255);
    SDL_RenderDrawRect(renderer, &rect);
}

void refresh_window(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
}

int main(int argc, char **argv)
{
    srand(time(NULL));
    printf("%d; %s\n", argc, *argv);
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture **tab_textures = NULL;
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
    window = SDL_CreateWindow("Fenêtre", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, long_fenetre,
                              haut_fenetre, SDL_WINDOW_SHOWN);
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
    int nb_asteroid = 20;
    char *fond_img_path = "";
    char *aste_img_tab[] = {"asteroid_1.png", "asteroid_2.svg", "asteroid_3.svg", "asteroid_4.png",
                            "asteroid_5.png", "asteroid_6.png"};
    int length = sizeof(aste_img_tab) / 8;

    Deplacement *vaisseau_dep = create_deplacement();
    vaisseau_dep->posX = (double)squareX;
    vaisseau_dep->posY = (double)squareY;
    Vaisseau *vaisseau = vaisseau_create("", 15, vaisseau_dep);
    double vit_rot_inter[] = {PI / 5, PI / 2};
    int vitesse_inter[] = {20, 50};
    Environnement *env = environnement_create(length, fond_img_path, aste_img_tab, vaisseau, long_fenetre,
                                              haut_fenetre, nb_asteroid, vit_rot_inter, vitesse_inter);

    if (env == NULL)
    {
        environnement_delete(NULL);
        exit(EXIT_FAILURE);
    }
    // Tableau avec différentes textures
    tab_textures = getTextures(renderer, aste_img_tab, length);

    // Boucle principale
    int running = 1;
    int square_size = 15;

    SDL_Rect *tab = create_rect_table(env->asteroids);

    Liste ast_tmp = env->asteroids;
    int compt = 0;

    while (running)
    {
        environnement_update(env, length, aste_img_tab, long_fenetre, haut_fenetre, vit_rot_inter, vitesse_inter);
        updateTab(env->asteroids, tab);
        refresh_window(renderer);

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
        drawRectangle(renderer, squareX, squareY, square_size, square_size);

        compt = 0;
        ast_tmp = env->asteroids;
        while (ast_tmp)
        {
            Asteroid *ast = ast_tmp->object;
            if (ast)
            {
                double x = ast->mouv->posX;
                double y = ast->mouv->posY;
                int texture_id = ast->texture_id;
                int taille = ast->taille;
                double angle = ast->mouv->angle;

                if (SDL_QueryTexture(tab_textures[texture_id], NULL, NULL, &taille, &taille) != 0)
                {
                    SDL_Log("ERREUR > %s\n", SDL_GetError());
                    exit(EXIT_FAILURE);
                }
                tab[compt].x = x;
                tab[compt].y = y;
                if (SDL_RenderCopyEx(renderer, tab_textures[texture_id], NULL, &tab[compt], angle, NULL,
                                     SDL_FLIP_NONE) != 0)
                {
                    SDL_Log("ERREUR > %s\n", SDL_GetError());
                    exit(EXIT_FAILURE);
                }
            }

            // printf("aste %d: %p ; x : %d, y : %d, taille : %d\n", compt, ast_tmp, tab[compt].x, tab[compt].y, tab[compt].w);
            ast_tmp = ast_tmp->next;
            compt++;
        }

        // Rafraîchissement de l'écran
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    // Suppression de l'environnement du jeu
    // Libération de la mémoire et fermeture de SDL
    if (environnement_delete(env) != NULL)
    {
        SDL_Log("ERREUR > Suppression environnement a échoué\n");
        exit(EXIT_FAILURE);
    }

    free(tab_textures); // Texture
    free(tab);          // Rectangle

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}

// gcc game.c -o bin/game -I include -L lib -lmingw32 -lSDL2main -lSDL2