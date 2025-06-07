#include "light.h"
#include <stdio.h>
#include <pigpio.h>

#define LIGHT_GPIO_ADDR 16

bool light_setup(){
    gpioInitialise();
    bool out = gpioSetMode(LIGHT_GPIO_ADDR, PI_OUTPUT);
    return out;
}

void light_on(){
    gpioWrite(LIGHT_GPIO_ADDR, 1);
}

void light_off(){
    gpioWrite(LIGHT_GPIO_ADDR, 0);
}

// int main(){
//     light_setup();
//     while(true){
//         light_on();
//         time_sleep(1);
//         light_off();
//         time_sleep(1);
//     }

// }