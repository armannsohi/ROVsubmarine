#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <netinet/in.h>
#include <sstream>
#include <arpa/inet.h>
#include "/home/devin/cse123rov/servo-control/servo.h"

#define PORT 1234
#define SERVER_IP "169.233.112.226"
#define BUFFER_SIZE 4096

int main() {
    int server_fd;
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
    address.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &address.sin_addr);


    if (connect(server_fd, (sockaddr *)&address, addrlen) == -1)
    {
        std::cerr << "Failed to connect to server.\n";
        close(server_fd);
        return 1;
    }
    std::string ID = "submarine";
    send(server_fd, ID.c_str(), ID.size(), 0);
    gpioInitialise();
    gpioSetSignalFunc(SIGINT, stop);
    // Read and display incoming data
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        float input = 0.0f;
        ssize_t bytesReceived = recv(server_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            std::cerr << "Connection closed or error occurred.\n";
        }
        std::string msg(buffer);
        std::istringstream stream(msg);
        std::string line;
        while (std::getline(stream, line)) {
            if (line.rfind("Right Stick X:", 0) == 0) {
                std::size_t colon_pos = line.find(':');
                if (colon_pos != std::string::npos) {
                    std::string value_str = line.substr(colon_pos + 1);
                    try {
                        input = std::stof(value_str);
                        std::cout << "Right Stick X value: " << input << std::endl;
                    } catch (const std::exception& e) {
                        std::cerr << "Failed to parse float: " << e.what() << std::endl;
                    }
                }
                break;  // Exit loop after finding the line
            }
        }
        std::cout << input << std::endl;
        int pulse_width = map_input_to_pulse(input);
        gpioServo(4, pulse_width);

        send(server_fd, "hi", 2, 0);
    }
    close(server_fd);
    return 0;
}