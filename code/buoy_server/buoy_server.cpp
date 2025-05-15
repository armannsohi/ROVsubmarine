#include <iostream>
#include <thread>
#include <mutex>
#include <cstring>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <condition_variable>
#include <queue>
#include <opencv2/opencv.hpp>
#include <boost/asio.hpp>
#include "../../camera-and-comms-subsystems/camera_udp_tx.h"

#define SERVER_PORT 1234
#define BUFFER_SIZE 65536
#define RESOLUTION_WIDTH 640

#define RECEIVER_WINDOW_NAME "TCP Receiver Display"
#define UDP_DEST_PORT 8009

using boost::asio::ip::tcp;
using boost::asio::ip::udp;
namespace asio = boost::asio;

std::mutex conn_mutex;
int tcp_controller = -1, tcp_sub = -1;
sockaddr_in udp_controller_addr{};
bool udp_controller_ready = false;
int udp_sock;

class ThreadSafeQueue {
    std::queue<cv::Mat> q_;
    std::mutex m_;
    std::condition_variable cv_;
public:
    void push(const cv::Mat &frame) {
        {
            std::lock_guard<std::mutex> lock(m_);
            q_.push(frame.clone());
        }
        cv_.notify_one();
    }

    bool pop(cv::Mat &frame) {
        std::unique_lock<std::mutex> lock(m_);
        if (q_.empty()) return false;
        frame = std::move(q_.front());
        q_.pop();
        return true;
    }
};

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

void handle_TCP_from_sub(){
    try {
  
        Camera_UDP_TX* cam_udp_tx = Camera_UDP_TX::get_instance();
        

        int send_sock_fd;
        cam_udp_tx->setup_send_sock(send_sock_fd, &udp_controller_addr);

        asio::io_context ctx;
        tcp::acceptor acceptor(ctx, {tcp::v4(), 1234});
        std::cout << "[TCP Receiver] Waiting for a peer..." << std::endl;
        tcp::socket socket(ctx);
        acceptor.accept(socket);
        std::cout << "[TCP Receiver] Connected from " << socket.remote_endpoint() << std::endl;
        socket.set_option(tcp::no_delay(true));

        ThreadSafeQueue decoded_frame_queue;

        std::atomic<bool> stop_flag(false);

        std::thread tcp_receiver_thread([&]() {
            try {
                while (!stop_flag) {
                    uint32_t len_be = 0;
                    asio::read(socket, asio::buffer(&len_be, 4));

                    uint32_t len = ntohl(len_be);

                    if (len == 0) break; // No more frames, exit cleanly

                    std::vector<uchar> jpeg(len);
                    ssize_t bytes_read_from_sub = asio::read(socket, asio::buffer(jpeg));
                    // if (std::string(jpeg.begin(), jpeg.begin() + std::min<size_t>(6, bytes_read_from_sub)) == "Sensor"){
                    //     if (udp_controller_ready){
                    //         send(tcp_controller, jpeg.data(), bytes_read_from_sub, 0);
                    //     }
                    //     continue;
                    // }

                    cv::Mat decoded_frame = cv::imdecode(jpeg, cv::IMREAD_COLOR);
                    if (decoded_frame.empty()) {
                        std::cerr << "[TCP Receiver Thread] Decode failed." << std::endl;
                        continue;
                    }
                    decoded_frame_queue.push(decoded_frame);
                }
            }
            catch (const std::exception& e) {
                std::cerr << "[TCP Receiver Thread Error]: " << e.what() << std::endl;
                stop_flag = true;
            }
        });

        std::thread udp_sender_thread([&]() {
            cv::Mat frame;
            while (!stop_flag) {
                if (decoded_frame_queue.pop(frame)) {
                    // Re-encode frame as lower quality JPEG
                    std::vector<uchar> compressed_jpeg;
                    std::vector<int> compression_params = {cv::IMWRITE_JPEG_QUALITY, 50}; // Lower JPEG quality to shrink size
                    cv::imencode(".jpg", frame, compressed_jpeg, compression_params);
        
                    // Split compressed JPEG into chunks
                    const size_t MAX_UDP_PAYLOAD = 1300; // Max size per UDP packet
                    size_t total_size = compressed_jpeg.size();
                    size_t num_packets = (total_size + MAX_UDP_PAYLOAD - 1) / MAX_UDP_PAYLOAD;
        
                    for (size_t packet_idx = 0; packet_idx < num_packets; ++packet_idx) {
                        size_t start = packet_idx * MAX_UDP_PAYLOAD;
                        size_t end = std::min(start + MAX_UDP_PAYLOAD, total_size);
                        size_t packet_size = end - start;
        
                        std::vector<uint8_t> datagram;
        
                        // Insert packet header (2 bytes for index, 2 bytes for total packets)
                        datagram.push_back(packet_idx & 0xFF);
                        datagram.push_back((packet_idx >> 8) & 0xFF);
                        datagram.push_back(num_packets & 0xFF);
                        datagram.push_back((num_packets >> 8) & 0xFF);
        
                        // Insert JPEG chunk
                        datagram.insert(datagram.end(), compressed_jpeg.begin() + start, compressed_jpeg.begin() + end);
        
                        // Send over UDP
                        cam_udp_tx->send_udp_msg(send_sock_fd, (char*)datagram.data(), datagram.size(), (sockaddr_in*)&udp_controller_addr);
                    }
                }
                else {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
            }
        });
        

        //cv::namedWindow(RECEIVER_WINDOW_NAME, cv::WINDOW_AUTOSIZE);
        //cv::startWindowThread();
        cv::Mat last_frame;

        while (!stop_flag) {
            if (decoded_frame_queue.pop(last_frame)) {
                //cv::imshow(RECEIVER_WINDOW_NAME, last_frame);
                if (cv::waitKey(1) == 27) { // ESC to exit
                    stop_flag = true;
                    break;
                }
            }
            else {
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }

        // Cleanup
        stop_flag = true;
        tcp_receiver_thread.join();
        udp_sender_thread.join();
        cv::destroyAllWindows();
    }
    catch (const std::exception& ex) {
        std::cerr << "[Main Error]: " << ex.what() << std::endl;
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
