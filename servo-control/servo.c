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

int randint(int from, int to)
{
   return (random() % (to - from + 1)) + from;
}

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

int main(int argc, char *argv[])
{
   // init gpio library
   if (gpioInitialise() < 0) return -1;

   // waits can stop program any time using control C
   gpioSetSignalFunc(SIGINT, stop);

   // will change, currently you must manually choose gpio outputs. Once we figure out layout we can fix this
   if (argc == 1) used[4] = 1;
   else
   {
      for (i=1; i<argc; i++)
      {
         g = atoi(argv[i]);
         if ((g>=0) && (g<NUM_GPIO)) used[g] = 1;
      }
   }

   printf("Sending servos pulses to GPIO");

   while (run)
   {
    float input = get_controller_value(); // Replace with your real input method
    int pulse_width = map_input_to_pulse(input); // Convert to 1000-2000 range

    // updates each servo depending on input
    for (g = 0; g < NUM_GPIO; g++)
    {
        if (used[g])
        {
            gpioServo(g, pulse_width);
        }
    }

    time_sleep(0.02); // 20 ms, standard servo refresh rate
   }

   printf("\ntidying up\n");

   for (g=0; g<NUM_GPIO; g++)
   {
      if (used[g]) gpioServo(g, 0);
   }

   gpioTerminate();

   return 0;
}

