#if !defined(ARSENAL_H)
#define ARSENAL_H
#include <SDL2/SDL.h>
#include "vaisseau.h"
#include "asteroid.h"
#include <SDL_mixer.h>

typedef struct arsenal
{
    float posX;
    float posY;
    float speedX;
    float speedY;
    float angle;

    float time_alive;
    int active;

    int masse;
    int taille;
    int fire_power;

    SDL_Texture *texture;
} Arsenal;

typedef Arsenal Projectile;
typedef Arsenal Bullet;

// Function to create and initialize a projectile based on the ship's current state
extern Projectile *create_projectile(Vaisseau *v, SDL_Renderer *renderer);

// Function to add a new projectile to the array
extern void add_projectile(Projectile *p, Projectile **projectiles);

// Function to update the projectiles in the array
extern void update_projectile(Projectile *p, float deltaTime);

// Update all active projectiles
extern void update_projectiles(float deltaTime, Projectile **projectiles);

// Draw all active projectiles
extern void draw_projectiles(SDL_Renderer *renderer, Projectile **projectiles);

// Cleanup all projectiles
extern void cleanup_projectiles(Projectile **projectiles);

// Bullets

// Function to create and initialize a bullet based on the ship's current state
extern Bullet *create_bullet(Vaisseau *v, SDL_Renderer *renderer);
// function to add a new bullet to the array
extern void add_bullet(Bullet *b, Bullet **bullets);
// Update all active bullets
extern void update_bullets(float deltaTime, Bullet **bullets);
// Draw all active bullets
extern void draw_bullets(SDL_Renderer *renderer, Bullet **bullets);
// Cleanup all bullets
extern void cleanup_bullets(Bullet **bullets);
// handle projectiles
extern void handle_bullet_firing(Clavier *keyboard, Vaisseau *ship, SDL_Renderer *renderer, Bullet **bullets,Mix_Chunk *bullet);
// Check collision between The ship | the projectiles, the bullets and the asteroid
extern int check_collision(Vaisseau *v, Liste asteroids, Projectile **projectiles, Bullet **bullets);

//handle missile
extern void handle_missile_firing(Clavier *keyboard, Vaisseau *ship, SDL_Renderer *renderer, Projectile **projectiles,Mix_Chunk *missile);

#endif // ARSENAL_H
