#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include <SDL.h>
#include <SDL_image.h>
#include "liste.h"
#include "environnement.h"

typedef struct graphic
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int long_fenetre;
    int haut_fenetre;
    SDL_Rect *ast_tab;
    SDL_Texture **ast_textures;
} Graphic;

extern Graphic *graphic_create(int long_fenetre, int haut_fenetre);
extern void graphic_delete(Graphic *graphic);
extern void rectangle_draw(SDL_Renderer *renderer, int squareX, int squareY, int square_w, int square_h);
extern void window_refresh(Graphic *graphic);
extern void ast_liste_draw(Liste asteroids, Graphic *graphic);
extern void updateTab(Liste asteroids, SDL_Rect *tab);
extern SDL_Rect *create_rect_table(Liste asteroids);
extern void update_aste_rec_table(Liste asteroids, Graphic *graphic);
// extern void environnement_draw(Environnement *env, Graphic *graphic);
SDL_Texture **ast_texture_create(Graphic *graphic, char *png[], int length);
void set_graphic_ast_textures(Graphic *graphic, char *png[]);
void environnement_draw(Environnement *env, Graphic *graphic);

#endif // AFFICHAGE_H
