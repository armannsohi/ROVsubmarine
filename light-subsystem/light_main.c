#include "light_controller.h"

int main(int argc, char** argv){
	// TODO: Implement abstracted pwm file read/write code and check whether sysf is enabled on the Rasbperry Pi
	int period = DEFAULT_PERIOD; 
	float duty_cycle = DEFAULT_DUTY_CYCLE;

	export_pwm();
	set_pwm_enable(false);
	set_pwm_period(DEFAULT_PERIOD);
	set_pwm_duty_cycle(DEFAULT_DUTY_CYCLE);

	printf("Completed enabling and setting PWM.\n");
	return EXIT_SUCCESS;
};
