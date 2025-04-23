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

#include "camera_udp_rx.h"

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define CAMERA_WINDOW_NAME "Camera Display"

using namespace cv;
using namespace boost::asio;

int main(int argc, char** argv){
    // TODO: Comments
    io_context recv_context;
    std::thread recv_thread([&recv_context](){ recv_context.run(); });

    struct CustomObserver : Camera_UDP_RX::Observer {
        void on_recvfrom(const char* data, size_t n, ip::udp::endpoint &endpoint) {
            std::cout << "Data from EP message: " << endpoint.address().to_string() << ": ";
            std::cout << endpoint.port();
            std::cout.write(data, n);
            std::cout << std::endl;
        }
    } observer;

    auto protocol = ip::udp::v4();
    uint16_t recv_port = 1234;

    Camera_UDP_RX * receiver = new Camera_UDP_RX(recv_context,observer);
    receiver->setup_recv_sock(argc,argv,protocol,recv_port);
    receiver->start_receiving();

    std::cout << "Exited program" << std::endl;

    std::cin.get();
    recv_context.stop();
    recv_thread.join();

    delete receiver;
    return EXIT_SUCCESS;
}