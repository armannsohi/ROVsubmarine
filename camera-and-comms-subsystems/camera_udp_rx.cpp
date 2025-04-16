#include "camera_udp_rx.h"
// ***The functions below are defined for setting up and receiving messages over UDP sockets***

#define MAX_BUF_SZ 65535

using namespace boost::asio;

void Camera_UDP_RX::Observer::on_recvfrom(const char* data, size_t n, const ip::udp::endpoint &endpoint){
    std::cout << "Endpoint Address metadata:" << endpoint.address().to_string() << "; ";
    std::cout.write(data,n);
    std::cout << "\n";

    std::cout << "Printed frame data: [TODO].\n";
}

void Camera_UDP_RX::check_recv_prog_args(int argc, char **argv){
    // Validate argument count
    if(argc < 2) { 
        perror("Command %s; Invalid argument count. Expected 2: program_name, controller_port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Check for formatting errors in arguments
    int controller_port =  atoi(argv[1]); // Account for regex parsing

}

bool Camera_UDP_RX::setup_recv_sock(int argc, char** argv, const ip::udp &protocol){

    // Validate program arguments' formatting
    check_recv_prog_args(argc, argv);

    // Validated program args 
    int controller_port =  atoi(argv[1]); // Account for regex parsing

    // Open socket and handle errors
    boost::system::error_code err;
    recv_sock.open(protocol,err);
    if(err) {
        perror("Error: %s.\n",err.message().c_str());
        return false;
    }

    printf("Success: Created buoy receiver socket on the controller.\n");
    return true;
}

bool Camera_UDP_RX::bind(uint16_t port)
{
    boost::system::error_code err;
    recv_sock.bind({recv_sock.local_endpoint(err).protocol(),port},err);
    
    if(err) {
        perror("Error: %s.\n",err.message().c_str());
        return false;
    }

    printf("Success: Successfully bound to UDP recv socket.\n");
    return true;
}

void Camera_UDP_RX::close_sock(void){
    boost::system::error_code err;
    recv_sock.close(err);
    
    if(err) perror("Error: %s.\n",err.message().c_str());
    else {
        printf("Success: Closed UDP recv socket.\n");
        is_receiving = false;
    }
}

// TODO: Implement
void Camera_UDP_RX::recv_udp_msg(void){
    is_receiving = true;

    auto buf = recv_buf.prepare(MAX_BUF_SZ);
    recv_sock.async_receive_from(buf,remote_endpoint, 
    [this](const boost::system::error_code &err, size_t bytes_transferred){
        if(err){
            printf("Error receiving datagrams: %s.\n",err.message().c_str());
            return close_sock();
        }

        recv_buf.commit(bytes_transferred); // Write

        observer.on_recvfrom((const char*)(recv_buf.data().data()),bytes_transferred,remote_endpoint);

        recv_buf.consume(bytes_transferred); // Clear
        recv_udp_msg();
    });
    
}


