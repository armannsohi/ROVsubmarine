#pragma once

#include<stdbool.h>
#include<string.h>
#include<sys/stat.h>
#include<errno.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define DEFAULT_PERIOD 100000 //ns
#define DEFAULT_DUTY_CYCLE 0.5

#define BASE_PATH "~/../../sys/class/pwm/pwmchip0"
#define PWM_CHANNEL 0
#define PATH_MAX 256 


// Public functions
// Read and write from Raspberry Pi PWM files to configure GPIO pin to PWM
bool write_to_file(const char* path, const char* buffer);
bool read_from_file(const char* path, char* buffer);


// Setter functions to set PWM parameters 
void set_pwm_enable(bool is_enabled);
void set_pwm_period(int period);
void set_pwm_duty_cycle(int duty_cycle_duration);
void set_pwm_duty_cycle_percent(float percent, int period);

void export_pwm(void);
char* get_pwm_path(void);
char* get_export_path(void);

// Getter functions for period, duty cycle, and enabled status
int get_pwm_duty_cycle(void);
int get_pwm_period(void);
int get_pwm_enabled(void);

void cleanup(void);


