#include "vaisseau.h"
#include "tool_box.h"
#include "mouvement.h"
#include "asteroid.h"

Vaisseau *create_vaisseau()
{
    Vaisseau *v = malloc(sizeof(Vaisseau));

    if (v == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de mémoire pour le vaisseau\n");
        return NULL;
    }

    Mouvement *mouv = calloc(1, sizeof(Mouvement));
    v->mouv = mouv;
    // Initialiser les attributs du vaisseau
    v->mouv->posX = window_Width / 2;
    v->mouv->posY = window_Hight / 2;
    v->mouv->speedX = 0;
    v->mouv->speedY = 0;
    v->mouv->accelerationX = 0;
    v->mouv->accelerationY = 0;
    v->mouv->forceX = 0;
    v->mouv->forceY = 0;
    v->mouv->angularForce = 0;
    v->mouv->angularAcceleration = 0;
    v->mouv->angularSpeed = 0;
    v->mouv->angle = 0;
    v->masse = 1;
    v->taille = 136 / 4;
    return v;
}

void update_vaisseau(Vaisseau *v, Controlleur *c, float deltaTime)
{
    // Apply linear force in the direction the ship is facing when up key is pressed
    if (c->clavier->up)
    {
        v->mouv->forceX += cos(v->mouv->angle) * THRUST;
        v->mouv->forceY -= sin(v->mouv->angle) * THRUST;
    }

    // Apply angular force when left or right keys are pressed
    if (c->clavier->left)
    {
        v->mouv->angularForce += ANGULAR_THRUST;
    }
    if (c->clavier->right)
    {
        v->mouv->angularForce -= ANGULAR_THRUST;
    }

    // Update the vaisseau's angular acceleration based on angular force and mass (assuming mass affects angular acceleration)
    v->mouv->angularAcceleration = v->mouv->angularForce / v->masse;

    // Update the vaisseau's angular speed and angle
    v->mouv->angularSpeed += v->mouv->angularAcceleration * deltaTime;
    v->mouv->angle += v->mouv->angularSpeed * deltaTime;

    // Normalize the angle to stay within 0 to 2*PI radians
    while (v->mouv->angle > 2 * M_PI)
    {
        v->mouv->angle -= 2 * M_PI;
    }
    while (v->mouv->angle < 0)
    {
        v->mouv->angle += 2 * M_PI;
    }

    // Update the vaisseau's linear speed based on force and mass
    v->mouv->speedX += (v->mouv->forceX / v->masse) * deltaTime;
    v->mouv->speedY += (v->mouv->forceY / v->masse) * deltaTime;

    // Update the vaisseau's position
    v->mouv->posX += v->mouv->speedX * deltaTime;
    v->mouv->posY += v->mouv->speedY * deltaTime;

    // Reset forces for the next frame
    v->mouv->forceX = 0;
    v->mouv->forceY = 0;
    v->mouv->angularForce = 0; // Reset the angular force as well
}

void delete_vaisseau(Vaisseau *v)
{
    if (v)
    {
        if (v->mouv)
        {
            free(v->mouv);
        }
        free(v);
    }
}

Direction_arrow *create_direction_arrow()
{
    Direction_arrow *d = calloc(1, sizeof(Direction_arrow));
    if (d == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de mémoire pour la direction_arrow\n");
        return NULL;
    }
    // Initialiser les attributs de la direction_arrow
    d->posX = 0;
    d->posY = 0;
    d->angle = 0;
    d->scale = 1;
    return d;
}

void update_direction_arrow(Direction_arrow *d, Vaisseau *v)
{
    // Update the direction arrow's position to be at the ship's position
    d->posX = v->mouv->posX;
    d->posY = v->mouv->posY;

    // Update the direction arrow's angle to match the speed direction of the ship
    if (v->mouv->speedX == 0 && v->mouv->speedY == 0)
    {
        // If the ship is not moving, keep the arrow pointing in the same direction
        d->angle = v->mouv->angle;
    }
    else
    {
        // Otherwise, update the arrow's angle to match the speed direction
        d->angle = atan2(-v->mouv->speedY, v->mouv->speedX);
    }
}

int check_collision(Vaisseau *v, Liste asteroids)
{
    while (asteroids)
    {
        Asteroid *ast_tmp = ((Asteroid *)asteroids->object);
        float posxV = v->mouv->posX;
        float posxA = ((Asteroid *)asteroids->object)->mouv->posX;
        float posyV = v->mouv->posY;
        float posyA = ((Asteroid *)asteroids->object)->mouv->posY;
        float l = sqrt(pow(posxV - posxA, 2) + pow(posyV - posyA, 2));
        printf("dist : %f\n", l);
        printf("taille ast : %f\n", ast_tmp->taille);
        printf("taille v : %f\n", v->taille);
        printf("taille sum : %f\n", v->taille + ast_tmp->taille);
        if (l < v->taille + ast_tmp->taille / 2)
        {
            return true;
        }
        asteroids = asteroids->next;
    }
    return false;
}
