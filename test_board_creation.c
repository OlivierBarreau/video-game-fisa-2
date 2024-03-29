#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {   // Structure declaration
  int up;           // fleche haut
  int left;         // fleche gauche
  int right;        // fleche droite
}Keyboard_state; // End the structure with a semicolon

int deplacement_x_y(int angle,int *pointeur_squareX, int *pointeur_squareY) {
    const float PI=3.141593;
    double angle_rad = (angle*PI/180); //Convert degree to radian
    int deplacement_x=round(cos(angle_rad)*10); //deplacement in x direction (pixels)
    int deplacement_y=round(sin(angle_rad)*10); //deplacement in y direction (pixels)
    *pointeur_squareX += deplacement_x;
    *pointeur_squareY -= deplacement_y;
    return 0;
    }


int get_new_angle(int angle,int variation) {
    int new_angle = angle+variation; //Ajoute la variation d'angle a l'ancien angle
    return ((new_angle+360)%360); //Return le nouvel angle modulo 360 degres (de 0 à 36)
}

void read_key_press(int *angle, int* pointeur_squareX, int *pointeur_squareY, SDL_Keycode key, Keyboard_state *etat_clavier) {
    switch (key) {
                    case SDLK_UP:
                        etat_clavier->up = 1;
                        //deplacement_x_y(*angle, pointeur_squareX, pointeur_squareY);
                        break;
                    case SDLK_LEFT:
                        etat_clavier->left = 1;
                        printf("%d\n",*angle);
                        break;
                    case SDLK_RIGHT:
                        etat_clavier->right = 1;
                        
                        printf("%d\n",*angle);
                        break;
                    case SDLK_SPACE:
                        *pointeur_squareX = 320;
                        *pointeur_squareY = 240;
                        break;

                    default:
                        break;
                }
}

void read_key_release(int *angle, int* pointeur_squareX, int *pointeur_squareY, SDL_Keycode key, Keyboard_state *etat_clavier) {
    switch (key) {
                    case SDLK_UP:
                        etat_clavier->up = 0;
                        //deplacement_x_y(*angle, pointeur_squareX, pointeur_squareY);
                        break;
                    case SDLK_LEFT:
                        etat_clavier->left = 0;
                        printf("%d\n",*angle);
                        break;
                    case SDLK_RIGHT:
                        etat_clavier->right = 0;
                        
                        printf("%d\n",*angle);
                        break;
                    default:
                        break;
                }
}

int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event event;

    int squareX = 320; // Position initiale du carré
    int squareY = 240;
    int * pointeur_squareX = &squareX;
    int * pointeur_squareY = &squareY;

    int angle = 0;
    int * angle_pointeur = &angle;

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
    
    Keyboard_state *etat_clavier;
    etat_clavier = malloc(sizeof(Keyboard_state));
    etat_clavier->left = 0;
    etat_clavier->up = 0;
    etat_clavier->right = 0;

    while (running) {
        
        // Gestion des événements
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) { //Quitter la fenetre
                running = 0;
            } else if (event.type == SDL_KEYDOWN) {
                read_key_press(angle_pointeur, pointeur_squareX, pointeur_squareY, event.key.keysym.sym, etat_clavier);
            }
            else if (event.type == SDL_KEYUP ) {
                read_key_release(angle_pointeur, pointeur_squareX, pointeur_squareY, event.key.keysym.sym, etat_clavier);

            }
        }
        if (etat_clavier->right == 1) {angle = get_new_angle(angle,-9);}
        if (etat_clavier->left == 1) {angle = get_new_angle(angle,9);}
        if (etat_clavier->up == 1) {deplacement_x_y(angle, pointeur_squareX, pointeur_squareY);}
        // Efface le contenu précédent
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Dessine le carré à sa nouvelle position
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect rect = { squareX - 10, squareY - 10, SQUARE_SIZE, SQUARE_SIZE };
        SDL_RenderDrawRect(renderer, &rect);

        // Rafraîchissement de l'écran
        SDL_RenderPresent(renderer);
        SDL_Delay(32);
    }

    // Libération de la mémoire et fermeture de SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}

