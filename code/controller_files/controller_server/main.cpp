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

#define SERVER_IP   "169.233.114.31"  // <--- CHANGE THIS to your Pi's IP!
#define SERVER_PORT 1234
#define UDP_PORT 1235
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

void start_udp_listener(boost::asio::io_context& io_context) {
    using boost::asio::ip::udp;

    try {
        udp::socket udp_socket(io_context, udp::endpoint(udp::v4(), UDP_PORT));
        std::array<char, 1024> recv_buffer;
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
