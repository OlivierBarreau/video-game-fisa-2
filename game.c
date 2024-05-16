#include "game.h"
#include "tool_box.h"
#include "vue.h"
#include "vaisseau.h"
#include "arsenal.h"
#include "controlleur.h"

int main(int argc, char *argv[])
{

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event event;
    // Array of projectile pointers
    Projectile *projectiles[MAX_MISSILE] = {NULL};

    // Array of bullets pointers
    Bullet *bullets[max_bullets] = {NULL};

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Création de la fenêtre
    window = SDL_CreateWindow("Fenêtre avec carré", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              800, 600, SDL_WINDOW_SHOWN);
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

    SDL_Surface *image = SDL_LoadBMP("images/vaisseau.bmp");
    if (!image)
    {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
        return -1;
    }
    SDL_Texture *monImage = SDL_CreateTextureFromSurface(renderer, image); // La texture monImage contient maintenant l'image importée
    SDL_FreeSurface(image);                                                // Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    SDL_Surface *image2 = SDL_LoadBMP("images/direction_arrow.bmp");
    if (!image2)
    {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
        return -1;
    }

    SDL_Texture *monImage2 = SDL_CreateTextureFromSurface(renderer, image2); // La texture monImage contient maintenant l'image importée

    SDL_FreeSurface(image2);
    // Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    // Create a ship, keyboard state, and direction arrow
    Vaisseau *ship = create_vaisseau(); // Create a ship

    Clavier *keyboard = create_clavier();

    Controlleur *controlleur = create_controlleur(keyboard); // Create a keyboard state

    Direction_arrow *arrow = create_direction_arrow(); // Create a direction arrow

    float deltaTime = 0.016f; // Time step for the simulation, approximately 60 frames per second

    // Define a rectangle to represent the ship
    SDL_Rect shipRect;
    shipRect.w = 50; // Ship width
    shipRect.h = 50; // Ship height

    // Define a rectangle to represent the arrow
    SDL_Rect arrowRect;
    arrowRect.w = 30;  // Arrow width
    arrowRect.h = 150; // Arrow height

    // Boucle principale
    int running = 1;
    while (running)
    {
        // Gestion des événements
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT: // Quitter la fenetre
                running = 0;
                break;
            case SDL_KEYDOWN:
                // Process key down events here...
                if (event.key.keysym.sym == SDLK_UP)
                    controlleur->clavier->up = 1;
                if (event.key.keysym.sym == SDLK_LEFT)
                    controlleur->clavier->left = 1;
                if (event.key.keysym.sym == SDLK_RIGHT)
                    controlleur->clavier->right = 1;
                if (event.key.keysym.sym == SDLK_SPACE)
                {
                    // Create and add a new projectile if space bar is pressed
                    Projectile *newProjectile = create_projectile(ship, renderer);
                    if (newProjectile != NULL)
                    {
                        add_projectile(newProjectile, projectiles);
                    }
                }
                if (event.key.keysym.sym == SDLK_DOWN)
                {
                    // Create and add a new bullet if space bar is pressed
                    Bullet *newBullet = create_bullet(ship, renderer);
                    if (newBullet != NULL)
                    {
                        add_bullet(newBullet, bullets);
                    }
                }
                break;
            case SDL_KEYUP:
                // Process key up events here...
                if (event.key.keysym.sym == SDLK_UP)
                    controlleur->clavier->up = 0;
                if (event.key.keysym.sym == SDLK_LEFT)
                    controlleur->clavier->left = 0;
                if (event.key.keysym.sym == SDLK_RIGHT)
                    controlleur->clavier->right = 0;
                break;
            }
        }

        // Update the ship's position before drawing
        update_vaisseau(ship, controlleur, deltaTime);
        update_direction_arrow(arrow, ship);

        // Clear the renderer with a black color
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderClear(renderer);

        // Convert ship's angle from radians to degrees for SDL_RenderCopyEx
        double angleInDegrees = ship->mouv->angle * (180.0 / M_PI);
        double angleInDegrees2 = arrow->angle * (180.0 / M_PI);

        // Set ship rectangle position to be the center of the ship
        shipRect.x = (int)(ship->mouv->PosX) - shipRect.w / 2; // Adjust if the ship's position represents its center
        shipRect.y = (int)(ship->mouv->PosY) - shipRect.h / 2; // Adjust accordingly

        // Draw the ship image with correct rotation
        // Adjust dstRect for ship to center the ship image
        SDL_Rect dstRect = {(int)(ship->mouv->PosX) - 64, (int)(ship->mouv->PosY) - 64, 128, 128}; // Centering the 128x128 ship image
        SDL_Point center = {64, 64};                                                               // Rotation center exactly in the middle of dstRect
        SDL_RenderCopyEx(renderer, monImage, NULL, &dstRect, -angleInDegrees + 90, &center, SDL_FLIP_NONE);

        // Draw the direction arrow image with correct rotation
        // Adjust dstRect2 for direction arrow to center the arrow image similarly
        // Draw the direction arrow image with correct rotation
        // Adjust dstRect2 for direction arrow to center the arrow image similarly
        SDL_Rect dstRect2 = {(int)(ship->mouv->PosX) - arrowRect.w / 2, (int)(ship->mouv->PosY) - arrowRect.h / 2, arrowRect.w, arrowRect.h}; // Centering the arrow image on the same center as the ship
        SDL_Point center2 = {arrowRect.w / 2, arrowRect.h / 2};                                                                               // Rotation center exactly in the middle of dstRect2
        SDL_RenderCopyEx(renderer, monImage2, NULL, &dstRect2, -angleInDegrees2 + 90, &center2, SDL_FLIP_NONE);

        // Update and draw projectiles
        update_projectiles(deltaTime, renderer, projectiles);
        draw_projectiles(renderer, projectiles);

        // Update and draw bullets
        update_bullets(deltaTime, renderer, bullets);
        draw_bullets(renderer, bullets);

        // Update the screen with everything that's been drawn
        SDL_RenderPresent(renderer);

        // Delay to limit frame rate
        SDL_Delay(16);
    }

    // Cleanup
    delete_vaisseau(ship);
    delete_controlleur(controlleur);
    free(arrow);
    cleanup_projectiles(projectiles);
    cleanup_bullets(bullets);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}