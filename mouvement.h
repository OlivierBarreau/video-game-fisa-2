#ifndef MOUVEMENT_H
#define MOUVEMENT_H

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

extern Mouvement *create_mouvement();
extern Mouvement *create_a_mouvement(double posX, double posY, double direction, double vitesse, double vitesse_rotation, double angle);
extern Mouvement *mouvement_delete(Mouvement *mouv);
extern void rotate(Mouvement *mouv, double angle);
extern void mouvement_update(Mouvement *mouv);

#endif