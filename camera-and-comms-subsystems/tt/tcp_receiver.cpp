#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>

using boost::asio::ip::tcp;
namespace asio = boost::asio;

class Receiver : public std::enable_shared_from_this<Receiver>
{
public:
    explicit Receiver(tcp::socket s) : socket_(std::move(s)) {}

    void start() { read_size(); }

private:
    void read_size()
    {
        asio::async_read(socket_, buffer_, asio::transfer_exactly(4),
            [self = shared_from_this()](boost::system::error_code ec, std::size_t)
            {
                std::cout << "async_read\n";
                if (ec) { if (ec != asio::error::eof) std::cerr << "Len err: "<<ec.message()<<'\n'; return; }

                uint32_t len_be;
                std::istream(&self->buffer_).read(reinterpret_cast<char*>(&len_be),4);
                self->expected_ = ntohl(len_be);
                self->read_body();
            });
    }

    void read_body()
    {
        asio::async_read(socket_, buffer_, asio::transfer_exactly(expected_),
            [self = shared_from_this()](boost::system::error_code ec, std::size_t)
            {
                std::cout << "RECEIVED SOMETHING" << std::endl;
                if (ec) { std::cerr << "Body err: " << ec.message() << '\n'; return; }

                std::vector<uchar> jpeg(self->expected_);
                std::istream(&self->buffer_).read(reinterpret_cast<char*>(jpeg.data()), self->expected_);

                cv::Mat img = cv::imdecode(jpeg, cv::IMREAD_COLOR);
                if (!img.empty()){
                    std::cout << "IMG NOT EMPTY" << std::endl;
                    if (!img.empty()) {
                        std::cout << "there is a received frame\n";
                        cv::imshow("Stream", img);
                        cv::waitKey(1);          
                    }
                    
                }

                self->read_size();                              // next frame
            });
    }

    tcp::socket     socket_;
    asio::streambuf buffer_;
    std::size_t     expected_{0};
};

int main()
{
    asio::io_context ctx;
    auto work_guard = asio::make_work_guard(ctx);           // keep ctx alive

    // --- HighGUI setup ----------------------------------------------------
    cv::namedWindow("Stream", cv::WINDOW_AUTOSIZE);         // create once
    cv::startWindowThread();                                // OpenCV pumps events
    // ----------------------------------------------------------------------

    tcp::acceptor acceptor(ctx, {tcp::v4(), 1234});

    // keep accepting so you can restart the sender without restarting receiver
    std::function<void()> do_accept;
    do_accept = [&]{
        std::cout << "[Receiver] Waiting for a peer …\n";
        acceptor.async_accept([&](boost::system::error_code ec, tcp::socket sock)
{
    if (ec) {
        std::cerr << "accept: " << ec.message() << '\n';
        return do_accept();
    }
    std::cout << "[Receiver] Accepted from "
              << sock.remote_endpoint() << '\n';   //  <<< here
    std::make_shared<Receiver>(std::move(sock))->start();
    do_accept();
});

    };
    do_accept();

    std::cout << "Receiver listening on 1234 …\n";
    ctx.run();                                              // runs indefinitely
}

