#include "camera_tcp_tx.h"
#include<cstdlib>

#define PORT 1234
#define IP "127.0.0.1"
int main(int argc, char** argv){
    struct : Camera_TCP_TX::Observer {
        
    } observer;

    io_context context;
    std::thread thread([&context](){context.run();});
    Camera_TCP_TX sender(context,observer);
    sender.connect({ip::address::from_string(IP),PORT}) // IP:PORT
    return EXIT_SUCCESS;
}