#include <stdio.h>
#include <stdlib.h>
#include "mouvement.h"
#include "tool_box.h"

// // Array of projectile pointers
// projectile *projectiles[MAX_MISSILE] = {NULL};

// // Array of bullets pointers
// bullet *bullets[max_bullets] = {NULL};

// // function to add a new bullet to the array
// void add_bullet(bullet *b)
// {
//     for (int i = 0; i < max_bullets; i++)
//     {
//         if (bullets[i] == NULL)
//         {
//             bullets[i] = b;
//             return;
//         }
//     }
//     fprintf(stderr, "Reached maximum bullet limit.\n");
// }

// // Update all active bullets
// void update_bullets(float deltaTime, SDL_Renderer *renderer)
// {
//     for (int i = 0; i < max_bullets; i++)
//     {
//         if (bullets[i] != NULL && bullets[i]->active)
//         {
//             bullets[i]->PosX += bullets[i]->speedX * deltaTime;
//             bullets[i]->PosY += bullets[i]->speedY * deltaTime;
//             bullets[i]->time_alive += deltaTime;
//             if (bullets[i]->time_alive >= MISSILE_LIFETIME)
//             {
//                 bullets[i]->active = 0; // Deactivate the bullet
//             }
//         }
//         else if (bullets[i] != NULL && !bullets[i]->active)
//         {
//             SDL_DestroyTexture(bullets[i]->texture);
//             free(bullets[i]);
//             bullets[i] = NULL;
//         }
//     }
// }

// // Draw all active bullets
// void draw_bullets(SDL_Renderer *renderer)
// {
//     for (int i = 0; i < max_bullets; i++)
//     {
//         if (bullets[i] != NULL && bullets[i]->active)
//         {
//             SDL_Rect dstRect = {(int)bullets[i]->PosX, (int)bullets[i]->PosY, 20, 50};
//             SDL_RenderCopyEx(renderer, bullets[i]->texture, NULL, &dstRect, -(bullets[i]->angle * 180.0 / M_PI) + 90, NULL, SDL_FLIP_NONE);
//         }
//     }
// }

// // Cleanup all bullets
// void cleanup_bullets()
// {
//     for (int i = 0; i < max_bullets; i++)
//     {
//         if (bullets[i] != NULL)
//         {
//             SDL_DestroyTexture(bullets[i]->texture);
//             free(bullets[i]);
//             bullets[i] = NULL;
//         }
//     }
// }

// // Function to create and initialize a bullet based on the ship's current state
// bullet *create_bullet(vaisseau *v, SDL_Renderer *renderer)
// {

//     bullet *b = (bullet *)malloc(sizeof(bullet));
//     if (b == NULL)
//     {
//         fprintf(stderr, "Error allocating memory for the bullet\n");
//         return NULL;
//     }

//     // Initialize the attributes of the bullet
//     b->PosX = v->PosX;
//     b->PosY = v->PosY;
//     b->angle = v->angle;
//     b->time_alive = 0;
//     b->active = 1; // Mark the bullet as active

//     // Set the speed of the bullet based on the ship's current speed and angle
//     b->speedX = v->speedX + cos(v->angle) * bullets_speed;
//     b->speedY = v->speedY - sin(v->angle) * bullets_speed;

//     // Load the bullet image
//     SDL_Surface *tempSurface = SDL_LoadBMP("images/bullet.bmp"); // Ensure this path is correct
//     if (!tempSurface)
//     {
//         fprintf(stderr, "Error loading bullet image: %s\n", SDL_GetError());
//         free(b);
//         return NULL;
//     }
//     b->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
//     SDL_FreeSurface(tempSurface); // Free the surface after creating texture

//     if (!b->texture)
//     {
//         fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
//         free(b);
//         return NULL;
//     }

//     return b;
// }

// // Function to add a new projectile to the array
// void add_projectile(projectile *p)
// {
//     for (int i = 0; i < MAX_MISSILE; i++)
//     {
//         if (projectiles[i] == NULL)
//         {
//             projectiles[i] = p;
//             return;
//         }
//     }
//     fprintf(stderr, "Reached maximum projectile limit.\n");
// }

// // Update all active projectiles
// void update_projectiles(float deltaTime, SDL_Renderer *renderer)
// {
//     for (int i = 0; i < MAX_MISSILE; i++)
//     {
//         if (projectiles[i] != NULL && projectiles[i]->active)
//         {
//             projectiles[i]->PosX += projectiles[i]->speedX * deltaTime;
//             projectiles[i]->PosY += projectiles[i]->speedY * deltaTime;
//             projectiles[i]->time_alive += deltaTime;
//             if (projectiles[i]->time_alive >= MISSILE_LIFETIME)
//             {
//                 projectiles[i]->active = 0; // Deactivate the projectile
//             }
//         }
//         else if (projectiles[i] != NULL && !projectiles[i]->active)
//         {
//             SDL_DestroyTexture(projectiles[i]->texture);
//             free(projectiles[i]);
//             projectiles[i] = NULL;
//         }
//     }
// }

// // Draw all active projectiles
// void draw_projectiles(SDL_Renderer *renderer)
// {
//     for (int i = 0; i < MAX_MISSILE; i++)
//     {
//         if (projectiles[i] != NULL && projectiles[i]->active)
//         {
//             SDL_Rect dstRect = {(int)projectiles[i]->PosX, (int)projectiles[i]->PosY, 200, 200};
//             SDL_RenderCopyEx(renderer, projectiles[i]->texture, NULL, &dstRect, -(projectiles[i]->angle * 180.0 / M_PI) + 90, NULL, SDL_FLIP_NONE);
//         }
//     }
// }

// // Cleanup all projectiles
// void cleanup_projectiles()
// {
//     for (int i = 0; i < MAX_MISSILE; i++)
//     {
//         if (projectiles[i] != NULL)
//         {
//             SDL_DestroyTexture(projectiles[i]->texture);
//             free(projectiles[i]);
//             projectiles[i] = NULL;
//         }
//     }
// }

// vaisseau *create_vaisseau()
// {
//     vaisseau *v = malloc(sizeof(vaisseau));
//     if (v == NULL)
//     {
//         fprintf(stderr, "Erreur lors de l'allocation de mémoire pour le vaisseau\n");
//         return NULL;
//     }
//     // Initialiser les attributs du vaisseau
//     v->PosX = window_Width / 2;
//     v->PosY = window_Hight / 2;
//     v->speedX = 0;
//     v->speedY = 0;
//     v->accelerationX = 0;
//     v->accelerationY = 0;
//     v->ForceX = 0;
//     v->ForceY = 0;
//     v->angularForce = 0;
//     v->angularAcceleration = 0;
//     v->angularSpeed = 0;
//     v->angle = 0;
//     v->masse = 1;
//     return v;
// }

// direction_arrow *create_direction_arrow()
// {
//     direction_arrow *d = malloc(sizeof(direction_arrow));
//     if (d == NULL)
//     {
//         fprintf(stderr, "Erreur lors de l'allocation de mémoire pour la direction_arrow\n");
//         return NULL;
//     }
//     // Initialiser les attributs de la direction_arrow
//     d->PosX = 0;
//     d->PosY = 0;
//     d->angle = 0;
//     d->scale = 1;
//     return d;
// }

// // Function to create and initialize a projectile based on the ship's current state
// projectile *create_projectile(vaisseau *v, SDL_Renderer *renderer)
// {
//     projectile *p = (projectile *)malloc(sizeof(projectile));
//     if (p == NULL)
//     {
//         fprintf(stderr, "Error allocating memory for the projectile\n");
//         return NULL;
//     }

//     // Initialize the attributes of the projectile
//     p->PosX = v->PosX;
//     p->PosY = v->PosY;
//     p->angle = v->angle;
//     p->time_alive = 0;
//     p->active = 1; // Mark the projectile as active

//     // Set the speed of the projectile based on the ship's current speed and angle
//     p->speedX = v->speedX + cos(v->angle) * MISSILE_SPEED;
//     p->speedY = v->speedY - sin(v->angle) * MISSILE_SPEED;

//     // Load the projectile image
//     SDL_Surface *tempSurface = SDL_LoadBMP("images/Missile_2_Flying_000.bmp"); // Ensure this path is correct
//     if (!tempSurface)
//     {
//         fprintf(stderr, "Error loading projectile image: %s\n", SDL_GetError());
//         free(p);
//         return NULL;
//     }
//     p->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
//     SDL_FreeSurface(tempSurface); // Free the surface after creating texture

//     if (!p->texture)
//     {
//         fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
//         free(p);
//         return NULL;
//     }

//     return p;
// }

// void update_projectile(projectile *p, float deltaTime)
// {
//     // Update the projectile's position based on its speed
//     p->PosX += p->speedX * deltaTime;
//     p->PosY += p->speedY * deltaTime;

//     // Update the projectile's time alive
//     p->time_alive += deltaTime;
// }

// void update_vaisseau(vaisseau *v, clavier *c, float deltaTime)
// {
//     // Apply linear force in the direction the ship is facing when up key is pressed
//     if (c->up)
//     {
//         v->ForceX += cos(v->angle) * THRUST;
//         v->ForceY -= sin(v->angle) * THRUST;
//     }

//     // Apply angular force when left or right keys are pressed
//     if (c->left)
//     {
//         v->angularForce += ANGULAR_THRUST;
//     }
//     if (c->right)
//     {
//         v->angularForce -= ANGULAR_THRUST;
//     }

//     // Update the vaisseau's angular acceleration based on angular force and mass (assuming mass affects angular acceleration)
//     v->angularAcceleration = v->angularForce / v->masse;

//     // Update the vaisseau's angular speed and angle
//     v->angularSpeed += v->angularAcceleration * deltaTime;
//     v->angle += v->angularSpeed * deltaTime;

//     // Normalize the angle to stay within 0 to 2*PI radians
//     while (v->angle > 2 * M_PI)
//     {
//         v->angle -= 2 * M_PI;
//     }
//     while (v->angle < 0)
//     {
//         v->angle += 2 * M_PI;
//     }

//     // Update the vaisseau's linear speed based on force and mass
//     v->speedX += (v->ForceX / v->masse) * deltaTime;
//     v->speedY += (v->ForceY / v->masse) * deltaTime;

//     // Update the vaisseau's position
//     v->PosX += v->speedX * deltaTime;
//     v->PosY += v->speedY * deltaTime;

//     // Reset forces for the next frame
//     v->ForceX = 0;
//     v->ForceY = 0;
//     v->angularForce = 0; // Reset the angular force as well
// }

// void update_direction_arrow(direction_arrow *d, vaisseau *v)
// {
//     // Update the direction arrow's position to be at the ship's position
//     d->PosX = v->PosX;
//     d->PosY = v->PosY;

//     // Update the direction arrow's angle to match the speed direction of the ship
//     if (v->speedX == 0 && v->speedY == 0)
//     {
//         // If the ship is not moving, keep the arrow pointing in the same direction
//         d->angle = v->angle;
//     }
//     else
//     {
//         // Otherwise, update the arrow's angle to match the speed direction
//         d->angle = atan2(-v->speedY, v->speedX);
//     }
// }

// clavier *create_clavier()
// {
//     clavier *c = malloc(sizeof(clavier));
//     if (c == NULL)
//     {
//         fprintf(stderr, "Erreur lors de l'allocation de mémoire pour le clavier\n");
//         return NULL;
//     }
//     // Initialiser les attributs du clavier
//     c->up = 0;
//     c->down = 0;
//     c->left = 0;
//     c->right = 0;
//     c->space = 0;
//     c->escape = 0;
//     return c;
// }
