#include <stdio.h>
#include <termios.h>
#include <unistd.h>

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
    printf("Press keys (press 'q' to quit):\n");

    while (1) {
        int c = getch();  // Get one key immediately
        printf("You pressed: '%c' (ASCII: %d)\n", c, c);

        if (c == 'q') {
            break;  // Quit if user presses 'q'
        }
    }

    printf("Exiting.\n");
    return 0;
}
