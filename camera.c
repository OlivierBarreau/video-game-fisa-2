#include <stdlib.h>
#include <stdio.h>
#include "environnement.h"
#include "vaisseau.h"
#include "liste.h"
#include "asteroid.h"
#include "mouvement.h"
#include "graphic.h"
#include "camera.h"
#include "arsenal.h"

Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, Projectile **projectiles, Bullet **bullets)
{
    Camera *camera = calloc(1, sizeof(Camera));
    camera->env = set_env_offset(vaisseau, environnement, graphic);
    camera->vaisseau = set_vaisseau_offset(vaisseau, graphic);
    camera->projectiles = set_projectiles_offset(projectiles, graphic, vaisseau);
    camera->bullets = set_bullets_offset(bullets, graphic, vaisseau);
    return camera;
}

// Crée le nouvel environnement avec les nouvelles positions des asteroids par rapport
//  à celle du vaisseau centré sur la fenêtre
Environnement *set_env_offset(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic)
{
    Environnement *env_camera = calloc(1, sizeof(Environnement));

    Liste asteroids = environnement->asteroids;
    env_camera->asteroids = liste_create();

    while (asteroids)
    {

        Asteroid *asteroid_camera = calloc(1, sizeof(Asteroid));
        asteroid_camera->mouv = calloc(1, sizeof(Mouvement));

        // printf("asteroid->mouv->posX %f\n", ((Asteroid *)asteroids->object)->mouv->posX);
        set_mouvement_offset(asteroid_camera->mouv, ((Asteroid *)asteroids->object)->mouv, vaisseau, graphic);
        // printf("asteroid_camera->mouv->posX %f\n", asteroid_camera->mouv->posX);
        asteroid_camera->dommage = ((Asteroid *)asteroids->object)->dommage;
        asteroid_camera->taille = ((Asteroid *)asteroids->object)->taille;
        asteroid_camera->texture_id = ((Asteroid *)asteroids->object)->texture_id;
        asteroid_camera->png = ((Asteroid *)asteroids->object)->png;
        asteroid_camera->masse = ((Asteroid *)asteroids->object)->masse;
        asteroid_camera->life_point = ((Asteroid *)asteroids->object)->life_point;
        asteroid_camera->lifebar_time_alive = ((Asteroid *)asteroids->object)->lifebar_time_alive;
        asteroid_camera->show_lifebar = ((Asteroid *)asteroids->object)->show_lifebar;

        insert_liste(asteroid_camera, env_camera->asteroids);
        asteroids = asteroids->next;
    }

    env_camera->fond = environnement->fond;
    env_camera->nb_asteroid = environnement->nb_asteroid;

    return env_camera;
}

Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic)
{

    Vaisseau *vaisseau_camera = calloc(1, sizeof(Vaisseau));

    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;
    vaisseau_camera->mouv = calloc(1, sizeof(Mouvement));
    vaisseau_camera->mouv->posX = center_x;
    vaisseau_camera->mouv->posY = center_y;
    vaisseau_camera->mouv->direction = vaisseau->mouv->direction;
    vaisseau_camera->mouv->angle = vaisseau->mouv->angle;
    vaisseau_camera->mouv->forceX = vaisseau->mouv->forceX;
    vaisseau_camera->mouv->forceY = vaisseau->mouv->forceY;
    vaisseau_camera->mouv->speedX = vaisseau->mouv->speedX;
    vaisseau_camera->mouv->speedY = vaisseau->mouv->speedY;
    vaisseau_camera->mouv->angularAcceleration = vaisseau->mouv->angularAcceleration;
    vaisseau_camera->mouv->angularForce = vaisseau->mouv->angularForce;
    vaisseau_camera->mouv->angularSpeed = vaisseau->mouv->angularSpeed;
    // printf("center_x %f\n", center_x);
    // printf("vaisseau_camera->mouv->posX %f\n", vaisseau_camera->mouv->posX);
    // printf("vaisseau->mouv->posX %f\n", vaisseau->mouv->posX);
    // printf("graphic->long_fenetre %d\n", graphic->long_fenetre);

    vaisseau_camera->masse = vaisseau->masse;
    vaisseau_camera->taille = vaisseau->taille;

    return vaisseau_camera;
}

Projectile *set_projectile_offset(Projectile *projectile, Graphic *graphic, Vaisseau *vaisseau)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // Distance du vaisseau par rapport au centre
    float vaisseau_offset_x = center_x - vaisseau->mouv->posX;
    float vaisseau_offset_y = center_y - vaisseau->mouv->posY;

    Projectile *projectile_camera = (Projectile *)calloc(1, sizeof(Projectile));
    if (projectile_camera == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    projectile_camera->posX = projectile->posX + vaisseau_offset_x;
    projectile_camera->posY = projectile->posY + vaisseau_offset_y;
    // printf("projectile_camera->posX %f\n", projectile_camera->posX);
    projectile_camera->texture = projectile->texture;
    projectile_camera->masse = projectile->masse;
    projectile_camera->active = projectile->active;
    projectile_camera->angle = projectile->angle;
    projectile_camera->taille = projectile->taille;

    return projectile_camera;
}

Projectile **set_projectiles_offset(Projectile **projectiles, Graphic *graphic, Vaisseau *vaisseau)
{
    Projectile **projectiles_camera = (Projectile **)calloc(MAX_MISSILE, sizeof(Projectile *));
    if (projectiles_camera == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    for (int i = 0; i < MAX_MISSILE; i++)
    {
        if (projectiles[i] != NULL)
        {
            Projectile *projectile_camera = (Projectile *)calloc(1, sizeof(Projectile));
            projectile_camera = set_projectile_offset(projectiles[i], graphic, vaisseau);
            if (projectile_camera != NULL)
            {
                add_projectile(projectile_camera, projectiles_camera);
            }
        }
    }
    return projectiles_camera;
}

Bullet *set_bullet_offset(Bullet *bullet, Graphic *graphic, Vaisseau *vaisseau)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // Distance du vaisseau par rapport au centre
    float vaisseau_offset_x = center_x - vaisseau->mouv->posX;
    float vaisseau_offset_y = center_y - vaisseau->mouv->posY;

    Bullet *bullet_camera = (Bullet *)calloc(1, sizeof(Bullet));
    if (bullet_camera == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    bullet_camera->posX = bullet->posX + vaisseau_offset_x;
    bullet_camera->posY = bullet->posY + vaisseau_offset_y;
    bullet_camera->texture = bullet->texture;
    bullet_camera->masse = bullet->masse;
    bullet_camera->active = bullet->active;
    bullet_camera->angle = bullet->angle;
    bullet_camera->taille = bullet->taille;
    bullet_camera->time_alive = bullet->time_alive;

    return bullet_camera;
}

Bullet **set_bullets_offset(Bullet **bullets, Graphic *graphic, Vaisseau *vaisseau)
{
    Bullet **bullets_camera = (Bullet **)calloc(MAX_BULLETS, sizeof(Bullet *));
    if (bullets_camera == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (bullets[i] != NULL)
        {
            Bullet *bullet_camera = (Bullet *)calloc(1, sizeof(Bullet));
            bullet_camera = set_bullet_offset(bullets[i], graphic, vaisseau);
            if (bullet_camera != NULL)
            {
                add_bullet(bullet_camera, bullets_camera);
            }
        }
    }
    return bullets_camera;
}

void set_mouvement_offset(Mouvement *object_camera, Mouvement *object, Vaisseau *vaisseau, Graphic *graphic)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // distance du vaisseau par rapport au centre
    float vaisseau_offset_x = center_x - vaisseau->mouv->posX;
    float vaisseau_offset_y = center_y - vaisseau->mouv->posY;

    object_camera->posX = object->posX + vaisseau_offset_x;
    object_camera->posY = object->posY + vaisseau_offset_y;

    object_camera->angularAcceleration = object->angularAcceleration;
    object_camera->angularForce = object->angularForce;
    object_camera->angularSpeed = object->angularSpeed;
    object_camera->speedX = object->speedX;
    object_camera->speedY = object->speedY;

    object_camera->accelerationX = object->accelerationX;
    object_camera->accelerationY = object->accelerationY;

    object_camera->angle = object->angle;
    object_camera->direction = object->direction;
    object_camera->vitesse = object->vitesse;
    object_camera->vitesse_rotation = object->vitesse_rotation;
}

void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, Projectile **projectiles, Bullet **bullets)
{
    camera->env = set_env_offset(vaisseau, environnement, graphic);
    camera->vaisseau = set_vaisseau_offset(vaisseau, graphic);
    camera->projectiles = set_projectiles_offset(projectiles, graphic, vaisseau);
    camera->bullets = set_bullets_offset(bullets, graphic, vaisseau);
}

void update_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // printf("center_x %f\n", center_x);
    // printf("vaisseau->mouv->posX %f\n", vaisseau->mouv->posX);
    vaisseau->mouv->posX = center_x;
    vaisseau->mouv->posY = center_y;
}

void delete_camera(Camera *camera)
{
    delete_vaisseau(camera->vaisseau);
    free(camera);
}
