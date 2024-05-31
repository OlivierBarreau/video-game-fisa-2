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
    float Thrust;
    float Angular_thrust;
    int missiles_restant;
    int balles_restantes;
    int nb_asteroid_destroyed;
    float time_alive;
    int score;
} Vaisseau;

typedef struct direction_arrow
{
    float posX;
    float posY;
    float angle;
    float scale;
    SDL_Rect arrowRect;
} Direction_arrow;

extern Vaisseau *create_vaisseau(void);
extern void update_vaisseau(Vaisseau *v, Controlleur *c, float deltaTime);
void delete_vaisseau(Vaisseau *v);

extern Direction_arrow *create_direction_arrow(SDL_Rect arrowRect);
extern void update_direction_arrow(Direction_arrow *d, Vaisseau *v);
extern void delete_direction_arrow(Direction_arrow *d);

#endif // VAISSEAU_H
