#include <stdalign.h>
#include "sonar.h"
// import signal                   
// import sys
// import RPi.GPIO as GPIO
volatile int sound[3] = {0,0,0}
// [tof, end, start]

int pulse(){
    // gpio pin to trigger 
    return 0;
}
int get_tof(){
    // do math, using a linear regression, fit the line to our data
    return sound[0];
}
int get_dist(){
    // do math, using a linear regression, fit the line to our data
    inst dist = 1 * sound [0] + 0;
    // dist = M x + b
    return return dist;
}

int interrupt(){
    // if(rising edge)
    // record start
    // if falling edge 
    // record end time
    return 0;
}