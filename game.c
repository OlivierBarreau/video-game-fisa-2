#include "game.h"
#include "tool_box.h"
#include "environnement.h"
#include "asteroid.h"
#include "vaisseau.h"
#include "controlleur.h"
#include "menu.h"

Game *create_game(int long_fenetre, int haut_fenetre, int nb_asteroid, int vitesse_inter[], double vit_rot_inter[],
                  char *fond_img_path, char *aste_img_tab[], float deltaTime)
{
    Game *game = calloc(1, sizeof(Game));

    Graphic *graphic = create_graphic(long_fenetre, haut_fenetre); // Graphic
    Vaisseau *ship = create_vaisseau();
    Environnement *env = create_environnement(fond_img_path, aste_img_tab, ship, long_fenetre, haut_fenetre, nb_asteroid, vit_rot_inter, vitesse_inter);
    // Vaisseau
    Controlleur *controlleur = create_controlleur(); // Controlleur
                                                     // Define a rectangle to represent the arrow
    SDL_Rect arrowRect;
    arrowRect.w = 30;                                           // Arrow width
    arrowRect.h = 150;                                          // Arrow height
    Direction_arrow *arrow = create_direction_arrow(arrowRect); // Arrow
    Vue *current_vue = init_views();
    Projectile **projectiles = (Projectile **)calloc(MAX_MISSILE, sizeof(Projectile *)); // Array of projectile pointers
    Bullet **bullets = (Bullet **)calloc(MAX_BULLETS, sizeof(Bullet *));                 // Array of bullets pointers
    Camera *camera = create_camera(ship, env, graphic, projectiles, bullets, long_fenetre / 2, haut_fenetre / 2);

    init_SDL_mixer();
    Mix_Chunk *bg_sound = Mix_LoadWAV("sons/interstellar.wav");
    Mix_Chunk *missile_son = Mix_LoadWAV("sons/rocket.wav");
    Mix_Chunk *bullet_son = Mix_LoadWAV("sons/laser_gun.wav");

    if (!graphic)
        fprintf(stderr, "Failed to create graphic.\n");
    if (!arrow)
        fprintf(stderr, "Failed to create arrow.\n");
    if (!ship)
        fprintf(stderr, "Failed to create ship.\n");
    if (!controlleur)
        fprintf(stderr, "Failed to create controlleur.\n");
    if (!env)
        fprintf(stderr, "Failed to create environment.\n");
    if (!current_vue)
        fprintf(stderr, "Failed to create current_vue.\n");
    if (!bg_sound)
        fprintf(stderr, "Failed to upload sound : %s\n", Mix_GetError());
    if (!missile_son)
        fprintf(stderr, "Failed to upload sound : %s\n", Mix_GetError());
    if (!bullet_son)
        fprintf(stderr, "Failed to upload sound : %s\n", Mix_GetError());
    if (!camera)
        fprintf(stderr, "Failed to create camera\n");

    TextTexture *text_textures = load_all_text_texture(graphic);

    if (!text_textures)
        fprintf(stderr, "Failed to create text_textures.\n");

    set_graphic_ast_textures(graphic, aste_img_tab);

    game->graphic = graphic;
    game->controlleur = controlleur;
    game->env = env;
    game->ship = ship;
    game->arrow = arrow;
    game->current_view = current_vue;
    game->camera = camera;
    game->projectiles = projectiles;
    game->bullets = bullets;
    game->text_textures = text_textures;
    game->missilesAmontTexture = NULL;
    game->bg_sound = bg_sound;
    game->missile_son = missile_son;
    game->bullet_son = bullet_son;
    game->deltaTime = deltaTime; // Time step for the simulation
    game->score_final = 0;
    return game;
}

void run(Game *game, bool *quit_pntr, int *mode, float *posX, float *posY, bool *is_menu_rendered,
         SDL_Rect startRect, SDL_Rect restartRect, SDL_Rect resumeRect, SDL_Rect exitRect,
         SDL_Rect GAME_over_FRECT, SDL_Rect game_OVER_LRECT, SDL_Rect big_munitionts, SDL_Rect small_munitionts,
         char *button_text_on, char *button_text_off)
{
    if (game->current_view->game == 0)
    { // si on est dans une des Vues du menu

        handle_events_menu(quit_pntr, game->current_view, startRect, exitRect); // check event in the main menu
        if (!*is_menu_rendered)
        {
            char score_txt[100];
            sprintf(score_txt, "Score : %d", game->score_final);
            SDL_Rect score_Rect = {740, 330, 30 * strlen(score_txt), 50};
            SDL_Color textColor = {255, 255, 255, 255};
            game->text_textures->score = load_text_texture(score_txt, textColor, game->graphic->menu_font, game->graphic->renderer);
            render_menu(game->current_view, game->text_textures, startRect, exitRect, resumeRect, restartRect, GAME_over_FRECT, game_OVER_LRECT, score_Rect, game->graphic->renderer); // render the main menu

            *is_menu_rendered = true;
        }
        SDL_Delay(16);
    }

    if (game->current_view->game == 1)
    {
        *is_menu_rendered = false;

        SDL_Event event;
        while (SDL_PollEvent(&event) != 0)
        {
            if (event.type == SDL_QUIT)
            {
                *quit_pntr = true;
            }

            else if (game->current_view->game == 1 && event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    game->current_view->game = 0;
                    game->current_view->pause_menu = 1;
                }
            }

            if (event.type == SDL_MOUSEBUTTONDOWN)
            {

                int x = -1;
                int y = -1;
                SDL_GetMouseState(&x, &y);
                if (x > 30 && x < 200 && y > 30 && y < 70)
                {
                    if (*mode == 1)
                    {
                        *posX = game->ship->mouv->posX;
                        *posY = game->ship->mouv->posY;
                        *mode = 0;
                    }
                    else
                    {
                        *mode = 1;
                    }
                }
            }

            switch (event.type)
            {
            case SDL_KEYDOWN:
                // Process key down events here...
                if (event.key.keysym.sym == SDLK_UP)
                    game->controlleur->clavier->up = 1;
                if (event.key.keysym.sym == SDLK_LEFT)
                    game->controlleur->clavier->left = 1;
                if (event.key.keysym.sym == SDLK_RIGHT)
                    game->controlleur->clavier->right = 1;
                if (event.key.keysym.sym == SDLK_SPACE)
                {
                    // Create and add a new projectile if space bar is pressed
                    game->controlleur->clavier->space = 1;
                }

                if (event.key.keysym.sym == SDLK_DOWN)
                {
                    game->controlleur->clavier->down = 1; // Track down key state
                }

                break;

            case SDL_KEYUP:
                // Process key up events here...
                if (event.key.keysym.sym == SDLK_UP)
                    game->controlleur->clavier->up = 0;
                if (event.key.keysym.sym == SDLK_LEFT)
                    game->controlleur->clavier->left = 0;
                if (event.key.keysym.sym == SDLK_RIGHT)
                    game->controlleur->clavier->right = 0;
                if (event.key.keysym.sym == SDLK_DOWN)
                    game->controlleur->clavier->down = 0;
                if (event.key.keysym.sym == SDLK_SPACE)
                    game->controlleur->clavier->space = 0;
                break;
            }
        }

        // Update the ship's position before drawing
        update_environnement(game->env, game->env->ast_img_paths, game->graphic->long_fenetre,
                             game->graphic->haut_fenetre, game->env->vit_rot_inter,
                             game->env->vitesse_inter, game->ship);
        update_vaisseau(game->ship, game->controlleur, game->deltaTime);
        update_direction_arrow(game->arrow, game->ship);
        handle_bullet_firing(game->controlleur->clavier, game->ship, game->graphic->renderer, game->bullets,
                             game->bullet_son);
        handle_missile_firing(game->controlleur->clavier, game->ship, game->graphic->renderer, game->projectiles,
                              game->missile_son);

        refresh_window(game->graphic);
        if (check_collision(game->ship, game->env->asteroids, game->projectiles, game->bullets))
        {
            game->score_final = round(game->ship->score + (game->ship->time_alive) * 20);
            game->current_view->game = 0;
            game->current_view->death_menu = 1;
            reset_game(&(game->ship), &(game->env), game->projectiles, game->bullets,
                       game->controlleur, game->graphic);
        }

        // Convert ship's angle from radians to degrees for SDL_RenderCopyEx
        // double angleInDegrees = ship->mouv->angle * (180.0 / PI);
        double angleInDegrees2 = game->arrow->angle * (180.0 / PI);

        // Draw the direction arrow image with correct rotation
        // Adjust dstRect2 for direction arrow to center the arrow image similarly
        // Draw the direction arrow image with correct rotation
        // Adjust dstRect2 for direction arrow to center the arrow image similarly

        SDL_Surface *surface_on = TTF_RenderText_Solid(game->graphic->camera_button_font, button_text_on, (SDL_Color){255, 255, 255, 255});
        SDL_Texture *texture_on = SDL_CreateTextureFromSurface(game->graphic->renderer, surface_on);

        SDL_Surface *surface_off = TTF_RenderText_Solid(game->graphic->camera_button_font, button_text_off, (SDL_Color){255, 255, 255, 255});
        SDL_Texture *texture_off = SDL_CreateTextureFromSurface(game->graphic->renderer, surface_off);

        // i want to draw button text to lock or unlock camera on screen
        SDL_Rect source = {0, 0, 200, 100};
        // SDL_Rect destination = {50, 50, 200, 100};

        SDL_Rect dstRect_off = {30, 30, surface_off->w, surface_off->h};
        SDL_Rect dstRect_on = {30, 30, surface_on->w, surface_on->h};

        // Update and draw projectiles
        update_projectiles(game->deltaTime, game->projectiles);
        update_bullets(game->deltaTime, game->bullets);

        if (game->missilesAmontTexture)
            free(game->missilesAmontTexture);

        game->missilesAmontTexture = NULL;
        game->missilesAmontTexture = load_missile_amount_texture(game->graphic, game->ship->missiles_restant, game->ship->balles_restantes);

        if (*mode == 1)
        {
            SDL_RenderCopy(game->graphic->renderer, texture_on, &source, &dstRect_on);
            update_direction_arrow(game->arrow, game->camera->vaisseau);
            update_camera(game->camera, game->ship, game->env, game->graphic, game->projectiles, game->bullets, game->ship->mouv->posX, game->ship->mouv->posY);
        }
        else
        {
            SDL_RenderCopy(game->graphic->renderer, texture_off, &source, &dstRect_off);
            update_direction_arrow(game->arrow, game->camera->vaisseau);
            update_camera(game->camera, game->ship, game->env, game->graphic, game->projectiles, game->bullets, *posX, *posY);
        }

        draw_vaisseau(game->graphic, game->camera->vaisseau);
        SDL_Rect dstRect2 = {(int)(game->camera->vaisseau->mouv->posX) - game->arrow->arrowRect.w / 2, (int)(game->camera->vaisseau->mouv->posY) - game->arrow->arrowRect.h / 2, game->arrow->arrowRect.w, game->arrow->arrowRect.h}; // Centering the arrow image on the same center as the ship
        SDL_Point center2 = {game->arrow->arrowRect.w / 2, game->arrow->arrowRect.h / 2};                                                                                                                                             // Rotation center exactly in the middle of dstRect2
        SDL_RenderCopyEx(game->graphic->renderer, game->graphic->arrow_texture, NULL, &dstRect2, -angleInDegrees2 + 90, &center2, SDL_FLIP_NONE);
        SDL_RenderCopy(game->graphic->renderer, game->missilesAmontTexture->bigMissileTexture, NULL, &big_munitionts); // render munitions remaining
        SDL_RenderCopy(game->graphic->renderer, game->missilesAmontTexture->smallMissileTexture, NULL, &small_munitionts);
        draw_projectiles(game->graphic->renderer, game->camera->projectiles);
        draw_bullets(game->graphic->renderer, game->camera->bullets);
        draw_environnement(game->camera->env, game->graphic);

        // Update the screen with everything that's been drawn
        SDL_RenderPresent(game->graphic->renderer);
        // Delay to limit frame rate
        SDL_Delay(16);
    }
}

void reset_game(Vaisseau **ship, Environnement **env, Projectile **projectiles, Bullet **bullets,
                Controlleur *controller, Graphic *graphic)
{
    delete_vaisseau(*ship);
    reset_controlleur(controller);
    cleanup_projectiles(projectiles);
    cleanup_bullets(bullets);
    *ship = create_vaisseau();

    // Sauvegarde des anciennes valeurs de env
    char *fond_path = (*env)->fond->image_path;
    char **aste_img_tab = (*env)->ast_img_paths;
    int nb_asteroid = (*env)->nb_asteroid;
    double *vit_rot_inter = (*env)->vit_rot_inter;
    int *vitesse_inter = (*env)->vitesse_inter;

    *env = delete_environnement(*env);
    *env = create_environnement(fond_path, aste_img_tab, *ship, graphic->long_fenetre, graphic->haut_fenetre,
                                nb_asteroid, vit_rot_inter, vitesse_inter);
}

void init_SDL_mixer(void)
{
    Mix_AllocateChannels(3); // Allouer 3 canaux

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        printf("Erreur d'initialisation de SDL_mixer : %s\n", Mix_GetError());
    }
}

void play_bg_music(Game *game)
{
    if (game)
    {
        if (game->bg_sound)
        {
            Mix_PlayChannel(0, game->bg_sound, 2);
            Mix_Volume(0, MIX_MAX_VOLUME);
        }
    }
}

int quit_game(Game *game)
{
    if (game->ship)
        delete_vaisseau(game->ship);

    if (game->camera)
        delete_camera(game->camera);

    if (game->env)
        delete_environnement(game->env);

    if (game->controlleur)
        delete_controlleur(game->controlleur);

    if (game->arrow)
        delete_direction_arrow(game->arrow);

    if (game->projectiles)
        cleanup_projectiles(game->projectiles);

    if (game->bullets)
        cleanup_bullets(game->bullets);

    if (game->text_textures)
        destroy_textures(game->text_textures);

    if (game->missile_son)
        Mix_FreeChunk(game->missile_son);

    if (game->bullet_son)
        Mix_FreeChunk(game->bullet_son);

    Mix_CloseAudio();
    if (game->bg_sound)
        Mix_FreeChunk(game->bg_sound);

    if (game->current_view)
        free(game->current_view);

    if (game->missilesAmontTexture)
        free(game->missilesAmontTexture);

    if (game->graphic)
        delete_graphic(game->graphic);

    free(game);
    return EXIT_SUCCESS;
}

int main(void)
{
    srand(time(NULL));
    int long_fenetre = 1280;
    int haut_fenetre = 700;
    float deltaTime = 0.016f;
    int nb_asteroid = 10;
    int mode = 1; // mode camera on
    int vitesse_inter[] = {20, 50};
    double vit_rot_inter[] = {PI / 5, PI / 2};
    char *fond_img_path = "";
    char *aste_img_tab[] = {"asteroid_1.png", "asteroid_2.svg", "asteroid_3.png", "asteroid_4.png",
                            "asteroid_5.png"};
    float posX = long_fenetre / 2;
    float posY = haut_fenetre / 2;

    SDL_Rect startRect = {100, 100, 60 * 10, 100};
    SDL_Rect restartRect = {100, 100, 60 * 7, 100};
    SDL_Rect resumeRect = {100, 100, 60 * 6, 100};
    SDL_Rect exitRect = {100, 300, 60 * 9, 100};
    SDL_Rect GAME_over_FRECT = {800, 100, 60 * 4, 100};
    SDL_Rect game_OVER_LRECT = {800, 200, 60 * 4, 100};
    SDL_Rect big_munitionts = {1130, 30, 11 * 10, 20};
    SDL_Rect small_munitionts = {1130, 70, 12 * 10, 20};
    char *button_text_on = "Camera On";
    char *button_text_off = "Camera Off";

    bool is_menu_rendered = false; // Menu variable
    bool quit = false;             // Quit variable
    bool *quit_pntr = &quit;

    Game *game = create_game(long_fenetre, haut_fenetre, nb_asteroid, vitesse_inter, vit_rot_inter, fond_img_path,
                             aste_img_tab, deltaTime);
    play_bg_music(game);

    while (!quit)
    {
        run(game, quit_pntr, &mode, &posX, &posY, &is_menu_rendered, startRect, restartRect, resumeRect,
            exitRect, GAME_over_FRECT, game_OVER_LRECT, big_munitionts, small_munitionts, button_text_on,
            button_text_off);
    }
    return quit_game(game);
}
