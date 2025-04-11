#include"camera_socket.h"
#include<opencv4/opencv2/opencv.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>

#include<unistd.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<cstdio>
#include<cstring>
#include "camera_udp_socket.h"

#define RX_BUF_SIZE 65536
#define SOCK_ERR -1
#define CONTROLLER_PORT 8009

// TODO: Comments
// ***The functions below are defined as general use***
int Camera_UDP_Socket::check_error(int condition,char *err_msg){
    if((bool)condition) {
        perror("Error: %s.\n",err_msg);
        exit(EXIT_FAILURE);
    }
    return condition;

    /*

    Equivalent example: 
    if(argc < 4) { 
        perror("Command %s; Invalid argument count. Expected 4: program_name, buoy_ip, buoy_port, msg\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    */
}

// ***The functions below are defined for setting up and sending messages over UDP sockets***
void Camera_UDP_Socket::check_send_prog_args(int argc, char** argv){

    // Validate argument count
    if(argc < 4) { 
        perror("Command %s; Invalid argument count. Expected 4: program_name, buoy_ip, buoy_port, msg\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Check for formatting errors in arguments
    const char* buoy_ip = argv[1];
    int buoy_port =  atoi(argv[2]); // Account for regex parsing
    const char* send_buoy_msg = argv[3];

}

void Camera_UDP_Socket::setup_send_sock(int argc, char** argv, int& sock_fd){

    // Validate program arguments' formatting
    check_send_prog_args(argc, argv);

    // Validated program args 
    const char* buoy_ip = argv[1];
    int buoy_port =  atoi(argv[2]); // Account for regex parsing
    const char* send_buoy_msg = argv[3];

    // Setup buoy send socket address
    struct sockaddr_in buoy_addr = {.sin_family = AF_INET, .sin_port = htons(buoy_port)};

    // Check if buoy IP address can be converted to binary
    if(inet_pton(AF_INET,buoy_ip, &(buoy_addr.sin_addr) <= 0)) {
        perror("Error: Invalid, but correctly formatted buoy IP address.\n");
        exit(EXIT_FAILURE);
    }

    // Socket creation
    int send_sock_fd = socket(AF_INET,SOCK_DGRAM,0);

    if(send_sock_fd < 0){
        perror("Error: Unable to create the socket for sending camera frames to the buoy.\n");
        exit(EXIT_FAILURE);
    }

    // Save send_sock_fd to caller for cleanup
    sock_fd = send_sock_fd;

    printf("Success: Created buoy sender socket.\n");
}

void Camera_UDP_Socket::cleanup_send(int sock_fd){
    int ret = close(sockfd);
    if(ret == -1){
        perror("Error: Unable to close UDP send socket.\n");
    }
}

void Camera_UDP_Socket::send_udp_msg(int sock_fd, char* msg, struct sockaddr_in * buoy_addr){
    // Note: the variable address of buoy_addr is used 

    // Send the message and store the return value
    int ret = sendto(sock_fd, msg, strlen(msg)+1,0,(struct sockaddr *)buoy_addr,sizeof(*buoy_addr));
    
    // Handle erroneous sends
    if(ret < 0){
        perror("Error: Unable to send message to buoy over UDP.\n");
        cleanup_send(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Success: Sent message - \"%s\" to %s:%d.\n");
    cleanup_send(sock_fd);
}

// TODO: Implement
void Camera_UDP_Socket::send_udp_frame(void){

}

// ***The functions below are defined for setting up and receiving messages over UDP sockets***

void Camera_UDP_Socket::check_recv_prog_args(int argc, char **argv){
    // Validate argument count
    if(argc < 2) { 
        perror("Command %s; Invalid argument count. Expected 2: program_name, controller_port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Check for formatting errors in arguments
    int controller_port =  atoi(argv[1]); // Account for regex parsing

}

void Camera_UDP_Socket::setup_recv_sock(int argc, char** argv, int& sock_fd){

    // Validate program arguments' formatting
    check_recv_prog_args(argc, argv);

    // Validated program args 
    int controller_port =  atoi(argv[1]); // Account for regex parsing

    char buf[RX_BUF_SIZE]; // Hold packet/datagram

    // Setup buoy recv socket address
    struct sockaddr_in buoy_addr = {.sin_family = AF_INET, .sin_port = htons(buoy_port)};
    struct sockaddr_in controller_addr = {
        .sin_family = AF_INET, 
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(CONTROLLER_PORT)
    };

    // Setup controller

    // Check if buoy IP address can be converted to binary
    // if(inet_pton(AF_INET,buoy_ip, &(buoy_addr.sin_addr) <= 0)) {
    //     perror("Error: Invalid, but correctly formatted buoy IP address.\n");
    //     exit(EXIT_FAILURE);
    // }

    // Socket creation
    int recv_sock_fd = socket(AF_INET,SOCK_DGRAM,0);
    if(recv_sock_fd < 0){
        perror("Error: Unable to create the socket for sending camera frames to the buoy.\n");
        exit(EXIT_FAILURE);
    }

    // Bind recv socket to controller(listener) address and port
    int ret = bind(recv_sock_fd, (struct sockaddr *)&controller_addr,sizeof(controller_addr));
    if(ret == -1) {
        perror("Error: Unable to bind UDP receiver socket to controller address and port.\n");
        exit(EXIT_FAILURE);
    }

    // Save send_sock_fd to caller for cleanup
    sock_fd = recv_sock_fd;

    printf("Success: Created buoy receiver socket on the controller.\n");
}

// TODO: Implement
void Camera_UDP_Socket::recv_udp_msg(void){
}