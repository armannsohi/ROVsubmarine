#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#include <pigpio.h>
#include "servo.h"
/*
# servo_demo.c
# 2016-10-08
# Public Domain

gcc -Wall -pthread -o servo_demo servo_demo.c -lpigpio

sudo ./servo_demo          # Send servo pulses to GPIO 4.
sudo ./servo_demo 23 24 25 # Send servo pulses to GPIO 23, 24, 25.
*/

#define NUM_GPIO 32

/*
Position -90° → ~1.0 ms pulse
Position 0° → 1.5 ms pulse
Position +90° → ~2.0 ms pulse
*/
#define MIN_WIDTH 1000
#define MAX_WIDTH 2000

int run=1;

int step[NUM_GPIO];
int width[NUM_GPIO];
int used[NUM_GPIO];

// replace this with your actual input method
// should be 2. One for side-to-side motion, other for up and down
// one joystick for acceleration, other for movement
int get_controller_value(){
   return 1;
} 

// Map controller input [-1.0, 1.0] to [1000, 2000] µs pulse width
int map_input_to_pulse(float input)
{
    return (int)((input + 1.0) * 500.0 + 1000.0);
}

// takes 
void stop(int signum)
{
   run = 0;
}