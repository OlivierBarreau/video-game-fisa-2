#if !defined(CAMERA_H)
#define CAMERA_H

#include "vaisseau.h"
#include "environnement.h"

typedef struct camera{
    Environnement *env;
    Vaisseau *vaisseau;
} Camera;


Camera *create_camera(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic);
Environnement *Copy_environnement(Environnement *env);
Environnement *set_env_offset(Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic);
Vaisseau *set_vaisseau_offset(Vaisseau *vaisseau, Graphic *graphic);
void set_mouvement_offset(Mouvement *object_camera, Mouvement *object,Vaisseau *vaisseau, Graphic *graphic);
void update_camera(Camera *camera, Vaisseau *vaisseau, Environnement *environnement, Graphic *graphic);
void delete_camera(Camera *camera);


#endif