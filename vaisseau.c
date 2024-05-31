#include "vaisseau.h"
#include "tool_box.h"
#include "mouvement.h"

Vaisseau *create_vaisseau(void)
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
    v->mouv->posX = WINDOW_WIDTH / 2;
    v->mouv->posY = WINDOW_HEIGHT / 2;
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

    v->missiles_restant = MAX_MISSILE;
    v->balles_restantes = MAX_BULLETS;
    v->nb_asteroid_destroyed = 0;
    v->time_alive = 0;
    v->score = 0;

    return v;
}

// Fonction pour mettre à jour le vaisseau
void update_vaisseau(Vaisseau *v, Controlleur *c, float deltaTime)
{

    // quand la touche pour accélérer est appuyée, on ajoute une force dans la direction de l'angle du vaisseau
    if (c->clavier->up)
    {
        v->mouv->forceX += cos(v->mouv->angle) * THRUST;
        v->mouv->forceY -= sin(v->mouv->angle) * THRUST;
    }

    // Quand les touches pour tourner sont appuyées, on ajoute une force angulaire
    if (c->clavier->left)
    {
        v->mouv->angularForce += ANGULAR_THRUST;
    }
    if (c->clavier->right)
    {
        v->mouv->angularForce -= ANGULAR_THRUST;
    }

    // mettre l'accélération en fonction de la force angulaire et de la masse
    v->mouv->angularAcceleration = v->mouv->angularForce / v->masse;

    // mettre à jour la vitesse angulaire et l'angle en fonction de l'accélération angulaire avec le principe d'Euler
    v->mouv->angularSpeed += v->mouv->angularAcceleration * deltaTime;
    v->mouv->angle += v->mouv->angularSpeed * deltaTime;

    // Normaliser l'angle entre 0 et 2*PI
    while (v->mouv->angle > 2 * PI)
    {
        v->mouv->angle -= 2 * PI;
    }
    while (v->mouv->angle < 0)
    {
        v->mouv->angle += 2 * PI;
    }

    // mettre à jour la vitesses en fonction de la force et de la masse avec le principe d'Euler
    v->mouv->speedX += (v->mouv->forceX / v->masse) * deltaTime;
    v->mouv->speedY += (v->mouv->forceY / v->masse) * deltaTime;

    // si la vitesse dépasse la vitesse maximale, on la remet à la vitesse maximale
    if (v->mouv->speedX > MAX_SPEED)
    {
        v->mouv->speedX = MAX_SPEED;
    }
    if (v->mouv->speedY > MAX_SPEED)
    {
        v->mouv->speedY = MAX_SPEED;
    }
    if (v->mouv->speedX < -MAX_SPEED)
    {
        v->mouv->speedX = -MAX_SPEED;
    }
    if (v->mouv->speedY < -MAX_SPEED)
    {
        v->mouv->speedY = -MAX_SPEED;
    }

    // mettre à jour la position en fonction de la vitesse avec le principe d'Euler
    v->mouv->posX += v->mouv->speedX * deltaTime;
    v->mouv->posY += v->mouv->speedY * deltaTime;

    // remettre les forces à 0 pour la prochaine frame
    v->mouv->forceX = 0;
    v->mouv->forceY = 0;
    v->mouv->angularForce = 0; // Reset the angular force as well

    v->time_alive += deltaTime;
}

// Fonction pour detruire le vaisseau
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

// fonction pour créer la fleche de la direction du mouvement du vaisseau
Direction_arrow *create_direction_arrow(SDL_Rect arrowRect)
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
    d->arrowRect = arrowRect;
    return d;
}

// fonction pour mettre à jour la flèche de direction
void update_direction_arrow(Direction_arrow *d, Vaisseau *v)
{
    // Mettre à jour la position de la flèche de direction pour qu'elle soit à la position du vaisseau
    d->posX = v->mouv->posX;
    d->posY = v->mouv->posY;

    // Mettre à jour l'angle de la flèche de direction pour correspondre à la direction de vitesse du vaisseau
    if (v->mouv->speedX == 0 && v->mouv->speedY == 0)
    {
        // Si le vaisseau ne bouge pas, garder la flèche pointant dans la même direction
        d->angle = v->mouv->angle;
    }
    else
    {
        // Sinon, mettre à jour l'angle de la flèche pour correspondre à la direction de vitesse
        d->angle = atan2(-v->mouv->speedY, v->mouv->speedX);
    }
}

// fonction pour detruires la flèche de direction
void delete_direction_arrow(Direction_arrow *d)
{
    if (d)
    {
        free(d);
    }
}
