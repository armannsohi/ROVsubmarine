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
#include <iostream>

#include "camera_stream_utils.h"
#include "camera_udp_tx.h"

using namespace cv;
int main(int argc, char** argv){
    // TODO: Comments
   
    printf("Initialize image stream sender\n");

    CameraStreamUtils * utils = CameraStreamUtils::get_instance();

    utils->setup_camera();
    utils->set_stream_resolution(RESOLUTION_WIDTH,RESOLUTION_HEIGHT);

    // As the camera is streaming, break the current frame up into rows and put 
    // each row into datagram; Make the below code into a separate function later 
    Camera_UDP_TX* cam_udp_tx = Camera_UDP_TX::get_instance();

    struct sockaddr_in controller_addr;
    int send_sock_fd;

    cam_udp_tx->setup_send_sock(argc,argv,send_sock_fd,controller_addr);

    utils->show_camera([utils,cam_udp_tx,send_sock_fd,controller_addr]{
        cv::Mat* current_frame = utils->get_current_frame();
        for(int i=0;i<current_frame->rows;i++){
            cv::Mat current_row = current_frame->row(i);
            std::stringstream os;
            os << current_row;
            std::string row_as_str = os.str();
            row_as_str.push_back('\0');
            const char* row_as_c_str = row_as_str.c_str();
            //std::cout << os.str() << std::endl;
            cam_udp_tx->send_udp_msg(send_sock_fd,(char*)row_as_c_str,(sockaddr_in*)&controller_addr);
            //cam_udp_tx->send_udp_msg(send_sock_fd,"broooo",(sockaddr_in*)&controller_addr);
        }
    });

    utils->cleanup();
    return EXIT_SUCCESS;
}