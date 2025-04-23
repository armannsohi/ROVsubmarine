#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 1234
#define SERVER_IP "169.233.116.174"
#define BUFFER_SIZE 4096

int main() {
    int server_fd, client_fd;
    sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        std::cerr << "Socket creation failed.\n";
        return 1;
    }

    // Bind to port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Accept from any IP
    address.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);


    if (connect(server_fd, (sockaddr *)&address, addrlen) == -1)
    {
        std::cerr << "Failed to connect to server.\n";
        close(server_fd);
        return 1;
    }
    std::string ID = "submarine";
    send(server_fd, ID.c_str(), ID.size(), 0);

    // Read and display incoming data
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytesReceived = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            std::cerr << "Connection closed or error occurred.\n";
        }

        std::cout << "\n--- Controller State ---\n";
        std::cout << buffer << std::endl;
        send(server_fd, "hi", 2, 0);
    }

    close(client_fd);
    close(server_fd);
    return 0;
}