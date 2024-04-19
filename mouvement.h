#include <SDL2/SDL.h>

typedef struct vaisseau {
    float PosX;
    float PosY;
    float speedX;
    float speedY;
    float accelerationX;
    float accelerationY;
    float ForceX;
    float ForceY;
    float angularForce;
    float angularAcceleration;
    float angularSpeed;
    float angle;

    int masse;
}vaisseau;


typedef struct asteroid {
    float PosX;
    float PosY;
    float speedX;
    float speedY;
    float accelerationX;
    float accelerationY;
    float ForceX;
    float ForceY;
    float angularForce;
    float angularAcceleration;
    float angularSpeed;
    float angle;

    int masse;
    int taille;
} asteroid;

typedef struct clavier {
    int up;
    int down;
    int left;
    int right;
    int space;
    int escape;
} clavier;

typedef struct direction_arrow {
    float PosX;
    float PosY;
    float angle;
    float scale;
} direction_arrow;


typedef struct projectile {
    float PosX;
    float PosY;
    float speedX;
    float speedY;
    float angle;

    float time_alive;
    int active;
    
    int masse;
    int taille;

    SDL_Texture *texture;
} projectile;

typedef struct bullet {

    float PosX;
    float PosY;
    float speedX;
    float speedY;
    float angle;

    float time_alive;
    int active;

    int masse;
    int taille;
    
    SDL_Texture *texture;
} bullet;