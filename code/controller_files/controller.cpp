#include <iostream>
#include <SDL3/SDL.h>
#include <QThread>
#include <sstream>
#include <string>
#include "controller.h"

// Normalize thumbstick values (-32768 to 32767) into -0.5 to 0.5
float normalizeThumb(int x, int y)
{
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    float magnitude = sqrt(fx * fx + fy * fy);
    if (magnitude <= 7849)
    {
        return 0.0f;
    }
    return fx / magnitude;
}

// Normalize trigger values (0 to 255) into 0.0 to 1.0
float normalizeTrigger(float value)
{
    return static_cast<float>(value) / 32767.0f;
}

void GetInput_Packed(SDL_Gamepad* gamepad, std::stringstream& ss){
    bool a_pressed = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_SOUTH);
    bool b_pressed = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_EAST);
    bool y_pressed = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_NORTH);
    bool x_pressed = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_WEST);
    bool rb_pressed = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
    bool lb_pressed = SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);

    float lt = normalizeTrigger(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER));
    float rt = normalizeTrigger(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));

    float lx = normalizeThumb(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX), SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY));
    float ly = normalizeThumb(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY), SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX));
    float rx = normalizeThumb(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTX), SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTY));
    float ry = normalizeThumb(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTY), SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTX));

    ss << "A:" << a_pressed << "\n"
       << "B:" << b_pressed << "\n"
       << "X:" << x_pressed << "\n"
       << "Y:" << y_pressed << "\n"
       << "RB:" << rb_pressed << "\n"
       << "LB:" << lb_pressed << "\n"
       << "Left Trigger:" << lt << "\n"
       << "Right Trigger:" << rt << "\n"
       << "Left Stick X:" << lx << "\n"
       << "Left Stick Y:" << ly << "\n"
       << "Right Stick X:" << rx << "\n"
       << "Right Stick Y:" << ry << "\n";
}

void initialize_SDL(SDL_Gamepad*& gamepad){
    if (!SDL_Init(SDL_INIT_GAMEPAD)){
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return;
    }
    SDL_UpdateGamepads();

    int numPads = 0;
    SDL_JoystickID* padIDs = SDL_GetGamepads(&numPads);
    if (numPads == 0){
        std::cerr << "No gamepads connected.\n";
        SDL_Quit();
        return;
    }

    SDL_JoystickID id = padIDs[0];
    SDL_free(padIDs);

    gamepad = SDL_OpenGamepad(id);
    if(!gamepad){
        std::cerr << "Failed To open gamepad: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return;
    }
    std::cout << "Gamepad connected: " << SDL_GetGamepadName(gamepad) << std::endl;
}
