#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <optional>
#include <netinet/in.h>
#include <sstream>
#include <opencv2/opencv.hpp>
#include <arpa/inet.h>
#include "/home/devin2/cse123rov/servo-control/servo.h"
#include "/home/devin2/cse123rov/camera-and-comms-subsystems/camera_tcp_connection.h"
#include "/home/devin2/cse123rov/code/attitude/BNO055.h"
using boost::asio::ip::udp;
namespace asio = boost::asio;
#define PORT 1234
#define SERVER_IP "169.233.116.98"
#define BUFFER_SIZE 4096

#define TOP_SERVO 18
#define DOWN_SERVO 24
#define RIGHT_SERVO 1
#define LEFT_SERVO 12
#define MOTOR 14


#define RECEIVER_WINDOW_NAME "UDP Receiver Display"
#define MAX_UDP_PACKET 1500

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

// Parses a float value from a line in the format: "Key:Value"
// Returns `defaultValue` if parsing fails or the key isn't found
float extractFloatValue(const std::string& msg, const std::string& key, float defaultValue = 0.0f) {
    std::istringstream stream(msg);
    std::string line;

    while (std::getline(stream, line)) {
        if (line.rfind(key, 0) == 0) {  // line starts with key
            std::size_t colon_pos = line.find(':');
            if (colon_pos != std::string::npos) {
                std::string value_str = line.substr(colon_pos + 1);
                try {
                    return std::stof(value_str);
                } catch (const std::exception& e) {
                    std::cerr << "Failed to parse float from '" << key << "': " << e.what() << std::endl;
                    return defaultValue;
                }
            }
        }
    }

    std::cerr << "Key not found: " << key << std::endl;
    return defaultValue;
}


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
    if(gpioInitialise()< 0){
        std::cout << "Failed to initialize" << std::endl;
        return 1;
    }
    // Read and display incoming data
    //setup();
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        float input = 0.0f;
        ssize_t bytesReceived = recv(server_fd, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            std::cerr << "Connection closed or error occurred.\n";
        }
        std::cout << buffer << "\n";
        std::string msg(buffer);
        float X_input = extractFloatValue(msg, "Right Stick X:");
        float Y_input = extractFloatValue(msg, "Right Stick Y:");
        float P_input = extractFloatValue(msg, "Left Stick Y:");

        int X_pulse_width = servo_input_to_pulse(X_input * -1.0f);
        int Y_pulse_width = servo_input_to_pulse(Y_input * -1.0f);
        int P_pulse_width = motor_input_to_pulse(P_input * -1.0f);

        gpioServo(TOP_SERVO, X_pulse_width);
        gpioServo(DOWN_SERVO, X_pulse_width);
        gpioServo(RIGHT_SERVO, Y_pulse_width);
        gpioServo(LEFT_SERVO, Y_pulse_width);
        gpioServo(MOTOR, P_pulse_width);
        std::string query = sensor_query();
        //send(server_fd, query.c_str(), query.size(), 0);


        // Camera TCP Sender CODE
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
    
                if (bytes_received < 4) continue; // must at least have header
    
                // Parse header
                int packet_idx = (uint8_t)buf[0] | ((uint8_t)buf[1] << 8);
                int num_packets = (uint8_t)buf[2] | ((uint8_t)buf[3] << 8);
    
                if (num_packets <= 0) continue; // invalid
    
                {
                    std::lock_guard<std::mutex> lock(assembler.mtx);
    
                    if (assembler.total_packets == -1) {
                        assembler.total_packets = num_packets;
                    }
    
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
                            if (it != assembler.chunks.end()) full_jpeg.insert(full_jpeg.end(), it->second.begin(), it->second.end());
                            else std::cerr << "[UDP Receiver] Missing packet " << i << "!" << std::endl;   
                        }
    
                        cv::Mat decoded_frame = cv::imdecode(full_jpeg, cv::IMREAD_COLOR);
                        if (!decoded_frame.empty()) {
                            cv::imshow(RECEIVER_WINDOW_NAME, decoded_frame);
                            if (cv::waitKey(1) == 27) break; 
                            
                        } else std::cerr << "[UDP Receiver] JPEG decode failed!" << std::endl;
                        
                        assembler.reset();
                    }
                }
            }
    
            socket.close();
        }
        catch (const std::exception& ex) {
            std::cerr << "[Main Error]: " << ex.what() << std::endl;
        }
    }
    close(server_fd);
    return 0;
}