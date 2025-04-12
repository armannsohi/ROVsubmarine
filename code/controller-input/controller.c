#include <SDL2/SDL.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_GAMECONTROLLER) < 0) {
        printf("Failed to init SDL: %s\n", SDL_GetError());
        return 1;
    }

    // Open the first available controller
    SDL_GameController* controller = NULL;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            controller = SDL_GameControllerOpen(i);
            if (controller) {
                printf("Controller %d connected: %s\n", i, SDL_GameControllerName(controller));
                break;
            }
        }
    }

    if (!controller) {
        printf("No controller found.\n");
        SDL_Quit();
        return 1;
    }

    SDL_Event e;
    int running = 1;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
            else if (e.type == SDL_CONTROLLERBUTTONDOWN) {
                printf("Button %s pressed\n", SDL_GameControllerGetStringForButton(e.cbutton.button));
            }
            else if (e.type == SDL_CONTROLLERAXISMOTION) {
                if (abs(e.caxis.value) > 8000) { // deadzone filter
                    printf("Axis %s moved: %d\n",
                        SDL_GameControllerGetStringForAxis(e.caxis.axis),
                        e.caxis.value);
                }
            }
        }
        SDL_Delay(16); // ~60 FPS
    }

    SDL_GameControllerClose(controller);
    SDL_Quit();
    return 0;
}
