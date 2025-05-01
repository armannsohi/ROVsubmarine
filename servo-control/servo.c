#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#include <pigpio.h>
#include "servo.h"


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