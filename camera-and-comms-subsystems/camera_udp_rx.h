#pragma once

#include<cstdio>
#include<cstdlib>
#include<iostream>
#include<boost/asio.hpp>

#define PORT 1234 // Port number for connection between Rasperry Pi's
#define RX_IP_ADDR "192.168.1.2" // IPv4 for the receiver Rasperry Pi

using namespace boost::asio;

class Camera_UDP_RX{
public:
    // Send socket function interface
    struct Observer {
        virtual void on_recvfrom(const char* data, size_t n, ip::udp::endpoint &endpoint)
    };

    Camera_UDP_RX(io_context &io_context, Observer &observer);
    bool setup_recv_sock(int argc, char** argv, const ip::udp &protocol);
    bool bind(uint16_t port);
    void close_sock(void);
    void recv_udp_msg(void)
   
private:
    ip::udp::socket recv_sock;
    ip::udp::endpoint remote_endpoint;
    streambuf recv_buf;
    Observer observer;
    bool is_receiving;
    
};
