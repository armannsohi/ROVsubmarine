#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<sys/socket.h>

#include<opencv4/opencv2/opencv.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>

#include<iostream>
#include"camera_socket.h"


int main(void){
    int sock_fd = create_socket();
    return EXIT_SUCCESS;
}