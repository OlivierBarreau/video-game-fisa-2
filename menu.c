#include "menu.h"

SDL_Texture *loadTextTexture(const char *text, SDL_Color color, TTF_Font *font, SDL_Renderer *renderer)
{ // pour les textes
    // Render text surface
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, text, color);
    if (!textSurface)
    {
        printf("Unable to render text surface! SDL_ttf Error: %s\n", TTF_GetError());
        return NULL;
    }

    // Create texture from surface pixels
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, textSurface);
    if (!texture)
    {
        printf("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        return NULL;
    }

    // Get rid of old surface
    SDL_FreeSurface(textSurface);

    return texture;
}

SDL_Texture *loadImageTexture(const char *path, SDL_Renderer *renderer)
{ // pour les images
    // Load image at specified path
    SDL_Surface *loadedSurface = IMG_Load(path);
    if (!loadedSurface)
    {
        printf("Unable to load image %s! SDL_image Error: %s\n", path, IMG_GetError());
        return NULL;
    }

    // Create texture from surface pixels
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, loadedSurface);
    if (!texture)
    {
        printf("Unable to create texture from %s! SDL Error: %s\n", path, SDL_GetError());
    }

    // Get rid of old loaded surface
    SDL_FreeSurface(loadedSurface);

    return texture;
}

void handleEvents_menu(bool *quit_pntr, vue *current_view, SDL_Rect startRect, SDL_Rect exitRect, SDL_Rect resumeRect, SDL_Rect restartRect)
{
    SDL_Event event;
    while (SDL_PollEvent(&event) != 0)
    {
        // printf("test");
        if (event.type == SDL_QUIT)
        {
            *quit_pntr = true;
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN)
        { // SDL_MOUSEMOTION
            int mouseX, mouseY;
            SDL_GetMouseState(&mouseX, &mouseY);
            if (mouseX >= startRect.x && mouseX <= startRect.x + startRect.w &&
                mouseY >= startRect.y && mouseY <= startRect.y + startRect.h)
            { // If we click on Start or Resume game
                // Handle start button click (e.g., start the game)
                printf("Start/Resume/Resart button clicked!\n");
                current_view->main_menu = 0;
                current_view->pause_menu = 0;
                current_view->death_menu = 0;
                current_view->game = 1;
            }

            else if (mouseX >= exitRect.x && mouseX <= exitRect.x + exitRect.w &&
                     mouseY >= exitRect.y && mouseY <= exitRect.y + exitRect.h)
            {
                *quit_pntr = true;
            }
        }
    }
}

void destroyTextures(TextTexture *textTexture)
{
    // Destroy textures before destroying renderer and window
    if (textTexture->startTexture != NULL)
    {
        SDL_DestroyTexture(textTexture->startTexture);
        textTexture->startTexture = NULL;
    }

    if (textTexture->exitTexture != NULL)
    {
        SDL_DestroyTexture(textTexture->exitTexture);
        textTexture->exitTexture = NULL;
    }

    if (textTexture->restartTexture != NULL)
    {
        SDL_DestroyTexture(textTexture->restartTexture);
        textTexture->restartTexture = NULL;
    }

    if (textTexture->pauseTexture != NULL)
    {
        SDL_DestroyTexture(textTexture->pauseTexture);
        textTexture->pauseTexture = NULL;
    }
    if (textTexture->game_OVER != NULL)
    {
        SDL_DestroyTexture(textTexture->game_OVER);
        textTexture->game_OVER = NULL;
    }
    if (textTexture->GAME_over != NULL)
    {
        SDL_DestroyTexture(textTexture->GAME_over);
        textTexture->GAME_over = NULL;
    }
    if (textTexture->score != NULL)
    {
        SDL_DestroyTexture(textTexture->score);
        textTexture->score = NULL;
    }
    // Quit SDL_ttf
    TTF_Quit();

    // Quit SDL
    // SDL_Quit();
}

// Peut etre changer les Rect en pointeur
void render_menu(TTF_Font *font, vue *current_view, TextTexture *textTextures, SDL_Rect startRect, SDL_Rect exitRect, SDL_Rect resumeRect, SDL_Rect restartRect,SDL_Rect GAME_over_FRECT,SDL_Rect game_OVER_LRECT,SDL_Rect score_Rect, SDL_Renderer *renderer)
{

    // Clear screen

    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(renderer);

    // Render background image
    SDL_Texture *backgroundImage = loadImageTexture("images/background.jpg", renderer);
    SDL_RenderCopy(renderer, backgroundImage, NULL, NULL);
    SDL_DestroyTexture(backgroundImage); // Free the texture after rendering

    if (current_view->main_menu == 1)
    {
        // Render buttons if textures are not already loaded
        SDL_RenderCopy(renderer, textTextures->startTexture, NULL, &startRect);
        SDL_RenderCopy(renderer, textTextures->exitTexture, NULL, &exitRect);
    }

    if (current_view->pause_menu == 1)
    {
        // Render buttons if textures are not already loaded
        SDL_RenderCopy(renderer, textTextures->pauseTexture, NULL, &resumeRect);
        SDL_RenderCopy(renderer, textTextures->exitTexture, NULL, &exitRect);
    }
    if (current_view->death_menu == 1)
    {
        // Render buttons if textures are not already loaded
        SDL_RenderCopy(renderer, textTextures->restartTexture, NULL, &restartRect);
        SDL_RenderCopy(renderer, textTextures->exitTexture, NULL, &exitRect);
        
        SDL_RenderCopy(renderer, textTextures->score, NULL, &score_Rect);
        SDL_RenderCopy(renderer, textTextures->GAME_over, NULL, &GAME_over_FRECT);
        SDL_RenderCopy(renderer, textTextures->game_OVER, NULL, &game_OVER_LRECT);

    }

    // Update screen
    SDL_RenderPresent(renderer);
}




vue *init_views()
{
    vue *current_view = calloc(1, sizeof(vue));
    current_view->main_menu = 1;
    current_view->game = 0;
    current_view->pause_menu = 0;
    current_view->death_menu = 0;
    return current_view;
}