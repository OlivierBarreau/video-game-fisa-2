#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>



int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event event;

    int squareX = 320; // Position initiale du carré
    int squareY = 240;

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Création de la fenêtre
    window = SDL_CreateWindow("Fenêtre avec carré", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              640, 480, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Création du renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Boucle principale
    int running = 1;
    int SQUARE_SIZE = 20;
    while (running) {
        // Gestion des événements
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) { //Quitter la fenetre
                running = 0;
            } else if (event.type == SDL_KEYDOWN) {
                // Déplacer le carré selon les touches directionnelles
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        squareY -= SQUARE_SIZE/2;
                        break;
                    case SDLK_DOWN:
                        squareY += SQUARE_SIZE/2;
                        break;
                    case SDLK_LEFT:
                        squareX -= SQUARE_SIZE/2;
                        break;
                    case SDLK_RIGHT:
                        squareX += SQUARE_SIZE/2;
                        break;
                    case SDLK_SPACE:
                        SQUARE_SIZE+=1;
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
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect rect = { squareX - SQUARE_SIZE / 2, squareY - SQUARE_SIZE / 2, SQUARE_SIZE, SQUARE_SIZE };
        SDL_RenderDrawRect(renderer, &rect);

        // Rafraîchissement de l'écran
        SDL_RenderPresent(renderer);
        SDL_Delay(30);
    }

    // Libération de la mémoire et fermeture de SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}
