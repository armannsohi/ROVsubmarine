#include "camera_tcp_tx.h"
#include<cstdlib>
#include<iostream>

#define PORT "1234"
#define IP "127.0.0.1"
int main(int argc, char** argv){
    struct : Camera_TCP_TX::Observer {
        void on_conn_success(){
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

    io_context context;
    std::thread thread([&context](){context.run();});
    Camera_TCP_TX sender(context,observer);

    ip::tcp::endpoint ep({ip::address::from_string(IP),1234});
    sender.connect(ep); // IP:PORT
    std::cout << "START";
    thread.join();
    return EXIT_SUCCESS;
}