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

#include <iostream>

#include "camera_socket.h"

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define CAMERA_WINDOW_NAME "Camera Display"

using namespace cv;
int main(int argc, char* argv[]){
    // TODO: Comments
    if(argc < 4) { 
        perror("Command %s; Invalid arg count. Expected 4: send_to_ip, send_to_port, msg\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* ip_send_to = argv[1];
    int send_to_port =  atoi(argv[2]); // Account for regex parsing
    const char* parsed_msg = argv[3];

    //if(inet_hton(AF_INET,ip_send_to,))
    


    printf("Initialize image stream sender\n");

    int sock_fd = create_socket();
    sockaddr_in* sock_server_addr create_socket_server_tx();

    // Open camera device
    cv::VideoCapture* img_stream = new cv::VideoCapture(DEVICE_ID);
    if(!img_stream->isOpened()){
        perror("Error: Can't open cam\n");
        return EXIT_FAILURE;
    } 

    cv::Mat current_frame;

    while(true){
        *img_stream >> current_frame;
        if(current_frame.empty()) break;

        send_encoded_frame(current_frame,sock_fd,sock_server_addr,91); // Send frame over UDP socket connection

        cv::imshow(CAMERA_WINDOW_NAME,current_frame); // Show frame

        if(cv::waitKey(1)==ESC_KEYCODE) break; // Exit and close
    }

    // Cleanup code
    img_stream->release();
    delete img_stream;
    cv::destroyAllWindows();
    close(sock_fd)
    delete sock_server_addr;

    return EXIT_SUCCESS;
}