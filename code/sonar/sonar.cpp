/*******************************************************************************
 * INCLUDES                                                                    *
 ******************************************************************************/
#include <stdint.h>
#include "pigpio.h"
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
int TRIG = 18;
int ECHO = 16;

void INTER_HANDLE(){
    // echo pin high or low, record time, 
    if( gpioRead( ECHO ) ){
        start_echo = chrono::system_clock::now();
    }
    else{
        stop_echo = chrono::system_clock::now();
        time = stop_echo - start_echo;
    }
}

char PING_Init(void) {
    gpioInitialize();
    gpioSetISRFunc(TRIG, EITHER_EDGE, INTER_HANDLE() );
    gpioSetMode(ECHO, PI_INPUT);

}

 
// TIM3 ISR
void loop(){

    while(true){
        // state machine of your design
        switch(state){
            case TRIGGER:
                // 10 µs
                
                // setting GPIO pin 5 high
                HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,1);
                // waiting 10 µs, sets an interupt for the clock to trigger
                // after 10 µs
                __HAL_TIM_SET_COUNTER(&htim3,0);
                __HAL_TIM_SET_AUTORELOAD(&htim3,10);
                


                // sets GPIO pin 5 to 0
                
                state = WAIT;

                break;
            case WAIT:
                // 60 ms for interupt, sets pin 5 to zero to stop trigger
                HAL_GPIO_WritePin(GPIOB,GPIO_PIN_8,0);
                __HAL_TIM_SET_COUNTER(&htim3,0);
                __HAL_TIM_SET_AUTORELOAD(&htim3,60000);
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
unsigned int PING_GetDistance(void){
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
unsigned int PING_GetTimeofFlight(void){
    return time;
}
