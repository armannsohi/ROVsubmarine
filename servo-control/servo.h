// servo_controller.h
#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <pigpio.h>

#define NUM_GPIO 4

// Pulse width range for servo control (in microseconds)
#define MIN_WIDTH 1000
#define MAX_WIDTH 2000

// Global run flag
extern int run;

// Servo control arrays
extern int step[NUM_GPIO];
extern int width[NUM_GPIO];
extern int used[NUM_GPIO];

// Function declarations
int randint(int from, int to);
int get_controller_value();  // Should be defined in a source file
int map_input_to_pulse(float input);
void stop(int signum);

#endif // SERVO_CONTROLLER_H
