#pragma once

#include<boost/asio.hpp>

#include "camera_tcp_connection.h"

class Camera_TCP_RX : Camera_TCP_Connection::Observer {
public:
    // Superclass struct to be overridden
    struct Observer {
        virtual void on_recv(int conn_id, char* data, size_t n);
        virtual void on_close_conn(int conn_id);
        virtual void on_conn_success(int conn_id);
    };
    Camera_TCP_RX(Camera_TCP_RX &inst) = delete;
    static Camera_TCP_RX * get_instance();

    bool listen(const ip::tcp &protocol, uint16_t port);
    void start_accept_pending_connection(void);
    void send_tcp_msg(int conn_id, char* data, size_t n);
    void cleanup(void);
    Camera_TCP_RX(io_context &io_context, Observer& observer);

private:
    //Camera_TCP_RX(io_context &io_context, Observer& observer);
    void accept_new_connection(void);

    void on_recv(int conn_id, char* data, size_t n) override;
    void on_close_conn(int conn_id) override;
    
    static Camera_TCP_RX * tcp_server;
    ip::tcp::acceptor tcp_acceptor;
    std::unordered_map<int, Camera_TCP_Connection*> tcp_connections;
    Observer &observer;

    int num_connections;
    bool is_accepting, is_closed;
};
