#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>

#include <array>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <iostream>

#include "camera_udp_rx.h"

using boost::asio::ip::udp;
namespace asio = boost::asio;

constexpr int    COLS   = 640;
constexpr int    ROWS   = 480;
constexpr int    ESC_KEYCODE = 27;
constexpr char   WIN_NAME[]  = "Cam Display Recv";
constexpr uint16_t UDP_PORT  = 1234;

class FrameQueue {
    std::queue<cv::Mat>      q_;
    std::mutex               m_;
    std::condition_variable  cv_;
    bool                     closed_ = false;
public:
    void push(const cv::Mat& f) {
        std::lock_guard lk(m_);
        if (closed_) return;
        q_.push(f);
        cv_.notify_one();
    }
    bool pop(cv::Mat& out) {                    
        std::unique_lock lk(m_);
        cv_.wait(lk, [&]{ return closed_ || !q_.empty(); });
        if (q_.empty()) return false;
        out = std::move(q_.front());
        q_.pop();
        return true;
    }
    void close() {
        std::lock_guard lk(m_);
        closed_ = true;
        cv_.notify_all();
    }
};

struct RebuildObserver : Camera_UDP_RX::Observer {
    FrameQueue&                 fq;
    cv::Mat                     frame{ROWS, COLS, CV_8UC3};
    std::array<bool, ROWS>      got{};
    int                         rows_done = 0;

    explicit RebuildObserver(FrameQueue& q) : fq(q) { got.fill(false); }

    void on_recvfrom(const char* data,
                     std::size_t,
                     const udp::endpoint&) override
    {
        /* ---- unpack header + row ---------------------------------------- */
        int16_t row =  (static_cast<uint8_t>(data[0])) |
                      ((static_cast<uint8_t>(data[1])) << 8);

        if (row < 0 || row >= ROWS) return;      

        const uchar* src = reinterpret_cast<const uchar*>(data + 2);
        std::memcpy(frame.ptr(row), src, COLS * 3);

        if (!got[row]) {
            got[row] = true;
            if (++rows_done == ROWS) {           
                fq.push(frame.clone());          
                got.fill(false);
                rows_done = 0;
            }
        }
    }
};

/* -------------------------------------------------------------------------- */
int main(int argc, char** argv){
    cv::startWindowThread();
    cv::namedWindow(WIN_NAME, cv::WINDOW_NORMAL);

    FrameQueue fq;

    std::thread rx_thread([&]{
        try {
            asio::io_context io;
            RebuildObserver   obs(fq);
            Camera_UDP_RX     rx(io, obs);

            if (!rx.setup_recv_sock(argc, argv, udp::v4(), UDP_PORT))
                return;

            rx.start_receiving();   
        }
        catch (const std::exception& e) {
            std::cerr << "receiver thread: " << e.what() << '\n';
        }
        fq.close();                 
    });

    cv::Mat frame;
    while (fq.pop(frame)) {
        cv::imshow(WIN_NAME, frame);
        if (cv::waitKey(1) == ESC_KEYCODE) break;
    }

    fq.close();          
    rx_thread.join();
    cv::destroyAllWindows();
    return EXIT_SUCCESS;
}
