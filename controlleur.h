#if !defined(CONTROLLEUR_H)
#define CONTROLLEUR_H
#include <SDL.h>
#include "menu.h"

typedef struct clavier
{
    int up;
    int down;
    int left;
    int right;
    int space;
    int escape;
} Clavier;

typedef struct controlleur
{
    SDL_Event *event;
    Clavier *clavier;
} Controlleur;

extern Clavier *create_clavier(void);
extern void delete_clavier(Clavier *c);
extern Controlleur *create_controlleur(Clavier *clavier);
extern void delete_controlleur(Controlleur *c);
extern void handleEvents_game(bool *quit_pntr, vue *current_view, Controlleur *controlleur);
extern void reset_controlleur(Controlleur *c);

#endif // CONTROLLEUR_H
