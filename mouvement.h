#ifndef MOUVEMENT_H
#define MOUVEMENT_H
#include "liste.h"

/*Déplacement*/
typedef struct mouvement
{
    float posX;
    float posY;
    float speedX;
    float speedY;
    float accelerationX;
    float accelerationY;
    float forceX;
    float forceY;
    float angularForce;
    float angularAcceleration;
    float angularSpeed;
    float angle;
    float direction;
    float vitesse;
    float vitesse_rotation;

} Mouvement;

extern Mouvement *create_mouvement(void);
extern Mouvement *create_a_mouvement(double posX, double posY, double direction, double vitesse, double vitesse_rotation, double angle);
extern Mouvement *delete_mouvement(Mouvement *mouv);
extern void rotate(Mouvement *mouv, double angle);
extern void update_mouvement(Mouvement *mouv, Liste asteroids);
extern Mouvement *copy_mouvement(Mouvement *mouv);

#endif
