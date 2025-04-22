#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SERVER_PORT 1234

// Function to display controller data (same format as in client)
void displayControllerData(const std::string &data)
{
    std::cout << "\n--- Incoming Controller Data ---\n";
}

int main()
{
    // Create server socket
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == -1)
    {
        std::cerr << "Socket creation failed.\n";
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(SERVER_PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Bind to any available network interface

    // Bind the server socket to a local address
    if (bind(serverSocket, (sockaddr *)&serverAddr, sizeof(serverAddr)) == -1)
    {
        std::cerr << "Binding failed.\n";
        close(serverSocket);
        return 1;
    }

    // Listen for incoming connections
    if (listen(serverSocket, 5) == -1)
    {
        std::cerr << "Listen failed.\n";
        close(serverSocket);
        return 1;
    }

    std::cout << "Server listening on port " << SERVER_PORT << "...\n";

    // Accept incoming connections
    int clientSocket = accept(serverSocket, nullptr, nullptr);
    if (clientSocket == -1)
    {
        std::cerr << "Accept failed.\n";
        close(serverSocket);
        return 1;
    }

    std::cout << "Client connected.\n";

    // Receive and display incoming controller data
    char buffer[1024];
    ssize_t bytesReceived;

    while (true)
    {
        // Clear the buffer
        memset(buffer, 0, sizeof(buffer));

        // Receive data from client
        bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived > 0)
        {
            buffer[bytesReceived] = '\0'; // Null-terminate the string

            // Display the received controller data
            displayControllerData(std::string(buffer));
            char buffer[128];
            int received = recv(clientSock, buffer, sizeof(buffer) - 1, 0);
            if (received > 0) {
                buffer[received] = '\0'; // Null-terminate
                printf("Received: %s", buffer);
            }
        }
        else if (bytesReceived == 0)
        {
            std::cout << "Connection closed by client.\n";
            break;
        }
        else
        {
            std::cerr << "Receive failed.\n";
            break;
        }
    }

    // Cleanup
    close(clientSocket);
    close(serverSocket);
    return 0;
}
