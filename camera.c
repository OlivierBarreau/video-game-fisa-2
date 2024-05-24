#include <stdlib.h>
#include <stdio.h>
#include "environnement.h"
#include "vaisseau.h"
#include "liste.h"
#include "asteroid.h"
#include "mouvement.h"
#include "graphic.h"
#include "camera.h"


Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic)
{
    Camera *camera = calloc(1, sizeof(Camera));
    camera->env = set_env_offset(vaisseau, environnement, graphic);
    camera->vaisseau = set_vaisseau_offset(vaisseau, graphic);

    return camera;
}


//Crée le nouvel environnement avec les nouvelles positions des asteroids par rapport
// à celle du vaisseau centré sur la fenêtre
Environnement *set_env_offset(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic)
{
     Environnement *env_camera = calloc(1, sizeof(Environnement));

     Liste asteroids = environnement->asteroids;
     int i = 0;

     while(i != 10)
     {
        
        Asteroid *asteroid_camera = calloc(1, sizeof(Asteroid));
        asteroid_camera->mouv = calloc(1, sizeof(Mouvement));
        

        set_mouvement_offset(asteroid_camera->mouv, ((Asteroid *)asteroids->object)->mouv, vaisseau, graphic);
        asteroid_camera->dommage = ((Asteroid *)asteroids->object)->dommage;
        asteroid_camera->taille = ((Asteroid *)asteroids->object)->taille;
        asteroid_camera->texture_id = ((Asteroid *)asteroids->object)->texture_id;
        asteroid_camera->png = ((Asteroid *)asteroids->object)->png;
        asteroid_camera->masse = ((Asteroid *)asteroids->object)->masse;

        liste_insert(asteroid_camera, env_camera->asteroids);
        asteroids = asteroids->next;
        i++;
     }


     env_camera->fond = environnement->fond;
     env_camera->nb_asteroid = environnement->nb_asteroid;
     env_camera->asteroids = environnement->asteroids;
     
     return env_camera;

}

Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic)
{

    Vaisseau *vaisseau_camera = calloc(1, sizeof(Vaisseau));
    float center_x = graphic->long_fenetre/2;
    float center_y = graphic->haut_fenetre/2;
    vaisseau_camera->mouv = calloc(1, sizeof(Mouvement));
    vaisseau_camera->mouv->posX = center_x;
    vaisseau_camera->mouv->posY = center_y;

    vaisseau_camera->masse = vaisseau->masse;
    vaisseau_camera->taille = vaisseau->taille;

    return vaisseau_camera;
}


void set_mouvement_offset(Mouvement *object_camera, Mouvement *object,Vaisseau *vaisseau, Graphic *graphic)
{
    float center_x = graphic->long_fenetre/2;
    float center_y = graphic->haut_fenetre/2;

    //distance du vaisseau par rapport au centre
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


void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic)
{
    camera->env = set_env_offset(vaisseau, environnement, graphic);
}

void update_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic)
{
    float center_x = graphic->long_fenetre/2;
    float center_y = graphic->haut_fenetre/2;
    vaisseau->mouv->posX = center_x;
    vaisseau->mouv->posY = center_y;
}


void delete_camera(Camera *camera)
{
    delete_vaisseau(camera->vaisseau);
    environnement_delete(camera->env);
    free(camera);
}