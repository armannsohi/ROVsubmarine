#include <boost/asio.hpp>
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

#include"../camera_udp_tx.h"
#include "../camera_stream_utils.h"

using boost::asio::ip::tcp;
namespace asio = boost::asio;

#define PORT 1234

int main(int argc, char** argv)
{
    try {
        // Setup Camera UDP sender
        Camera_UDP_TX* cam_udp_tx = Camera_UDP_TX::get_instance();
        struct sockaddr_in controller_addr;
        int send_sock_fd;

        cam_udp_tx->setup_send_sock(argc,argv,send_sock_fd,controller_addr);

        // Setup TCP connection w/ sender
        asio::io_context ctx;
        tcp::acceptor acceptor(ctx, {tcp::v4(), PORT});

        std::cout << "[Receiver] Waiting for a peer …\n";
        tcp::socket socket(ctx);
        acceptor.accept(socket); // Blocking call waiting until sender connection is established                 
        std::cout << "[Receiver] Connected from "  << socket.remote_endpoint() << '\n';


        // Begin Buoy mechanism : TCP receive -> decode -> UDP send; to be modified to put decode after UDP send
        cv::namedWindow("Stream", cv::WINDOW_AUTOSIZE);

        while(true){
            /*** 1. read 4-byte length field (big-endian) ***/
            uint32_t len_be = 0;
            asio::read(socket, asio::buffer(&len_be, 4)); // Blocking call
            uint32_t len = ntohl(len_be);

            // Break on empty frame/no frame
            if (len == 0) break;                            

            // Read encoded jpeg
            std::vector<uchar> jpeg(len); 
            asio::read(socket, asio::buffer(jpeg)); // Blocking call

            // Decode jpeg
            cv::Mat current_frame = cv::imdecode(jpeg, cv::IMREAD_COLOR);

            if (current_frame.empty()) {
                std::cerr << "decode failed (size " << len << ")\n";
                continue;
            }
            //cv::imshow("Stream", current_frame);

            // Send decoded frame over UDP
            for(int i=0;i<current_frame.rows;i++){
                //cv::Mat current_row = current_frame->row(i);
                const uchar* row_ptr = current_frame.ptr<uchar>(i); // Get row i of the current Mat frame as a uchar byte array 
                std::vector<uint8_t> datagram;

                // Insert index header, Note the header is sent in little endian
                datagram.push_back((i & 0xff));
                datagram.push_back((i >> 8) & 0xff);

                // Insert row array
                datagram.insert(datagram.end(),row_ptr,row_ptr+RESOLUTION_WIDTH*3);
                //std::cout << i << "\n";

                cam_udp_tx->send_udp_msg(send_sock_fd,(char*) datagram.data(),datagram.size(),(sockaddr_in*)&controller_addr);
            }
            //cv::waitKey(1);                                 
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "receiver: " << ex.what() << '\n';
    }
    return EXIT_SUCCESS;
}
