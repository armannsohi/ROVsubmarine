#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include<thread>
#include<chrono>

#include "custom-widgets/ReactiveLabel.h"
#include "custom-widgets/StylesheetLoader.h"
#include "custom-widgets/QFlightControls/qfi/qfi_HI.h"
#include "custom-widgets/QFlightControls/qfi/qfi_AI.h"

#include "custom-widgets/TempBarWidget.h"
#include <SDL3/SDL.h>
#include <boost/asio.hpp>
#include "../../camera-and-comms-subsystems/camera_udp_rx.h"
#include "../controller_files/controller.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>

#define SERVER_IP   "169.233.116.98"  // <--- CHANGE THIS to your Pi's IP!
#define SERVER_PORT 1239
#define UDP_PORT 1234
#define ESC_KEYCODE 27
using boost::asio::ip::tcp;
using boost::asio::ip::udp;

#define DEVICE_ID 0
#define ESC_KEYCODE 27
#define RECEIVER_CAMERA_WINDOW_NAME "Cam Display Recv"
#define RECEIVER_WINDOW_NAME "UDP Receiver Display"
#define MAX_UDP_PACKET 1500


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

        //std::cout << index_header << "\n";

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



bool TCP_To_Buoy(tcp::socket& socket){
    try{
        // Resolve the IP address and port number to an endpoint
        tcp::endpoint endpoint(boost::asio::ip::make_address(SERVER_IP), SERVER_PORT);
        socket.connect(endpoint);
        return true;
    } catch (const boost::system::system_error& e) {
        std::cerr << "Connection error: " << e.what() << std::endl;
        return false;
    }
}

void start_udp_listener(boost::asio::io_context& io_context, QLabel* videoLabel) {
    try {
        using namespace boost::asio;
        udp::socket socket(io_context, udp::endpoint(udp::v4(), 1235));
        socket.set_option(boost::asio::socket_base::receive_buffer_size(1024*1024));

        FrameAssembler assembler;

        while (true) {
            std::vector<char> buf(MAX_UDP_PACKET);
            udp::endpoint sender_endpoint;
            boost::system::error_code err;

            size_t bytes_received = socket.receive_from(boost::asio::buffer(buf), sender_endpoint, 0, err);

            if (err) {
                std::cerr << "[UDP Receiver Error]: " << err.message() << std::endl;
                continue;
            }

            if (bytes_received < 4) continue;

            // Header parsing
            int packet_idx = (uint8_t)buf[0] | ((uint8_t)buf[1] << 8);
            int num_packets = (uint8_t)buf[2] | ((uint8_t)buf[3] << 8);

            if (num_packets <= 0) continue;

            {
                std::lock_guard<std::mutex> lock(assembler.mtx);

                if (assembler.total_packets == -1) assembler.total_packets = num_packets;
                if (num_packets != assembler.total_packets) {
                    assembler.reset();
                    assembler.total_packets = num_packets;
                }

                // Store packet chunk
                std::vector<uchar> chunk(buf.begin() + 4, buf.begin() + bytes_received);
                assembler.chunks[packet_idx] = chunk;
                assembler.packets_received++;

                if (assembler.packets_received == assembler.total_packets) {
                    std::vector<uchar> full_jpeg;
                    for (int i = 0; i < assembler.total_packets; ++i) {
                        auto it = assembler.chunks.find(i);
                        if (it != assembler.chunks.end()) {
                            full_jpeg.insert(full_jpeg.end(), it->second.begin(), it->second.end());
                        }
                    }

                    cv::Mat decoded_frame = cv::imdecode(full_jpeg, cv::IMREAD_COLOR);
                    if (!decoded_frame.empty()) {
                        // Convert to QImage
                        QImage qimg(decoded_frame.data, decoded_frame.cols, decoded_frame.rows, decoded_frame.step, QImage::Format_BGR888);

                        // Thread-safe Qt call
                        QMetaObject::invokeMethod(videoLabel, [videoLabel, qimg = qimg.copy()]() {
                            videoLabel->setPixmap(QPixmap::fromImage(qimg).scaled(
                                videoLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                        }, Qt::QueuedConnection);
                    } else {
                        std::cerr << "[UDP Receiver] JPEG decode failed!" << std::endl;
                    }

                    assembler.reset();
                }
            }
        }

        socket.close();
    } catch (const std::exception& ex) {
        std::cerr << "[Main Error]: " << ex.what() << std::endl;
    }
}


int main(int argc, char *argv[]){
    QApplication app(argc, argv);
    StylesheetLoader::load_stylesheet(app, ":/main_styles.qss");

    QMainWindow main_window;
    main_window.resize(600, 400);

    QWidget* centralWidget = new QWidget(&main_window);
    QVBoxLayout* vlayout = new QVBoxLayout(centralWidget);
    QHBoxLayout* hlayout = new QHBoxLayout();

	QLabel* video_label = new QLabel(centralWidget);
	video_label->setAlignment(Qt::AlignCenter);
	video_label->setText("Waiting for video...");
	video_label->setMinimumSize(640, 480); 
	vlayout->addWidget(video_label); 

    qfi_AI* ai = new qfi_AI(centralWidget);
    qfi_HI* hi = new qfi_HI(centralWidget);


	TemperatureBar* tempBar = new TemperatureBar(centralWidget);
	tempBar->setFixedSize(60, 200);   
	tempBar->set_temperature(34.2);    
	hlayout->addWidget(tempBar);
       
    hlayout->addWidget(ai);
    hlayout->addWidget(hi);

    ReactiveLabel* label = new ReactiveLabel("Hello Qt6", centralWidget);
    label->setAlignment(Qt::AlignCenter);

    vlayout->addLayout(hlayout);
    vlayout->addWidget(label);

    main_window.setCentralWidget(centralWidget);

    main_window.show();
	ai->setFixedSize(200, 200); 
    ai->setPitch(24.0);          
    ai->setRoll(-10.0); 

	hi->setFixedSize(200, 200);
    //hi->setHeading(123.0);   

	hi->redraw();
	ai->redraw();

	// Controller code below

	boost::asio::io_context io_context;
    std::thread udp_thread(start_udp_listener, std::ref(io_context), video_label);


    //QCoreApplication app(argc, argv);
    tcp::socket socket(io_context);
    SDL_Gamepad* gamepad = nullptr;
    std::stringstream ss;
    std::string sensor_data;
    initialize_SDL(gamepad);
    if(TCP_To_Buoy(socket) == false){
        return 1;
    }
    std::string ID = "controller:1235";
    boost::asio::write(socket, boost::asio::buffer(ID));
    while(true){
        SDL_PumpEvents();
        GetInput_Packed(gamepad, ss);
        boost::asio::write(socket, boost::asio::buffer(ss.str()));
        ss.str("");
        ss.clear();
        boost::asio::read(socket, boost::asio::buffer(sensor_data));
        //std::cout << sensor_data <<std::endl;
        //std::cout << ss.str() << std::endl;
		//std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }



    return app.exec();
}
