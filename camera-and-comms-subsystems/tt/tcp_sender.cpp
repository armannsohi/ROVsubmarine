#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <deque>
#include<thread>
#include<chrono>

using boost::asio::ip::tcp;
namespace asio = boost::asio;

class Sender : public std::enable_shared_from_this<Sender>
{
public:
    explicit Sender(asio::io_context& ctx) : socket_(ctx) {}

    void connect(const tcp::endpoint& ep, std::function<void()> on_ready)
    {
        std::cout << "[Sender] Starting async-connect …\n";
        socket_.async_connect(ep,
            [self = shared_from_this(), on_ready](boost::system::error_code ec)
            {
                if (ec) {
                    std::cerr << "connect: " << ec.message() << '\n';
                    return;
                }
                std::cout << "[Sender] Connected.\n";
                if (!self->queue_.empty()) self->write_next();
                on_ready();                        // start camera *after* connect
            });
    }
    

    // ---------- one call per encoded frame ----------
    void send(std::vector<uchar> jpeg)
    {
        std::cout << "[Sender] send() called  (connected_=" << connected_ << ')' << std::endl;
        uint32_t len_be = htonl(static_cast<uint32_t>(jpeg.size()));
        auto frame = std::make_shared<std::vector<uchar>>();
        frame->resize(4 + jpeg.size());
        std::memcpy(frame->data(), &len_be, 4);
        std::memcpy(frame->data() + 4, jpeg.data(), jpeg.size());

        asio::post(socket_.get_executor(),
            [self = shared_from_this(), frame]
            {
                bool idle = self->queue_.empty();
                self->queue_.push_back(frame);
                if (idle) self->write_next();
            });
    }

private:
    void write_next()
    {
        asio::async_write(socket_, asio::buffer(*queue_.front()),
            [self = shared_from_this()](boost::system::error_code ec, std::size_t)
            {
                if (!ec) {
                    std::cout << "Frame written/sent\n";
                    self->queue_.pop_front();
                    if (!self->queue_.empty()) self->write_next();
                } else {
                    std::cerr << "[Sender] Write error: " << ec.message() << '\n';
                }
            });
    }

    tcp::socket                                            socket_;
    std::deque<std::shared_ptr<std::vector<uchar>>>        queue_;
    bool connected_{true};
};

int main()
{
    std::cout.setf(std::ios::unitbuf);   // auto-flush while debugging
    std::cerr.setf(std::ios::unitbuf);

    asio::io_context ctx;
    auto guard = asio::make_work_guard(ctx);   // keep ctx alive

    std::thread io_thread([&]{ ctx.run(); });  // 1) pump Asio

    auto sender = std::make_shared<Sender>(ctx);
    std::thread capture_thread;                // 2) will be launched later

    sender->connect({asio::ip::make_address("172.22.146.66"), 1234},
        [&]                                     // on_ready
    {
        capture_thread = std::thread([&]{
            cv::VideoCapture cam("test_video2.mp4");
            if (!cam.isOpened()) {
                std::cerr << "Cannot open video\n";
                return;
            }
            cv::Mat frame; std::vector<uchar> jpeg;
            while (cam.read(frame)) {
                cv::imencode(".jpg", frame, jpeg,
                             {cv::IMWRITE_JPEG_QUALITY, 80});
                sender->send(jpeg);
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
        });
    });

    // ----- orderly shutdown ---------------------------------------------
    if (capture_thread.joinable()) capture_thread.join();  // 3) wait camera
    guard.reset();                                         // 4) let ctx finish
    io_thread.join();                                      // 5) wait Asio
}
