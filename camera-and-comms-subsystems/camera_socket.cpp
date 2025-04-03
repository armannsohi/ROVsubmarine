#include"camera_socket.h"
#include<opencv4/opencv2/opencv.hpp>
#include<opencv4/opencv2/videoio.hpp>
#include<opencv4/opencv2/highgui/highgui.hpp>
#include<opencv4/opencv2/imgproc.hpp>

#define RX_BUF_SIZE 65536

// TODO: Comments
int create_socket(void){
    int sock_fd = socket(AF_INET,SOCK_DGRAM,0);

    if(sock_fd < 0){
        perror("Error: Unable to open socket\n");
        return -1;
    }

    return sock_fd;
}

sockaddr_in* create_socket_server_tx(void){
    struct sockaddr_in* server_addr = new sockaddr_in;
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    server_addr->sin_addr.s_addr = inet_addr(RX_IP_ADDR);

    return server_addr;
}

void create_socket_server_rx(int sock_fd, sockaddr_in*& host_addr, sockaddr_in*& user_client){
    struct sockaddr_in *server_addr = new struct sockaddr_in, *client_addr = new struct sockaddr_in;
    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(PORT);
    server_addr->sin_addr.s_addr = INADDR_ANY;

    socklen_t client_addr_length = sizeof(*client_addr);
    

    if(bind(sock_fd, (struct sockaddr*)server_addr, sizeof(*server_addr)) < 0){
        perror("Error: Unable to bind to socket to server address\n");
        delete server_addr;
        delete client_addr;
        return;
    }

    // Both of these pointer references are used to effectively return the server and client addresses for deletion
    host_addr = server_addr;
    user_client = client_addr;
    return;
}

ssize_t send_encoded_frame(cv::Mat frame, int sock_fd, sockaddr_in* server_addr, int jpeg_encoding_quality){
    std::vector<u_char> buf;

    // Encode frame object into buffer
    std::vector<int> imwrite_flags = {cv::IMWRITE_JPEG_QUALITY, jpeg_encoding_quality};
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
        return -1;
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
            return -1;
        }

        // Update tracking variables
        offset += sent_repeat;
        remaining_butes_to_send -= sent_repeat;
        num_bytes_sent += sent_repeat;  
    }
    return num_bytes_sent;
}

cv::Mat receive_decoded_frame(int server_sock_fd, sockaddr_in* client_addr){
    int frame_length;
    char receive_buf[RX_BUF_SIZE];

    size_t client_addr_length = sizeof(*client_addr)
    ssize_t num_bytes_read = recvfrom(server_sock_fd,receive_buf,RX_BUF_SIZE,0,(struct sockaddr*)client_addr,&client_addr_length);

    if(num_bytes_read < 0){
        perror("Error: Unable to read frame\n");
        return cv::Mat();
    }

    std::vector<u_char> dec_buf(receive_buf,receive_buf+num_bytes_read);
    cv::Mat frame = cv::imdecode(dec_buf,cv::IMREAD_COLOR);
    return frame;
}

