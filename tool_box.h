#if !defined(TOOL_BOX_H)
#define TOOL_BOX_H
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "string.h"
//#define M_PI 3.14159265358979323846

// Define constants for thrust and angular thrust
#define THRUST 500.0f
#define ANGULAR_THRUST 6.0f
#define MAX_SPEED 500.0f

#define MISSILE_SPEED 400.0f
#define MISSILE_COOLDOWN 3         // cooldown in seconds
#define MISSILE_LIFETIME 6 // lifetime of a projectile in seconds
#define LIFEBAR_LIFETIME 3
#define MAX_MISSILE 20 // Maximum number of projectiles
#define MISSILE_ACCELERATION 1000.0f


#define DELTATIME 0.016f

#define MAX_BULLETS 2000
#define BULLETS_COOLDOWN 0.1
#define BULLETS_SPEED 500.0f

#define WINDOW_HEIGHT 800
#define WINDOW_WIDTH 600

#define constante_gravitationnelle 1000

#endif // TOOL_BOX_H

