#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {   // Structure declaration
  int up;           // fleche haut
  int left;         // fleche gauche
  int right;        // fleche droite
}Keyboard_state; // End the structure with a semicolon



int deplacement_x_y_ship(int angle,int *pointeur_shipX, int *pointeur_shipY) {
    const float PI=3.141593;
    double angle_rad = (angle*PI/180); //Convert degree to radian
    int deplacement_x=round(cos(angle_rad)*8); //deplacement in x direction (pixels)
    int deplacement_y=round(sin(angle_rad)*8); //deplacement in y direction (pixels)
    *pointeur_shipX += deplacement_x;
    *pointeur_shipY -= deplacement_y;
    return 0;
    }



int get_new_angle(int angle,int variation) {
    int new_angle = angle+variation; //Ajoute la variation d'angle a l'ancien angle
    return ((new_angle+360)%360); //Return le nouvel angle modulo 360 degres (de 0 à 36)
}

void read_key_press(int *angle, int* pointeur_shipX, int *pointeur_shipY, SDL_Keycode key, Keyboard_state *etat_clavier) {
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
                        *pointeur_shipX = 320;
                        *pointeur_shipY = 240;
                        break;

                    default:
                        break;
                }
}

void read_key_release(int *angle, SDL_Keycode key, Keyboard_state *etat_clavier) {
    switch (key) {
                    case SDLK_UP:
                        etat_clavier->up = 0;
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

    int window_Hight = 800;
    int window_Width = 600;

    int shipX = (window_Hight/2)-64;
    int shipY = (window_Width/2)-64;
    int * pointeur_shipX = &shipX;
    int * pointeur_shipY = &shipY;

    int angle = 0;
    int * angle_pointeur = &angle;





    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Création de la fenêtre
    window = SDL_CreateWindow("Fenêtre avec carré", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                800, 600, SDL_WINDOW_SHOWN);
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
    
    Keyboard_state *etat_clavier;
    etat_clavier = malloc(sizeof(Keyboard_state));
    etat_clavier->left = 0;
    etat_clavier->up = 0;
    etat_clavier->right = 0;


    SDL_Surface* image = SDL_LoadBMP("vaisseau.bmp");
    if(!image)
        {
            printf("Erreur de chargement de l'image : %s",SDL_GetError());
            return -1;
        }
    SDL_Texture* monImage = SDL_CreateTextureFromSurface(renderer,image);  //La texture monImage contient maintenant l'image importée
    SDL_FreeSurface(image); //Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface



    while (running) {
        
        // Gestion des événements
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) { //Quitter la fenetre
                running = 0;
            } else if (event.type == SDL_KEYDOWN) {
                read_key_press(angle_pointeur, pointeur_shipX, pointeur_shipY, event.key.keysym.sym, etat_clavier);
            }
            else if (event.type == SDL_KEYUP ) {
                read_key_release(angle_pointeur, event.key.keysym.sym, etat_clavier);

            }
        }
        if (etat_clavier->right == 1) {angle = get_new_angle(angle,-6);}
        if (etat_clavier->left == 1) {angle = get_new_angle(angle,6);}
        if (etat_clavier->up == 1) {deplacement_x_y_ship(angle, pointeur_shipX, pointeur_shipY);}
        
        // Efface le contenu précédent
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);


        // Dessiner l'image
        SDL_Rect dstRect = { shipX, shipY, 128, 128 }; // Définir la position et la taille de l'image sur le rendu
        //SDL_RenderCopy(renderer, monImage, NULL, &dstRect); // Copier la texture sur le rendu
        SDL_Point center = { dstRect.w / 2, dstRect.h / 2 }; // Centre de rotation (centre de l'image)
        SDL_RenderCopyEx(renderer, monImage, NULL, &dstRect, -angle+90, &center, SDL_FLIP_NONE);
        // Rafraîchissement de l'écran
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Rafraichissement toutes les 16 secondes soit environ 60 images par seconde
    }

    // Libération de la mémoire et fermeture de SDL
    SDL_DestroyTexture(monImage);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}

