#include <iostream>
#include <SDL3/SDL.h>
#include <QTcpSocket>
#include <QCoreApplication>
#include <QHostAddress>
#include <thread>
#include <sstream>
#include <string>
#include <QThread>
#include<opencv2/opencv.hpp>
#include<opencv2/videoio.hpp>
#include<opencv2/highgui/highgui.hpp>
#include<opencv2/imgproc.hpp>
#include <boost/asio.hpp>
#include "C:/Users/arman/cse123/cse123rov/code/controller_files/controller.h"
#include "C:/Users/arman/cse123/cse123rov/camera-and-comms-subsystems/camera_udp_rx.h"

#define SERVER_IP   "169.233.121.120"  // <--- CHANGE THIS to your Pi's IP!
// #define SERVER_PORT 123
// #define UDP_PORT 1234
#define ESC_KEYCODE 27
#define PORT 1234
using boost::asio::ip::tcp;

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define RECEIVER_CAMERA_WINDOW_NAME "Cam Display Recv"

using namespace cv;
using namespace boost::asio;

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
        if(q_.empty()) return false;
        frame = std::move(q_.front());
        q_.pop();
        return true;
    }
};

struct CustomObserver : Camera_UDP_RX::Observer {
    cv::Mat current_frame = cv::Mat(480,640,CV_8UC3);
    std::array<bool,480> is_received_row_indices = {{false}};
    int n_rows_received = 0;
    ThreadSafeQueue &frame_queue;

    CustomObserver(ThreadSafeQueue &queue) : frame_queue(queue) {}

    void on_recvfrom(const char* data, size_t n, const boost::asio::ip::udp::endpoint& endpoint) override {
        const int row_len = 640 * 3;
        const int header_len = 2; // 2 bytes for int16_t header
        if(n < header_len + row_len) return; // safeguard

        int16_t index_header = (uint8_t)(data[0]) | ((uint8_t)(data[1]) << 8);
        if (index_header < 0 || index_header >= 480) return; // safety check

        const uchar* row_byte_arr = reinterpret_cast<const uchar*>(data + header_len);
        memcpy(current_frame.ptr(index_header), row_byte_arr, row_len);

        if (!is_received_row_indices[index_header]) {
            is_received_row_indices[index_header] = true;
            n_rows_received++;
        }

        if (n_rows_received == current_frame.rows) {
            frame_queue.push(current_frame);
            std::fill(is_received_row_indices.begin(), is_received_row_indices.end(), false);
            n_rows_received = 0;
        }
    }
};



// bool TCP_To_Buoy(tcp::socket& socket){
//     try{
//         // Resolve the IP address and port number to an endpoint
//         tcp::endpoint endpoint(boost::asio::ip::make_address(SERVER_IP), SERVER_PORT);
//         socket.connect(endpoint);
//         return true;
//     } catch (const boost::system::system_error& e) {
//         std::cerr << "Connection error: " << e.what() << std::endl;
//         return false;
//     }
// }

void start_udp_listener(boost::asio::io_context& io_context, int argc, char *argv[]) {
    cv::namedWindow(RECEIVER_CAMERA_WINDOW_NAME, cv::WINDOW_AUTOSIZE);

    ThreadSafeQueue frame_queue;
    CustomObserver observer(frame_queue);

    Camera_UDP_RX receiver(io_context, observer);
    receiver.setup_recv_sock(argc, argv, ip::udp::v4(), PORT);

    std::thread recv_thread([&io_context](){ io_context.run(); });
    std::thread udp_thread([&receiver](){ receiver.start_receiving(); });

    cv::Mat frame;
    while(true) {
        if(frame_queue.pop(frame)) {
            cv::imshow(RECEIVER_CAMERA_WINDOW_NAME, frame);
            if(cv::waitKey(1) == ESC_KEYCODE) break;
        }
        else {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    io_context.stop();
    receiver.close_sock();
    recv_thread.join();
    udp_thread.join();
    //cv::destroyAllWindows();
}


int main(int argc, char *argv[])
{
    boost::asio::io_context io_context;
    std::thread udp_thread(start_udp_listener, std::ref(io_context), argc, argv);

    QCoreApplication app(argc, argv);
    //tcp::socket socket(io_context);
    SDL_Gamepad* gamepad = nullptr;
    std::stringstream ss;
    initialize_SDL(gamepad);
    // if(TCP_To_Buoy(socket) == false){
    //     return 1;
    // }
    std::string ID = "controller:1235";
    //boost::asio::write(socket, boost::asio::buffer(ID));
    while(true){
        SDL_PumpEvents();
        GetInput_Packed(gamepad, ss);
        //boost::asio::write(socket, boost::asio::buffer(ss.str()));
        ss.str("");
        ss.clear();
        //std::cout << ss.str() << std::endl;
        QThread::msleep(100);
    }
    return 0;
}
