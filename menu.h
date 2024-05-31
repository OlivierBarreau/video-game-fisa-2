#ifndef MENU_H
#define MENU_H
#include <SDL_ttf.h>
#include <stdlib.h>
#include <stdio.h>
#include <SDL.h>
#include <SDL_image.h>
#include <stdbool.h>

typedef struct etat_vues
{ // Structure des différentres vues
  int main_menu;
  int game;
  int pause_menu;
  int death_menu;
} Vue;

typedef struct textTexture
{
  SDL_Texture *startTexture;
  SDL_Texture *exitTexture;
  SDL_Texture *restartTexture;
  SDL_Texture *pauseTexture;
  SDL_Texture *GAME_over;
  SDL_Texture *game_OVER;
  SDL_Texture *score;

} TextTexture;

typedef struct missile_amount
{
  SDL_Texture *smallMissileTexture;
  SDL_Texture *bigMissileTexture;
} Missile_quantity;

#define windows_width 1000
#define windows_high 700

extern SDL_Window *gWindow;
extern SDL_Renderer *gRenderer;
extern TTF_Font *gFont;
extern SDL_Renderer *gRenderer;

extern SDL_Rect startRect;
extern SDL_Rect restartRect;
extern SDL_Rect resumeRect;
extern SDL_Rect exitRect;
extern SDL_Event event;

extern void destroy_textures(TextTexture *textTexture);
extern void render_menu(Vue *current_view, TextTexture *text_textures, SDL_Rect startRect,
                        SDL_Rect exitRect, SDL_Rect resumeRect, SDL_Rect restartRect, SDL_Rect GAME_over_FRECT,
                        SDL_Rect game_OVER_LRECT, SDL_Rect score_Rect, SDL_Renderer *renderer);
extern void handle_events_menu(bool *quit_pntr, Vue *current_view, SDL_Rect startRect, SDL_Rect exitRect);
extern SDL_Texture *load_text_texture(const char *text, SDL_Color color, TTF_Font *gFont, SDL_Renderer *renderer);
extern SDL_Texture *load_image_texture(const char *path, SDL_Renderer *renderer);
extern Vue *init_views(void);

#endif // MENU_H
