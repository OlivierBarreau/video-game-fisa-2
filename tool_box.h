#if !defined(TOOL_BOX_H)
#define TOOL_BOX_H
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "string.h"
#define M_PI 3.14159265358979323846

// Define constants for thrust and angular thrust
#define THRUST 500.0f
#define ANGULAR_THRUST 3.0f

#define MISSILE_SPEED 400.0f
#define COOLDOWN 3         // cooldown in seconds
#define MISSILE_LIFETIME 6 // lifetime of a projectile in seconds
#define MAX_MISSILE 5      // Maximum number of projectiles
#define missile_acceleration 1000.0f

#define max_bullets 100
#define bullets_cooldown 0.1
#define bullets_speed 500.0f

#define window_Hight 800
#define window_Width 600

#endif // TOOL_BOX_H
