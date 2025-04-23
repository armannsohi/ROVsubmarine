// #include <stdalign.h>
// #include "sonar.h"
// // import signal                   
// // import sys
// // import RPi.GPIO as GPIO
// volatile int sound[3] = {0,0,0}
// // [tof, end, start]

// int pulse(){
//     // gpio pin to trigger 
//     return 0;
// }
// int get_tof(){
//     // do math, using a linear regression, fit the line to our data
//     return sound[0];
// }
// int get_dist(){
//     // do math, using a linear regression, fit the line to our data
//     inst dist = 1 * sound [0] + 0;
//     // dist = M x + b
//     return return dist;
// }

// int interrupt(){
//     // if(rising edge)
//     // record start
//     // if falling edge 
//     // record end time
//     return 0;
// }
// C program to implement one side of FIFO
// This side writes first, then reads
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int main()
{
    int fd;

    // FIFO file path
    char * myfifo = "/tmp/myfifo";

    // Creating the named file(FIFO)
    // mkfifo(<pathname>, <permission>)
    mkfifo(myfifo, 0666);

    char arr1[80], arr2[80];
    while (1)
    {
        // Open FIFO for write only
        fd = open(myfifo, O_WRONLY);

        // Take an input arr2ing from user.
        // 80 is maximum length
        fgets(arr2, 80, stdin);

        // Write the input arr2ing on FIFO
        // and close it
        write(fd, arr2, strlen(arr2)+1);
        close(fd);

        // Open FIFO for Read only
        fd = open(myfifo, O_RDONLY);

        // Read from FIFO
        read(fd, arr1, sizeof(arr1));

        // Print the read message
        printf("User2: %s\n", arr1);
        close(fd);
    }
    return 0;
}
