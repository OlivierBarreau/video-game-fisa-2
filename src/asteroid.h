#ifndef ASTEROID_H
#define ASTEROID_H

#include "deplacement.h"
#include "liste.h"

/*Astéroid*/
typedef struct asteroid
{
    char *png;
    int texture_id;
    int taille;
    int dommage;
    Deplacement *mouv;
} Asteroid;

/*Créer une instance de type Asteroid*/
extern Asteroid *create_asteroid(char *png, int texture_id, int taille, int dommage, Deplacement *mouv);

/*Créer aléatoirement une liste d'instance de type Astéroid*/
extern Liste create_asteroid_liste(int nb_texture, char **png, int taille, Position *vaisseau, int long_fenetre, int haut_fenetre);

/*Supprime l'instance de type Asteroid*/
extern Asteroid *delete_asteroid(Asteroid *asteroid);

/**/
extern Liste asteroid_destroy(Liste liste);

extern Liste asteroid_l_del_next(Liste liste);

/*Supprime la liste des asteroides*/
extern Liste asteroid_liste_delete(Liste liste);

/*Met à jour une astéroide*/
extern void asteroid_update(Asteroid *asteroid);

/*Met à jour la liste des astéroides*/
extern Liste asteroid_liste_update(Liste liste);

extern Liste check_existance(Liste liste);

#endif // MACRO
