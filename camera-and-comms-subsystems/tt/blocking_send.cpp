
asio::io_context ctx;
tcp::socket      sock(ctx);
sock.connect(tcp::endpoint(asio::ip::make_address(IP), PORT));
sock.set_option(tcp::no_delay(true));


std::queue<std::vector<uchar>> out_q;
std::mutex                     q_mtx;
std::condition_variable        q_cv;
bool                           finished = false;

std::thread sender([&]{
    try {
        for (;;) {
            std::vector<uchar> pkt;

           
            {
                std::unique_lock<std::mutex> lk(q_mtx);
                q_cv.wait(lk, [&]{ return finished || !out_q.empty(); });
                if (finished && out_q.empty()) break;
                pkt = std::move(out_q.front());
                out_q.pop();
            }

           
            uint32_t sz_be = htonl(static_cast<uint32_t>(pkt.size()));
            asio::write(sock, asio::buffer(&sz_be, sizeof(sz_be)));
            asio::write(sock, asio::buffer(pkt));
        }
    }
    catch (const std::exception& e) {
        std::cerr << "sender thread: " << e.what() << '\n';
    }
});


cv::Mat frame;
std::vector<uchar> jpeg;

while (true) {
    if (!cam.read(frame)) break;                 

    cv::imshow(WIN_NAME, frame);
    if (cv::waitKey(1) == 27) break;           

    cv::imencode(".jpg", frame, jpeg, {cv::IMWRITE_JPEG_QUALITY, 80});

    {
        std::lock_guard<std::mutex> lk(q_mtx);
        out_q.push(jpeg);                      
    }
    q_cv.notify_one();                          
}

{
    std::lock_guard<std::mutex> lk(q_mtx);
    finished = true;
}
q_cv.notify_one();
sender.join();
cv::destroyAllWindows();
