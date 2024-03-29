#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480
#define ACCELERATION_VALUE 100.0f

typedef struct {
    float x, y;          // Position
    float speedX, speedY; // Speed
    float accelX, accelY; // Acceleration
    int size;            // Square size
    // Key state flags
    int upPressed;
    int downPressed;
    int leftPressed;
    int rightPressed;
} Square;

void updateKeyStates(Square* square, SDL_Event* event) {
    int keyState = (event->type == SDL_KEYDOWN) ? 1 : 0; // 1 if keydown, 0 if keyup

    switch (event->key.keysym.sym) {
        case SDLK_UP:
            square->upPressed = keyState;
            break;
        case SDLK_DOWN:
            square->downPressed = keyState;
            break;
        case SDLK_LEFT:
            square->leftPressed = keyState;
            break;
        case SDLK_RIGHT:
            square->rightPressed = keyState;
            break;
        case SDLK_SPACE:
            if (keyState) { // Only reset on keydown, not keyup
                square->accelX = 0;
                square->accelY = 0;
                square->speedX = 0;
                square->speedY = 0;
            }
            break;
    }
}

void applyKeyBasedAcceleration(Square* square) {
    square->accelX = 0;
    square->accelY = 0;

    if (square->upPressed) square->accelY -= ACCELERATION_VALUE;
    if (square->downPressed) square->accelY += ACCELERATION_VALUE;
    if (square->leftPressed) square->accelX -= ACCELERATION_VALUE;
    if (square->rightPressed) square->accelX += ACCELERATION_VALUE;
}

void updateSquare(Square* square, float deltaTime) {
    applyKeyBasedAcceleration(square);

    // Update speed based on acceleration
    square->speedX += square->accelX * deltaTime;
    square->speedY += square->accelY * deltaTime;

    // Update position based on speed
    square->x += square->speedX * deltaTime;
    square->y += square->speedY * deltaTime;

            // Optional: Implement boundary checks to prevent the square from leaving the screen
            if (square->x < 0) {
                square->x = WINDOW_WIDTH - square->size;
            }
            if (square->y < 0) {
                square->y = WINDOW_HEIGHT - square->size;
            }
            if (square->x > WINDOW_WIDTH - square->size) {
                square->x = 0;
            }
            if (square->y > WINDOW_HEIGHT - square->size) {
                square->y = 0;
            }
        }

int main(int argc, char *argv[]) {
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow("Fenêtre avec carré", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    Square square = {WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f, 0, 0, 0, 0, 50, 0, 0, 0, 0};
    int running = 1;
    Uint32 lastTime = SDL_GetTicks(), currentTime, deltaTime;

    while (running) {
        currentTime = SDL_GetTicks();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
                updateKeyStates(&square, &event);
            }
        }

        updateSquare(&square, deltaTime / 1000.0f); // Convert deltaTime to seconds

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_Rect rect = {(int)(square.x - square.size / 2), (int)(square.y - square.size / 2), square.size, square.size};
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &rect);

        SDL_RenderPresent(renderer);

        SDL_Delay(16); // Approximately 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}
