#ifndef GAME_H
#define GAME_H
#include "graphic.h"
#include "arsenal.h"

// extern init();
// extern run();
// extern update();
// extern quit();
void reset_game(Vaisseau **ship, Environnement **env, Projectile **projectiles, Bullet **bullets,
                Controlleur *controller, Graphic *graphic);
#endif // GAME_H
