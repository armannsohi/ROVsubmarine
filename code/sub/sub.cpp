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
#include "/home/devin2/cse123rov/camera-and-comms-subsystems/camera_tcp_tx.h"
using boost::asio::ip::udp;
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

constexpr char DEST_IP[] = "127.0.0.1";
#define uint16_t DEST_PORT = 1234;
constexpr char VIDEO_FILE[] = "test_video2.mp4";
#define JPEG_QUALITY = 80;


class FrameQueue {
    std::deque<cv::Mat>            q_;
    std::mutex                     m_;
    std::condition_variable        cv_;
    const std::size_t              MAX_DEPTH_ = 4;   

public:
    void push(cv::Mat f) {
        std::lock_guard lk(m_);
        if (q_.size() >= MAX_DEPTH_)
            q_.pop_front();                          
        q_.push_back(std::move(f));
        cv_.notify_one();
    }

    bool pop(cv::Mat &out) {                         
        std::unique_lock lk(m_);
        cv_.wait(lk, [&]{ return !q_.empty(); });
        if (q_.front().empty()) return false;        
        out = std::move(q_.front());
        q_.pop_front();
        return true;
    }

    void close() { push(cv::Mat()); }               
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
        
            cv::VideoCapture cam(0);
            if (!cam.isOpened()) {
                std::cerr << "Cannot open video source: " << VIDEO_FILE << '\n';
                return EXIT_FAILURE;
            }
    
            cam.set(cv::CAP_PROP_FRAME_WIDTH, 640);
            cam.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
     
            const std::string WIN = "Sender preview";
            cv::namedWindow(WIN, cv::WINDOW_NORMAL);
            cv::resizeWindow(WIN,640,480);
            cv::startWindowThread();
    
            asio::io_context ctx;
            tcp::socket sock(ctx);
            sock.connect({asio::ip::make_address(DEST_IP), DEST_PORT});
            sock.set_option(tcp::no_delay(true));
            std::cout << "[Sender] Connected to " << DEST_IP << ':' << DEST_PORT << '\n';
    
            FrameQueue q;
            std::atomic<bool> sender_error{false};
    
            std::thread sender([&]{
                try {
                    cv::Mat              frame;
                    std::vector<uchar>   jpeg;
                    while (q.pop(frame)) {
            
                        cv::imencode(".jpg", frame, jpeg, {cv::IMWRITE_JPEG_QUALITY, JPEG_QUALITY});
    
                       
                        uint32_t sz_be = htonl(static_cast<uint32_t>(jpeg.size()));
                        asio::write(sock, asio::buffer(&sz_be, sizeof sz_be));
                        asio::write(sock, asio::buffer(jpeg));
                    }
                }
                catch (const std::exception& e) {
                    std::cerr << "sender thread: " << e.what() << '\n';
                    sender_error = true;
                }
            });
    
    
            cv::Mat frame;
            while (cam.read(frame)) {
                cv::imshow(WIN, frame);                     
                q.push(frame.clone());                       
                if (cv::waitKey(33) == 27) break;            
                if (sender_error)       break;
            }
    
          
            q.close();             
            sender.join();
            cv::destroyAllWindows();
        }
        catch (const std::exception& err) {
            std::cerr << "sender: " << err.what() << '\n';
        }
    }
    close(server_fd);
    return 0;
}