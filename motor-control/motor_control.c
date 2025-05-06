#include <stdio.h>
#include <pigpio.h>
#include <termios.h>
#include <unistd.h>

#define ESC_GPIO 4   // Change this to the GPIO you connected signal wire to
#define STEP 50       // Amount to increase/decrease pulsewidth per key press
#define MIN_PULSE 1100 // motor off, motor starts at 1100 us
#define MAX_PULSE 2000 // max 

// Function to get key press without waiting for Enter
int getch(void) {
    struct termios oldt, newt;
    int ch;
    
    tcgetattr(STDIN_FILENO, &oldt);           // Save current terminal settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);          // Disable buffering and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);   // Apply new settings
    
    ch = getchar();                           // Read one character
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);   // Restore original settings
    return ch;
}

int main() {
    // init gpio
    if (gpioInitialise() < 0) {
        printf("pigpio initialization failed\n");
        return 1;
    }

    printf("pigpio initialized.\n");
    printf("Press UP to speed up, DOWN to slow down, 's' to stop, 'q' to quit.\n");

    
    int pulsewidth = MIN_PULSE; // Start at minimum pulse

    gpioSetPWMfrequency(ESC_GPIO, 10000);
    gpioServo(ESC_GPIO, pulsewidth);

    int running = 1;
    while (running) {
        int key = getch();

        if (key == 'q') { // Quit
            running = 0;
        } else if (key == 's') { // Stop motor
            pulsewidth = MIN_PULSE;
            gpioServo(ESC_GPIO, pulsewidth);
            printf("Motor stopped.\n");
        } else if (key == 27) { // Special keys (arrow keys)
            if (getch() == 91) { // [
                key = getch();
                if (key == 65) { // UP arrow
                    pulsewidth += STEP;
                    if (pulsewidth > MAX_PULSE) pulsewidth = MAX_PULSE;
                    gpioServo(ESC_GPIO, pulsewidth);
                    printf("Increasing speed: %d us\n", pulsewidth);
                } else if (key == 66) { // DOWN arrow
                    pulsewidth -= STEP;
                    if (pulsewidth < MIN_PULSE) pulsewidth = MIN_PULSE;
                    gpioServo(ESC_GPIO, pulsewidth);
                    printf("Decreasing speed: %d us\n", pulsewidth);
                }
            }
        }
    }

    // Cleanup
    gpioServo(ESC_GPIO, 0); // Stop motor
    gpioTerminate();
    printf("Exiting.\n");

    return 0;
}
