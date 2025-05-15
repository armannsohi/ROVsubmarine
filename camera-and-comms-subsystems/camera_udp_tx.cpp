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
#include "camera_udp_tx.h"


#define RX_BUF_SIZE 65536
#define SOCK_ERR -1
#define CONTROLLER_PORT 8009

// TODO: Comments
// ***The functions below are defined as general use***
Camera_UDP_TX* Camera_UDP_TX::cam_udp_tx = nullptr;
Camera_UDP_TX::Camera_UDP_TX(void){

}

Camera_UDP_TX * Camera_UDP_TX::get_instance(void){
    if(cam_udp_tx == nullptr) cam_udp_tx = new Camera_UDP_TX();
    return cam_udp_tx;
}

int Camera_UDP_TX::check_error(int condition,char *err_msg){
    if((bool)condition) {
        printf("Error: %s.\n",err_msg);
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
void Camera_UDP_TX::check_send_prog_args(int argc, char** argv){

    // Validate argument count
    if(argc < 4) { 
        printf("Command %s; Invalid argument count. Expected 4: program_name, buoy_ip, buoy_port, msg\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Check for formatting errors in arguments
    const char* buoy_ip = argv[1];
    int buoy_port =  atoi(argv[2]); // Account for regex parsing
    const char* send_buoy_msg = argv[3];

}

void Camera_UDP_TX::setup_send_sock(int argc, char **argv, int &sock_fd, sockaddr_in &send_addr)
{
    // Validate program arguments' formatting
    check_send_prog_args(argc, argv);

    // Validated program args 
    const char* buoy_ip = argv[1];
    int buoy_port =  atoi(argv[2]); // Account for regex parsing
    const char* send_buoy_msg = argv[3];

    // Setup buoy send socket address
    //struct sockaddr_in buoy_addr = {.sin_family = AF_INET, .sin_port = htons(buoy_port)};
    send_addr.sin_family = AF_INET;
    send_addr.sin_port = htons(buoy_port);

    // Check if buoy IP address can be converted to binary
    if(inet_pton(AF_INET,buoy_ip, &(send_addr.sin_addr)) <= 0) {
        printf("Error: Invalid, but correctly formatted buoy IP address.\n");
        exit(EXIT_FAILURE);
    }

    // Socket creation
    int send_sock_fd = socket(AF_INET,SOCK_DGRAM,0);

    if(send_sock_fd < 0){
        printf("Error: Unable to create the socket for sending camera frames to the buoy.\n");
        exit(EXIT_FAILURE);
    }

    // Save send_sock_fd to caller for cleanup
    sock_fd = send_sock_fd;

    printf("Success: Created buoy sender socket.\n");
    fflush(stdout);
}


void Camera_UDP_TX::cleanup_send(int sock_fd)
{
    int ret = close(sock_fd);
    if(ret == -1){
        printf("Error: Unable to close UDP send socket.\n");
        fflush(stdout);
    }
}

void Camera_UDP_TX::send_udp_msg(int sock_fd, char* msg, size_t n,struct sockaddr_in * buoy_addr){
    // Note: the variable address of buoy_addr is used 

    // Send the message and store the return value
    //int ret = sendto(sock_fd, msg, strlen(msg)+1,0,(struct sockaddr *)buoy_addr,sizeof(*buoy_addr));
    int ret = sendto(sock_fd, msg, n, 0, (struct sockaddr *)buoy_addr,sizeof(*buoy_addr));
    
    // Handle erroneous sends
    if(ret < 0){
        printf("Error: Unable to send message to buoy over UDP.\n");
        fflush(stdout);
        //cleanup_send(sock_fd);
        //exit(EXIT_FAILURE);
    } else {
        //printf("Success: Sent message - \"%s\" to %s:%d.\n",msg,RX_IP_ADDR,PORT);
        //fflush(stdout);
        //cleanup_send(sock_fd);
    }
}

// TODO: Implement
void Camera_UDP_TX::send_udp_frame(void){

}

void Camera_UDP_TX::cleanup(void){
    if(cam_udp_tx != nullptr) delete cam_udp_tx;
}

void Camera_UDP_TX::setup_send_sock(int &sock_fd, sockaddr_in *send_addr){


    // Setup buoy send socket address
    struct sockaddr_in buoy_addr = {.sin_family = AF_INET, .sin_port = send_addr->sin_port, .sin_addr = send_addr->sin_addr};
    //send_addr = buoy_addr;

    // Socket creation
    int send_sock_fd = socket(AF_INET,SOCK_DGRAM,0);

    if(send_sock_fd < 0){
        printf("Error: Unable to create the socket for sending camera frames to the buoy.\n");
        exit(EXIT_FAILURE);
    }

    // Save send_sock_fd to caller for cleanup
    sock_fd = send_sock_fd;

    printf("Success: Created buoy sender socket.\n");
    fflush(stdout);
}
