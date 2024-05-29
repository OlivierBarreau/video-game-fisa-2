#include "arsenal.h"
#include "stdlib.h"
#include "mouvement.h"
#include "tool_box.h"
#include <SDL_mixer.h>

// Missiles

// Fonction pour créer et initialiser un projectile en fonction de l'état actuel du vaisseau
Projectile *create_projectile(Vaisseau *v, SDL_Renderer *renderer)
{
    Projectile *p = (Projectile *)malloc(sizeof(Projectile));
    if (p == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de mémoire pour le projectile\n");
        return NULL;
    }

    // Initialiser les attributs du projectile
    p->posX = v->mouv->posX;
    p->posY = v->mouv->posY;
    p->angle = v->mouv->angle;
    p->time_alive = 0;
    p->active = 1; // Marquer le projectile comme actif
    p->taille = 100;
    p->fire_power = 4;

    // Définir la vitesse du projectile en fonction de la vitesse et de l'angle actuels du vaisseau
    p->speedX = v->mouv->speedX + cos(v->mouv->angle) * MISSILE_SPEED;
    p->speedY = v->mouv->speedY - sin(v->mouv->angle) * MISSILE_SPEED;

    // Charger l'image du projectile
    SDL_Surface *tempSurface = SDL_LoadBMP("images/Missile_2_Flying_000.bmp");
    if (!tempSurface)
    {
        fprintf(stderr, "Erreur lors du chargement de l'image du projectile : %s\n", SDL_GetError());
        free(p);
        return NULL;
    }
    p->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface); // Libérer la surface après la création de la texture

    if (!p->texture)
    {
        fprintf(stderr, "Erreur lors de la création de la texture à partir de la surface : %s\n", SDL_GetError());
        free(p);
        return NULL;
    }

    return p;
}

// Fonction pour ajouter un nouveau projectile au tableau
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

// Fonction pour mettre à jour un projectile
void update_projectile(Projectile *p, float deltaTime)
{
    // Mettre à jour la position du projectile en fonction de sa vitesse avec le principe d'Euler
    p->posX += p->speedX * deltaTime;
    p->posY += p->speedY * deltaTime;
    p->speedX += p->speedX + MISSILE_ACCELERATION * cos(p->angle) * deltaTime;
    p->speedY += p->speedY - MISSILE_ACCELERATION * sin(p->angle) * deltaTime;

    // Mettre à jour le temps de vie du projectile
    p->time_alive += deltaTime;
}

// Fonction pour mettre à jour tous les projectiles actifs
void update_projectiles(float deltaTime, Projectile **projectiles)
{
    // Parcourir tous les projectiles
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        // Vérifier si le projectile est actif
        if (projectiles[i] != NULL && projectiles[i]->active)
        {
            // Mettre à jour la position du projectile en fonction de sa vitesse avec le principe d'Euler
            projectiles[i]->posX += projectiles[i]->speedX * deltaTime;
            projectiles[i]->posY += projectiles[i]->speedY * deltaTime;

            // Mettre à jour la vitesse du projectile en fonction de l'angle et de l'accélération du missile avec le principe d'Euler
            projectiles[i]->speedX += cos(projectiles[i]->angle) * MISSILE_ACCELERATION * deltaTime;
            projectiles[i]->speedY -= sin(projectiles[i]->angle) * MISSILE_ACCELERATION * deltaTime;

            // Mettre à jour le temps de vie du projectile
            projectiles[i]->time_alive += deltaTime;
            if (projectiles[i]->time_alive >= MISSILE_LIFETIME)
            {
                projectiles[i]->active = 0; // Désactiver le projectile
            }
        }
        // Si le projectile n'est pas actif, le détruire
        else if (projectiles[i] != NULL && !projectiles[i]->active)
        {
            SDL_DestroyTexture(projectiles[i]->texture);
            free(projectiles[i]);
            projectiles[i] = NULL;
        }
    }
}

// Fonction pour dessiner tous les projectiles actifs
void draw_projectiles(SDL_Renderer *renderer, Projectile **projectiles)
{
    // Parcourir tous les projectiles
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        // Vérifier si le projectile est actif
        if (projectiles[i] != NULL && projectiles[i]->active)
        {
            // Dessiner le projectile
            SDL_Rect dstRect = {(int)projectiles[i]->posX - 138 / 10, (int)projectiles[i]->posY - 517 / 10, 138 / 5, 517 / 5};
            SDL_RenderCopyEx(renderer, projectiles[i]->texture, NULL, &dstRect, -(projectiles[i]->angle * 180.0 / M_PI) + 90, NULL, SDL_FLIP_NONE);
        }
    }
}

// Fonction pour nettoyer tous les projectiles
void cleanup_projectiles(Projectile **projectiles)
{
    // Parcourir tous les projectiles
    for (int i = 0; i < MAX_MISSILE; i++)
    {
        // Vérifier si le projectile est actif
        if (projectiles[i] != NULL)
        {
            // Détruire la texture du projectile et libérer la mémoire
            SDL_DestroyTexture(projectiles[i]->texture);
            free(projectiles[i]);
            projectiles[i] = NULL;
        }
    }
}

// Fonction pour gérer le tir des balles
void handle_missile_firing(Clavier *keyboard, Vaisseau *ship, SDL_Renderer *renderer, Projectile **projectiles, Mix_Chunk *missile)
{
    static Uint32 lastmissileTime = 0;
    if (keyboard->space && ship->missiles_restant > 0)
    {
        Uint32 currentTime = SDL_GetTicks(); // le temps actuel en millisecondes
        // Vérifier si le temps écoulé depuis le dernier tir est supérieur au temps de recharge des missiles
        if (currentTime - lastmissileTime >= MISSILE_COOLDOWN * 1000)
        {
            Projectile *newProjectile = create_projectile(ship, renderer);
            if (newProjectile != NULL)
            {
                // Charger le son du missile
                Mix_PlayChannel(2, missile, 0);
                add_projectile(newProjectile, projectiles);
                lastmissileTime = currentTime; // Mettre à jour le temps du dernier tir
                ship->missiles_restant--;
            }
        }
    }
}

// Balles

// Fonction pour créer et initialiser une balle en fonction de l'état actuel du vaisseau
Bullet *create_bullet(Vaisseau *v, SDL_Renderer *renderer)
{
    Bullet *b = (Bullet *)malloc(sizeof(Bullet));
    if (b == NULL)
    {
        fprintf(stderr, "Error allocating memory for the bullet\n");
        return NULL;
    }

    // initialise les attributs de la balle
    b->posX = v->mouv->posX;
    b->posY = v->mouv->posY;
    b->angle = v->mouv->angle;
    b->time_alive = 0;
    b->active = 1;
    b->taille = 30;
    b->fire_power = 1;

    b->speedX = v->mouv->speedX + cos(v->mouv->angle) * BULLETS_SPEED;
    b->speedY = v->mouv->speedY - sin(v->mouv->angle) * BULLETS_SPEED;

    // Charge l'image de la balle
    SDL_Surface *tempSurface = SDL_LoadBMP("images/bullet.bmp");
    if (!tempSurface)
    {
        fprintf(stderr, "Error loading bullet image: %s\n", SDL_GetError());
        free(b);
        return NULL;
    }
    b->texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
    SDL_FreeSurface(tempSurface); // libère la surface après la création de la texture

    if (!b->texture)
    {
        fprintf(stderr, "Error creating texture from surface: %s\n", SDL_GetError());
        free(b);
        return NULL;
    }

    return b;
}

// Ajoute une nouvelle balle au tableau
void add_bullet(Bullet *b, Bullet **bullets)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (bullets[i] == NULL)
        {
            bullets[i] = b;
            return;
        }
    }
    // fprintf(stderr, "Reached maximum bullet limit.\n");
}

// Met à jour toutes les balles actives
void update_bullets(float deltaTime, Bullet **bullets)
{
    // Parcourir toutes les balles
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        // Vérifier si la balle est active
        if (bullets[i] != NULL && bullets[i]->active)
        {
            // Mettre à jour la position de la balle en fonction de sa vitesse avec le principe d'Euler
            bullets[i]->posX += bullets[i]->speedX * deltaTime;
            bullets[i]->posY += bullets[i]->speedY * deltaTime;
            bullets[i]->time_alive += deltaTime;
            if (bullets[i]->time_alive >= MISSILE_LIFETIME)
            {
                bullets[i]->active = 0; // Désactiver la balle
            }
        }
        // Si la balle n'est pas active, la détruire
        else if (bullets[i] != NULL && !bullets[i]->active)
        {
            SDL_DestroyTexture(bullets[i]->texture);
            free(bullets[i]);
            bullets[i] = NULL;
        }
    }
}

// Dessine toutes les balles actives
void draw_bullets(SDL_Renderer *renderer, Bullet **bullets)
{
    // Parcourir toutes les balles
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        // Vérifier si la balle est active
        if (bullets[i] != NULL && bullets[i]->active)
        {
            // Dessiner la balle
            SDL_Rect dstRect = {(int)bullets[i]->posX - 10, (int)bullets[i]->posY - 25, 20, 50}; // Position et taille de la balle
            SDL_RenderCopyEx(renderer, bullets[i]->texture, NULL, &dstRect, -(bullets[i]->angle * 180.0 / M_PI) + 90, NULL, SDL_FLIP_NONE);
        }
    }
}

// Nettoie toutes les balles
void cleanup_bullets(Bullet **bullets)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (bullets[i] != NULL)
        {
            SDL_DestroyTexture(bullets[i]->texture);
            free(bullets[i]);
            bullets[i] = NULL;
        }
    }
}

// Fonction pour gérer le tir des balles
void handle_bullet_firing(Clavier *keyboard, Vaisseau *ship, SDL_Renderer *renderer, Bullet **bullets, Mix_Chunk *bullet)
{
    static Uint32 lastBulletTime = 0;

    if (keyboard->down && ship->balles_restantes > 0)
    {
        Uint32 currentTime = SDL_GetTicks(); // le temps actuel en millisecondes
        // Vérifier si le temps écoulé depuis le dernier tir est supérieur au temps de recharge des balles
        if (currentTime - lastBulletTime >= BULLETS_COOLDOWN * 1000)
        {
            Bullet *newBullet = create_bullet(ship, renderer);

            if (newBullet != NULL)
            {
                add_bullet(newBullet, bullets);
                // Charger le son du laser
                Mix_PlayChannel(3, bullet, 0);
                lastBulletTime = currentTime; // Mettre à jour le temps du dernier tir
                ship->balles_restantes--;
            }
        }
    }
}

// Fonction pour vérifier les collisions entre le vaisseau et les astéroïdes. Et les collisions entre les projectiles et les astéroïdes
int check_collision(Vaisseau *v, Liste asteroids, Projectile **projectiles, Bullet **bullets)
{
    // Parcourir tous les astéroïdes
    while (asteroids)
    {
        // récupérer les coordonnées de l'astéroïde
        Asteroid *ast_tmp = ((Asteroid *)asteroids->object);
        float posxA = ast_tmp->mouv->posX;
        float posyA = ast_tmp->mouv->posY;

        // Missiles
        for (int i = 0; i < MAX_MISSILE; i++)
        {
            Projectile *p = projectiles[i];
            if (p == NULL || !p->active)
            {
                continue;
            }

            // Calculer la distance entre le missile et l'astéroïde
            float posxM = p->posX;
            float posyM = p->posY;
            float l = sqrt(pow(posxM - posxA, 2) + pow(posyM - posyA, 2));

            // Vérifier si la distance est inférieure à la somme des rayons des deux objets
            if (l < ast_tmp->taille + p->taille / 2)
            {
                // Réduire les points de vie de l'astéroïde en fonction de la puissance de feu du missile
                ast_tmp->life_point -= p->fire_power;
                ast_tmp->show_lifebar = true;

                // Désactiver le missile
                p->time_alive = 999;

                v->score += 100;
                v->nb_asteroid_destroyed++;
            }
        }

        // balles
        // Parcourir toutes les balles
        for (int i = 0; i < MAX_BULLETS; i++)
        {
            Bullet *b = bullets[i];
            if (b == NULL || !b->active)
            {
                continue;
            }

            // Calculer la distance entre la balle et l'astéroïde
            float posxM = b->posX;
            float posyM = b->posY;
            float l = sqrt(pow(posxM - posxA, 2) + pow(posyM - posyA, 2));

            if (l < ast_tmp->taille + b->taille / 2)
            {
                ast_tmp->life_point -= b->fire_power;
                ast_tmp->show_lifebar = true;
                b->time_alive = 999;

                v->score += 100;
                v->nb_asteroid_destroyed++;
            }
        }

        // Vérifier la collision entre le vaisseau et l'astéroïde
        float posxV = v->mouv->posX;
        float posyV = v->mouv->posY;
        float l = sqrt(pow(posxV - posxA, 2) + pow(posyV - posyA, 2));
        if (l < v->taille + ast_tmp->taille / 2)
        {
            return true; // Collision détectée
        }
        asteroids = asteroids->next; // Passer à l'astéroïde suivant
    }
    return false; // Pas de collision détectée
}
