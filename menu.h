#ifndef MENU_H
#define MENU_H
#include <SDL2/SDL_ttf.h>
#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include "graphic.h"



typedef struct etat_vues{   // Structure des différentres vues
  int main_menu;          
  int game;        
  int pause_menu; 
  int death_menu; 
}vue; 


typedef struct textTexture
{
    SDL_Texture* startTexture;
    SDL_Texture* exitTexture;
    SDL_Texture* restartTexture;
    SDL_Texture* pauseTexture;
} TextTexture;

#define windows_width 1000
#define windows_high 700

extern SDL_Window* gWindow;
extern SDL_Renderer* gRenderer;
extern TTF_Font* gFont;
extern SDL_Renderer* gRenderer;

extern SDL_Rect startRect;
extern SDL_Rect restartRect;
extern SDL_Rect resumeRect;
extern SDL_Rect exitRect;
extern SDL_Event event;



extern void destroyTextures(TextTexture * textTexture);
extern void render_menu(TTF_Font* gFont, vue *current_view, TextTexture * textTexture,SDL_Rect startRect,SDL_Rect exitRect,SDL_Rect resumeRect,SDL_Rect restartRect,SDL_Renderer *renderer);
extern void handleEvents_menu(bool* quit_pntr, vue *current_view,SDL_Rect startRect,SDL_Rect exitRect,SDL_Rect resumeRect,SDL_Rect restartRect);
extern SDL_Texture* loadTextTexture(const char* text, SDL_Color color, TTF_Font* gFont,SDL_Renderer *renderer);
extern SDL_Texture* loadImageTexture(const char* path,SDL_Renderer *renderer);
extern TextTexture * load_all_text_texture(Graphic * graphic);
extern vue * init_views();

#endif // MENU_H