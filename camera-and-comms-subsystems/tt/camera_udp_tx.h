#pragma once

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<iostream>

#define PORT 1234 // Port number for connection between Rasperry Pi's
#define RX_IP_ADDR "169.233.113.131" // IPv4 for the receiver Rasperry Pi


class Camera_UDP_TX{
public:
    Camera_UDP_TX(const Camera_UDP_TX &inst) = delete;
    static Camera_UDP_TX * get_instance(void);

    // Send socket function interface
    void setup_send_sock(int argc, char** argv, int& sock_fd, struct sockaddr_in &send_addr);
    void setup_send_sock(int& sock_fd, struct sockaddr_in * send_addr);
    void cleanup_send(int sock_fd);
    void send_udp_msg(int sock_fd, char* msg, size_t n, struct sockaddr_in * buoy_addr);
    void send_udp_frame(void);

    // Receive socket function interface

    // General function interface
    int check_error(int ret, char* err_msg);
    void cleanup(void);

private:
    static Camera_UDP_TX * cam_udp_tx;
    Camera_UDP_TX(void);

    // Send socket function interface
    void check_send_prog_args(int argc, char** argv);

    // Receive socket function interface
    void check_recv_prog_args(int argc, char** argv);
};
