#include "mouvement.h"
#include "tool_box.h"
#include "asteroid.h"

/*Effectuer une rotation d'un angle donné*/
void rotate(Mouvement *mouv, double angle)
{
    double x = mouv->posX;
    double y = mouv->posY;

    mouv->posX = cos(angle) * x - sin(angle) * y;
    mouv->posY = sin(angle) * x + cos(angle) * y;
}

Mouvement *create_mouvement(void)
{
    // Asteroid déplacement
    Mouvement *de = calloc(1, sizeof(Mouvement));
    de->posX = 0;
    de->posY = 0;
    de->direction = 0;
    de->vitesse = 0;
    de->angle = 0;
    de->vitesse_rotation = 0;
    return de;
}

Mouvement *create_a_mouvement(double posX, double posY, double direction, double vitesse, double vitesse_rotation, double angle)
{
    // Asteroid déplacement
    Mouvement *de = calloc(1, sizeof(Mouvement));
    de->posX = posX;
    de->posY = posY;
    de->direction = direction;
    de->vitesse = vitesse;
    de->vitesse_rotation = vitesse_rotation;
    de->angle = angle;
    return de;
}

Mouvement *copy_mouvement(Mouvement *mouv)
{
    // Asteroid déplacement
    Mouvement *de = calloc(1, sizeof(Mouvement));
    de->posX = mouv->posX;
    de->posY = mouv->posY;
    de->speedX = mouv->speedX;
    de->speedY = mouv->speedY;
    de->accelerationX = mouv->accelerationX;
    de->accelerationY = mouv->accelerationY;
    de->forceX = mouv->forceX;
    de->forceY = mouv->forceY;
    de->angularForce = mouv->angularForce;
    de->angularAcceleration = mouv->angularAcceleration;
    de->angularSpeed = mouv->angularSpeed;
    de->angle = mouv->angle;
    de->direction = mouv->direction;
    de->vitesse = mouv->vitesse;
    de->vitesse_rotation = mouv->vitesse_rotation;
    return de;
}

Mouvement *delete_mouvement(Mouvement *mouv)
{
    if (mouv)
    {
        mouv->posX = 0;
        mouv->posY = 0;
        mouv->direction = 0;
        mouv->vitesse = 0;
        mouv->angle = 0;
        free(mouv);
    }
    return (Mouvement *)NULL;
}

void update_mouvement(Mouvement *mouv, Liste asteroids)
{
    const double epsilon = 0.01;  // small value to avoid extreme forces
    const double max_force = 500; // maximum force to avoid extreme acceleration
    mouv->forceX = 0;
    mouv->forceY = 0;

    // Calculate the Force to apply to the asteroid based on the gravitational pull of the other asteroids
    while (asteroids)
    {
        Asteroid *ast_tmp = ((Asteroid *)asteroids->object);

        double dx = ast_tmp->mouv->posX - mouv->posX;
        double dy = ast_tmp->mouv->posY - mouv->posY;
        double distance_squared = dx * dx + dy * dy + epsilon; // Add epsilon to avoid extreme forces

        double force = ast_tmp->taille * 2 * constante_gravitationnelle / distance_squared;

        // Cap the force to a maximum value
        if (force > max_force)
        {
            force = max_force;
        }

        double distance = sqrt(distance_squared);
        double forceX = force * (dx / distance);
        double forceY = force * (dy / distance);

        mouv->forceX += forceX;
        mouv->forceY += forceY;

        asteroids = asteroids->next;
    }

    double temps = 0.050; // seconds
    if (mouv)
    {
        // Update the speed of the asteroid
        mouv->speedX += mouv->forceX * temps;
        mouv->speedY += mouv->forceY * temps;

        // Update the position of the asteroid
        mouv->posX += mouv->speedX * temps;
        mouv->posY += mouv->speedY * temps;

        mouv->angle += mouv->vitesse_rotation;
    }
}
