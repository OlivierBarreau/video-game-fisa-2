#include "arsenal.h"
#include "stdlib.h"
#include "mouvement.h"
#include "tool_box.h"

// Function to create and initialize a projectile based on the ship's current state
Projectile *create_projectile(Vaisseau *v, SDL_Renderer *renderer)
{
    Projectile *p = (Projectile *)malloc(sizeof(Projectile));
    if (p == NULL)
    {
        fprintf(stderr, "Error allocating memory for the projectile\n");
        return NULL;
    }

    // Initialize the attributes of the projectile
    p->posX = v->mouv->posX;
    p->posY = v->mouv->posY;
    p->angle = v->mouv->angle;
    p->time_alive = 0;
    p->active = 1; // Mark the projectile as active
    p->taille = 100;
    p->fire_power = 4;

    // Set the speed of the projectile based on the ship's current speed and angle
    p->speedX = v->mouv->speedX + cos(v->mouv->angle) * MISSILE_SPEED;
    p->speedY = v->mouv->speedY - sin(v->mouv->angle) * MISSILE_SPEED;

    // Load the projectile image
    SDL_Surface *tempSurface = SDL_LoadBMP("images/Missile_2_Flying_000.bmp"); // Ensure this path is correct
    if (!tempSurface)
    {
        fprintf(stderr, "Error loading projectile image: %s\n", SDL_GetError());
        free(p);
        return NULL;
    }
    p->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface); // Free the surface after creating texture

    if (!p->texture)
    {
        fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
        free(p);
        return NULL;
    }

    return p;
}

// Function to add a new projectile to the array
void add_projectile(Projectile *p, Projectile **projectiles)
{
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        if (projectiles[i] == NULL)
        {
            projectiles[i] = p;
            return;
        }
    }
    fprintf(stderr, "Reached maximum projectile limit.\n");
}

void update_projectile(Projectile *p, float deltaTime)
{
    // Update the projectile's position based on its speed
    p->posX += p->speedX * deltaTime;
    p->posY += p->speedY * deltaTime;
    p->speedX += p->speedX + missile_acceleration * cos(p->angle) * deltaTime;
    p->speedY += p->speedY - missile_acceleration * sin(p->angle) * deltaTime;

    // Update the projectile's time alive
    p->time_alive += deltaTime;
}

// Update all active projectiles
void update_projectiles(float deltaTime, Projectile **projectiles)
{
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        if (projectiles[i] != NULL && projectiles[i]->active)
        {
            projectiles[i]->posX += projectiles[i]->speedX * deltaTime;
            projectiles[i]->posY += projectiles[i]->speedY * deltaTime;

            // increase projectile speed
            projectiles[i]->speedX += cos(projectiles[i]->angle) * missile_acceleration * deltaTime;
            projectiles[i]->speedY -= sin(projectiles[i]->angle) * missile_acceleration * deltaTime;

            projectiles[i]->time_alive += deltaTime;
            if (projectiles[i]->time_alive >= MISSILE_LIFETIME)
            {
                projectiles[i]->active = 0; // Deactivate the projectile
            }
        }
        else if (projectiles[i] != NULL && !projectiles[i]->active)
        {
            SDL_DestroyTexture(projectiles[i]->texture);
            free(projectiles[i]);
            projectiles[i] = NULL;
        }
    }
}

// Draw all active projectiles
void draw_projectiles(SDL_Renderer *renderer, Projectile **projectiles)
{
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        if (projectiles[i] != NULL && projectiles[i]->active)
        {
            SDL_Rect dstRect = {(int)projectiles[i]->posX - 138 / 10, (int)projectiles[i]->posY - 517 / 10, 138 / 5, 517 / 5};
            SDL_RenderCopyEx(renderer, projectiles[i]->texture, NULL, &dstRect, -(projectiles[i]->angle * 180.0 / M_PI) + 90, NULL, SDL_FLIP_NONE);
        }
    }
}

// Cleanup all projectiles
void cleanup_projectiles(Projectile **projectiles)
{
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        if (projectiles[i] != NULL)
        {
            SDL_DestroyTexture(projectiles[i]->texture);
            free(projectiles[i]);
            projectiles[i] = NULL;
        }
    }
}

// Bullets

// Function to create and initialize a bullet based on the ship's current state
Bullet *create_bullet(Vaisseau *v, SDL_Renderer *renderer)
{
    Bullet *b = (Bullet *)malloc(sizeof(Bullet));
    if (b == NULL)
    {
        fprintf(stderr, "Error allocating memory for the bullet\n");
        return NULL;
    }

    // Initialize the attributes of the bullet
    b->posX = v->mouv->posX;
    b->posY = v->mouv->posY;
    b->angle = v->mouv->angle;
    b->time_alive = 0;
    b->active = 1; // Mark the bullet as active
    b->taille = 30;
    b->fire_power = 1;

    // Set the speed of the bullet based on the ship's current speed and angle
    b->speedX = v->mouv->speedX + cos(v->mouv->angle) * bullets_speed;
    b->speedY = v->mouv->speedY - sin(v->mouv->angle) * bullets_speed;

    // Load the bullet image
    SDL_Surface *tempSurface = SDL_LoadBMP("images/bullet.bmp"); // Ensure this path is correct
    if (!tempSurface)
    {
        fprintf(stderr, "Error loading bullet image: %s\n", SDL_GetError());
        free(b);
        return NULL;
    }
    b->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface); // Free the surface after creating texture

    if (!b->texture)
    {
        fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
        free(b);
        return NULL;
    }

    return b;
}

// function to add a new bullet to the array
void add_bullet(Bullet *b, Bullet **bullets)
{
    for (int i = 0; i < max_bullets; i++)
    {
        if (bullets[i] == NULL)
        {
            bullets[i] = b;
            return;
        }
    }
    fprintf(stderr, "Reached maximum bullet limit.\n");
}

// Update all active bullets
void update_bullets(float deltaTime, Bullet **bullets)
{
    for (int i = 0; i < max_bullets; i++)
    {
        if (bullets[i] != NULL && bullets[i]->active)
        {
            bullets[i]->posX += bullets[i]->speedX * deltaTime;
            bullets[i]->posY += bullets[i]->speedY * deltaTime;
            bullets[i]->time_alive += deltaTime;
            if (bullets[i]->time_alive >= MISSILE_LIFETIME)
            {
                bullets[i]->active = 0; // Deactivate the bullet
            }
        }
        else if (bullets[i] != NULL && !bullets[i]->active)
        {
            SDL_DestroyTexture(bullets[i]->texture);
            free(bullets[i]);
            bullets[i] = NULL;
        }
    }
}

// Draw all active bullets
void draw_bullets(SDL_Renderer *renderer, Bullet **bullets)
{
    for (int i = 0; i < max_bullets; i++)
    {
        if (bullets[i] != NULL && bullets[i]->active)
        {
            SDL_Rect dstRect = {(int)bullets[i]->posX - 10, (int)bullets[i]->posY - 25, 20, 50}; // Centering the bullet image
            SDL_RenderCopyEx(renderer, bullets[i]->texture, NULL, &dstRect, -(bullets[i]->angle * 180.0 / M_PI) + 90, NULL, SDL_FLIP_NONE);
        }
    }
}

// Cleanup all bullets
void cleanup_bullets(Bullet **bullets)
{
    for (int i = 0; i < max_bullets; i++)
    {
        if (bullets[i] != NULL)
        {
            SDL_DestroyTexture(bullets[i]->texture);
            free(bullets[i]);
            bullets[i] = NULL;
        }
    }
}

void handle_bullet_firing(Clavier *keyboard, Vaisseau *ship, SDL_Renderer *renderer, Bullet **bullets)
{
    static Uint32 lastBulletTime = 0;

    if (keyboard->down)
    {
        Uint32 currentTime = SDL_GetTicks(); // Get current time in milliseconds
        if (currentTime - lastBulletTime >= bullets_cooldown * 1000)
        {
            Bullet *newBullet = create_bullet(ship, renderer);
            if (newBullet != NULL)
            {
                add_bullet(newBullet, bullets);
                lastBulletTime = currentTime; // Update last bullet shot time
            }
        }
    }
}

int check_collision(Vaisseau *v, Liste asteroids, Projectile **projectiles, Bullet **bullets)
{
    while (asteroids)
    {
        Asteroid *ast_tmp = ((Asteroid *)asteroids->object);
        float posxA = ast_tmp->mouv->posX;
        float posyA = ast_tmp->mouv->posY;

        // Projectiles
        for (int i = 0; i < MAX_MISSILE; i++)
        {
            Projectile *p = projectiles[i];
            if (p == NULL || !p->active)
            {
                continue;
            }

            float posxM = p->posX;
            float posyM = p->posY;
            float l = sqrt(pow(posxM - posxA, 2) + pow(posyM - posyA, 2));

            if (l < ast_tmp->taille + p->taille / 2)
            {
                ast_tmp->live_point -= p->fire_power;
                p->time_alive = 999;
            }
        }

        // bullets
        for (int i = 0; i < max_bullets; i++)
        {
            Bullet *b = bullets[i];
            if (b == NULL || !b->active)
            {
                continue;
            }

            float posxM = b->posX;
            float posyM = b->posY;
            float l = sqrt(pow(posxM - posxA, 2) + pow(posyM - posyA, 2));

            if (l < ast_tmp->taille + b->taille / 2)
            {
                ast_tmp->live_point -= b->fire_power;
                b->time_alive = 999;
            }
        }

        float posxV = v->mouv->posX;
        // float posxA = ((Asteroid *)asteroids->object)->mouv->posX;
        float posyV = v->mouv->posY;
        // float posyA = ((Asteroid *)asteroids->object)->mouv->posY;
        float l = sqrt(pow(posxV - posxA, 2) + pow(posyV - posyA, 2));
        // printf("dist : %f\n", l);
        // printf("taille ast : %f\n", ast_tmp->taille);
        // printf("taille v : %f\n", v->taille);
        // printf("taille sum : %f\n", v->taille + ast_tmp->taille);
        if (l < v->taille + ast_tmp->taille / 2)
        {
            return true;
        }
        asteroids = asteroids->next;
    }
    return false;
}
