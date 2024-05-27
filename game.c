#include "game.h"
#include "tool_box.h"
#include "environnement.h"
#include "asteroid.h"
#include "vaisseau.h"
#include "controlleur.h"
#include "menu.h"
#include <SDL_mixer.h>
#include "camera.h"
#include <SDL2/SDL_ttf.h>

void reset_game(Vaisseau **ship, Environnement *env, Projectile **projectiles, Bullet **bullets,
                Controlleur *controller, Graphic *graphic)
{
    delete_vaisseau(*ship);
    reset_controlleur(controller);
    cleanup_projectiles(projectiles);
    cleanup_bullets(bullets);

    *ship = create_vaisseau();

    // Sauvegarde des anciennes valeurs de env
    char *fond_path = env->fond->image_path;
    char **aste_img_tab = env->ast_img_paths;
    int nb_asteroid = env->nb_asteroid;
    double *vit_rot_inter = env->vit_rot_inter;
    int *vitesse_inter = env->vitesse_inter;

    env = environnement_delete(env);
    env = environnement_create(fond_path, aste_img_tab, *ship, graphic->long_fenetre, graphic->haut_fenetre,
                               nb_asteroid, vit_rot_inter, vitesse_inter);
}

int main(void)
{
    srand(time(NULL));
    int long_fenetre = 1280;
    int haut_fenetre = 700;
    Graphic *graphic = NULL;
    Environnement *env = NULL;
    Vaisseau *ship = NULL;
    Clavier *keyboard = NULL;
    Controlleur *controlleur = NULL;
    Direction_arrow *arrow = NULL;
    SDL_Event event;

    // TextTexture * textTexture = NULL;
    SDL_Rect startRect = {100, 100, 60 * 10, 100};
    SDL_Rect restartRect = {100, 100, 60 * 7, 100};
    SDL_Rect resumeRect = {100, 100, 60 * 6, 100};
    SDL_Rect exitRect = {100, 300, 60 * 9, 100};
    SDL_Rect GAME_over_FRECT = {800, 100, 60 * 4, 100};
    SDL_Rect game_OVER_LRECT = {800, 200, 60 * 4, 100};

    SDL_Rect big_munitionts = {1130, 30, 11 * 10, 20};
    SDL_Rect small_munitionts = {1130, 70, 12 * 10, 20};

    TextTexture *textTextures = NULL;
    Missile_quantity *missilesAmontTexture = NULL;
    vue *current_view = NULL;

    // mode camera on
    int mode = 1;
    int one_tour = 0;
    int score_final = 0;

    Projectile *projectiles[MAX_MISSILE] = {NULL}; // Array of projectile pointers
    Bullet *bullets[MAX_BULLETS] = {NULL};         // Array of bullets pointers

    graphic = create_graphic(long_fenetre, haut_fenetre);
    if (!graphic)
    {
        printf("Failed to create graphic.\n");
        return -1;
    }

    TTF_Init();
    const char *button_text_on = "Camera On";
    const char *button_text_off = "Camera Off";
    TTF_Font *font = TTF_OpenFont("Roboto-Regular.ttf", 24);
    if (!font)
    {
        printf("Erreur de chargement de la police : %s\n", TTF_GetError());
    }

    SDL_Surface *image = SDL_LoadBMP("images/vaisseau.bmp");
    if (!image)
    {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
        return -1;
    }
    SDL_Texture *monImage = SDL_CreateTextureFromSurface(graphic->renderer, image); // La texture monImage contient maintenant l'image importée
    if (!monImage)
    {
        printf("Erreur de création de texture : %s", SDL_GetError());
        SDL_FreeSurface(image);
        return -1;
    }
    SDL_FreeSurface(image); // Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    SDL_Surface *image2 = SDL_LoadBMP("images/direction_arrow.bmp");
    if (!image2)
    {
        printf("Erreur de chargement de l'image : %s", SDL_GetError());
        return -1;
    }

    SDL_Texture *monImage2 = SDL_CreateTextureFromSurface(graphic->renderer, image2); // La texture monImage contient maintenant l'image importée
    if (!monImage2)
    {
        printf("Erreur de création de texture : %s", SDL_GetError());
        SDL_FreeSurface(image2);
        return -1;
    }
    SDL_FreeSurface(image2);
    // Équivalent du destroyTexture pour les surface, permet de libérer la mémoire quand on n'a plus besoin d'une surface

    // Create a ship, keyboard state, and direction arrow
    ship = create_vaisseau();
    if (!ship)
    {
        printf("Failed to create ship.\n");
        return -1;
    }

    keyboard = create_clavier();
    if (!keyboard)
    {
        printf("Failed to create keyboard.\n");
        return -1;
    }

    controlleur = create_controlleur(keyboard);
    if (!controlleur)
    {
        printf("Failed to create controlleur.\n");
        return -1;
    }

    arrow = create_direction_arrow();
    if (!arrow)
    {
        printf("Failed to create arrow.\n");
        return -1;
    }

    int nb_asteroid = 10;
    char *fond_img_path = "";
    char *aste_img_tab[] = {"asteroid_1.png", "asteroid_2.svg", "asteroid_3.png", "asteroid_4.png",
                            "asteroid_5.png"};
    set_graphic_ast_textures(graphic, aste_img_tab);
    double vit_rot_inter[] = {M_PI / 5, M_PI / 2};
    int vitesse_inter[] = {20, 50};
    env = environnement_create(fond_img_path, aste_img_tab, ship, long_fenetre, haut_fenetre, nb_asteroid, vit_rot_inter, vitesse_inter);
    if (!env)
    {
        printf("Failed to create environment.\n");
        return -1;
    }
    // Load textures...
    textTextures = load_all_text_texture(graphic);

    // Initialies views
    current_view = init_views();

    float deltaTime = 0.016f; // Time step for the simulation, approximately 60 frames per second

    // Define a rectangle to represent the ship
    SDL_Rect shipRect;
    shipRect.w = 50; // Ship width
    shipRect.h = 50; // Ship height

    // Define a rectangle to represent the arrow
    SDL_Rect arrowRect;
    arrowRect.w = 30;  // Arrow width
    arrowRect.h = 150; // Arrow height

    bool is_menu_rendered = false;

    bool quit = false; // Declare quit variable here
    bool *quit_pntr = &quit;

    Mix_AllocateChannels(10); // Allouer 3 canaux
    int channel = 1;

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        printf("Erreur d'initialisation de SDL_mixer : %s\n", Mix_GetError());
    }

    // Charge la musique de fond
    Mix_Chunk *bg_sound = Mix_LoadWAV("sons/interstellar.wav");
    if (!bg_sound)
    {
        printf("Erreur de chargement du son : %s\n", Mix_GetError());
    }

    Mix_PlayChannel(0, bg_sound, 2);
    Mix_Volume(0, MIX_MAX_VOLUME);

    // Charger les sons des missiles
    Mix_Chunk *missile3 = Mix_LoadWAV("sons/rocket.wav");
    if (!missile3)
    {
        printf("Erreur de chargement du son : %s\n", Mix_GetError());
    }

    Mix_Chunk *missile2 = Mix_LoadWAV("sons/laser_gun.wav");
    if (!missile2)
    {
        printf("Erreur de chargement du son : %s\n", Mix_GetError());
    }

    // Initialisation camera
    Camera *camera = create_camera(ship, env, graphic, projectiles, bullets);

    while (!quit)
    {

        if (current_view->game == 0)
        {                                                                    // si on est dans une des vues du menu
            handleEvents_menu(quit_pntr, current_view, startRect, exitRect); // check event in the main menu
            if (!is_menu_rendered)
            {
                // printf("menu is not rendered\n");

                char score_txt[100];
                sprintf(score_txt, "Score : %d", score_final);
                SDL_Rect score_Rect = {740, 330, 30 * strlen(score_txt), 50};
                SDL_Color textColor = {255, 255, 255, 255};
                textTextures->score = loadTextTexture(score_txt, textColor, graphic->font, graphic->renderer);
                render_menu(current_view, textTextures, startRect, exitRect, resumeRect, restartRect, GAME_over_FRECT, game_OVER_LRECT, score_Rect, graphic->renderer); // render the main menu

                is_menu_rendered = true;
            }
            SDL_Delay(16);
        }

        if (current_view->game == 1)
        {
            is_menu_rendered = false;
            // handleEvents_game(quit_pntr, current_view, controlleur);
            while (SDL_PollEvent(&event) != 0)
            {
                if (event.type == SDL_QUIT)
                {
                    *quit_pntr = true;
                }

                else if (current_view->game == 1 && event.type == SDL_KEYDOWN)
                {
                    if (event.key.keysym.sym == SDLK_ESCAPE)
                    {
                        current_view->game = 0;
                        current_view->pause_menu = 1;
                        //*quit_pntr = true;
                    }
                }

                if (event.type == SDL_MOUSEBUTTONDOWN)
                {
                    int x = -1;
                    int y = -1;
                    SDL_GetMouseState(&x, &y);
                    if (x > 30 && x < 200 && y > 30 && y < 70)
                    {
                        if (mode == 1)
                        {
                            mode = 0;
                        }
                        else
                        {
                            mode = 1;
                        }
                    }
                }

                switch (event.type)
                {
                case SDL_KEYDOWN:
                    // Process key down events here...
                    if (event.key.keysym.sym == SDLK_UP)
                        controlleur->clavier->up = 1;
                    if (event.key.keysym.sym == SDLK_LEFT)
                        controlleur->clavier->left = 1;
                    if (event.key.keysym.sym == SDLK_RIGHT)
                        controlleur->clavier->right = 1;
                    if (event.key.keysym.sym == SDLK_SPACE)
                    {
                        // Charger le son du missile (WAV)
                        Mix_PlayChannel(4, missile3, 0);
                        if (channel == 0)
                            channel = 1;
                        // Create and add a new projectile if space bar is pressed
                        Projectile *newProjectile = create_projectile(ship, graphic->renderer);
                        if (newProjectile != NULL)
                        {
                            add_projectile(newProjectile, projectiles);
                        }
                    }

                    if (event.key.keysym.sym == SDLK_DOWN)
                    {
                        Mix_PlayChannel(2 + (channel % 2), missile2, 0);
                        channel++;                      // Cycle through channels 1-29
                        controlleur->clavier->down = 1; // Track down key state
                    }

                    if (event.key.keysym.sym == SDLK_w)
                    {
                        // change ship thrust to 50 if 500 and 500 if 50
                        if (ship->Thrust == 500)
                        {
                            ship->Thrust = 50;
                        }
                        else
                        {
                            ship->Thrust = 500;
                        }
                    }
                    if (event.key.keysym.sym == SDLK_x)
                    {
                        // change ship thrust to 6 if 3 and 3 if 6
                        if (ship->Angular_thrust == 3)
                        {
                            ship->Angular_thrust = 6;
                        }
                        else
                        {
                            ship->Angular_thrust = 3;
                        }
                    }

                    break;

                case SDL_KEYUP:
                    // Process key up events here...
                    if (event.key.keysym.sym == SDLK_UP)
                        controlleur->clavier->up = 0;
                    if (event.key.keysym.sym == SDLK_LEFT)
                        controlleur->clavier->left = 0;
                    if (event.key.keysym.sym == SDLK_RIGHT)
                        controlleur->clavier->right = 0;
                    if (event.key.keysym.sym == SDLK_DOWN)
                        controlleur->clavier->down = 0;
                    break;
                }
            }
            // Update the ship's position before drawing
            environnement_update(env, aste_img_tab, long_fenetre, haut_fenetre, vit_rot_inter, vitesse_inter, ship);
            update_vaisseau(ship, controlleur, deltaTime);
            update_direction_arrow(arrow, ship);
            handle_bullet_firing(controlleur->clavier, ship, graphic->renderer, bullets);
            handle_missile_firing(controlleur->clavier, ship, graphic->renderer, projectiles);

            refresh_window(graphic);
            if (check_collision(ship, env->asteroids, projectiles, bullets))
            {
                printf("ship>score %d\n", ship->score);
                printf("ship>time_alive %f\n", ship->time_alive);
                score_final = round(ship->score + (ship->time_alive) * 20);

                printf("game over, score final : %d\n", score_final);
                current_view->game = 0;
                current_view->death_menu = 1;

                reset_game(&ship, env, projectiles, bullets, controlleur, graphic);
            }

            // Convert ship's angle from radians to degrees for SDL_RenderCopyEx
            // double angleInDegrees = ship->mouv->angle * (180.0 / M_PI);
            double angleInDegrees2 = arrow->angle * (180.0 / M_PI);

            // Set ship rectangle position to be the center of the ship
            shipRect.x = (int)(ship->mouv->posX) - shipRect.w / 2; // Adjust if the ship's position represents its center
            shipRect.y = (int)(ship->mouv->posY) - shipRect.h / 2; // Adjust accordingly

            // OLD:
            /// SDL_Rect dstRect = {(int)(ship->mouv->posX) - 64, (int)(ship->mouv->posY) - 64, 128, 128}; // Centering the 128x128 ship image
            /// SDL_Point center = {64, 64};                                                               // Rotation center exactly in the middle of dstRect
            /// SDL_RenderCopyEx(graphic->renderer, monImage, NULL, &dstRect, -angleInDegrees + 90, &center, SDL_FLIP_NONE);

            // Draw the direction arrow image with correct rotation
            // Adjust dstRect2 for direction arrow to center the arrow image similarly
            // Draw the direction arrow image with correct rotation
            // Adjust dstRect2 for direction arrow to center the arrow image similarly

            SDL_Surface *surface_on = TTF_RenderText_Solid(font, button_text_on, (SDL_Color){255, 255, 255, 255});
            SDL_Texture *texture_on = SDL_CreateTextureFromSurface(graphic->renderer, surface_on);

            SDL_Surface *surface_off = TTF_RenderText_Solid(font, button_text_off, (SDL_Color){255, 255, 255, 255});
            SDL_Texture *texture_off = SDL_CreateTextureFromSurface(graphic->renderer, surface_off);

            // i want to draw button text to lock or unlock camera on screen
            SDL_Rect source = {0, 0, 200, 100};
            // SDL_Rect destination = {50, 50, 200, 100};

            SDL_Rect dstRect_off = {30, 30, surface_off->w, surface_off->h};
            SDL_Rect dstRect_on = {30, 30, surface_on->w, surface_on->h};

            // Update and draw projectiles
            update_projectiles(deltaTime, projectiles);
            update_bullets(deltaTime, bullets);
            free(missilesAmontTexture);
            missilesAmontTexture = NULL;
            missilesAmontTexture = load_missile_amount_texture(graphic, 5, 99);

            if (mode == 1)
            {
                SDL_RenderCopy(graphic->renderer, texture_on, &source, &dstRect_on);
                // Draw the ship image with correct rotation
                // Adjust dstRect for ship to center the ship image
                // update_camera(camera, ship, env, graphic, projectiles, bullets);
                update_direction_arrow(arrow, camera->vaisseau);
                update_camera(camera, ship, env, graphic, projectiles, bullets);
                draw_vaisseau(graphic, monImage, camera->vaisseau);
                SDL_Rect dstRect2 = {(int)(camera->vaisseau->mouv->posX) - arrowRect.w / 2, (int)(camera->vaisseau->mouv->posY) - arrowRect.h / 2, arrowRect.w, arrowRect.h}; // Centering the arrow image on the same center as the ship
                SDL_Point center2 = {arrowRect.w / 2, arrowRect.h / 2};                                                                                                       // Rotation center exactly in the middle of dstRect2
                SDL_RenderCopyEx(graphic->renderer, monImage2, NULL, &dstRect2, -angleInDegrees2 + 90, &center2, SDL_FLIP_NONE);
                SDL_RenderCopy(graphic->renderer, missilesAmontTexture->bigMissileTexture, NULL, &big_munitionts); // render munitions remaining
                SDL_RenderCopy(graphic->renderer, missilesAmontTexture->smallMissileTexture, NULL, &small_munitionts);
                draw_projectiles(graphic->renderer, camera->projectiles);
                draw_bullets(graphic->renderer, camera->bullets);
                draw_environnement(camera->env, graphic);
            }
            else
            {
                SDL_RenderCopy(graphic->renderer, texture_off, &source, &dstRect_off);
                // Draw the ship image with correct rotation
                // Adjust dstRect for ship to center the ship image
                draw_vaisseau(graphic, monImage, ship);
                SDL_Rect dstRect2 = {(int)(ship->mouv->posX) - arrowRect.w / 2, (int)(ship->mouv->posY) - arrowRect.h / 2, arrowRect.w, arrowRect.h}; // Centering the arrow image on the same center as the ship
                SDL_Point center2 = {arrowRect.w / 2, arrowRect.h / 2};                                                                               // Rotation center exactly in the middle of dstRect2
                SDL_RenderCopyEx(graphic->renderer, monImage2, NULL, &dstRect2, -angleInDegrees2 + 90, &center2, SDL_FLIP_NONE);
                SDL_RenderCopy(graphic->renderer, missilesAmontTexture->bigMissileTexture, NULL, &big_munitionts); // render munitions remaining
                SDL_RenderCopy(graphic->renderer, missilesAmontTexture->smallMissileTexture, NULL, &small_munitionts);
                draw_projectiles(graphic->renderer, projectiles);
                draw_bullets(graphic->renderer, bullets);
                draw_environnement(env, graphic);
            }

            one_tour++;

            if (one_tour == 1)
            {
                mode = 0;
            }

            // Update the screen with everything that's been drawn
            SDL_RenderPresent(graphic->renderer);
            // Delay to limit frame rate
            SDL_Delay(16);
        }
    }

    // Cleanup
    delete_vaisseau(ship);
    environnement_delete(env);
    delete_controlleur(controlleur);
    free(arrow);
    cleanup_projectiles(projectiles);
    cleanup_bullets(bullets);
    destroyTextures(textTextures);
    Mix_FreeChunk(missile3);
    Mix_FreeChunk(missile2);
    Mix_FreeChunk(bg_sound);
    Mix_CloseAudio();
    delete_graphic(graphic);
    return EXIT_SUCCESS;
}

// void quit()
// {
//     delete_vaisseau(ship);
//     environnement_delete(env);
//     delete_controlleur(controlleur);
//     free(arrow);
//     cleanup_projectiles(projectiles);
//     cleanup_bullets(bullets);
//     destroyTextures(textTextures);
//     Mix_FreeChunk(missile3);
//     Mix_FreeChunk(missile2);
//     Mix_FreeChunk(bg_sound);
//     Mix_CloseAudio();
//     delete_graphic(graphic);
//     return EXIT_SUCCESS;
// }