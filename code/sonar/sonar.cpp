/*******************************************************************************
 * INCLUDES                                                                    *
 ******************************************************************************/
#include <stdint.h>
#include "pigpio.h"
#include <chrono>
#include "time.h"
#include <iostream>


#include <thread>

enum{
    TRIGGER = 0,
    WAIT = 1
};
volatile float distance = 0;
volatile unsigned int tim = 0;
volatile int state = TRIGGER;
volatile uint32_t stop_echo;
volatile uint32_t start_echo;
#define TRIG 18
#define ECHO 16


void INTER_HANDLE(int gpio, int level, uint32_t tick){
    /*
    // echo pin high or low, record tim, 
    if( gpioRead( ECHO ) ){
        start_echo = chrono::system_clock::now();
    }
    else{
        stop_echo = chrono::system_clock::now();
        tim = stop_echo - start_echo;
    }
    */
   printf("\n\ni\n\n");
    if(gpioRead(ECHO)){
        //Returns the current system tick.
        //Tick is the number of microseconds since system boot.
        start_echo = gpioTick();
        printf("up");
        return;
    }
    else{
        stop_echo = gpioTick();
        tim = stop_echo - start_echo;
        printf("down");
        return;
    }
}

int sonar_init(void) {
    // init gpio (prolly don't gotta do this because we do in the main control loop)
    // must be terminated before program exit
    if( gpioInitialise() < 0){
        printf("gpio aint initin");
        return 1;
    }
    /*
    gpioSetISRFunc(TRIG, EITHER_EDGE, INTER_HANDLE());
    gpioSetMode(ECHO, PI_INPUT);
    */

    // gpioSetMode(ECHO, PI_INPUT);
    gpioSetMode(TRIG, PI_OUTPUT);

    // function input must be pointer to function INTER_HANDLE
    // added timout(in milisecs) 
    // int gpioSetISRFunc(unsigned gpio, unsigned edge, int timeout, gpioISRFunc_t f)
    if( gpioSetISRFunc(ECHO + 512, EITHER_EDGE, 60, INTER_HANDLE) == 0){
        printf("Interupt Set\n");
    }
    else{
        printf("Interrupt Setup Failure\n");
    }

    // might not need this
    // pulse();

    return 0;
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
    // be sure to calibrate!
    distance = tim * 1 +  0;
    unsigned int dist = (unsigned int) distance;
    return dist;
}

/**
 * @function    PING_GettimofFlight(void)
 * @brief       Returns the raw microsecond duration of the echo from the sensor.
 *              NO I/O should be done in this function.
 * @return      tim of flight in uSec
 */
unsigned int get_tof(void){
    return tim;
}

 
// TIM3 ISR
// changed pgioWrite() arguments
void pulse(){

    while(true){
        // state machine of your design
        switch(state){
            case TRIGGER:
                // 10 µs
                
                // setting GPIO pin ECHO high
                gpioWrite(TRIG, 1);
                // waiting 10 µs, sets an interupt for the clock to trigger
                // after 10 µs
                //this_thread::sleep_for(chrono::milliseconds(10));
                gpioDelay(10);
                
                // sets GPIO pin 5 to 0
                
                state = WAIT;
                // printf("whadahelyl\n");

                break;
            case WAIT:
                // 60 ms for interupt, sets pin 5 to zero to stop trigger
                //     if(){
                gpioWrite(TRIG, 0);

                // while(!gpioRead(ECHO)){
                //     start_echo = gpioTick();
                //     printf("gpio ECHO = 0 \n");
                // }

                // while(gpioRead(ECHO)){
                //     stop_echo = gpioTick();
                //     tim = stop_echo - start_echo;
                //     printf("gpio ECHO = 1 \n");
                // }
                std::this_thread::sleep_for(std::chrono::milliseconds(60));
                state = TRIGGER;
		        printf("\n\n%d \n\n",get_tof());
                break;
        }
    }
}


int main(){
    if(sonar_init() != 0){
        return 1;
    }
    pulse();

    // // thread for pulse
    // std::thread pulse_thread(pulse);

    // // Example: print distance every second
    // for (int i = 0; i < 10; ++i) {
    //     std::this_thread::sleep_for(std::chrono::seconds(1));
    //     printf("tim of flight: %u µs\n", get_tof());
    //     printf("Distance: %u mm\n\n", get_dist());
    // }

    // // stop gpio lib
    // gpioTerminate();

    // // exit
    // return 0;
}

// dont need this
//main();
