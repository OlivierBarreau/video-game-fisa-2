#if !defined(VAISSEAU_H)
#define VAISSEAU_H
#include "mouvement.h"
#include "controlleur.h"
#include "liste.h"

typedef struct vaisseau
{
    Mouvement *mouv;
    int masse;
    int taille;
} Vaisseau;

typedef struct direction_arrow
{
    float posX;
    float posY;
    float angle;
    float scale;
} Direction_arrow;

extern Vaisseau *create_vaisseau();
extern void update_vaisseau(Vaisseau *v, Controlleur *c, float deltaTime);
void delete_vaisseau(Vaisseau *v);

extern Direction_arrow *create_direction_arrow();
extern void update_direction_arrow(Direction_arrow *d, Vaisseau *v);
extern int check_collision(Vaisseau *v, Liste asteroids);

#endif // VAISSEAU_H
