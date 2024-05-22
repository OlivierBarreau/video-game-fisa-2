#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

/*Déplacement*/
typedef struct mouvement
{
    double posX;
    double posY;
    double direction;
    double angle;
    double vitesse;
    double vitesse_rotation;
} Mouvement;

extern Mouvement *create_deplacement();
extern Mouvement *create_a_deplacement(double posX, double posY, double direction, double vitesse, double vitesse_rotation, double angle);
extern Mouvement *deplacement_delete(Mouvement *mouv);
extern void rotate(Mouvement *mouv, double angle);
extern void deplacement_update(Mouvement *mouv);

#endif
