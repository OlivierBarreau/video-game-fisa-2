#include <stdlib.h>
#include <stdio.h>
#include "environnement.h"
#include "vaisseau.h"
#include "liste.h"
#include "asteroid.h"
#include "mouvement.h"
#include "graphic.h"
#include "camera.h"

Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic,
                      Projectile **projectiles, Bullet **bullets, float posX, float posY)
{
    Camera *camera = calloc(1, sizeof(Camera));
    camera->env = set_env_offset(environnement, graphic, posX, posY);
    camera->vaisseau = set_vaisseau_offset(vaisseau, graphic, posX, posY);
    camera->projectiles = set_projectiles_offset(projectiles, graphic, posX, posY);
    camera->bullets = set_bullets_offset(bullets, graphic, posX, posY);
    return camera;
}

// Crée le nouvel environnement avec les nouvelles positions des asteroids par rapport
//  à celle du vaisseau centré sur la fenêtre
Environnement *set_env_offset(Environnement *environnement, Graphic *graphic, float posX, float posY)
{
    Environnement *env_camera = calloc(1, sizeof(Environnement));

    Liste asteroids = environnement->asteroids;
    env_camera->asteroids = create_liste();

    while (asteroids)
    {
        Asteroid *asteroid_camera = calloc(1, sizeof(Asteroid));
        asteroid_camera->mouv = calloc(1, sizeof(Mouvement));

        set_mouvement_offset(asteroid_camera->mouv, ((Asteroid *)asteroids->object)->mouv, graphic, posX, posY);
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

    env_camera->fond = copy_background(environnement->fond);
    env_camera->nb_asteroid = environnement->nb_asteroid;

    return env_camera;
}

Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic, float posX, float posY)
{

    Vaisseau *vaisseau_camera = calloc(1, sizeof(Vaisseau));

    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    float camera_offset_x = vaisseau->mouv->posX - posX;
    float camera_offset_y = vaisseau->mouv->posY - posY;

    vaisseau_camera->mouv = calloc(1, sizeof(Mouvement));
    vaisseau_camera->mouv->posX = camera_offset_x + center_x;
    vaisseau_camera->mouv->posY = camera_offset_y + center_y;
    vaisseau_camera->mouv->direction = vaisseau->mouv->direction;
    vaisseau_camera->mouv->angle = vaisseau->mouv->angle;
    vaisseau_camera->mouv->forceX = vaisseau->mouv->forceX;
    vaisseau_camera->mouv->forceY = vaisseau->mouv->forceY;
    vaisseau_camera->mouv->speedX = vaisseau->mouv->speedX;
    vaisseau_camera->mouv->speedY = vaisseau->mouv->speedY;
    vaisseau_camera->mouv->angularAcceleration = vaisseau->mouv->angularAcceleration;
    vaisseau_camera->mouv->angularForce = vaisseau->mouv->angularForce;
    vaisseau_camera->mouv->angularSpeed = vaisseau->mouv->angularSpeed;

    vaisseau_camera->masse = vaisseau->masse;
    vaisseau_camera->taille = vaisseau->taille;

    return vaisseau_camera;
}

Projectile **set_projectiles_offset(Projectile **projectiles, Graphic *graphic, float posX, float posY)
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
            Projectile *projectile_camera = set_projectile_offset(projectiles[i], graphic, posX, posY);
            if (projectile_camera != NULL)
            {
                add_projectile(projectile_camera, projectiles_camera);
            }
        }
    }
    return projectiles_camera;
}

Projectile *set_projectile_offset(Projectile *projectile, Graphic *graphic, float posX, float posY)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // Distance du vaisseau par rapport au centre
    float camera_offset_x = center_x - posX;
    float camera_offset_y = center_y - posY;

    Projectile *projectile_camera = (Projectile *)calloc(1, sizeof(Projectile));
    if (projectile_camera == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    projectile_camera->posX = projectile->posX + camera_offset_x;
    projectile_camera->posY = projectile->posY + camera_offset_y;
    projectile_camera->texture = projectile->texture;
    projectile_camera->masse = projectile->masse;
    projectile_camera->active = projectile->active;
    projectile_camera->angle = projectile->angle;
    projectile_camera->taille = projectile->taille;
    projectile_camera->fire_power = projectile->fire_power;
    projectile_camera->speedX = projectile->speedX;
    projectile_camera->speedY = projectile->speedY;
    projectile_camera->time_alive = projectile->time_alive;

    return projectile_camera;
}

Bullet **set_bullets_offset(Bullet **bullets, Graphic *graphic, float posX, float posY)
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
            Bullet *bullet_camera = set_bullet_offset(bullets[i], graphic, posX, posY);
            if (bullet_camera != NULL)
            {
                add_bullet(bullet_camera, bullets_camera);
            }
        }
    }
    return bullets_camera;
}

Bullet *set_bullet_offset(Bullet *bullet, Graphic *graphic, float posX, float posY)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // Distance du vaisseau par rapport au centre
    float camera_offset_x = center_x - posX;
    float camera_offset_y = center_y - posY;

    Bullet *bullet_camera = (Bullet *)calloc(1, sizeof(Bullet));
    if (bullet_camera == NULL)
    {
        // Handle memory allocation failure
        return NULL;
    }

    bullet_camera->posX = bullet->posX + camera_offset_x;
    bullet_camera->posY = bullet->posY + camera_offset_y;
    bullet_camera->texture = bullet->texture;
    bullet_camera->masse = bullet->masse;
    bullet_camera->active = bullet->active;
    bullet_camera->angle = bullet->angle;
    bullet_camera->taille = bullet->taille;
    bullet_camera->time_alive = bullet->time_alive;

    return bullet_camera;
}

void set_mouvement_offset(Mouvement *object_camera, Mouvement *object, Graphic *graphic, float posX,
                          float posY)
{
    float center_x = graphic->long_fenetre / 2;
    float center_y = graphic->haut_fenetre / 2;

    // distance du vaisseau par rapport au centre
    float camera_offset_x = center_x - posX;
    float camera_offset_y = center_y - posY;

    object_camera->posX = object->posX + camera_offset_x;
    object_camera->posY = object->posY + camera_offset_y;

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

    object_camera->forceX = object->forceX;
    object_camera->forceY = object->forceY;
}

void update_vaisseau_offset(Vaisseau *vaisseau_camera, Vaisseau *vaisseau, Graphic *graphic, float posX,
                            float posY)
{
    float center_x = 0;
    float center_y = 0;
    if (graphic)
    {
        center_x = graphic->long_fenetre / 2;
        center_y = graphic->haut_fenetre / 2;
    }

    if (vaisseau_camera && vaisseau)
    {
        float camera_offset_x = vaisseau->mouv->posX - posX;
        float camera_offset_y = vaisseau->mouv->posY - posY;

        vaisseau_camera->mouv->posX = camera_offset_x + center_x;
        vaisseau_camera->mouv->posY = camera_offset_y + center_y;
        vaisseau_camera->mouv->direction = vaisseau->mouv->direction;
        vaisseau_camera->mouv->angle = vaisseau->mouv->angle;
        vaisseau_camera->mouv->forceX = vaisseau->mouv->forceX;
        vaisseau_camera->mouv->forceY = vaisseau->mouv->forceY;
        vaisseau_camera->mouv->speedX = vaisseau->mouv->speedX;
        vaisseau_camera->mouv->speedY = vaisseau->mouv->speedY;
        vaisseau_camera->mouv->angularAcceleration = vaisseau->mouv->angularAcceleration;
        vaisseau_camera->mouv->angularForce = vaisseau->mouv->angularForce;
        vaisseau_camera->mouv->angularSpeed = vaisseau->mouv->angularSpeed;

        vaisseau_camera->masse = vaisseau->masse;
        vaisseau_camera->taille = vaisseau->taille;
        vaisseau_camera->Thrust = vaisseau->Thrust;
        vaisseau_camera->Angular_thrust = vaisseau->Angular_thrust;
        vaisseau_camera->missiles_restant = vaisseau->missiles_restant;
        vaisseau_camera->balles_restantes = vaisseau->balles_restantes;
        vaisseau_camera->nb_asteroid_destroyed = vaisseau->nb_asteroid_destroyed;
        vaisseau_camera->time_alive = vaisseau->time_alive;
        vaisseau_camera->score = vaisseau->score;
    }
}

void update_env_offset(Environnement *env_camera, Environnement *env, Graphic *graphic, float posX,
                       float posY)
{
    Liste ast_cam_list = env_camera->asteroids;
    Liste ast_list = env->asteroids;
    while (ast_list && ast_cam_list)
    {

        Asteroid *asteroid = (Asteroid *)ast_list->object;
        Asteroid *asteroid_camera = (Asteroid *)ast_cam_list->object;

        set_mouvement_offset(asteroid_camera->mouv, asteroid->mouv, graphic, posX, posY);

        asteroid_camera->dommage = asteroid->dommage;
        asteroid_camera->taille = asteroid->taille;
        asteroid_camera->texture_id = asteroid->texture_id;
        asteroid_camera->png = asteroid->png;
        asteroid_camera->masse = asteroid->masse;
        asteroid_camera->life_point = asteroid->life_point;
        asteroid_camera->lifebar_time_alive = asteroid->lifebar_time_alive;
        asteroid_camera->show_lifebar = asteroid->show_lifebar;

        ast_list = ast_list->next;
        ast_cam_list = ast_cam_list->next;
    }

    env_camera->fond = env->fond;
    env_camera->nb_asteroid = env->nb_asteroid;
}

void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic,
                   Projectile **projectiles, Bullet **bullets, float posX, float posY)
{
    update_env_offset(camera->env, environnement, graphic, posX, posY);
    update_vaisseau_offset(camera->vaisseau, vaisseau, graphic, posX, posY);
    camera->projectiles = set_projectiles_offset(projectiles, graphic, posX, posY);
    camera->bullets = set_bullets_offset(bullets, graphic, posX, posY);
}

void delete_camera_projectiles(Projectile **projectiles)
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
    free(projectiles);
}

void delete_camera_bullets(Bullet **bullets)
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
    free(bullets);
}

void delete_camera(Camera *camera)
{
    delete_vaisseau(camera->vaisseau);
    delete_environnement(camera->env);
    delete_camera_projectiles(camera->projectiles);
    delete_camera_bullets(camera->bullets);
    free(camera);
}
