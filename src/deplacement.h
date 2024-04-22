#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

/*Déplacement*/
typedef struct deplacement
{
    double posX;
    double posY;
    double direction;
    double angle;
    double vitesse;
    double vitesse_rotation;
} Deplacement;

extern Deplacement *create_deplacement();
extern Deplacement *create_a_deplacement(double posX, double posY, double direction, double vitesse, double vitesse_rotation, double angle);
extern Deplacement *deplacement_delete(Deplacement *mouv);
extern void rotate(Deplacement *mouv, double angle);
extern void deplacement_update(Deplacement *mouv);

#endif
