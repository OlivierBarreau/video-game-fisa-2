#if !defined(VUE_H)
#define VUE_H

#include <SDL.h>
#include <SDL_image.h>

typedef struct vue
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int long_fenetre;
    int haut_fenetre;
} Vue;

#endif // VUE_H
