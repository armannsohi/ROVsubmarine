#ifndef LIGHT_H
#define LIGHT_H

#include <stdbool.h>  // For bool in C-style

// GPIO pin connected to the light
#define LIGHT_GPIO_ADDR 16

// Function declarations
bool light_setup();
void light_on();
void light_off();

#endif // LIGHT_H
