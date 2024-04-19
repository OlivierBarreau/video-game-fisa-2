#ifndef GAME_H
#define GAME_H

#include <SDL.h>
#include <SDL_image.h>

// extern SDL_Surface *getPicture(char **image_path);

extern SDL_Texture **getTextures(SDL_Renderer *renderer, char **aste_img_tab, int length);

#endif // GAME_H
