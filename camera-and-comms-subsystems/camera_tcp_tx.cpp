#include<iostream>
#include "camera_tcp_tx.h"
#include "camera_tcp_connection.h"

void Camera_TCP_TX::Observer::on_conn_success(){}

void Camera_TCP_TX::Observer::on_recv(const char *data, size_t n){}

void Camera_TCP_TX::Observer::on_disconnect(){}

Camera_TCP_TX::Camera_TCP_TX(io_context &context, Observer &observer) : context(context), tcp_connection(nullptr),observer(observer){}

void Camera_TCP_TX::connect(ip::tcp::endpoint &ep) {
    if (tcp_connection) return; // Connection already established prior

    ip::tcp::socket tcp_socket(context);

    boost::system::error_code ec;
    tcp_socket.connect(ep, ec);  // ← Synchronous connect

    if (ec) {
        std::cerr << "Error: Unable to establish TCP camera sender connection. "
                  << ec.message() << std::endl;
        observer.on_disconnect();
        return;
    }

    tcp_connection = Camera_TCP_Connection::get_instance(
        std::move(tcp_socket),
        (Camera_TCP_Connection::Observer&)observer,
        0
    );

    tcp_connection->start_receiving();

    std::cout << "Successfully connected to TCP camera frame sender." << std::endl;
    observer.on_conn_success();
}
void Camera_TCP_TX::disconnect(void){
    if(tcp_connection) tcp_connection->cleanup();
}

void Camera_TCP_TX::send_tcp_msg(const char* data, size_t n){
    if(!tcp_connection) {
        std::cerr << "Error: Unable to send TCP camera frame" << std::endl;
        return;
    }
    tcp_connection->send_tcp_msg(data,n);
}

// Override functions
void Camera_TCP_TX::on_recv(int conn_id, char* data, size_t n){
    observer.on_recv(data,n);
}
void Camera_TCP_TX::on_close_conn(int conn_id){
    if(!tcp_connection) return;
    delete Camera_TCP_Connection::get_instance();
    std::cout << "Disconnected from TCP Camera frame sender." << std::endl;
    observer.on_disconnect();
}