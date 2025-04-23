#include <iostream>
#include <thread>
#include <string>
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 1234


int main () {
    int server_fd, client1_fd, client2_fd;
    sockaddr_in client1_address, client2_address;
    socklen_t addrlen1 = sizeof(client1_address);
    socklent_t addrlen2 = sizeof(client2_address);
    char buffer[4096];

    // socket creation
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1){
        std::cerr << "Socket creation failed.\n";
        return 1;
    }

    //port binding to server
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed.\n";
        close(server_fd);
        return 1;
    }

    //listen for tcp connections
    if (listen(server_fd, 2) < 0){
        std::cerr << "Listen failed.\n";
        close(server_fd);
        return 1;
    }
    while (true){
        
        client1_fd = accept(server_fd, (struct sockaddr*)&client1_address, &addrlen1);
        client2_fd = accept(server_fd, (struct sockaddr*)&client2_address, &addrlen2);

        std::thread t1(handle_connection, )
    }
}