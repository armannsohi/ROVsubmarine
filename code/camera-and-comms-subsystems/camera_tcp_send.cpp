#include "camera_tcp_tx.h"
#include<cstdlib>
#include<iostream>
#include<cstring>
#include<string>

#include<opencv4/opencv2/opencv.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>
#include<opencv4/opencv2/imgcodecs.hpp>

#include "camera_stream_utils.h"


#define PORT "1234"
#define IP "127.0.0.1" 
#define SUBMARINE_ID "submarine"
int main(int argc, char** argv){
    // ***OpenCV Code
    CameraStreamUtils * utils = CameraStreamUtils::get_instance();

    utils->setup_camera();
    utils->set_stream_resolution(RESOLUTION_WIDTH,RESOLUTION_HEIGHT);
    
    // As the camera is streaming, break the current frame up into rows and put 
    // each row into datagram; Make the below code into a separate function later 


    // ***Boost TCP Sender code
    io_context context;
    std::thread thread([&context](){context.run();});
    struct : Camera_TCP_TX::Observer {
        Camera_TCP_TX* sender = nullptr;
        void on_conn_success(){
            if (sender) {
                std::cout << "Sending submarine..." << std::endl;
                sender->send_tcp_msg(SUBMARINE_ID, strlen(SUBMARINE_ID));
                
                std::this_thread::sleep_for(std::chrono::seconds(2));
        
                std::cout << "Sending message from devin's laptop..." << std::endl;
                sender->send_tcp_msg("Sending message from devin's laptop.\n", strlen("Sending message from devin's laptop.\n"));
            }
            std::cout << "ROV Pi connected to camera TCP sender." << std::endl;
        }
    
        void on_disconnect(){
            std::cout << "ROV Pi disconnected from camera TCP sender" << std::endl;
        }

        void on_recv(const char* data, size_t n){
            std::cout << "Received frame data from buoy server, which shouldn't happen." ;
            std::cout.write(data,n);
            std::cout << std::endl;
        }
    } observer;

    Camera_TCP_TX sender(context, observer);
    observer.sender = &sender; 
    //Camera_TCP_TX sender = Camera_TCP_TX(context,observer);

    ip::tcp::endpoint ep({ip::address::from_string(IP),1234});

    std::cout << "CAMERA SETUP DONE" << std::endl;
    sender.connect(ep); // IP:PORT
    std::cout << "START";
    //sender.send_tcp_msg(SUBMARINE_ID, sizeof("submarine"));
    //sender.send_tcp_msg("submarine",sizeof(SUBMARINE_ID));
    //sender.send_tcp_msg("Sending message from devin's laptop.\n",sizeof("Sending message from devin's laptop.\n"));
    // sender.send_tcp_msg("submarineSending message from devin's laptop.\n",std::strlen("submarineSending message from devin's laptop.\n"));
    // sender.send_tcp_msg("submarineSending message from devin's laptop.\n",std::strlen("submarineSending message from devin's laptop.\n"));
    // sender.send_tcp_msg("submarineSending message from devin's laptop.\n",std::strlen("submarineSending message from devin's laptop.\n"));
    
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // utils->show_camera([utils,&sender]{
    //     cv::Mat* current_frame = utils->get_current_frame();
    //     for(int i=0;i<current_frame->rows;i++){
    //         //cv::Mat current_row = current_frame->row(i);
    //         const uchar* row_ptr = current_frame->ptr<uchar>(i); // Get row i of the current Mat frame as a uchar byte array 
    //         std::vector<uint8_t> datagram;

    //         // Insert index header, Note the header is sent in little endian
    //         datagram.push_back((i & 0xff));
    //         datagram.push_back((i >> 8) & 0xff);

    //         // Insert row array
    //         datagram.insert(datagram.end(),row_ptr,row_ptr+RESOLUTION_WIDTH*3);
    //         std::cout << i << "\n";
    //         //cam_udp_tx->send_udp_msg(send_sock_fd,(char*) datagram.data(),datagram.size(),(sockaddr_in*)&controller_addr);
    //         //sender.send_tcp_msg((const char*)datagram.data(),datagram.size());
    //         sender.send_tcp_msg("Sending message from devin's laptop.\n",std::strlen("Sending message from devin's laptop.\n"));
    //     }
    // });
    
    std::cin.get(); // wait for keypress before exit

    thread.join();
    utils->cleanup();
    return EXIT_SUCCESS;
}

