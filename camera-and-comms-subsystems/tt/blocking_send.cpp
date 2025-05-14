#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>

using boost::asio::ip::tcp;

namespace asio = boost::asio;

#define IP "169.233.120.103"
#define PORT 1234

int main()
{
    try {
        // Setup camera
        cv::VideoCapture cam("test_video2.mp4");  
        if (!cam.isOpened()) {
            std::cerr << "Cannot open video source\n";
            return EXIT_FAILURE;
        }

        const std::string WIN_NAME = "Sender preview";
        cv::namedWindow(WIN_NAME, cv::WINDOW_NORMAL);
        cv::startWindowThread();  // lets GUI run on its own thread

        // Connect to TCP buoy receiver
        asio::io_context ctx;
        tcp::socket send_socket(ctx);

        tcp::endpoint ep(asio::ip::make_address(IP), PORT);

        std::cout << "[Sender] Connecting to " << ep << "\n";
        send_socket.connect(ep); // Blocking call                      
        send_socket.set_option(tcp::no_delay(true));
        std::cout << "[Sender] Connected.\n";

        
        // The ROV sending mechanism is to encode the frame and then send.
        cv::Mat frame;
        std::vector<uchar> jpeg;

        while(true) {
            if (!cam.read(frame)) break; // End of camera stream/final frame in video    
            
            cv::imshow(WIN_NAME, frame);
            //if (cv::waitKey(1) == 27) break;
            
            cv::imencode(".jpg", frame, jpeg, {cv::IMWRITE_JPEG_QUALITY, 80});

            uint32_t compressed_size = htonl(static_cast<uint32_t>(jpeg.size())); // Big endian 
            
            
            // Blocking calls
            asio::write(send_socket, asio::buffer(&compressed_size, sizeof(uint32_t)));   // Send size jpeg size as bytes 
            asio::write(send_socket, asio::buffer(jpeg));         // Send encoded/compressed frame

            //std::cout << "[Sender] frame " << jpeg.size() << " bytes\n";
            
            //std::this_thread::sleep_for(std::chrono::milliseconds(20));
            if (cv::waitKey(1) == 27) break;
        }

        //uint32_t zero = 0; // Sending 0 allows for receiver to exit
        //asio::write(send_socket, asio::buffer(&zero, 4));
    }
    catch (const std::exception& err) {
        std::cerr << "sender: " << err.what() << '\n';
    }
    return EXIT_SUCCESS;
}
