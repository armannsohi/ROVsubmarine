#pragma once

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<iostream>

#define PORT 1234 // Port number for connection between Rasperry Pi's
#define RX_IP_ADDR "192.168.1.2" // IPv4 for the receiver Rasperry Pi

int create_socket(void);
sockaddr_in* create_socket_server_tx(void);
sockaddr_in* create_socket_server_rx(int sock_fd);
ssize_t send_encoded_frame(cv::Mat frame, int sock_fd, sockaddr_in* server_addr, int jpeg_encoding_quality);
