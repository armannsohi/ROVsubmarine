#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <SDL3/SDL.h>
#include <sstream>

// Initializes SDL and opens the first available gamepad
void initialize_SDL(SDL_Gamepad*& gamepad);

// Normalizes thumbstick values (-32768 to 32767) into -0.5 to 0.5
float normalizeThumb(int x, int y);

// Normalizes trigger values (0 to 32767) into 0.0 to 1.0
float normalizeTrigger(float value);

// Populates a stringstream with packed input state from the gamepad
void GetInput_Packed(SDL_Gamepad* gamepad, std::stringstream& ss);

#endif // CONTROLLER_H
