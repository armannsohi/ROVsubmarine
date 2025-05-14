#include "camera_udp_rx.h"
// ***The functions below are defined for setting up and receiving messages over UDP sockets***

#define MAX_BUF_SZ 65535

using namespace boost::asio;

void Camera_UDP_RX::Observer::on_recvfrom(const char* data, size_t n, const ip::udp::endpoint &endpoint){
    std::cout << "Endpoint Address metadata:" << endpoint.address().to_string() << ":" << (int)endpoint.port() << "\n";
    //std::cout.write(data,n);

    //Inside here, reconstruct mat(s) -> decode -> imshow; data is a mat row
    //std::cout << "\n" << "Length of data: " << strlen(data) << "\n";

    //std::cout << "Printed frame data: [TODO].\n";
}

void Camera_UDP_RX::check_recv_prog_args(int argc, char **argv){
    // Validate argument count
    if(argc < 2) { 
        printf("Error: Command %s; Invalid argument count. Expected 2: program_name, controller_port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Check for formatting errors in arguments
    int controller_port =  atoi(argv[1]); // Account for regex parsing

}

Camera_UDP_RX::Camera_UDP_RX(io_context &io_context, Observer &observer) : 
    recv_sock(io_context),remote_endpoint(),recv_buf(),observer(observer),is_receiving(false)
{
}

bool Camera_UDP_RX::setup_recv_sock(int argc, char **argv, const ip::udp &protocol, uint16_t port){

    // Validate program arguments' formatting
    check_recv_prog_args(argc, argv);

    // Validated program args 
    int controller_port =  atoi(argv[1]); // Account for regex parsing

    // Open socket and handle errors
    boost::system::error_code err;
    recv_sock.open(ip::udp::v4(),err);

    if(err) {
        printf("Error: %s.\n",err.message().c_str());
        fflush(stdout);
        return false;
    }

    printf("Success: Created buoy receiver socket on the controller.\n");
    fflush(stdout);

   // recv_sock.bind({recv_sock.local_endpoint(err).protocol(),port},err);
    recv_sock.set_option(boost::asio::socket_base::reuse_address(true), err);
    recv_sock.bind({ip::udp::v4(),port}, err);

    
    if(err) {
        printf("Error: %s.\n",err.message().c_str());
        fflush(stdout);
        return false;
    }

    std::cout << "Bound to: " << recv_sock.local_endpoint().address().to_string() << ":" << recv_sock.local_endpoint().port() << std::endl;
    printf("Success: Successfully bound to UDP recv socket.\n");
    fflush(stdout);
    return true;
}

void Camera_UDP_RX::close_sock(void){
    boost::system::error_code err;
    recv_sock.close(err);
    
    if(err) {
        printf("Error: %s.\n",err.message().c_str());
        fflush(stdout);
    }
    else {
        printf("Success: Closed UDP recv socket.\n");
        fflush(stdout);
        is_receiving = false;
    }
}

void Camera_UDP_RX::start_receiving(void){
    if(is_receiving) return;
    recv_udp_msg();
}

// TODO: Implement
// void Camera_UDP_RX::recv_udp_msg(void){
//     std::cout << "Begin receiving packets " << std::endl;
//     is_receiving = true;

//     auto buf = recv_buf.prepare(MAX_BUF_SZ);
//     boost::system::error_code err;

//     while(true){
//         size_t num_bytes_received = recv_sock.receive_from(buf,remote_endpoint,0,err);
//         if(err) {
//             printf("Error: %s.\n",err.message().c_str());
//             fflush(stdout);
//             break;
//         }
//         else {
//             observer.on_recvfrom((const char*)buf.data(),num_bytes_received,remote_endpoint);
//             printf("Success: received msg.\n");
//             fflush(stdout);
//             std::cout << recv_buf.data().data() << std::endl;
//         }
//     }
// //     [this](const boost::system::error_code &err, size_t num_bytes_sent){
// //         if(err){
// //             printf("Error receiving datagrams: %s.\n",err.message().c_str());
// //             return close_sock();
// //         }

// //         recv_buf.commit(num_bytes_sent); // Write

// //         observer.on_recvfrom((const char*)(recv_buf.data().data()),num_bytes_sent,remote_endpoint);

// //         recv_buf.consume(num_bytes_sent); // Clear
// //         recv_udp_msg();
// //         std::cout << "Success: Received message " << std::endl;
// //     }
// // );    
// }


void Camera_UDP_RX::recv_udp_msg()
{
    std::cout << "Begin receiving packets\n";
    is_receiving = true;

    boost::system::error_code ec;

    while (true)
    {
        // 1. reserve fresh writable space for *this* datagram
        auto buf = recv_buf.prepare(MAX_BUF_SZ);

        std::size_t n = recv_sock.receive_from(buf, remote_endpoint, 0, ec);
        if (ec) {
            std::cerr << "receive_from error: " << ec.message() << '\n';
            break;
        }

        // 2. mark the bytes that were actually written
        recv_buf.commit(n);

        // 3. access them
        const char* data =
            boost::asio::buffer_cast<const char*>(recv_buf.data());

        observer.on_recvfrom(data, n, remote_endpoint);

        // 4. recycle the buffer for the next packet
        recv_buf.consume(n);
    }
}



