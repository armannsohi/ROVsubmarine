/*******************************************************************************
 * INCLUDES                                                                    *
 ******************************************************************************/
#include <stdint.h>
#include <pigpio.h>

enum{
    TRIGGER = 0,
    WAIT = 1
};
volatile float distance = 0;
volatile unsigned int time = 0;
volatile int state = TRIGGER;
volatile uint32_t stop_echo;
volatile uint32_t start_echo;


char PING_Init(void) {
    // init other libraries
    BOARD_Init();
    TIMER_Init();

    // this block initializes the GPIO output pin (PB8, PWM_5 on shield)
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    // this block inits the timer generated interrupt
    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = 83; // divide by 1 prescaler (84-1) = 1 Mhz tick
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = 0xFFFF; // MUST CHANGE. number of clock cycles between interrupts
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
    {
        return ERROR;
    }
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
    {
        return ERROR;
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
    {
        return ERROR;
    }
    HAL_TIM_Base_Start_IT(&htim3); // start interrupt

    // this block inits the external pin-generted interrupt on any change of pin PB5 (ENC_B)
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    return SUCCESS;
}

 
// TIM3 ISR
void TIM3_IRQHandler(void) {
    if (__HAL_TIM_GET_IT_SOURCE(&htim3, TIM_IT_UPDATE) != RESET) {
        __HAL_TIM_CLEAR_IT(&htim3, TIM_IT_UPDATE); // clear interrupt flag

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
    float distance = time * .0154 +  0.7186;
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
