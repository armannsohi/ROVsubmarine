#pragma once

#include<boost/asio.hpp>

#include "camera_tcp_connection.h"

class Camera_TCP_TX : Camera_TCP_Connection::Observer {
public:
    // Superclass struct to be overridden
    struct Observer {
        virtual void on_recv(int conn_id, char* data, size_t n);
        virtual void on_close_conn(int conn_id);
        virtual void on_conn_success(int conn_id);
    };
    Camera_TCP_TX(Camera_TCP_TX &inst) = delete;
    static Camera_TCP_TX * get_instance()

    bool listen(ip::tcp::protocol &protocol, uint16_t port);
    void start_accept_pending_connection(void);
    void send_tcp_msg(int conn_id, char* data, size_t n);
    void cleanup(void);

private:
    static Camera_TCP_TX * tcp_server;
    void exec_accept(void);
    void exec_recv(int conn_id, char* data, size_t n);
    
    void on_close_conn(int conn_id) override;
  
    ip::tcp::acceptor tcp_acceptor;
    std::unordered_map<int, std::shared_ptr<TcpConnection>> tcp_connections;
    Observer &observer;

    int num_connections;
    bool is_accepting, is_closed;
};