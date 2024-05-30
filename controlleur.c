#include "controlleur.h"
#include "tool_box.h"

// void handleEvents_game(bool* quit_pntr, vue *current_view, Controlleur *controlleur) {
//     while (SDL_PollEvent(&event) != 0) {
//         if (event.type == SDL_QUIT) {
//             *quit_pntr = true;
//         }

//         else if (current_view->game == 1 && event.type == SDL_KEYDOWN ) {
//             if (event.key.keysym.sym == SDLK_ESCAPE) {
//                 current_view->game = 0;
//                 current_view->pause_menu = 1;
//             }
//         }

//         switch (event.type)
//             {
//             case SDL_KEYDOWN:
//                 // Process key down events here...
//                 if (event.key.keysym.sym == SDLK_UP)
//                     controlleur->clavier->up = 1;
//                 if (event.key.keysym.sym == SDLK_LEFT)
//                     controlleur->clavier->left = 1;
//                 if (event.key.keysym.sym == SDLK_RIGHT)
//                     controlleur->clavier->right = 1;
//                 if (event.key.keysym.sym == SDLK_SPACE)
//                 {
//                     // Create and add a new projectile if space bar is pressed
//                     Projectile *newProjectile = create_projectile(ship, graphic->renderer);
//                     if (newProjectile != NULL)
//                     {
//                         add_projectile(newProjectile, projectiles);
//                     }
//                 }
//                 if (event.key.keysym.sym == SDLK_DOWN)
//                 {
//                     // Create and add a new bullet if space bar is pressed
//                     Bullet *newBullet = create_bullet(ship, graphic->renderer);
//                     if (newBullet != NULL)
//                     {
//                         add_bullet(newBullet, bullets);
//                     }
//                 }
//                 break;
//             case SDL_KEYUP:
//                 // Process key up events here...
//                 if (event.key.keysym.sym == SDLK_UP)
//                     controlleur->clavier->up = 0;
//                 if (event.key.keysym.sym == SDLK_LEFT)
//                     controlleur->clavier->left = 0;
//                 if (event.key.keysym.sym == SDLK_RIGHT)
//                     controlleur->clavier->right = 0;
//                 break;
//             }

//     }
// }

// Créer un clavier avec les touches initialisées à 0
Clavier *create_clavier(void)
{
    Clavier *c = calloc(1, sizeof(Clavier));
    if (c == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de mémoire pour le clavier\n");
        return NULL;
    }
    // Initialiser les attributs du clavier
    c->up = 0;
    c->down = 0;
    c->left = 0;
    c->right = 0;
    c->space = 0;
    c->escape = 0;
    return c;
}

// Libérer la mémoire allouée pour le clavier
void delete_clavier(Clavier *c)
{
    if (c)
        free(c);
}

Controlleur *create_controlleur(Clavier *clavier)
{
    Controlleur *c = calloc(1, sizeof(Controlleur));
    if (c)
    {
        c->clavier = clavier;
    }

    return c;
}

void delete_controlleur(Controlleur *c)
{
    if (c)
    {
        delete_clavier(c->clavier);
        free(c);
    }
}

void reset_clavier(Clavier *c)
{
    if (c)
    {
        c->up = 0;
        c->down = 0;
        c->left = 0;
        c->right = 0;
        c->space = 0;
        c->escape = 0;
    }
}

void reset_controlleur(Controlleur *c)
{
    if (c)
    {
        reset_clavier(c->clavier);
    }
}
