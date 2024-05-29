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

Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, Projectile **projectiles, Bullet **bullets, float posX, float posY);
Environnement *set_env_offset(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, float posX, float posY);
Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic, float posX, float posY);
Projectile *set_projectile_offset(Projectile *projectile, Graphic *graphic, Vaisseau *vaisseau, float posX, float posY);
Projectile **set_projectiles_offset(Projectile **projectiles, Graphic *graphic, Vaisseau *vaisseau, float posX, float posY);
Bullet *set_bullet_offset(Bullet *bullet, Graphic *graphic, Vaisseau *vaisseau, float posX, float posY);
Bullet **set_bullets_offset(Bullet **bullets, Graphic *graphic, Vaisseau *vaisseau, float posX, float posY);

void set_mouvement_offset(Mouvement *object_camera, Mouvement *object, Vaisseau *vaisseau, Graphic *graphic, float posX, float posY);
void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, Projectile **projectiles, Bullet **bullets, float posX, float posY);
void update_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic, float posX, float posY);
void delete_camera(Camera *camera);

#endif