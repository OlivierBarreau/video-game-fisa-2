#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <math.h>
#include <time.h>
#include "mouvement.h"

// Define constants for thrust and angular thrust
#define THRUST 500.0f
#define ANGULAR_THRUST 3.0f
#define M_PI 3.14159265358979323846

#define MISSILE_SPEED 400.0f
#define COOLDOWN 3 // cooldown in seconds
#define MISSILE_LIFETIME 6 // lifetime of a projectile in seconds
#define MAX_MISSILE 5  // Maximum number of projectiles

#define max_bullets 100
#define bullets_cooldown 0.5
#define bullets_speed 500.0f


#define window_Hight 800
#define window_Width 600




// Array of projectile pointers
projectile* projectiles[MAX_MISSILE] = { NULL };

// Array of bullets pointers
bullet* bullets[max_bullets] = { NULL };

//function to add a new bullet to the array
void add_bullet(bullet* b) {
    for (int i = 0; i < max_bullets; i++) {
        if (bullets[i] == NULL) {
            bullets[i] = b;
            return;
        }
    }
    fprintf(stderr, "Reached maximum bullet limit.\n");
}

// Update all active bullets
void update_bullets(float deltaTime, SDL_Renderer* renderer) {
    for (int i = 0; i < max_bullets; i++) {
        if (bullets[i] != NULL && bullets[i]->active) {
            bullets[i]->PosX += bullets[i]->speedX * deltaTime;
            bullets[i]->PosY += bullets[i]->speedY * deltaTime;
            bullets[i]->time_alive += deltaTime;
            if (bullets[i]->time_alive >= MISSILE_LIFETIME) {
                bullets[i]->active = 0;  // Deactivate the bullet
            }
        } else if (bullets[i] != NULL && !bullets[i]->active) {
            SDL_DestroyTexture(bullets[i]->texture);
            free(bullets[i]);
            bullets[i] = NULL;
        }
    }
}

// Draw all active bullets
void draw_bullets(SDL_Renderer* renderer) {
    for (int i = 0; i < max_bullets; i++) {
        if (bullets[i] != NULL && bullets[i]->active) {
            SDL_Rect dstRect = { (int)bullets[i]->PosX, (int)bullets[i]->PosY, 20, 50 };
            SDL_RenderCopyEx(renderer, bullets[i]->texture, NULL, &dstRect, -(bullets[i]->angle * 180.0 / M_PI)+90, NULL, SDL_FLIP_NONE);
        }
    }
}

// Cleanup all bullets
void cleanup_bullets() {
    for (int i = 0; i < max_bullets; i++) {
        if (bullets[i] != NULL) {
            SDL_DestroyTexture(bullets[i]->texture);
            free(bullets[i]);
            bullets[i] = NULL;
        }
    }
}

// Function to create and initialize a bullet based on the ship's current state
bullet* create_bullet(vaisseau* v, SDL_Renderer* renderer) {

    bullet* b = (bullet*) malloc(sizeof(bullet));
    if (b == NULL) {
        fprintf(stderr, "Error allocating memory for the bullet\n");
        return NULL;
    }

    // Initialize the attributes of the bullet
    b->PosX = v->PosX;
    b->PosY = v->PosY;
    b->angle = v->angle;
    b->time_alive = 0;
    b->active = 1;  // Mark the bullet as active

    // Set the speed of the bullet based on the ship's current speed and angle
    b->speedX = v->speedX + cos(v->angle) * bullets_speed;
    b->speedY = v->speedY - sin(v->angle) * bullets_speed;

    // Load the bullet image
    SDL_Surface* tempSurface = SDL_LoadBMP("bullet.bmp");  // Ensure this path is correct
    if (!tempSurface) {
        fprintf(stderr, "Error loading bullet image: %s\n", SDL_GetError());
        free(b);
        return NULL;
    }
    b->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface);  // Free the surface after creating texture

    if (!b->texture) {
        fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
        free(b);
        return NULL;
    }

    return b;
}


// Function to add a new projectile to the array
void add_projectile(projectile* p) {
    for (int i = 0; i < MAX_MISSILE; i++) {
        if (projectiles[i] == NULL) {
            projectiles[i] = p;
            return;
        }
    }
    fprintf(stderr, "Reached maximum projectile limit.\n");
}

// Update all active projectiles
void update_projectiles(float deltaTime, SDL_Renderer* renderer) {
    for (int i = 0; i < MAX_MISSILE; i++) {
        if (projectiles[i] != NULL && projectiles[i]->active) {
            projectiles[i]->PosX += projectiles[i]->speedX * deltaTime;
            projectiles[i]->PosY += projectiles[i]->speedY * deltaTime;
            projectiles[i]->time_alive += deltaTime;
            if (projectiles[i]->time_alive >= MISSILE_LIFETIME) {
                projectiles[i]->active = 0;  // Deactivate the projectile
            }
        } else if (projectiles[i] != NULL && !projectiles[i]->active) {
            SDL_DestroyTexture(projectiles[i]->texture);
            free(projectiles[i]);
            projectiles[i] = NULL;
        }
    }
}

// Draw all active projectiles
void draw_projectiles(SDL_Renderer* renderer) {
    for (int i = 0; i < MAX_MISSILE; i++) {
        if (projectiles[i] != NULL && projectiles[i]->active) {
            SDL_Rect dstRect = { (int)projectiles[i]->PosX, (int)projectiles[i]->PosY, 200, 200 };
            SDL_RenderCopyEx(renderer, projectiles[i]->texture, NULL, &dstRect, -(projectiles[i]->angle * 180.0 / M_PI)+90, NULL, SDL_FLIP_NONE);
        }
    }
}




// Cleanup all projectiles
void cleanup_projectiles() {
    for (int i = 0; i < MAX_MISSILE; i++) {
        if (projectiles[i] != NULL) {
            SDL_DestroyTexture(projectiles[i]->texture);
            free(projectiles[i]);
            projectiles[i] = NULL;
        }
    }
}


vaisseau* create_vaisseau() {
    vaisseau* v = malloc(sizeof(vaisseau));
    if (v == NULL) {
        fprintf(stderr, "Erreur lors de l'allocation de mémoire pour le vaisseau\n");
        return NULL;
    }
    // Initialiser les attributs du vaisseau
    v->PosX = window_Width/2;
    v->PosY = window_Hight/2;
    v->speedX = 0;
    v->speedY = 0;
    v->accelerationX = 0;
    v->accelerationY = 0;
    v->ForceX = 0;
    v->ForceY = 0;
    v->angularForce = 0;
    v->angularAcceleration = 0;
    v->angularSpeed = 0;
    v->angle = 0;
    v->masse = 1;
    return v;
}


direction_arrow* create_direction_arrow() {
    direction_arrow* d = malloc(sizeof(direction_arrow));
    if (d == NULL) {
        fprintf(stderr, "Erreur lors de l'allocation de mémoire pour la direction_arrow\n");
        return NULL;
    }
    // Initialiser les attributs de la direction_arrow
    d->PosX = 0;
    d->PosY = 0;
    d->angle = 0;
    d->scale = 1;
    return d;
}

// Function to create and initialize a projectile based on the ship's current state
projectile* create_projectile(vaisseau* v, SDL_Renderer* renderer) {
    projectile* p = (projectile*) malloc(sizeof(projectile));
    if (p == NULL) {
        fprintf(stderr, "Error allocating memory for the projectile\n");
        return NULL;
    }

    // Initialize the attributes of the projectile
    p->PosX = v->PosX;
    p->PosY = v->PosY;
    p->angle = v->angle;
    p->time_alive = 0;
    p->active = 1;  // Mark the projectile as active

    // Set the speed of the projectile based on the ship's current speed and angle
    p->speedX = v->speedX + cos(v->angle) * MISSILE_SPEED;
    p->speedY = v->speedY - sin(v->angle) * MISSILE_SPEED;

    // Load the projectile image
    SDL_Surface* tempSurface = SDL_LoadBMP("Missile_2_Flying_000.bmp");  // Ensure this path is correct
    if (!tempSurface) {
        fprintf(stderr, "Error loading projectile image: %s\n", SDL_GetError());
        free(p);
        return NULL;
    }
    p->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface);  // Free the surface after creating texture

    if (!p->texture) {
        fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
        free(p);
        return NULL;
    }

    return p;
}

void update_projectile(projectile* p, float deltaTime) {
    // Update the projectile's position based on its speed
    p->PosX += p->speedX * deltaTime;
    p->PosY += p->speedY * deltaTime;

    // Update the projectile's time alive
    p->time_alive += deltaTime;
}


void update_vaisseau(vaisseau* v, clavier* c, float deltaTime) {
    // Apply linear force in the direction the ship is facing when up key is pressed
    if (c->up) {
        v->ForceX += cos(v->angle) * THRUST;
        v->ForceY -= sin(v->angle) * THRUST;
    }

    // Apply angular force when left or right keys are pressed
    if (c->left) {
        v->angularForce += ANGULAR_THRUST;
    }
    if (c->right) {
        v->angularForce -= ANGULAR_THRUST;
    }

    // Update the vaisseau's angular acceleration based on angular force and mass (assuming mass affects angular acceleration)
    v->angularAcceleration = v->angularForce / v->masse;

    // Update the vaisseau's angular speed and angle
    v->angularSpeed += v->angularAcceleration * deltaTime;
    v->angle += v->angularSpeed * deltaTime;

    // Normalize the angle to stay within 0 to 2*PI radians
    while (v->angle > 2 * M_PI) {
        v->angle -= 2 * M_PI;
    }
    while (v->angle < 0) {
        v->angle += 2 * M_PI;
    }

    // Update the vaisseau's linear speed based on force and mass
    v->speedX += (v->ForceX / v->masse) * deltaTime;
    v->speedY += (v->ForceY / v->masse) * deltaTime;

    // Update the vaisseau's position
    v->PosX += v->speedX * deltaTime;
    v->PosY += v->speedY * deltaTime;

    // Reset forces for the next frame
    v->ForceX = 0;
    v->ForceY = 0;
    v->angularForce = 0; // Reset the angular force as well
}


void update_direction_arrow(direction_arrow* d, vaisseau* v) {
    // Update the direction arrow's position to be at the ship's position
    d->PosX = v->PosX;
    d->PosY = v->PosY;

    // Update the direction arrow's angle to match the speed direction of the ship
    if (v->speedX == 0 && v->speedY == 0) {
        // If the ship is not moving, keep the arrow pointing in the same direction
        d->angle = v->angle;
    } else {
        // Otherwise, update the arrow's angle to match the speed direction
        d->angle = atan2(-v->speedY, v->speedX);
}
}




clavier* create_clavier() {
    clavier* c = malloc(sizeof(clavier));
    if (c == NULL) {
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



int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event event;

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

     SDL_Surface* image = SDL_LoadBMP("vaisseau.bmp");
    if(!image)
        {
            printf("Erreur de chargement de l'image : %s",SDL_GetError());
            return -1;
        }
    SDL_Texture* monImage = SDL_CreateTextureFromSurface(renderer,image);  //La texture monImage contient maintenant l'image importée
    SDL_FreeSurface(image); //Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    SDL_Surface* image2 = SDL_LoadBMP("direction_arrow.bmp");
    if(!image2)
        {
            printf("Erreur de chargement de l'image : %s",SDL_GetError());
            return -1;
        }
    SDL_Texture* monImage2 = SDL_CreateTextureFromSurface(renderer,image2);  //La texture monImage contient maintenant l'image importée
    SDL_FreeSurface(image2); //Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    
    // Create a ship, keyboard state, and direction arrow
    vaisseau* ship = create_vaisseau(); // Create a ship
    clavier* keyboard = create_clavier(); // Create a keyboard state
    direction_arrow* arrow = create_direction_arrow(); // Create a direction arrow
    float deltaTime = 0.016f; // Time step for the simulation, approximately 60 frames per second

    // Define a rectangle to represent the ship
    SDL_Rect shipRect;
    shipRect.w = 50; // Ship width
    shipRect.h = 50; // Ship height

    // Define a rectangle to represent the arrow
    SDL_Rect arrowRect;
    arrowRect.w = 30; // Arrow width
    arrowRect.h = 150; // Arrow height


    // Boucle principale
    int running = 1;
    while (running) {
        // Gestion des événements
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT: // Quitter la fenetre
                    running = 0;
                    break;
                case SDL_KEYDOWN:
                    // Process key down events here...
                    if (event.key.keysym.sym == SDLK_UP) keyboard->up = 1;
                    if (event.key.keysym.sym == SDLK_LEFT) keyboard->left = 1;
                    if (event.key.keysym.sym == SDLK_RIGHT) keyboard->right = 1;
                    if (event.key.keysym.sym == SDLK_SPACE) {
                        // Create and add a new projectile if space bar is pressed
                        projectile* newProjectile = create_projectile(ship, renderer);
                        if (newProjectile != NULL) {
                            add_projectile(newProjectile);
                        }
                    }
                    if (event.key.keysym.sym == SDLK_DOWN) {
                        // Create and add a new bullet if space bar is pressed
                        bullet* newBullet = create_bullet(ship, renderer);
                        if (newBullet != NULL) {
                            add_bullet(newBullet);
                        }
                    }
                    break;
                case SDL_KEYUP:
                    // Process key up events here...
                    if (event.key.keysym.sym == SDLK_UP) keyboard->up = 0;
                    if (event.key.keysym.sym == SDLK_LEFT) keyboard->left = 0;
                    if (event.key.keysym.sym == SDLK_RIGHT) keyboard->right = 0;
                    break;

                
            }
        }


        // Update the ship's position before drawing
update_vaisseau(ship, keyboard, deltaTime);
update_direction_arrow(arrow, ship);

// Clear the renderer with a black color
SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
SDL_RenderClear(renderer);

// Convert ship's angle from radians to degrees for SDL_RenderCopyEx
double angleInDegrees = ship->angle * (180.0 / M_PI);
double angleInDegrees2 = arrow->angle * (180.0 / M_PI);

// Set ship rectangle position to be the center of the ship
shipRect.x = (int)(ship->PosX) - shipRect.w / 2; // Adjust if the ship's position represents its center
shipRect.y = (int)(ship->PosY) - shipRect.h / 2; // Adjust accordingly


// Draw the ship image with correct rotation
// Adjust dstRect for ship to center the ship image
SDL_Rect dstRect = { (int)(ship->PosX) - 64, (int)(ship->PosY) - 64, 128, 128 }; // Centering the 128x128 ship image
SDL_Point center = { 64, 64 }; // Rotation center exactly in the middle of dstRect
SDL_RenderCopyEx(renderer, monImage, NULL, &dstRect, -angleInDegrees + 90, &center, SDL_FLIP_NONE);




// Draw the direction arrow image with correct rotation
// Adjust dstRect2 for direction arrow to center the arrow image similarly
// Draw the direction arrow image with correct rotation
// Adjust dstRect2 for direction arrow to center the arrow image similarly
SDL_Rect dstRect2 = { (int)(ship->PosX) - arrowRect.w / 2, (int)(ship->PosY) - arrowRect.h / 2, arrowRect.w, arrowRect.h }; // Centering the arrow image on the same center as the ship
SDL_Point center2 = { arrowRect.w / 2, arrowRect.h / 2 }; // Rotation center exactly in the middle of dstRect2
SDL_RenderCopyEx(renderer, monImage2, NULL, &dstRect2, -angleInDegrees2 + 90, &center2, SDL_FLIP_NONE);


// Update and draw projectiles
update_projectiles(deltaTime, renderer);
draw_projectiles(renderer);

// Update and draw bullets
update_bullets(deltaTime, renderer);
draw_bullets(renderer);



// Update the screen with everything that's been drawn
SDL_RenderPresent(renderer);


        // Delay to limit frame rate
        SDL_Delay(16);
    }


    // Cleanup
    free(ship);
    free(keyboard);
    free(arrow);
    cleanup_projectiles();
    cleanup_bullets();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}