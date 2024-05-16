#if !defined(MOUVEMENT_H)
#define MOUVEMENT_H

typedef struct mouvement
{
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

} Mouvement;

#endif // MOUVEMENT_H

// typedef struct asteroid
// {
//     float PosX;
//     float PosY;
//     float speedX;
//     float speedY;
//     float accelerationX;
//     float accelerationY;
//     float ForceX;
//     float ForceY;
//     float angularForce;
//     float angularAcceleration;
//     float angularSpeed;
//     float angle;

//     int masse;
//     int taille;
// } asteroid;
