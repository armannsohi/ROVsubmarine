#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <queue>
#include <atomic>
#include <condition_variable>

#include "camera_udp_tx.h"  

using boost::asio::ip::tcp;
namespace asio = boost::asio;

#define RECEIVER_WINDOW_NAME "TCP Receiver Display"
#define UDP_DEST_PORT 8009

// Thread-safe queue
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

int main(int argc, char** argv) {
    try {
  
        Camera_UDP_TX* cam_udp_tx = Camera_UDP_TX::get_instance();
        struct sockaddr_in controller_addr;
        int send_sock_fd;
        cam_udp_tx->setup_send_sock(argc, argv, send_sock_fd, controller_addr);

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
                    asio::read(socket, asio::buffer(jpeg));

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

     
        // std::thread udp_sender_thread([&]() { //udp send class
        //     cv::Mat frame;
        //     while (!stop_flag) {
        //         if (decoded_frame_queue.pop(frame)) {
        //             for (int i = 0; i < frame.rows; ++i) {
        //                 const uchar* row_ptr = frame.ptr<uchar>(i);

        //                 std::vector<uint8_t> datagram;
        //                 datagram.push_back((i & 0xff));
        //                 datagram.push_back((i >> 8) & 0xff);
        //                 datagram.insert(datagram.end(), row_ptr, row_ptr + frame.cols * frame.channels());

        //                 cam_udp_tx->send_udp_msg(send_sock_fd, (char*)datagram.data(), datagram.size(), (sockaddr_in*)&controller_addr);
        //             }
        //         }
        //         else {
        //             std::this_thread::sleep_for(std::chrono::milliseconds(1));
        //         }
        //     }
        // });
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
                        cam_udp_tx->send_udp_msg(send_sock_fd, (char*)datagram.data(), datagram.size(), (sockaddr_in*)&controller_addr);
                    }
                }
                else {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
            }
        });
        

        // Main control loop (optional: display frame if you want)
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
    return EXIT_SUCCESS;
}
