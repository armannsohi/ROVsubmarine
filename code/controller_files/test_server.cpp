// simple_server.cpp
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <cstring>

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(12345);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&address, sizeof(address));
    listen(server_fd, 1);

    std::cout << "Waiting for connection...\n";
    int client_fd = accept(server_fd, nullptr, nullptr);
    std::cout << "Client connected!\n";

    char buffer[128];
    while (true) {
        int len = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (len <= 0) break;
        buffer[len] = '\0';
        std::cout << "Input: " << buffer;
    }

    close(client_fd);
    close(server_fd);
    return 0;
}