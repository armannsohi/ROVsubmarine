#include <stdio.h>
#include <termios.h>
#include <unistd.h>

int getkey() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int main() {
    printf("Press keys (press 'q' to quit):\n");

    while (1) {
        int c = getkey();  // Get one key immediately
        printf("You pressed: '%c' (ASCII: %d)\n", c, c);

        if (c == 'q') {
            break;  // Quit if user presses 'q'
        }
    }

    printf("Exiting.\n");
    return 0;
}
