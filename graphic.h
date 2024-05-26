#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include <SDL.h>
#include <SDL_image.h>
#include "liste.h"
#include "environnement.h"
#include "vaisseau.h"

typedef struct graphic
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int long_fenetre;
    int haut_fenetre;
    SDL_Rect *ast_tab;
    SDL_Texture **ast_textures;
} Graphic;

extern Graphic *create_graphic(int long_fenetre, int haut_fenetre);
extern void delete_graphic(Graphic *graphic);

extern void refresh_window(Graphic *graphic);

extern void draw_rectangle(SDL_Renderer *renderer, int squareX, int squareY, int square_w, int square_h);
extern void draw_environnement(Environnement *env, Graphic *graphic);
extern void draw_ast_liste(Liste asteroids, Graphic *graphic);
extern void draw_vaisseau(Graphic *graphique, SDL_Texture *shipTexture, Vaisseau *ship);

extern SDL_Rect *create_rect_table(Liste asteroids);
extern void update_rect_table(Liste asteroids, SDL_Rect *tab);

extern void set_graphic_ast_textures(Graphic *graphic, char *png[]);
extern void draw_life_bar(SDL_Renderer *renderer, double x, double y, int taille, int life_point);

#endif // AFFICHAGE_H
