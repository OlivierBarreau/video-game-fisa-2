#ifndef GAME_H
#define GAME_H
#include "graphic.h"
#include "arsenal.h"
#include <SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include "camera.h"

typedef struct game
{
    Vaisseau *ship;
    Environnement *env;
    Controlleur *controlleur;
    Graphic *graphic;
    Camera *camera;
    Projectile **projectiles;
    Bullet **bullets;
    Direction_arrow *arrow;
    Vue *current_view;
    TextTexture *text_textures;
    Missile_quantity *missilesAmontTexture;
    Mix_Chunk *bg_sound;
    Mix_Chunk *missile_son;
    Mix_Chunk *bullet_son;
    float deltaTime;
    int score_final;
} Game;

extern Game *create_game(int long_fenetre, int haut_fenetre, int nb_asteroid, int vitesse_inter[],
                         double vit_rot_inter[], char *fond_img_path, char *aste_img_tab[], float deltaTime);

extern void run(Game *game, bool *quit_pntr, int *mode, float *posX, float *posY, bool *is_menu_rendered,
                SDL_Rect startRect, SDL_Rect restartRect, SDL_Rect resumeRect, SDL_Rect exitRect,
                SDL_Rect GAME_over_FRECT, SDL_Rect game_OVER_LRECT, SDL_Rect big_munitionts,
                SDL_Rect small_munitionts, char *button_text_on, char *button_text_off);
// extern update();

void reset_game(Vaisseau **ship, Environnement **env, Projectile **projectiles, Bullet **bullets,
                Controlleur *controller, Graphic *graphic);
extern void init_SDL_mixer(void);
extern void play_bg_music(Game *game);
extern int quit_game(Game *game);
#endif // GAME_H
