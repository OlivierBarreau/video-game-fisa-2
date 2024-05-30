// clang -Wall test_menu.c -o menu -lSDL2 -lSDL2_ttf -lSDL2_image
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>

// Function prototypes
bool init(int a);
void close();
void handleEvents(bool *b);
void render(TTF_Font *gFont);                                                     // Added gFont parameter
SDL_Texture *loadTextTexture(const char *text, SDL_Color color, TTF_Font *gFont); // Added gFont parameter
SDL_Texture *loadTexture(const char *path);

// SDL variables
SDL_Window *gWindow = NULL;
SDL_Renderer *gRenderer = NULL;
SDL_Texture *startTexture = NULL;
SDL_Texture *exitTexture = NULL;
SDL_Rect startRect = {100, 100, 600, 150};
SDL_Rect exitRect = {100, 400, 600, 150};
SDL_Event event;
TTF_Font *gFont = NULL; // Global font variable

int main(int argc, char *args[])
{
    // printf("arg1 = %s\n", args[1]);
    // int taille_police = atoi(args[1]);
    int taille_police = 80;

    SDL_RenderSetIntegerScale(gRenderer, SDL_TRUE);

    // Initialize SDL
    if (!init(taille_police))
    {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    // Main loop
    bool quit = false; // Declare quit variable here
    bool *quit_pntr = &quit;
    while (!quit)
    {
        // Handle events
        handleEvents(quit_pntr);

        // Render
        render(gFont); // Pass gFont to render function
    }

    // Clean up and close SDL
    close();

    return 0;
}

bool init(int taille_police)
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return false;
    }

    // Create window
    gWindow = SDL_CreateWindow("Menu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               800, 600, SDL_WINDOW_SHOWN);
    if (!gWindow)
    {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return false;
    }

    // Create renderer
    gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
    if (!gRenderer)
    {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return false;
    }
    SDL_RenderSetScale(gRenderer, 1, 1);
    // Initialize SDL_ttf
    if (TTF_Init() == -1)
    {
        printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
        return false;
    }

    // Load font
    gFont = TTF_OpenFont("Stoutface.ttf", taille_police);
    if (!gFont)
    {
        printf("Failed to load font! SDL_ttf Error: %s\n", TTF_GetError());
        return false;
    }

    return true;
}

void close(void)
{
    // Destroy textures before destroying renderer and window
    SDL_DestroyTexture(startTexture);
    SDL_DestroyTexture(exitTexture);

    // Destroy renderer and window
    SDL_DestroyRenderer(gRenderer);
    SDL_DestroyWindow(gWindow);

    // Quit SDL_ttf
    TTF_Quit();

    // Quit SDL
    SDL_Quit();
}

void handleEvents(bool *quit_pntr)
{
    while (SDL_PollEvent(&event) != 0)
    {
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
            {
                // Handle start button click (e.g., start the game)
            }
            else if (mouseX >= exitRect.x && mouseX <= exitRect.x + exitRect.w &&
                     mouseY >= exitRect.y && mouseY <= exitRect.y + exitRect.h)
            {
                *quit_pntr = true;
            }
        }
    }
}

void render(TTF_Font *gFont)
{
    // Clear screen
    SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(gRenderer);

    // Render background image
    SDL_Texture *backgroundImage = loadTexture("background.jpg");
    SDL_RenderCopy(gRenderer, backgroundImage, NULL, NULL);
    SDL_DestroyTexture(backgroundImage); // Free the texture after rendering

    // Render buttons if textures are not already loaded
    if (!startTexture)
    {
        SDL_Color textColor = {255, 255, 255, 255}; // R G B transparence
        startTexture = loadTextTexture("Start Game", textColor, gFont);
        if (!startTexture)
        {
            printf("Failed to load start button texture!\n");
            return;
        }
    }
    if (!exitTexture)
    {
        SDL_Color textColor = {255, 255, 255, 255}; // R G B transparence
        exitTexture = loadTextTexture("Exit Game", textColor, gFont);
        if (!exitTexture)
        {
            printf("Failed to load exit button texture!\n");
            return;
        }
    }

    // Render buttons
    SDL_RenderCopy(gRenderer, startTexture, NULL, &startRect);
    SDL_RenderCopy(gRenderer, exitTexture, NULL, &exitRect);

    // Update screen
    SDL_RenderPresent(gRenderer);
}

SDL_Texture *loadTextTexture(const char *text, SDL_Color color, TTF_Font *gFont)
{
    // Render text surface
    SDL_Surface *textSurface = TTF_RenderText_Solid(gFont, text, color);
    if (!textSurface)
    {
        printf("Unable to render text surface! SDL_ttf Error: %s\n", TTF_GetError());
        return NULL;
    }

    // Create texture from surface pixels
    SDL_Texture *texture = SDL_CreateTextureFromSurface(gRenderer, textSurface);
    if (!texture)
    {
        printf("Unable to create texture from rendered text! SDL Error: %s\n", SDL_GetError());
        return NULL;
    }

    // Get rid of old surface
    SDL_FreeSurface(textSurface);

    return texture;
}

SDL_Texture *loadTexture(const char *path)
{
    // Load image at specified path
    SDL_Surface *loadedSurface = IMG_Load(path);
    if (!loadedSurface)
    {
        printf("Unable to load image %s! SDL_image Error: %s\n", path, IMG_GetError());
        return NULL;
    }

    // Create texture from surface pixels
    SDL_Texture *texture = SDL_CreateTextureFromSurface(gRenderer, loadedSurface);
    if (!texture)
    {
        printf("Unable to create texture from %s! SDL Error: %s\n", path, SDL_GetError());
    }

    // Get rid of old loaded surface
    SDL_FreeSurface(loadedSurface);

    return texture;
}
