#if !defined(CAMERA_H)
#define CAMERA_H

#include "vaisseau.h"
#include "environnement.h"
#include "liste.h"
#include "arsenal.h"
#include "tool_box.h"

typedef struct camera{
    Environnement *env;
    Vaisseau *vaisseau;
    Projectile **projectiles;
    Bullet **bullets;
} Camera;


Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, Projectile **projectiles, Bullet **bullets);
Environnement *Copy_environnement(Environnement *env);
Environnement *set_env_offset(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic);
Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic);
Projectile *set_projectile_offset(Projectile *projectile, Graphic *graphic,  Vaisseau *vaisseau);
Projectile **set_projectiles_offset(Projectile **projectiles, Graphic *graphic,  Vaisseau *vaisseau);
Bullet *set_bullet_offset(Bullet *bullet, Graphic *graphic, Vaisseau *vaisseau);
Bullet **set_bullets_offset(Bullet **bullets, Graphic *graphic,  Vaisseau *vaisseau);

void set_mouvement_offset(Mouvement *object_camera, Mouvement *object,Vaisseau *vaisseau, Graphic *graphic);
void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic, Projectile **projectiles, Bullet **bullets);
void update_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic);
void delete_camera(Camera *camera);


#endif