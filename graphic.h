#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include "liste.h"
#include "environnement.h"
#include "vaisseau.h"
#include "menu.h"

typedef struct graphic
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int long_fenetre;
    int haut_fenetre;
    SDL_Rect *ast_tab;
    TTF_Font *menu_font;
    TTF_Font *camera_button_font;
    SDL_Texture **ast_textures;
    SDL_Texture *ship_texture;
    SDL_Texture *arrow_texture;
} Graphic;

extern Graphic *create_graphic(int long_fenetre, int haut_fenetre);
extern void delete_graphic(Graphic *graphic);

extern void refresh_window(Graphic *graphic);

extern void draw_rectangle(SDL_Renderer *renderer, int squareX, int squareY, int square_w, int square_h);
extern void draw_environnement(Environnement *env, Graphic *graphic);
extern void draw_ast_liste(Liste asteroids, Graphic *graphic);
extern void draw_vaisseau(Graphic *graphique, Vaisseau *ship);

extern SDL_Rect *create_rect_table(Liste asteroids);
extern void update_rect_table(Liste asteroids, SDL_Rect *tab);

extern void set_graphic_ast_textures(Graphic *graphic, char *png[]);
extern void draw_life_bar(SDL_Renderer *renderer, double x, double y, int taille, int life_point);

extern TextTexture *load_all_text_texture(Graphic *graphic);
extern Missile_quantity *load_missile_amount_texture(Graphic *graphic, int big, int small);

#endif // AFFICHAGE_H
