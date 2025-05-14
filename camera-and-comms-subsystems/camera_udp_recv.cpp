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
#include<algorithm>
#include<vector>
#include<array>
#include<thread> 
#include "camera_udp_rx.h"

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define RECEIVER_CAMERA_WINDOW_NAME "Cam Display Recv"

using namespace cv;
using namespace boost::asio;

int main(int argc, char** argv){
    // TODO: Comments
    io_context recv_context;
    cv::startWindowThread();
    cv::namedWindow(RECEIVER_CAMERA_WINDOW_NAME);
    std::thread recv_thread([&recv_context](){ recv_context.run(); });

    struct CustomObserver : Camera_UDP_RX::Observer {
        cv::Mat current_frame = cv::Mat(480,640,CV_8UC3);
        int n_rows_received = 0;
        std::array<bool,480> is_received_row_indeces = {{false}};
        
        // void on_recvfrom(const char* data, size_t n, const boost::asio::ip::udp::endpoint& endpoint) override {
        //     //std::thread temp_thread([this,data,n,endpoint]{
        //     // Override print information
        //     std::cout << "Data from EP message: " << endpoint.address().to_string() << ":";
        //     //std::cout << endpoint.port() << "\n";
        //     //std::cout.write(data, n);
        //     //std::cout << std::endl;
            
        //     // Constants
        //     const int row_len = 640 * 3; // 640 cols * 3 channels
        //     const int header_len = sizeof(int16_t);

        //     // Convert received byte array into row index and Mat frame image row
        //     int16_t index_header = (uint8_t)(data[0]) | ((uint8_t)(data[1]) << 8); // recombine row index bytes 
        //     const uchar* row_byte_arr = (const uchar*)(header_len+data); // Skip to Mat part of data byte array (non row index part)
        //     memcpy(current_frame.ptr(index_header),row_byte_arr,row_len);

        //     if (!is_received_row_indeces[index_header]) {
        //         is_received_row_indeces[index_header] = true;
        //         n_rows_received++;
        //     }
        // //});
        // //temp_thread.detach();
        //     if (n_rows_received == current_frame.rows) {
        //         cv::imshow(RECEIVER_CAMERA_WINDOW_NAME, current_frame);
        //         if (cv::waitKey(20) == ESC_KEYCODE) cv::destroyAllWindows();
                
        //         // Reset tracker array and received row count for next frame
        //         std::fill(is_received_row_indeces.begin(), is_received_row_indeces.end(), false); 
        //         n_rows_received = 0;
        //     }
        // //});
        //     //temp_thread.detach();

        // }



        void on_recvfrom(const char* data, size_t n, const boost::asio::ip::udp::endpoint& endpoint) override {
            std::cout << "Data from EP message: " << endpoint.address().to_string() << ":";
constexpr int COLS = 640;
constexpr int ROWS = 480;
constexpr int ROW_LEN = COLS * 3;
constexpr int HEADER = sizeof(int16_t);


           


int16_t row =  static_cast<uint8_t>(data[0]) | (static_cast<uint8_t>(data[1]) << 8);

const uchar* row_bytes = reinterpret_cast<const uchar*>(data + sizeof(int16_t));
std::memcpy(current_frame.ptr(row), row_bytes, 640 * 3);


if (!is_received_row_indeces[row]) {
   is_received_row_indeces[row] = true;
   ++n_rows_received;
}

if (n_rows_received == ROWS) {
   cv::imshow(RECEIVER_CAMERA_WINDOW_NAME, current_frame);
   if (cv::waitKey(1) == ESC_KEYCODE) cv::destroyAllWindows();

   std::fill(is_received_row_indeces.begin(),
             is_received_row_indeces.end(), false);
   n_rows_received = 0;
}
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