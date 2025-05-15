#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <map>
#include <mutex>
#include <thread>
#include <condition_variable>

using boost::asio::ip::udp;
namespace asio = boost::asio;

#define RECEIVER_WINDOW_NAME "UDP Receiver Display"
#define MAX_UDP_PACKET 1500
#define PORT 1234

struct FrameAssembler {
    std::map<int, std::vector<uchar>> chunks;
    int total_packets = -1;
    int packets_received = 0;
    std::mutex mtx;

    void reset() {
        chunks.clear();
        total_packets = -1;
        packets_received = 0;
    }
};

int main(int argc, char** argv) {
    try {
        asio::io_context io_context;
        udp::socket socket(io_context, udp::endpoint(udp::v4(), PORT));
        socket.set_option(boost::asio::socket_base::receive_buffer_size(1024*1024));

        cv::startWindowThread();
        cv::namedWindow(RECEIVER_WINDOW_NAME, cv::WINDOW_AUTOSIZE);

        FrameAssembler assembler;

        while (true) {
            std::vector<char> buf(MAX_UDP_PACKET);
            udp::endpoint sender_endpoint;
            boost::system::error_code err;

            size_t bytes_received = socket.receive_from(asio::buffer(buf), sender_endpoint, 0, err);

            if (err) {
                std::cerr << "[UDP Receiver Error]: " << err.message() << std::endl;
                continue;
            }

            if (bytes_received < 4) continue; // header check

            // Parse header
            int packet_idx = (uint8_t)buf[0] | ((uint8_t)buf[1] << 8);
            int num_packets = (uint8_t)buf[2] | ((uint8_t)buf[3] << 8);

            if (num_packets <= 0) continue; 

            {
                std::lock_guard<std::mutex> lock(assembler.mtx);

                if (assembler.total_packets == -1) assembler.total_packets = num_packets;
                

                if (num_packets != assembler.total_packets) {
                    assembler.reset(); // mismatch! Start over
                    assembler.total_packets = num_packets;
                }

                // Store chunk
                std::vector<uchar> chunk(buf.begin() + 4, buf.begin() + bytes_received);
                assembler.chunks[packet_idx] = chunk;
                assembler.packets_received++;

                if (assembler.packets_received == assembler.total_packets) {
                    
                    std::vector<uchar> full_jpeg;
                    for (int i = 0; i < assembler.total_packets; ++i) {
                        auto it = assembler.chunks.find(i);
                        if (it != assembler.chunks.end()) {
                            full_jpeg.insert(full_jpeg.end(), it->second.begin(), it->second.end());
                        } else {
                            std::cerr << "[UDP Receiver] Missing packet " << i << "!" << std::endl;
                        }
                    }

                    cv::Mat decoded_frame = cv::imdecode(full_jpeg, cv::IMREAD_COLOR);
                    if (!decoded_frame.empty()) {
                        cv::imshow(RECEIVER_WINDOW_NAME, decoded_frame);
                        if (cv::waitKey(1) == 27) { break; 
                    } else {
                        std::cerr << "[UDP Receiver] JPEG decode failed!" << std::endl;
                    }

                    assembler.reset();
                }
            }
        }

        socket.close();
    }
    catch (const std::exception& ex) {
        std::cerr << "[Main Error]: " << ex.what() << std::endl;
    }

    return EXIT_SUCCESS;
}
