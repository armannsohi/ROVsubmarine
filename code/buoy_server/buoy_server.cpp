#include <iostream>
#include <thread>
#include <mutex>
#include <cstring>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 1234
#define BUFFER_SIZE 65536
#define RESOLUTION_WIDTH 640

std::mutex conn_mutex;
int tcp_controller = -1, tcp_sub = -1;
sockaddr_in udp_controller_addr{};
bool udp_controller_ready = false;
int udp_sock;

void handle_TCP_from_controller()
{
    char buffer[BUFFER_SIZE];
    while (true)
    {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes = recv(tcp_controller, buffer, BUFFER_SIZE-1, 0);
        //std::cout << "[Server] Controller TCP → Submarine TCP: " << std::string(buffer, bytes) << "\n";
        if (tcp_sub != -1)
        {
            //std::cout << "[Server] Controller TCP → Submarine TCP: " << std::string(buffer, bytes) << "\n";
            send(tcp_sub, buffer, bytes, 0);
            //std::cout << "hello\n";
        }
    }
    close(tcp_controller);
    tcp_controller = -1;
}

void handle_TCP_from_sub()
{
    constexpr size_t row_size = 2 + RESOLUTION_WIDTH * 3; // 2 bytes header + 3 bytes per pixel (assuming RGB)
    std::vector<uint8_t> recv_buffer(BUFFER_SIZE); // reserve space
    size_t buffer_data_len = 0;

    while (true)
    {
        ssize_t bytes = recv(tcp_sub, recv_buffer.data() + buffer_data_len, BUFFER_SIZE - buffer_data_len, 0);
        //std::cout << "\n";
        if (bytes <= 0) {
            close(tcp_sub);
            tcp_sub = -1;
            pthread_exit(NULL);
        }

        buffer_data_len += bytes;

        // Process complete rows
        while (buffer_data_len >= row_size)
        {
            // We have at least one full row
            const uint8_t* row_ptr = recv_buffer.data();

            uint16_t row_index = row_ptr[0] | (row_ptr[1] << 8);
            std::cout << row_index << std::endl;

            const uint8_t* pixel_data = row_ptr + 2;

            // You can forward this row via UDP
            if (udp_controller_ready) {
                sendto(udp_sock, row_ptr, row_size, 0, (sockaddr *)&udp_controller_addr, sizeof(udp_controller_addr));
            }

            // Shift remaining bytes left
            memmove(recv_buffer.data(), recv_buffer.data() + row_size, buffer_data_len - row_size);
            buffer_data_len -= row_size;
        }
    }

    close(tcp_sub);
    tcp_sub = -1;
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
    std::cout << "Buoy server running on port " << SERVER_PORT << "...\n";

    // UDP socket setup
    udp_sock = socket(AF_INET, SOCK_DGRAM, 0);

    while (true)
    {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(server_fd, (sockaddr *)&client_addr, &addr_len);

        char buffer[BUFFER_SIZE]{};
        recv(client_sock, buffer, BUFFER_SIZE-1, 0);

        std::string msg(buffer);
        std::cout << msg << '\n';
        std::lock_guard<std::mutex> lock(conn_mutex);

        if (msg.rfind("controller", 0) == 0)
        {
            int udp_port = std::stoi(msg.substr(11));
            udp_controller_addr.sin_family = AF_INET;
            udp_controller_addr.sin_port = htons(udp_port);
            udp_controller_addr.sin_addr = client_addr.sin_addr;

            tcp_controller = client_sock;
            udp_controller_ready = true;
            std::cout << "Controller connected from "
                      << inet_ntoa(client_addr.sin_addr)
                      << ", UDP port: " << udp_port << "\n";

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
    close(udp_sock);
    return 0;
}
