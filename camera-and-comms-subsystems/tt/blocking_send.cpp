#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>

#include <deque>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <iostream>

using boost::asio::ip::tcp;
namespace asio = boost::asio;


constexpr char   DEST_IP[] = "169.233.116.98";
constexpr uint16_t DEST_PORT = 1234;
constexpr char   VIDEO_FILE[] = "test_video2.mp4";
constexpr int    JPEG_QUALITY = 80;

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

int main()
{
    try {
        
        cv::VideoCapture cam(VIDEO_FILE);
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
    return EXIT_SUCCESS;
}