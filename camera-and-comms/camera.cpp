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

#define PORT 1234
#define RX_IP_ADDR "192.168.1.2"
#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define CAMERA_WINDOW_NAME "Camera Display"

using namespace cv;
int main(void){
    printf("Initialize image stream sender\n");

    // Open camera device
    cv::VideoCapture* img_stream = new cv::VideoCapture(DEVICE_ID);
    if(!img_stream->isOpened()){
        printf("Error: Can't open cam");
        return -1;
    } 

    cv::Mat current_frame;

    while(true){
        *img_stream >> current_frame;
        if(current_frame.empty()) break;

        std::vector<u_char> buf;
        std::vector<int> imwrite_flags = {IMWRITE_JPEG_QUALITY,91};
        cv::imencode(".jpg",current_frame,buf,imwrite_flags);

        cv::imshow(CAMERA_WINDOW_NAME,current_frame);

        if(cv::waitKey(1)==27) break;
    }

    delete img_stream;
    cv::destroyAllWindows();
    return EXIT_SUCCESS;
}