#if !defined(CAMERA_H)
#define CAMERA_H

#include "vaisseau.h"
#include "environnement.h"
#include "liste.h"
#include "arsenal.h"
#include "tool_box.h"

typedef struct camera
{
    Environnement *env;
    Vaisseau *vaisseau;
    Projectile **projectiles;
    Bullet **bullets;
} Camera;

extern Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic,
                             Projectile **projectiles, Bullet **bullets, float posX, float posY);
Environnement *set_env_offset(Environnement *environnement, Graphic *graphic, float posX, float posY);
Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic, float posX, float posY);
Projectile **set_projectiles_offset(Projectile **projectiles, Graphic *graphic, float posX, float posY);
Projectile *set_projectile_offset(Projectile *projectile, Graphic *graphic, float posX, float posY);
void update_projectile_offset(Projectile *projectile_camera, Projectile *projectile, Graphic *graphic,
                              float posX, float posY);
Bullet **set_bullets_offset(Bullet **bullets, Graphic *graphic, float posX, float posY);
Bullet *set_bullet_offset(Bullet *bullet, Graphic *graphic, float posX, float posY);
void update_bullet_offset(Bullet *bullet_camera, Bullet *bullet, Graphic *graphic, float posX,
                          float posY);
void set_mouvement_offset(Mouvement *object_camera, Mouvement *object, Graphic *graphic, float posX,
                          float posY);

void update_vaisseau_offset(Vaisseau *vaisseau_camera, Vaisseau *vaisseau, Graphic *graphic, float posX,
                            float posY);
void update_env_offset(Environnement *env_camera, Environnement *env, Graphic *graphic, float posX,
                       float posY);
void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic,
                   Projectile **projectiles, Bullet **bullets, float posX, float posY);

extern void delete_camera(Camera *camera);

#endif
