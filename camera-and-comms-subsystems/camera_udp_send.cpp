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
#include<opencv4/opencv2/imgcodecs.hpp>


using namespace cv;
#include <iostream>
imshow()
//#include "camera_socket.h"

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define CAMERA_WINDOW_NAME "Camera Display"

using namespace cv;
int main(int argc, char* argv[]){
    // TODO: Comments
   
    printf("Initialize image stream sender\n");

    //int sock_fd = create_socket();
    //sockaddr_in* sock_server_addr create_socket_server_tx();

    // Open camera device
    cv::VideoCapture* img_stream = new cv::VideoCapture(0);
    img_stream->set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    if(!img_stream->isOpened()){
        perror("Error: Can't open cam\n");
        return EXIT_FAILURE;
    } 

    cv::Mat current_frame;

    while(true){
        *img_stream >> current_frame;
        if(current_frame.empty()) break;

        //send_encoded_frame(current_frame,sock_fd,sock_server_addr,91); // Send frame over UDP socket connection

        cv::imshow(CAMERA_WINDOW_NAME,current_frame); // Show frame

        if(cv::waitKey(1)==ESC_KEYCODE) break; // Exit and close
    }

    // Cleanup code
    img_stream->release();
    delete img_stream;
    cv::destroyAllWindows();
    //close(sock_fd)
    //delete sock_server_addr;

    return EXIT_SUCCESS;
}