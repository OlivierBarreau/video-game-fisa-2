#include <stdlib.h>
#include <stdio.h>
#include "graphic.h"
#include "asteroid.h"
#include "tool_box.h"

void drawCircle(SDL_Renderer *renderer, double centerX, double centerY, int radius)
{
    int x = radius - 1;
    int y = 0;
    int dx = 1;
    int dy = 1;
    int err = dx - (radius << 1);

    while (x >= y)
    {
        SDL_RenderDrawPoint(renderer, centerX + x, centerY + y);
        SDL_RenderDrawPoint(renderer, centerX + y, centerY + x);
        SDL_RenderDrawPoint(renderer, centerX - y, centerY + x);
        SDL_RenderDrawPoint(renderer, centerX - x, centerY + y);
        SDL_RenderDrawPoint(renderer, centerX - x, centerY - y);
        SDL_RenderDrawPoint(renderer, centerX - y, centerY - x);
        SDL_RenderDrawPoint(renderer, centerX + y, centerY - x);
        SDL_RenderDrawPoint(renderer, centerX + x, centerY - y);

        if (err <= 0)
        {
            y++;
            err += dy;
            dy += 2;
        }
        if (err > 0)
        {
            x--;
            dx += 2;
            err += dx - (radius << 1);
        }
    }
}

Graphic *create_graphic(int long_fenetre, int haut_fenetre)
{
    Graphic *graphic = calloc(1, sizeof(Graphic));
    graphic->long_fenetre = long_fenetre;
    graphic->haut_fenetre = haut_fenetre;

    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
    }

    // Création de la fenêtre
    graphic->window = SDL_CreateWindow("Astéroide", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, long_fenetre,
                                       haut_fenetre, SDL_WINDOW_SHOWN);
    if (graphic->window == NULL)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s\n", SDL_GetError());
        SDL_Quit();
    }

    // Création du renderer
    graphic->renderer = SDL_CreateRenderer(graphic->window, -1, SDL_RENDERER_ACCELERATED);
    if (graphic->renderer == NULL)
    {
        fprintf(stderr, "Erreur SDL_CreateRenderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(graphic->window);
        SDL_Quit();
    }

    if (TTF_Init() == -1)
    { // pour les textes
        printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
        return false;
    }

    // Load font
    graphic->menu_font = TTF_OpenFont("police/slkscr.ttf", 8);
    if (!graphic->menu_font)
    {
        printf("Failed to load font! SDL_ttf Error: %s\n", TTF_GetError());
        return false;
    }

    // Load camera button font
    graphic->camera_button_font = TTF_OpenFont("police/Roboto-Regular.ttf", 24);
    if (!graphic->camera_button_font)
    {
        printf("Erreur de chargement de la police : %s\n", TTF_GetError());
    }

    SDL_Surface *image_vaisseau = SDL_LoadBMP("images/vaisseau.bmp");
    if (!image_vaisseau)
    {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
    }
    SDL_Texture *vaisseau_texture = SDL_CreateTextureFromSurface(graphic->renderer, image_vaisseau); // La texture monImage contient maintenant l'image importée
    if (!vaisseau_texture)
    {
        printf("Erreur de création de texture : %s", SDL_GetError());
    }
    SDL_FreeSurface(image_vaisseau); // Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    SDL_Surface *image_arrow = SDL_LoadBMP("images/direction_arrow.bmp");
    if (!image_arrow)
    {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
    }
    SDL_Texture *arrow_texture = SDL_CreateTextureFromSurface(graphic->renderer, image_arrow); // La texture monImage contient maintenant l'image importée
    if (!arrow_texture)
    {
        printf("Erreur de création de texture : %s", SDL_GetError());
    }
    SDL_FreeSurface(image_arrow);
    graphic->ship_texture = vaisseau_texture;
    graphic->arrow_texture = arrow_texture;

    return graphic;
}

void delete_graphic(Graphic *graphic)
{
    graphic->long_fenetre = 0;
    graphic->haut_fenetre = 0;
    if (graphic->renderer != NULL)
    {
        SDL_DestroyRenderer(graphic->renderer);
    }
    if (graphic->window != NULL)
    {
        SDL_DestroyWindow(graphic->window);
    }
    free(graphic);
    SDL_Quit();
}

void draw_rectangle(SDL_Renderer *renderer, int posX, int posY, int square_w, int square_h)
{
    SDL_Rect rect = {posX - 1 / 2, posY - 1 / 2, square_w, square_h};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &rect);
}

void draw_environnement(Environnement *env, Graphic *graphic)
{
    Liste ast_liste = (Liste)env->asteroids;
    draw_ast_liste(ast_liste, graphic);
}

void update_aste_rec_table(Liste asteroids, Graphic *graphic)
{
    if (!graphic->ast_tab)
    {
        graphic->ast_tab = create_rect_table(asteroids);
    }
    else
    {
        update_rect_table(asteroids, graphic->ast_tab);
    }
}

void draw_ast_liste(Liste asteroids, Graphic *graphic)
{
    update_aste_rec_table(asteroids, graphic);
    int cmpt = 0;
    Liste ast_tmp = asteroids;
    while (ast_tmp)
    {
        Asteroid *ast = ast_tmp->object;
        if (ast)
        {
            double x = ast->mouv->posX;
            double y = ast->mouv->posY;
            double angle = ast->mouv->angle;
            int texture_id = ast->texture_id;

            graphic->ast_tab[cmpt].x = x - graphic->ast_tab[cmpt].w / 2;
            graphic->ast_tab[cmpt].y = y - graphic->ast_tab[cmpt].h / 2;

            if (ast->show_lifebar)
            {
                draw_life_bar(graphic->renderer, graphic->ast_tab[cmpt].x, graphic->ast_tab[cmpt].y, ast->taille, ast->life_point);
            }

            SDL_Point center = {graphic->ast_tab[cmpt].w / 2, graphic->ast_tab[cmpt].h / 2}; // Rotation center exactly in the middle of dstRect

            if (SDL_RenderCopyEx(graphic->renderer, graphic->ast_textures[texture_id], NULL, &graphic->ast_tab[cmpt], angle, &center,
                                 SDL_FLIP_NONE) != 0)
            {
                SDL_Log("ERREUR > %s\n", SDL_GetError());
                exit(EXIT_FAILURE);
            }
        }

        ast_tmp = ast_tmp->next;
        cmpt++;
    }
}

void refresh_window(Graphic *graphic)
{
    SDL_SetRenderDrawColor(graphic->renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(graphic->renderer);
}

SDL_Rect *create_rect_table(Liste asteroids)
{
    int nb_asteroid = liste_length(asteroids);
    SDL_Rect *tab = calloc(nb_asteroid, sizeof(SDL_Rect));
    int cpt = 0;
    while (asteroids)
    {
        Asteroid *asteroid = asteroids->object;
        if (asteroid)
        {
            double x = asteroid->mouv->posX;
            double y = asteroid->mouv->posY;
            int taille = asteroid->taille;
            SDL_Rect rect = {x, y, taille, taille};
            tab[cpt] = rect;
            cpt++;
        }
        asteroids = asteroids->next;
    }
    return tab;
}

void update_rect_table(Liste asteroids, SDL_Rect *tab)
{
    int nb_asteroid = liste_length(asteroids);
    tab = realloc(tab, nb_asteroid * sizeof(SDL_Rect));
    int cpt = 0;
    while (asteroids)
    {
        Asteroid *asteroid = asteroids->object;
        if (asteroid)
        {
            double x = asteroid->mouv->posX;
            double y = asteroid->mouv->posY;
            int taille = asteroid->taille;
            SDL_Rect rect = {x, y, taille, taille};
            tab[cpt] = rect;
            cpt++;
        }
        asteroids = asteroids->next;
    }
}

SDL_Texture **create_ast_textures(Graphic *graphic, char *png[], int length)
{
    SDL_Surface *picture = NULL;
    SDL_Texture *texture = NULL;
    SDL_Texture **tab_textures = calloc(length, 8);
    for (int i = 0; i < length; i++)
    {

        char *fullpath = calloc(23, sizeof(char));
        strcpy(fullpath, "./images/");
        strcat(fullpath, png[i]);
        picture = IMG_Load(fullpath);
        if (picture)
        {
            texture = SDL_CreateTextureFromSurface(graphic->renderer, picture);
            if (texture == NULL)
            {
                SDL_Log("ERREUR > %s\n", SDL_GetError());
                exit(EXIT_FAILURE);
            }
            tab_textures[i] = texture;
            SDL_FreeSurface(picture);
        }
        else if (picture == NULL)
        {
            SDL_Log("ERREUR > %s\n", SDL_GetError());
            exit(EXIT_FAILURE);
        }
        free(fullpath);
    }

    return tab_textures;
}

void set_graphic_ast_textures(Graphic *graphic, char *png[])
{
    int taille = 5;
    graphic->ast_textures = create_ast_textures(graphic, png, taille);
}

void draw_vaisseau(Graphic *graphique, Vaisseau *ship)
{
    SDL_Rect shipRect;
    shipRect.w = 115 / 2; // Ship width
    shipRect.h = 157 / 2; // Ship height

    // Convert ship's angle from radians to degrees for SDL_RenderCopyEx
    double angleInDegrees = ship->mouv->angle * (180.0 / 3.14);

    // Set ship rectangle position to be the center of the ship
    SDL_Rect dstRect = {(int)(ship->mouv->posX) - shipRect.w / 2, (int)(ship->mouv->posY) - shipRect.h / 2, shipRect.w, shipRect.h};
    SDL_Point center = {shipRect.w / 2, shipRect.h / 2}; // Rotation center exactly in the middle of dstRect
    SDL_RenderCopyEx(graphique->renderer, graphique->ship_texture, NULL, &dstRect, -angleInDegrees + 90, &center, SDL_FLIP_NONE);
}

void draw_life_bar(SDL_Renderer *renderer, double x, double y, int taille, int life_point)
{
    int bar_w = 30; // Largeur
    int bar_h = 5;  // Hauteur
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect rect = {x, y - taille / 2, life_point * (bar_w / 10), bar_h};
    SDL_RenderFillRect(renderer, &rect);
    draw_rectangle(renderer, x, y - taille / 2, bar_w, bar_h);
}

TextTexture *load_all_text_texture(Graphic *graphic)
{
    TextTexture *text_textures = calloc(1, sizeof(TextTexture));
    SDL_Color textColor = {255, 255, 255, 255};
    text_textures->exitTexture = load_text_texture("EXIT GAME", textColor, graphic->menu_font, graphic->renderer);
    text_textures->restartTexture = load_text_texture("RESTART", textColor, graphic->menu_font, graphic->renderer);
    text_textures->pauseTexture = load_text_texture("RESUME", textColor, graphic->menu_font, graphic->renderer);
    text_textures->startTexture = load_text_texture("START GAME", textColor, graphic->menu_font, graphic->renderer);
    text_textures->GAME_over = load_text_texture("GAME", textColor, graphic->menu_font, graphic->renderer);
    text_textures->game_OVER = load_text_texture("OVER", textColor, graphic->menu_font, graphic->renderer);

    return text_textures;
}

Missile_quantity *load_missile_amount_texture(Graphic *graphic, int big, int small)
{
    Missile_quantity *missilesTextures = calloc(1, sizeof(Missile_quantity));
    SDL_Color textColor = {255, 255, 255, 255};
    char big_missiles[17];
    sprintf(big_missiles, "Rockets : %d", big);
    char small_missiles[19];
    sprintf(small_missiles, "Bullets : %d", small);

    missilesTextures->bigMissileTexture = load_text_texture(big_missiles, textColor, graphic->menu_font, graphic->renderer);
    missilesTextures->smallMissileTexture = load_text_texture(small_missiles, textColor, graphic->menu_font, graphic->renderer);
    return missilesTextures;
}
