#include"camera_socket.h"


// TODO: Comments
int create_socket(void){
    int sock_fd = socket(AF_INET,SOCK_DGRAM,0);

    if(sock_fd < 0){
        perror("Error: Unable to open socket\n");
        return EXIT_FAILURE;
    }

    return sock_fd;
}

sockaddr_in* create_socket_server(void){
    struct sockaddr_in* server_addr = new sockaddr_in;
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    server_addr->sin_addr.s_addr = inet_addr(RX_IP_ADDR);

    return server_addr;
}

ssize_t send_encoded_frame(cv::Mat frame, int sock_fd, sockaddr_in* server_addr, int jpeg_encoding_quality){
    std::vector<u_char> buf;

    // Encode frame object into buffer
    std::vector<int> imwrite_flags = {IMWRITE_JPEG_QUALITY, jpeg_encoding_quality};
    cv::imencode(".jpg",frame,buf,imwrite_flags);

    // Send encoded frame to receiver 
    size_t total_bytes_to_send = buf.size(); // Initial amount to send
    ssize_t num_bytes_sent = sendto(
        sock_fd,
        buf.data(),
        buf.size(),
        0,
        (struct sockaddr*)server_addr,
        sizeof(*server_addr)
    );

    if(num_bytes_sent < 0){
        perror("Error: Unable to send encoded frame\n");
        return EXIT_FAILURE;
    }

    size_t remaining_bytes_to_send = total_bytes_to_send - num_bytes_sent;
    size_t offset = num_bytes_sent;

    while(remaining_bytes_to_send > 0){ // Repeat sendto until entire buffer is sent
        ssize_t sent_repeat = sendto(
            sock_fd,
            buf.data() + offset,
            bytes_remaining,
            0,
            (struct sockaddr*)server_addr,
            sizeof(*server_addr)
        );
        if (sent_repeat < 0) {
            perror("Error: Unable to send encoded frame in loop");
            return EXIT_FAILURE;
        }

        // Update tracking variables
        offset += sent_repeat;
        bytes_remaining -= sent_repeat;
        num_bytes_sent += sent_repeat;  
    }
    return num_bytes_sent;
}