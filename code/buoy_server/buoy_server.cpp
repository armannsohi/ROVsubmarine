#include <iostream>
#include <thread>
#include <mutex>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 1239
#define BUFFER_SIZE 65536

std::mutex conn_mutex;
int tcp_controller = -1, tcp_sub = -1;

void handle_TCP_from_controller()
{
    char buffer[BUFFER_SIZE];
    while (true)
    {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes = recv(tcp_controller, buffer, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) {
            std::cerr << "Controller disconnected.\n";
            close(tcp_controller);
            tcp_controller = -1;
            break;
        }

        std::lock_guard<std::mutex> lock(conn_mutex);
        if (tcp_sub != -1) {
            send(tcp_sub, buffer, bytes, 0);
        }
    }
}

void handle_TCP_from_sub()
{
    char buffer[BUFFER_SIZE];
    while (true)
    {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes = recv(tcp_sub, buffer, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) {
            std::cerr << "Submarine disconnected.\n";
            close(tcp_sub);
            tcp_sub = -1;
            break;
        }

        std::lock_guard<std::mutex> lock(conn_mutex);
        if (tcp_controller != -1) {
            send(tcp_controller, buffer, bytes, 0);
        }
    }
}

int main()
{
    // TCP server setup
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_fd, 2);
    std::cout << "Buoy TCP relay server running on port " << SERVER_PORT << "...\n";

    while (true)
    {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(server_fd, (sockaddr *)&client_addr, &addr_len);

        char buffer[BUFFER_SIZE]{};
        recv(client_sock, buffer, BUFFER_SIZE - 1, 0);

        std::string msg(buffer);
        std::lock_guard<std::mutex> lock(conn_mutex);

        if (msg.rfind("controller", 0) == 0)
        {
            tcp_controller = client_sock;
            std::cout << "Controller connected from "
                      << inet_ntoa(client_addr.sin_addr) << "\n";
            std::thread(handle_TCP_from_controller).detach();
        }
        else if (msg.rfind("submarine", 0) == 0)
        {
            tcp_sub = client_sock;
            std::cout << "Submarine connected from "
                      << inet_ntoa(client_addr.sin_addr) << "\n";
            std::thread(handle_TCP_from_sub).detach();
        }
        else
        {
            std::cerr << "Unknown client message: " << msg << "\n";
            close(client_sock);
        }
    }

    close(server_fd);
    return 0;
}
