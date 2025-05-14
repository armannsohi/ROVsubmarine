#include <iostream>
#include <SDL3/SDL.h>
#include <QTcpSocket>
#include <QCoreApplication>
#include <QHostAddress>
#include <thread>
#include <sstream>
#include <string>
#include <QThread>
#include<opencv2/opencv.hpp>
#include<opencv2/videoio.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include <boost/asio.hpp>
#include "C:/Users/arman/cse123/cse123rov/code/controller_files/controller.h"
#include "C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems/camera_udp_rx.h"

#define SERVER_IP   "10.42.0.1"  // <--- CHANGE THIS to your Pi's IP!
#define SERVER_PORT 1234
#define UDP_PORT 1235
#define ESC_KEYCODE 27
using boost::asio::ip::tcp;


bool TCP_To_Buoy(tcp::socket& socket){
    try{
        // Resolve the IP address and port number to an endpoint
        tcp::endpoint endpoint(boost::asio::ip::make_address(SERVER_IP), SERVER_PORT);
        socket.connect(endpoint);
        return true;
    } catch (const boost::system::system_error& e) {
        std::cerr << "Connection error: " << e.what() << std::endl;
        return false;
    }
}

// void start_udp_listener(boost::asio::io_context& io_context) {
//     using boost::asio::ip::udp;

//     // OpenCV code to initialize window and gui
//     boost::asio::io_context recv_context;
//     cv::startWindowThread();
//     cv::namedWindow("hello");
//     std::thread recv_thread([&recv_context](){ recv_context.run(); });

    
//     cv::Mat current_frame = cv::Mat(480,640,CV_8UC3);
//     int n_rows_received = 0;
//     std::array<bool,480> is_received_row_indeces = {{false}};

//     try {
//         udp::socket udp_socket(io_context, udp::endpoint(udp::v4(), UDP_PORT));
//         std::array<uchar, 65536> recv_buffer;
//         udp::endpoint sender_endpoint;

//         while (true) {
//             size_t len = udp_socket.receive_from(boost::asio::buffer(recv_buffer), sender_endpoint);
//             //std::string data(recv_buffer.data(), len);
//             //std::cout << "[UDP] Received from " << sender_endpoint.address().to_string() << ": " << data << std::endl;

//             // You can process the received data here (e.g., handle video frames or telemetry)
            
//             // TODO: Comments
           
//             // Override print information
//             std::cout << "Data from EP message: " << sender_endpoint.address().to_string() << ":";
//             std::cout << sender_endpoint.port() << "\n";
//             //std::cout.write(data, n);
//             std::cout << std::endl;
            
//             // Constants
//             const int row_len = 640 * 3; // 640 cols * 3 channels
//             const int header_len = sizeof(int16_t);

//             // Convert received byte array into row index and Mat frame image row
//             int16_t index_header = (uint8_t)(recv_buffer[0]) | ((uint8_t)(recv_buffer[1]) << 8); // recombine row index bytes
//             std::cout << "Byte[0]: " << (int)recv_buffer[0] << " Byte[1]: " << (int)recv_buffer[1] << std::endl;

//             const uchar* row_byte_arr = (const uchar*)(recv_buffer.data()+header_len); // Skip to Mat part of data byte array (non row index part)
//             if (index_header < 0 || index_header >= current_frame.rows) {
//                 std::cerr << "Invalid row index: " << index_header << std::endl;
//                 continue;
//             }

//             memcpy(current_frame.ptr(index_header),row_byte_arr,row_len);

//             if (!is_received_row_indeces[index_header]) {
//                 is_received_row_indeces[index_header] = true;
//                 n_rows_received++;
//             }

//             if (n_rows_received == current_frame.rows) {
//                 cv::imshow("hello", current_frame);
//                 if (cv::waitKey(20) == ESC_KEYCODE) cv::destroyAllWindows();
                
//                 // Reset tracker array and received row count for next frame
//                 std::fill(is_received_row_indeces.begin(), is_received_row_indeces.end(), false);
//                 n_rows_received = 0;
//             }
//             // END CAM CODE
//         }
//     } catch (std::exception& e) {
//         std::cerr << "UDP Listener error: " << e.what() << std::endl;
//     }

//     // CLEANUP THREAD FOR UDP RECV
//     recv_thread.join();
// }

void start_udp_listener(boost::asio::io_context& io_context) {
    using boost::asio::ip::udp;

    try {
        udp::socket udp_socket(io_context, udp::endpoint(udp::v4(), UDP_PORT));
        std::array<char, 65536> recv_buffer;
        udp::endpoint sender_endpoint;

        while (true) {
            size_t len = udp_socket.receive_from(boost::asio::buffer(recv_buffer), sender_endpoint);
            std::string data(recv_buffer.data(), len);
            std::cout << "[UDP] Received from " << sender_endpoint.address().to_string()
                      << ": " << data << std::endl;

            // You can process the received data here (e.g., handle video frames or telemetry)
        }
    } catch (std::exception& e) {
        std::cerr << "UDP Listener error: " << e.what() << std::endl;
    }
}



int main(int argc, char *argv[])
{
    boost::asio::io_context io_context;
    std::thread udp_thread(start_udp_listener, std::ref(io_context));

    QCoreApplication app(argc, argv);
    tcp::socket socket(io_context);
    SDL_Gamepad* gamepad = nullptr;
    std::stringstream ss;
    initialize_SDL(gamepad);
    if(TCP_To_Buoy(socket) == false){
        return 1;
    }
    std::string ID = "controller:1235";
    boost::asio::write(socket, boost::asio::buffer(ID));
    while(true){
        SDL_PumpEvents();
        GetInput_Packed(gamepad, ss);
        boost::asio::write(socket, boost::asio::buffer(ss.str()));
        ss.str("");
        ss.clear();
        //std::cout << ss.str() << std::endl;
        QThread::msleep(100);
    }
    return 0;
}
