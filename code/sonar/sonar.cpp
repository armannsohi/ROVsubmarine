/*******************************************************************************
 * INCLUDES                                                                    *
 ******************************************************************************/
#include <stdint.h>
#include "pigpio.h"
#include "sonar.h"
#include  <time.h>
#include <chrono>
#include <iostream>

enum{
    TRIGGER = 0,
    WAIT = 1
};
volatile float distance = 0;
volatile unsigned int time = 0;
volatile int state = TRIGGER;
volatile uint32_t stop_echo;
volatile uint32_t start_echo;
#DEFINE TRIG 18
#DEFINE ECHO 16
extern int pi

void INTER_HANDLE(){
    /*
    // echo pin high or low, record time, 
    if( gpioRead( ECHO ) ){
        start_echo = chrono::system_clock::now();
    }
    else{
        stop_echo = chrono::system_clock::now();
        time = stop_echo - start_echo;
    }
    */
    if(pgioREAD(ECHO)){
        //Returns the current system tick.
        //Tick is the number of microseconds since system boot.
        start_echo = gpioTick();
    }
    else{
        stop_echo = gpioTick();
    }
}

int sonar_init(void) {
    // init gpio (prolly don't gotta do this because we do in the main control loop)
    // must be terminated before program exit
    if( gpioInitialize() < 0){
        printf("gpio aint initin");
    }
    /*
    gpioSetISRFunc(TRIG, EITHER_EDGE, INTER_HANDLE());
    gpioSetMode(ECHO, PI_INPUT);
    */

    // function input must be pointer to function INTER_HANDLE
    // added timeout(in milisecs) 
    gpioSetISRFunc(TRIG, EITHER_EDGE, 0, INTER_HANDLE);
    gpioSetMode(ECHO, PI_INPUT);

    
    pulse();
}

 
// TIM3 ISR
void pulse(){

    while(true){
        // state machine of your design
        switch(state){
            case TRIGGER:
                // 10 µs
                
                // setting GPIO pin ECHO high
                gpioWrite(pi, ECHO, 1);
                // waiting 10 µs, sets an interupt for the clock to trigger
                // after 10 µs
                this_thread::sleep_for(chrono::milliseconds(10));
                
                


                // sets GPIO pin 5 to 0
                
                state = WAIT;

                break;
            case WAIT:
                // 60 ms for interupt, sets pin 5 to zero to stop trigger
                gpioWrite(pi, ECHO, 0)
                this_thread::sleep_for(chrono::milliseconds(60000));
                state = TRIGGER;

                break;
        }
    }
}


/**
 * @function    PING_GetDistance(void)
 * @brief       Returns the calculated distance in mm using the sensor model determined
 *              experimentally. 
 *              No I/O should be done in this function
 * @return      distance in mm
 */
unsigned int get_dist(void){
    // returns the calibrated distance using the regressed data curve.
    float distance = time * 1 +  0;
    unsigned int dist = (unsigned int) distance;
    return dist;
}

/**
 * @function    PING_GetTimeofFlight(void)
 * @brief       Returns the raw microsecond duration of the echo from the sensor.
 *              NO I/O should be done in this function.
 * @return      time of flight in uSec
 */
unsigned int get_tof(void){
    return time;
}

int main(){

    sonar_init();

}

main();